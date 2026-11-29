#include <QCommandLineOption>
#include <QCommandLineParser>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QGuiApplication>
#include <QJSEngine>
#include <QJSValue>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QMetaType>
#include <QMap>
#include <QProcess>
#include <QQmlComponent>
#include <QQmlError>
#include <QQmlContext>
#include <QQmlEngine>
#include <QRegularExpression>
#include <QTemporaryFile>
#include <QTextStream>
#include <QUrl>

#include <readline/history.h>
#include <readline/readline.h>

#include <cstdlib>
#include <memory>
#include <optional>

namespace {

constexpr auto kDefaultEditor = "vim";
constexpr auto kUsageText = R"(.discard, .d                  Clear the current buffer and the current input block
.edit, .e                     Edit the current visible buffer and evaluate it from scratch
.examples [qjs|qml]           Show bundled example files
.help, .h, .?                 Show help
.load, .l <file>              Load and evaluate a file incrementally in the current session
.open, .o <file>              Load a file into the current visible buffer without evaluating it
.qmlcall <object> <call>      Call a method on a loaded QML object
.qmlcontext <name> <value>    Set a QML context property for future loads
.qmlcontextclear [name]       Clear one or all QML context properties
.qmlcontexts                  Show configured QML context properties
.qmlcontextload <file>        Load QML context properties from a JSON object file
.qmlexpr <expr>               Evaluate an expression with the QML root exposed as root
.qmlget <object> <property>   Read a property from a loaded QML object
.qmlobjects                   Show loaded QML objects with objectName
.qmlopen <file>               Load and instantiate a QML file
.qmlreload                    Reload the currently loaded QML file
.qmlroot                      Show the current QML root object
.qmlset <object> <property> <value>
                              Write a property on a loaded QML object
.quit, .q                     Quit the program
.reset                        Reset the current JavaScript and QML session state
.run, .r                      Evaluate the current visible buffer from scratch
.save, .s [file]              Save the current visible buffer
.show, .sh [range]            Show the current visible buffer with line numbers
                              range: start or start:end
                              examples: .show 3   .show 3:8)";

QTextStream standardOutput(stdout);
QTextStream standardError(stderr);

enum class EngineMode {
    Qjs,
    Qml
};

struct ParsedCommand
{
    QString commandName;
    QString argument;
};

struct ShowRange
{
    int firstLineNumber = 1;
    int lastLineNumber = -1;
};

std::optional<QString> readConsoleLine(const QString& promptText)
{
    const QByteArray promptBytes = promptText.toLocal8Bit();
    char* rawLine = ::readline(promptBytes.constData());
    if (rawLine == nullptr) {
        return std::nullopt;
    }

    const QString line = QString::fromLocal8Bit(rawLine);
    std::free(rawLine);
    return line;
}

ParsedCommand parseCommand(const QString& trimmedLine)
{
    const QStringList commandParts = trimmedLine.split(QRegularExpression(QStringLiteral("\\s+")),
                                                       Qt::SkipEmptyParts);

    ParsedCommand parsedCommand;
    if (commandParts.isEmpty()) {
        return parsedCommand;
    }

    parsedCommand.commandName = commandParts.first();
    parsedCommand.argument = trimmedLine.mid(parsedCommand.commandName.size()).trimmed();
    return parsedCommand;
}

QString trimTrailingNewlines(QString text)
{
    while (text.endsWith(QLatin1Char('\n'))) {
        text.chop(1);
    }
    return text;
}

QString formatVariant(const QVariant& value)
{
    if (!value.isValid()) {
        return QStringLiteral("undefined");
    }

    if (value.metaType().id() == QMetaType::Bool) {
        return value.toBool() ? QStringLiteral("true") : QStringLiteral("false");
    }

    return value.toString();
}

bool printEvaluationError(const QJSValue& evaluationResult)
{
    if (!evaluationResult.isError()) {
        return false;
    }

    const int lineNumber = evaluationResult.property(QStringLiteral("lineNumber")).toInt();
    standardError << QStringLiteral("Uncaught exception at line %1: %2")
                         .arg(lineNumber)
                         .arg(evaluationResult.toString())
                  << Qt::endl;
    return true;
}

QString formatQmlError(const QQmlError& error)
{
    const QString source = error.url().isEmpty() ? QStringLiteral("<unknown>") : error.url().toString();
    const int line = error.line();
    const int column = error.column();

    if (line > 0 && column > 0) {
        return QStringLiteral("%1:%2:%3: %4").arg(source).arg(line).arg(column).arg(error.description());
    }

    if (line > 0) {
        return QStringLiteral("%1:%2: %3").arg(source).arg(line).arg(error.description());
    }

    return QStringLiteral("%1: %2").arg(source).arg(error.description());
}

bool isUsableJavaScriptIdentifier(const QString& text)
{
    static const QRegularExpression identifierPattern(
        QStringLiteral(R"(^[$A-Za-z_][$0-9A-Za-z_]*$)"));
    return identifierPattern.match(text).hasMatch();
}

QString examplesDirectoryPath(const QString& category)
{
    const QString relativeExamplesPath = QStringLiteral("examples/%1").arg(category);

    const QDir currentDir(QDir::currentPath());
    const QString currentPathCandidate = currentDir.filePath(relativeExamplesPath);
    if (QFileInfo::exists(currentPathCandidate)) {
        return currentPathCandidate;
    }

    const QDir applicationDir(QCoreApplication::applicationDirPath());
    const QString appPathCandidate = applicationDir.filePath(relativeExamplesPath);
    if (QFileInfo::exists(appPathCandidate)) {
        return appPathCandidate;
    }

    const QString parentCandidate = applicationDir.filePath(QStringLiteral("../%1").arg(relativeExamplesPath));
    return QDir::cleanPath(parentCandidate);
}

