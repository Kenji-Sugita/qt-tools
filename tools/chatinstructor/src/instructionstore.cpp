#include "instructionstore.h"

#include <QClipboard>
#include <QDir>
#include <QFileInfo>
#include <QGuiApplication>
#include <QLockFile>
#include <QSettings>
#include <QStandardPaths>
#include <QUuid>

InstructionStore::InstructionStore(QObject *parent)
    : QObject(parent),
      m_path(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
             + QStringLiteral("/instructions.ini"))
{
    apply(Action::Load);
}

bool InstructionStore::append(const QString &text)
{
    return !text.trimmed().isEmpty() && apply(Action::Append, {}, text);
}

bool InstructionStore::insert(const QString &id, bool after, const QString &text)
{
    return !text.trimmed().isEmpty() && apply(after ? Action::After : Action::Before, id, text);
}

bool InstructionStore::edit(const QString &id, const QString &text)
{
    return !text.trimmed().isEmpty() && apply(Action::Edit, id, text);
}

bool InstructionStore::remove(const QString &id)
{
    return apply(Action::Remove, id);
}

bool InstructionStore::move(const QString &id, int step)
{
    if (step != -1 && step != 1)
        return false;
    return apply(step < 0 ? Action::Up : Action::Down, id);
}

bool InstructionStore::apply(Action action, const QString &id, const QString &text)
{
    if (!QDir().mkpath(QFileInfo(m_path).absolutePath()))
        return false;

    QLockFile lock(m_path + QStringLiteral(".append.lock"));
    if (!lock.tryLock(500))
        return false;

    QSettings settings(m_path, QSettings::IniFormat);
    settings.sync();
    if (settings.status() != QSettings::NoError)
        return false;
    auto entries = settings.value("entries").toStringList();
    auto ids = settings.value("entryIds").toStringList();
    // Earlier versions stored only instruction text and could append new rows.
    if (ids.size() > entries.size())
        return false;
    const bool needsIds = ids.size() < entries.size();
    auto newId = [] { return QUuid::createUuid().toString(QUuid::WithoutBraces); };
    while (ids.size() < entries.size())
        ids.append(newId());

    const auto index = ids.indexOf(id);
    if (action != Action::Load && action != Action::Append && index < 0)
        return false;
    switch (action) {
    case Action::Load:
        break;
    case Action::Append:
    case Action::Before:
    case Action::After: {
        const auto position = action == Action::Append ? entries.size()
                                                      : index + (action == Action::After);
        entries.insert(position, text);
        ids.insert(position, newId());
        break;
    }
    case Action::Edit:
    case Action::Remove: {
        const auto previous = m_ids.indexOf(id);
        if (previous < 0 || entries[index] != m_entries[previous])
            return false;
        if (action == Action::Edit) {
            entries[index] = text;
        } else {
            entries.removeAt(index);
            ids.removeAt(index);
        }
        break;
    }
    case Action::Up:
    case Action::Down: {
        const auto to = index + (action == Action::Up ? -1 : 1);
        if (to < 0 || to >= entries.size())
            return false;
        entries.move(index, to);
        ids.move(index, to);
        break;
    }
    }
    if (needsIds || action != Action::Load) {
        settings.setValue("entries", entries);
        settings.setValue("entryIds", ids);
    }
    settings.sync();
    if (settings.status() != QSettings::NoError)
        return false;
    m_ids = ids;
    m_entries = entries;
    emit entriesChanged();
    return true;
}

void InstructionStore::copy(const QString &text)
{
    QGuiApplication::clipboard()->setText(text);
}
