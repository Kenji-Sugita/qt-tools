#pragma once

#include <QObject>
#include <QStringList>
#include <QtQml/qqmlregistration.h>

class InstructionStore : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QStringList entries READ entries NOTIFY entriesChanged FINAL)
    Q_PROPERTY(QStringList entryIds READ entryIds NOTIFY entriesChanged FINAL)

public:
    explicit InstructionStore(QObject *parent = nullptr);
    QStringList entries() const { return m_entries; }
    QStringList entryIds() const { return m_ids; }
    Q_INVOKABLE bool append(const QString &text);
    Q_INVOKABLE bool insert(const QString &id, bool after, const QString &text);
    Q_INVOKABLE bool edit(const QString &id, const QString &text);
    Q_INVOKABLE bool remove(const QString &id);
    Q_INVOKABLE bool move(const QString &id, int step);
    Q_INVOKABLE void copy(const QString &text);

signals:
    void entriesChanged();

private:
    enum class Action { Load, Append, Before, After, Edit, Remove, Up, Down };
    bool apply(Action action, const QString &id = {}, const QString &text = {});
    QString m_path;
    QStringList m_entries;
    QStringList m_ids;
};