QString normalizeSourceCode(QString sourceCode)
{
    if (!sourceCode.isEmpty() && !sourceCode.endsWith(QLatin1Char('\n'))) {
        sourceCode += QLatin1Char('\n');
    }
    return sourceCode;
}

QString joinSourceCodeBlocks(const QString& firstBlock, const QString& secondBlock)
{
    QString joinedSourceCode;

    if (!firstBlock.isEmpty()) {
        joinedSourceCode += normalizeSourceCode(firstBlock);
    }

    if (!secondBlock.isEmpty()) {
        joinedSourceCode += normalizeSourceCode(secondBlock);
    }

    return joinedSourceCode;
}

std::optional<ShowRange> parseShowRange(const QString& rangeText)
{
    ShowRange showRange;

    if (rangeText.isEmpty()) {
        return showRange;
    }

    const QRegularExpression rangePattern(
        QStringLiteral(R"(^\s*(\d+)(?:\s*:\s*(\d+))?\s*$)"));
    const QRegularExpressionMatch match = rangePattern.match(rangeText);
    if (!match.hasMatch()) {
        return std::nullopt;
    }

    showRange.firstLineNumber = match.captured(1).toInt();
    if (showRange.firstLineNumber <= 0) {
        return std::nullopt;
    }

    if (match.lastCapturedIndex() >= 2 && !match.captured(2).isEmpty()) {
        showRange.lastLineNumber = match.captured(2).toInt();
        if (showRange.lastLineNumber <= 0 || showRange.lastLineNumber < showRange.firstLineNumber) {
            return std::nullopt;
        }
    }

    return showRange;
}

class JavaScriptEvaluator
{
public:
    JavaScriptEvaluator(QObject* parent, EngineMode engineMode)
        : engineParent(parent)
        , selectedEngineMode(engineMode)
    {
        resetEngine();
    }

    bool evaluateIncrementally(const QString& sourceCode)
    {
        return evaluateWithEngine(*scriptEngine, sourceCode);
    }

    bool evaluateFromScratch(const QString& sourceCode)
    {
        std::unique_ptr<QJSEngine> freshEngine = createEngine();
        const bool evaluationSucceeded = evaluateWithEngine(*freshEngine, sourceCode);
        if (evaluationSucceeded) {
            scriptEngine = std::move(freshEngine);
        }
        return evaluationSucceeded;
    }

    void reset()
    {
        resetEngine();
    }

private:
    std::unique_ptr<QJSEngine> createEngine() const
    {
        std::unique_ptr<QJSEngine> engine;
        if (selectedEngineMode == EngineMode::Qml) {
            engine = std::make_unique<QQmlEngine>();
        } else {
            engine = std::make_unique<QJSEngine>();
        }

        if (engineParent != nullptr) {
            engine->setParent(engineParent);
        }

        engine->installExtensions(QJSEngine::ConsoleExtension | QJSEngine::GarbageCollectionExtension);
        engine->globalObject().setProperty(QStringLiteral("global"), engine->globalObject());
        return engine;
    }

    void resetEngine()
    {
        scriptEngine = createEngine();
    }

    bool evaluateWithEngine(QJSEngine& engine, const QString& sourceCode) const
    {
        const QJSValue evaluationResult = engine.evaluate(sourceCode, QStringLiteral("qjs"));

        if (printEvaluationError(evaluationResult)) {
            return false;
        }

        standardOutput << evaluationResult.toString() << Qt::endl;
        return true;
    }

    QObject* engineParent = nullptr;
    EngineMode selectedEngineMode = EngineMode::Qjs;
    std::unique_ptr<QJSEngine> scriptEngine;
};

class QmlRuntime
{
public:
    QmlRuntime()
        : qmlEngine(std::make_unique<QQmlEngine>())
    {
    }

    void reset()
    {
        componentContext.reset();
        rootObject.reset();
        currentQmlFilePath.clear();
        contextProperties.clear();
        qmlEngine = std::make_unique<QQmlEngine>();
    }

    bool openFile(const QString& filePath)
    {
        if (filePath.isEmpty()) {
            standardError << QStringLiteral(".qmlopen requires a file path.") << Qt::endl;
            return false;
        }

        const QString absoluteFilePath = QFileInfo(filePath).absoluteFilePath();
        QQmlComponent component(qmlEngine.get(), QUrl::fromLocalFile(absoluteFilePath));
        if (component.isError()) {
            printComponentErrors(component);
            return false;
        }

        auto freshContext = std::make_unique<QQmlContext>(qmlEngine->rootContext());
        for (auto it = contextProperties.cbegin(); it != contextProperties.cend(); ++it) {
            freshContext->setContextProperty(it.key(), it.value());
        }

        std::unique_ptr<QObject> createdRootObject(component.create(freshContext.get()));
        if (!createdRootObject) {
            printComponentErrors(component);
            return false;
        }

        currentQmlFilePath = absoluteFilePath;
        componentContext = std::move(freshContext);
        rootObject = std::move(createdRootObject);
        standardOutput << QStringLiteral("Loaded QML root: %1")
                              .arg(describeObject(*rootObject))
                       << Qt::endl;
        return true;
    }

    bool reload()
    {
        if (currentQmlFilePath.isEmpty()) {
            standardError << QStringLiteral("No QML file has been loaded.") << Qt::endl;
            return false;
        }

        return openFile(currentQmlFilePath);
    }

    bool showRoot() const
    {
        const QObject* currentRootObject = requireRootObject();
        if (!currentRootObject) {
            return false;
        }

        standardOutput << QStringLiteral("QML root: %1").arg(describeObject(*currentRootObject))
                       << Qt::endl;
        return true;
    }

    bool showObjects() const
    {
        const QObject* currentRootObject = requireRootObject();
        if (!currentRootObject) {
            return false;
        }

        const QList<const QObject*> objects = collectObjects(*currentRootObject);
        for (const QObject* object : objects) {
            standardOutput << describeObject(*object) << Qt::endl;
        }
        return true;
    }

    bool setContextPropertyValue(const QString& name, const QString& valueExpression)
    {
        if (name.trimmed().isEmpty()) {
            standardError << QStringLiteral(".qmlcontext requires a property name.") << Qt::endl;
            return false;
        }

        const QJSValue evaluatedValue = qmlEngine->evaluate(
            QStringLiteral("(%1)").arg(valueExpression),
            QStringLiteral(".qmlcontext"));
        if (printEvaluationError(evaluatedValue)) {
            return false;
        }

        contextProperties.insert(name, evaluatedValue.toVariant());
        standardOutput << QStringLiteral("Set context property: %1").arg(name) << Qt::endl;
        return true;
    }

    bool clearContextPropertyValue(const QString& name)
    {
        if (name.trimmed().isEmpty()) {
            contextProperties.clear();
            standardOutput << QStringLiteral("Cleared all context properties.") << Qt::endl;
            return true;
        }

        if (!contextProperties.remove(name)) {
            standardError << QStringLiteral("No context property named '%1'.").arg(name) << Qt::endl;
            return false;
        }

        standardOutput << QStringLiteral("Cleared context property: %1").arg(name) << Qt::endl;
        return true;
    }

    bool showContextProperties() const
    {
        if (contextProperties.isEmpty()) {
            standardOutput << QStringLiteral("No context properties configured.") << Qt::endl;
            return true;
        }

        for (auto it = contextProperties.cbegin(); it != contextProperties.cend(); ++it) {
            standardOutput << QStringLiteral("%1 = %2").arg(it.key(), formatVariant(it.value()))
                           << Qt::endl;
        }
        return true;
    }

    bool loadContextPropertiesFromFile(const QString& filePath)
    {
        if (filePath.trimmed().isEmpty()) {
            standardError << QStringLiteral(".qmlcontextload requires a file path.") << Qt::endl;
            return false;
        }

        QFile inputFile(filePath);
        if (!inputFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            standardError << QStringLiteral("%1: Cannot open.").arg(filePath) << Qt::endl;
            return false;
        }

        const QByteArray inputBytes = inputFile.readAll();
        QJsonParseError parseError;
        const QJsonDocument document = QJsonDocument::fromJson(inputBytes, &parseError);
        if (parseError.error != QJsonParseError::NoError) {
            standardError << QStringLiteral("%1:%2: %3")
                                 .arg(filePath)
                                 .arg(parseError.offset)
                                 .arg(parseError.errorString())
                          << Qt::endl;
            return false;
        }

        if (!document.isObject()) {
            standardError << QStringLiteral("%1: Top-level JSON value must be an object.")
                          .arg(filePath)
                          << Qt::endl;
            return false;
        }

        const QVariantMap loadedValues = document.object().toVariantMap();
        for (auto it = loadedValues.cbegin(); it != loadedValues.cend(); ++it) {
            contextProperties.insert(it.key(), it.value());
        }

        standardOutput << QStringLiteral("Loaded %1 context propert%2 from %3")
                              .arg(loadedValues.size())
                              .arg(loadedValues.size() == 1 ? QStringLiteral("y") : QStringLiteral("ies"))
                              .arg(QFileInfo(filePath).fileName())
                       << Qt::endl;
        return true;
    }

    bool getProperty(const QString& objectName, const QString& propertyName) const
    {
        QObject* targetObject = resolveObject(objectName);
        if (!targetObject) {
            return false;
        }

        if (!hasProperty(*targetObject, propertyName)) {
            standardError << QStringLiteral("%1 has no property named '%2'.")
                                 .arg(describeObject(*targetObject))
                                 .arg(propertyName)
                          << Qt::endl;
            return false;
        }

        standardOutput << formatVariant(targetObject->property(propertyName.toLocal8Bit().constData()))
                       << Qt::endl;
        return true;
    }

    bool setProperty(const QString& objectName,
                     const QString& propertyName,
                     const QString& valueExpression) const
    {
        QObject* targetObject = resolveObject(objectName);
        if (!targetObject) {
            return false;
        }

        if (!hasProperty(*targetObject, propertyName)) {
            standardError << QStringLiteral("%1 has no property named '%2'.")
                                 .arg(describeObject(*targetObject))
                                 .arg(propertyName)
                          << Qt::endl;
            return false;
        }

        const QJSValue evaluatedValue = qmlEngine->evaluate(
            QStringLiteral("(%1)").arg(valueExpression),
            QStringLiteral(".qmlset"));
        if (printEvaluationError(evaluatedValue)) {
            return false;
        }

        if (!targetObject->setProperty(propertyName.toLocal8Bit().constData(), evaluatedValue.toVariant())) {
            standardError << QStringLiteral("Failed to set %1.%2. Use a JavaScript expression such as 123, true, \"text\", [1, 2], or { key: \"value\" }.")
                                 .arg(describeObject(*targetObject))
                                 .arg(propertyName)
                          << Qt::endl;
            return false;
        }

        standardOutput << QStringLiteral("ok") << Qt::endl;
        return true;
    }

    bool call(const QString& objectName, const QString& callExpression) const
    {
        QObject* targetObject = resolveObject(objectName);
        if (!targetObject) {
            return false;
        }

        QJSValue globalObject = qmlEngine->globalObject();
        globalObject.setProperty(QStringLiteral("__qjsTarget"), qmlEngine->newQObject(targetObject));
        const QJSValue callResult = qmlEngine->evaluate(
            QStringLiteral("__qjsTarget.%1").arg(callExpression),
            QStringLiteral(".qmlcall"));
        globalObject.deleteProperty(QStringLiteral("__qjsTarget"));

        if (printEvaluationError(callResult)) {
            return false;
        }

        standardOutput << callResult.toString() << Qt::endl;
        return true;
    }

    bool evaluateExpression(const QString& expression) const
    {
        QObject* currentRootObject = resolveObject(QStringLiteral("root"));
        if (!currentRootObject) {
            return false;
        }

        QJSValue globalObject = qmlEngine->globalObject();
        globalObject.setProperty(QStringLiteral("root"), qmlEngine->newQObject(currentRootObject));
        const QList<const QObject*> objects = collectObjects(*currentRootObject);
        QStringList injectedNames;
        for (const QObject* object : objects) {
            const QString objectName = object->objectName();
            if (objectName.isEmpty() || !isUsableJavaScriptIdentifier(objectName)) {
                continue;
            }

            globalObject.setProperty(objectName, qmlEngine->newQObject(const_cast<QObject*>(object)));
            injectedNames.append(objectName);
        }
        const QJSValue evaluationResult =
            qmlEngine->evaluate(expression, QStringLiteral(".qmlexpr"));
        for (const QString& injectedName : injectedNames) {
            if (injectedName != QStringLiteral("root")) {
                globalObject.deleteProperty(injectedName);
            }
        }
        globalObject.deleteProperty(QStringLiteral("root"));

        if (printEvaluationError(evaluationResult)) {
            return false;
        }

        standardOutput << evaluationResult.toString() << Qt::endl;
        return true;
    }

private:
    const QObject* requireRootObject() const
    {
        if (rootObject) {
            return rootObject.get();
        }

        standardError << QStringLiteral("No QML file has been loaded.") << Qt::endl;
        return nullptr;
    }

    QObject* resolveObject(const QString& objectName) const
    {
        const QObject* currentRootObject = requireRootObject();
        if (!currentRootObject) {
            return nullptr;
        }

        if (objectName.isEmpty() || objectName == QStringLiteral(".")
            || objectName == QStringLiteral("root")) {
            return rootObject.get();
        }

        if (currentRootObject->objectName() == objectName) {
            return rootObject.get();
        }

        QObject* resolvedObject = rootObject->findChild<QObject*>(objectName, Qt::FindChildrenRecursively);
        if (!resolvedObject) {
            standardError << QStringLiteral("Cannot find QML object '%1'. Use objectName to address objects.")
                                 .arg(objectName)
                          << Qt::endl;
        }
        return resolvedObject;
    }

    bool hasProperty(const QObject& object, const QString& propertyName) const
    {
        return object.metaObject()->indexOfProperty(propertyName.toLocal8Bit().constData()) >= 0
               || object.dynamicPropertyNames().contains(propertyName.toLocal8Bit());
    }

    QString describeObject(const QObject& object) const
    {
        const QString objectName = object.objectName().isEmpty()
                                       ? QStringLiteral("<unnamed>")
                                       : object.objectName();
        return QStringLiteral("%1 (%2)").arg(objectName, object.metaObject()->className());
    }

    QList<const QObject*> collectObjects(const QObject& root) const
    {
        QList<const QObject*> objects;
        objects.append(&root);

        const QList<QObject*> children = root.findChildren<QObject*>(QString(), Qt::FindChildrenRecursively);
        for (QObject* child : children) {
            if (!child->objectName().isEmpty()) {
                objects.append(child);
            }
        }

        return objects;
    }

    void printComponentErrors(const QQmlComponent& component) const
    {
        const QList<QQmlError> errors = component.errors();
        if (errors.isEmpty()) {
            standardError << QStringLiteral("Failed to load QML component.") << Qt::endl;
            return;
        }

        for (const QQmlError& error : errors) {
            standardError << formatQmlError(error) << Qt::endl;
        }
    }

    std::unique_ptr<QQmlEngine> qmlEngine;
    std::unique_ptr<QQmlContext> componentContext;
    std::unique_ptr<QObject> rootObject;
    QString currentQmlFilePath;
    QMap<QString, QVariant> contextProperties;
};

class ReplSession
{
public:
    ReplSession(QGuiApplication& application, EngineMode engineMode)
        : javaScriptEvaluator(&application, engineMode)
        , qmlRuntime(engineMode == EngineMode::Qml ? std::make_unique<QmlRuntime>() : nullptr)
        , historyFilePath(QDir::homePath() + QStringLiteral("/.qjs_history"))
    {
    }

    int run()
    {
        loadHistory();

        while (!shouldQuit) {
            const std::optional<QString> line = readConsoleLine(currentPrompt);
            if (!line.has_value()) {
                break;
            }

            processLine(*line);
        }

        saveHistory();
        return 0;
    }

private:
    void loadHistory() const
    {
        ::using_history();
        ::read_history(historyFilePath.toLocal8Bit().constData());
    }

    void saveHistory() const
    {
        ::write_history(historyFilePath.toLocal8Bit().constData());
    }

    void processLine(const QString& line)
    {
        const QString trimmedLine = line.trimmed();

        if (trimmedLine.isEmpty()) {
            if (currentInputSourceCode.isEmpty()) {
                return;
            }

            evaluateCurrentInputBlock();
            return;
        }

        if (handleCommand(trimmedLine)) {
            return;
        }

        currentInputSourceCode += line;
        currentInputSourceCode += QLatin1Char('\n');
    }

    bool handleCommand(const QString& trimmedLine)
    {
        if (!trimmedLine.startsWith(QLatin1Char('.'))) {
            return false;
        }

        const ParsedCommand parsedCommand = parseCommand(trimmedLine);
        const QString& commandName = parsedCommand.commandName;

        if (commandName == QStringLiteral(".quit") || commandName == QStringLiteral(".q")) {
            shouldQuit = true;
            return true;
        }

        if (commandName == QStringLiteral(".help") || commandName == QStringLiteral(".h")
            || commandName == QStringLiteral(".?")) {
            standardOutput << kUsageText << Qt::endl;
            addHistoryEntry(trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".edit") || commandName == QStringLiteral(".e")) {
            openEditor(trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".examples")) {
            showExamples(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".show") || commandName == QStringLiteral(".sh")) {
            showVisibleSourceCode(parsedCommand.argument);
            addHistoryEntry(trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".discard") || commandName == QStringLiteral(".d")) {
            discardVisibleSourceCode();
            addHistoryEntry(trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".run") || commandName == QStringLiteral(".r")) {
            runVisibleSourceCode();
            addHistoryEntry(trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".load") || commandName == QStringLiteral(".l")) {
            loadAndEvaluateFile(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlopen")) {
            openQmlFile(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlobjects")) {
            showQmlObjects(trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlreload")) {
            reloadQmlFile(trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlcontext")) {
            setQmlContextProperty(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlcontexts")) {
            showQmlContextProperties(trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlcontextload")) {
            loadQmlContextProperties(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlcontextclear")) {
            clearQmlContextProperty(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlroot")) {
            showQmlRoot(trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlget")) {
            getQmlProperty(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlset")) {
            setQmlProperty(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlcall")) {
            callQmlMethod(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".qmlexpr")) {
            evaluateQmlExpression(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".open") || commandName == QStringLiteral(".o")) {
            openFileIntoVisibleBuffer(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".save") || commandName == QStringLiteral(".s")) {
            saveVisibleBuffer(parsedCommand.argument, trimmedLine);
            return true;
        }

        if (commandName == QStringLiteral(".reset")) {
            resetSession(trimmedLine);
            return true;
        }


        standardError << QStringLiteral("Unknown command: %1").arg(commandName) << Qt::endl;
        return true;
    }

    QString visibleSourceCode() const
    {
        return joinSourceCodeBlocks(committedSourceCode, currentInputSourceCode);
    }

    void replaceVisibleSourceCode(const QString& sourceCode)
    {
        committedSourceCode = normalizeSourceCode(sourceCode);
        currentInputSourceCode.clear();
    }

    void appendCommittedSourceCode(const QString& sourceCode)
    {
        if (sourceCode.isEmpty()) {
            return;
        }

        committedSourceCode = joinSourceCodeBlocks(committedSourceCode, sourceCode);
    }

    void evaluateCurrentInputBlock()
    {
        const QString sourceCodeToEvaluate = currentInputSourceCode;
        if (!javaScriptEvaluator.evaluateIncrementally(sourceCodeToEvaluate)) {
            return;
        }

        appendCommittedSourceCode(sourceCodeToEvaluate);
        addHistoryEntry(trimmedSourceForHistory(sourceCodeToEvaluate));
        currentInputSourceCode.clear();
    }

    void runVisibleSourceCode()
    {
        const QString sourceCodeToEvaluate = visibleSourceCode();
        if (sourceCodeToEvaluate.isEmpty()) {
            standardError << QStringLiteral("Edit buffer is empty.") << Qt::endl;
            return;
        }

        if (!javaScriptEvaluator.evaluateFromScratch(sourceCodeToEvaluate)) {
            return;
        }

        replaceVisibleSourceCode(sourceCodeToEvaluate);
    }

    void addHistoryEntry(const QString& historyEntry) const
    {
        if (historyEntry.trimmed().isEmpty()) {
            return;
        }
        ::add_history(historyEntry.toLocal8Bit().constData());
    }

    QString trimmedSourceForHistory(QString sourceCode) const
    {
        return trimTrailingNewlines(sourceCode);
    }

    QString determineEditorCommand() const
    {
        QString editorCommand = qEnvironmentVariable("QJS_EDITOR");
        if (editorCommand.isEmpty()) {
            editorCommand = qEnvironmentVariable("VISUAL");
        }
        if (editorCommand.isEmpty()) {
            editorCommand = qEnvironmentVariable("EDITOR");
        }
        if (editorCommand.isEmpty()) {
            editorCommand = QString::fromLatin1(kDefaultEditor);
        }
        return editorCommand;
    }

    std::optional<QString> readTextFile(const QString& filePath) const
    {
        QFile inputFile(filePath);
        if (!inputFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            standardError << QStringLiteral("%1: Cannot open.").arg(filePath) << Qt::endl;
            return std::nullopt;
        }

        QTextStream inputStream(&inputFile);
        return inputStream.readAll();
    }

    bool writeTextFile(const QString& filePath, const QString& sourceCode) const
    {
        QFile outputFile(filePath);
        if (!outputFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
            standardError << QStringLiteral("%1: Cannot write.").arg(filePath) << Qt::endl;
            return false;
        }

        QTextStream outputStream(&outputFile);
        outputStream << sourceCode;
        outputStream.flush();
        return outputStream.status() == QTextStream::Ok;
    }

    void rememberVisibleBufferFilePath(const QString& filePath)
    {
        rememberedVisibleBufferFilePath = QFileInfo(filePath).absoluteFilePath();
    }

    void openEditor(const QString& historyEntry)
    {
        QTemporaryFile temporaryFile(QDir::tempPath() + QStringLiteral("/qjs_XXXXXX.js"));
        if (!temporaryFile.open()) {
            standardError << QStringLiteral("Cannot open a temporary file.") << Qt::endl;
            return;
        }

        QTextStream outputStream(&temporaryFile);
        outputStream << visibleSourceCode();
        outputStream.flush();

        const QString temporaryFilePath = temporaryFile.fileName();
        temporaryFile.close();

        const QString editorCommand = determineEditorCommand();
        QStringList editorCommandParts = QProcess::splitCommand(editorCommand);
        if (editorCommandParts.isEmpty()) {
            standardError << QStringLiteral("Cannot determine the editor command.") << Qt::endl;
            return;
        }

        const QString editorProgram = editorCommandParts.takeFirst();
        editorCommandParts.append(temporaryFilePath);

        QProcess editorProcess;
        editorProcess.setInputChannelMode(QProcess::ForwardedInputChannel);
        editorProcess.setProcessChannelMode(QProcess::ForwardedChannels);
        editorProcess.start(editorProgram, editorCommandParts);

        if (!editorProcess.waitForStarted()) {
            standardError << QStringLiteral("Cannot start the editor: %1").arg(editorProgram)
                          << Qt::endl;
            return;
        }

        editorProcess.waitForFinished(-1);

        const std::optional<QString> editedSourceCode = readTextFile(temporaryFilePath);
        if (!editedSourceCode.has_value()) {
            standardError << QStringLiteral("Cannot open the edited temporary file.") << Qt::endl;
            return;
        }

        replaceVisibleSourceCode(*editedSourceCode);
        addHistoryEntry(historyEntry);

        if (visibleSourceCode().isEmpty()) {
            standardOutput << QStringLiteral("Edit buffer is empty.") << Qt::endl;
            return;
        }

        runVisibleSourceCode();
    }

    void showVisibleSourceCode(const QString& rangeText) const
    {
        const QString sourceCodeToShow = visibleSourceCode();
        if (sourceCodeToShow.isEmpty()) {
            standardOutput << QStringLiteral("Edit buffer is empty.") << Qt::endl;
            return;
        }

        const std::optional<ShowRange> showRange = parseShowRange(rangeText);
        if (!showRange.has_value()) {
            standardError << QStringLiteral("Invalid range. Use .show, .show 3, or .show 3:8")
                          << Qt::endl;
            return;
        }

        const QStringList allLines = sourceCodeToShow.split(QLatin1Char('\n'));
        int availableLineCount = allLines.size();
        if (!allLines.isEmpty() && allLines.last().isEmpty()) {
            --availableLineCount;
        }

        if (availableLineCount <= 0) {
            standardOutput << QStringLiteral("Edit buffer is empty.") << Qt::endl;
            return;
        }

        const int firstLineNumber = qBound(1, showRange->firstLineNumber, availableLineCount);
        const int lastLineNumber = showRange->lastLineNumber > 0
                                       ? qBound(firstLineNumber,
                                                showRange->lastLineNumber,
                                                availableLineCount)
                                       : availableLineCount;

        const int lineNumberWidth = QString::number(lastLineNumber).size();
        for (int lineNumber = firstLineNumber; lineNumber <= lastLineNumber; ++lineNumber) {
            standardOutput << QStringLiteral("%1: %2")
                                  .arg(lineNumber, lineNumberWidth)
                                  .arg(allLines.at(lineNumber - 1))
                           << Qt::endl;
        }
        standardOutput.flush();
    }

    void showExamples(const QString& categoryArgument, const QString& historyEntry) const
    {
        QStringList categories;
        const QString trimmedCategory = categoryArgument.trimmed().toLower();
        if (trimmedCategory.isEmpty()) {
            categories << QStringLiteral("qjs") << QStringLiteral("qml");
        } else if (trimmedCategory == QStringLiteral("qjs")
                   || trimmedCategory == QStringLiteral("qml")) {
            categories << trimmedCategory;
        } else {
            standardError << QStringLiteral(".examples accepts only 'qjs' or 'qml'.") << Qt::endl;
            return;
        }

        for (const QString& category : categories) {
            const QDir examplesDir(examplesDirectoryPath(category));
            if (!examplesDir.exists()) {
                standardError << QStringLiteral("Examples directory not found: %1")
                                     .arg(examplesDir.path())
                              << Qt::endl;
                return;
            }

            standardOutput << QStringLiteral("[%1]").arg(category) << Qt::endl;
            const QStringList nameFilters =
                category == QStringLiteral("qjs") ? QStringList{QStringLiteral("*.js")}
                                                  : QStringList{QStringLiteral("*.qml")};
            const QStringList fileNames = examplesDir.entryList(nameFilters, QDir::Files, QDir::Name);
            for (const QString& fileName : fileNames) {
                standardOutput << QStringLiteral("  %1").arg(
                    QDir::current().relativeFilePath(examplesDir.filePath(fileName)))
                               << Qt::endl;
            }
        }

        addHistoryEntry(historyEntry);
    }

    void discardVisibleSourceCode()
    {
        if (committedSourceCode.isEmpty() && currentInputSourceCode.isEmpty()) {
            standardOutput << QStringLiteral("Edit buffer is already empty.") << Qt::endl;
            return;
        }

        committedSourceCode.clear();
        currentInputSourceCode.clear();
        standardOutput << QStringLiteral("Edit buffer cleared.") << Qt::endl;
    }

    void resetSession(const QString& historyEntry)
    {
        javaScriptEvaluator.reset();
        if (qmlRuntime) {
            qmlRuntime->reset();
        }

        committedSourceCode.clear();
        currentInputSourceCode.clear();
        rememberedVisibleBufferFilePath.clear();
        standardOutput << QStringLiteral("Session reset.") << Qt::endl;
        addHistoryEntry(historyEntry);
    }

    void loadAndEvaluateFile(const QString& filePath, const QString& historyEntry)
    {
        if (filePath.isEmpty()) {
            standardError << QStringLiteral(".load requires a file path.") << Qt::endl;
            return;
        }

        if (qmlRuntime && QFileInfo(filePath).suffix().compare(QStringLiteral("qml"), Qt::CaseInsensitive) == 0) {
            if (qmlRuntime->openFile(filePath)) {
                addHistoryEntry(historyEntry);
            }
            return;
        }

        const std::optional<QString> sourceCode = readTextFile(filePath);
        if (!sourceCode.has_value()) {
            return;
        }

        if (!javaScriptEvaluator.evaluateIncrementally(*sourceCode)) {
            return;
        }

        replaceVisibleSourceCode(*sourceCode);
        rememberVisibleBufferFilePath(filePath);
        addHistoryEntry(historyEntry);
    }

    void openFileIntoVisibleBuffer(const QString& filePath, const QString& historyEntry)
    {
        if (filePath.isEmpty()) {
            standardError << QStringLiteral(".open requires a file path.") << Qt::endl;
            return;
        }

        const std::optional<QString> sourceCode = readTextFile(filePath);
        if (!sourceCode.has_value()) {
            return;
        }

        replaceVisibleSourceCode(*sourceCode);
        rememberVisibleBufferFilePath(filePath);
        addHistoryEntry(historyEntry);

        standardOutput << QStringLiteral("Loaded into edit buffer: %1")
                              .arg(QFileInfo(rememberedVisibleBufferFilePath).fileName())
                       << Qt::endl;
    }

    void saveVisibleBufferToFile(const QString& filePath, const QString& historyEntry)
    {
        if (filePath.isEmpty()) {
            standardError << QStringLiteral(".save requires a file path.") << Qt::endl;
            return;
        }

        const QString sourceCodeToWrite = visibleSourceCode();
        if (sourceCodeToWrite.isEmpty()) {
            standardError << QStringLiteral("Edit buffer is empty.") << Qt::endl;
            return;
        }

        if (!writeTextFile(filePath, sourceCodeToWrite)) {
            return;
        }

        rememberVisibleBufferFilePath(filePath);
        addHistoryEntry(historyEntry);
        standardOutput << QStringLiteral("Saved: %1")
                              .arg(QFileInfo(rememberedVisibleBufferFilePath).fileName())
                       << Qt::endl;
    }

    void saveVisibleBuffer(const QString& filePathArgument, const QString& historyEntry)
    {
        QString resolvedFilePath = filePathArgument;
        if (resolvedFilePath.isEmpty()) {
            resolvedFilePath = rememberedVisibleBufferFilePath;
        }

        if (resolvedFilePath.isEmpty()) {
            standardError << QStringLiteral(".save requires a file path the first time.")
                          << Qt::endl;
            return;
        }

        saveVisibleBufferToFile(resolvedFilePath,
                                 historyEntry.isEmpty()
                                     ? QStringLiteral(".save %1").arg(resolvedFilePath)
                                     : historyEntry);
    }

    bool requireQmlRuntime() const
    {
        if (qmlRuntime) {
            return true;
        }

        standardError << QStringLiteral("QML runtime commands require --engine qml.") << Qt::endl;
        return false;
    }

    void openQmlFile(const QString& filePath, const QString& historyEntry)
    {
        if (!requireQmlRuntime()) {
            return;
        }

        if (qmlRuntime->openFile(filePath)) {
            addHistoryEntry(historyEntry);
        }
    }

    void reloadQmlFile(const QString& historyEntry)
    {
        if (!requireQmlRuntime()) {
            return;
        }

        if (qmlRuntime->reload()) {
            addHistoryEntry(historyEntry);
        }
    }

    void showQmlObjects(const QString& historyEntry) const
    {
        if (!requireQmlRuntime()) {
            return;
        }

        if (qmlRuntime->showObjects()) {
            addHistoryEntry(historyEntry);
        }
    }

    void setQmlContextProperty(const QString& argument, const QString& historyEntry)
    {
        if (!requireQmlRuntime()) {
            return;
        }

        const QRegularExpression pattern(QStringLiteral(R"(^\s*(\S+)\s+(.+)\s*$)"));
        const QRegularExpressionMatch match = pattern.match(argument);
        if (!match.hasMatch()) {
            standardError << QStringLiteral(".qmlcontext requires: .qmlcontext <name> <value>")
                          << Qt::endl;
            return;
        }

        if (qmlRuntime->setContextPropertyValue(match.captured(1), match.captured(2))) {
            addHistoryEntry(historyEntry);
        }
    }

    void showQmlContextProperties(const QString& historyEntry) const
    {
        if (!requireQmlRuntime()) {
            return;
        }

        if (qmlRuntime->showContextProperties()) {
            addHistoryEntry(historyEntry);
        }
    }

    void loadQmlContextProperties(const QString& filePath, const QString& historyEntry)
    {
        if (!requireQmlRuntime()) {
            return;
        }

        if (qmlRuntime->loadContextPropertiesFromFile(filePath)) {
            addHistoryEntry(historyEntry);
        }
    }

    void clearQmlContextProperty(const QString& argument, const QString& historyEntry)
    {
        if (!requireQmlRuntime()) {
            return;
        }

        if (qmlRuntime->clearContextPropertyValue(argument.trimmed())) {
            addHistoryEntry(historyEntry);
        }
    }

    void showQmlRoot(const QString& historyEntry) const
    {
        if (!requireQmlRuntime()) {
            return;
        }

        if (qmlRuntime->showRoot()) {
            addHistoryEntry(historyEntry);
        }
    }

    void getQmlProperty(const QString& argument, const QString& historyEntry) const
    {
        if (!requireQmlRuntime()) {
            return;
        }

        const QRegularExpression pattern(QStringLiteral(R"(^\s*(\S+)\s+(\S+)\s*$)"));
        const QRegularExpressionMatch match = pattern.match(argument);
        if (!match.hasMatch()) {
            standardError << QStringLiteral(".qmlget requires: .qmlget <object> <property>")
                          << Qt::endl;
            return;
        }

        if (qmlRuntime->getProperty(match.captured(1), match.captured(2))) {
            addHistoryEntry(historyEntry);
        }
    }

    void setQmlProperty(const QString& argument, const QString& historyEntry) const
    {
        if (!requireQmlRuntime()) {
            return;
        }

        const QRegularExpression pattern(QStringLiteral(R"(^\s*(\S+)\s+(\S+)\s+(.+)\s*$)"));
        const QRegularExpressionMatch match = pattern.match(argument);
        if (!match.hasMatch()) {
            standardError << QStringLiteral(".qmlset requires: .qmlset <object> <property> <value>")
                          << Qt::endl;
            return;
        }

        if (qmlRuntime->setProperty(match.captured(1), match.captured(2), match.captured(3))) {
            addHistoryEntry(historyEntry);
        }
    }

    void callQmlMethod(const QString& argument, const QString& historyEntry) const
    {
        if (!requireQmlRuntime()) {
            return;
        }

        const QRegularExpression pattern(QStringLiteral(R"(^\s*(\S+)\s+(.+)\s*$)"));
        const QRegularExpressionMatch match = pattern.match(argument);
        if (!match.hasMatch()) {
            standardError << QStringLiteral(".qmlcall requires: .qmlcall <object> <method(args)>")
                          << Qt::endl;
            return;
        }

        if (qmlRuntime->call(match.captured(1), trimTrailingNewlines(match.captured(2)))) {
            addHistoryEntry(historyEntry);
        }
    }

    void evaluateQmlExpression(const QString& expression, const QString& historyEntry) const
    {
        if (!requireQmlRuntime()) {
            return;
        }

        if (expression.trimmed().isEmpty()) {
            standardError << QStringLiteral(".qmlexpr requires an expression.") << Qt::endl;
            return;
        }

        if (qmlRuntime->evaluateExpression(expression)) {
            addHistoryEntry(historyEntry);
        }
    }

    JavaScriptEvaluator javaScriptEvaluator;
    std::unique_ptr<QmlRuntime> qmlRuntime;
    const QString historyFilePath;
    const QString currentPrompt = QStringLiteral("> ");
    QString committedSourceCode;
    QString currentInputSourceCode;
    QString rememberedVisibleBufferFilePath;
    bool shouldQuit = false;
};

std::optional<EngineMode> parseEngineMode(const QString& engineName)
{
    const QString normalizedEngineName = engineName.trimmed().toLower();
    if (normalizedEngineName == QStringLiteral("qjs")) {
        return EngineMode::Qjs;
    }

    if (normalizedEngineName == QStringLiteral("qml")) {
        return EngineMode::Qml;
    }

    return std::nullopt;
}

} // namespace

int main(int argc, char* argv[])
{
    QGuiApplication application(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("qjs"));
    QGuiApplication::setApplicationVersion(QStringLiteral("1.0"));

    QCommandLineParser commandLineParser;
    commandLineParser.setApplicationDescription(
        QStringLiteral("Interactive JavaScript REPL for QJSEngine and QQmlEngine."));
    commandLineParser.addHelpOption();
    commandLineParser.addVersionOption();

    const QCommandLineOption engineOption(QStringList() << QStringLiteral("engine"),
                                          QStringLiteral("Select the JavaScript engine: qjs or qml."),
                                          QStringLiteral("engine"),
                                          QStringLiteral("qjs"));
    commandLineParser.addOption(engineOption);
    commandLineParser.process(application);

    const std::optional<EngineMode> engineMode =
        parseEngineMode(commandLineParser.value(engineOption));
    if (!engineMode.has_value()) {
        standardError << QStringLiteral("Invalid value for --engine. Use 'qjs' or 'qml'.")
                      << Qt::endl;
        return 1;
    }

    ReplSession replSession(application, *engineMode);
    return replSession.run();
}
