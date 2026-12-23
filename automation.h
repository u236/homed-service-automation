#ifndef AUTOMATION_H
#define AUTOMATION_H

#define STORE_DATABASE_DELAY    20

#include <QFile>
#include <QMetaEnum>
#include <QSettings>
#include <QTimer>
#include "action.h"
#include "trigger.h"

class DeviceObject;
typedef QSharedPointer <DeviceObject> Device;

class AutomationObject;
typedef QSharedPointer <AutomationObject> Automation;

class DeviceObject
{

public:

    DeviceObject(const QString &key, const QString &topic, const QString &name) :
        m_key(key), m_topic(topic), m_name(name) {}

    inline QString key(void) { return m_key; }

    inline QString topic(void) { return m_topic; }
    inline void setTopic(const QString &value) { m_topic = value; }
    inline void clearTopic(void) { m_topic.clear(); }

    inline QString name(void) { return m_name; }
    inline void setName(const QString &value) { m_name = value; }

    inline QMap <quint8, QMap <QString, QVariant>> &properties(void) { return m_properties; }

private:

    QString m_key, m_topic, m_name;
    QMap <quint8, QMap <QString, QVariant>> m_properties;

};

class AutomationObject : public QObject
{
    Q_OBJECT

public:

    enum class Mode
    {
        single,
        restart,
        queued,
        parallel
    };

    AutomationObject(Mode mode, const QString &uuid, const QString &name) :
        QObject(nullptr), m_mode(mode), m_uuid(uuid), m_name(name), m_active(false), m_log(false), m_debounce(0), m_lastTriggered(0), m_counter(1) {}

    inline Mode mode(void) { return m_mode; }
    inline QString uuid(void) { return m_uuid; }
    inline QString name(void) { return m_name; }

    inline QString note(void) { return m_note; }
    inline void setNote(const QString &value) { m_note = value; }

    inline bool active(void) { return m_active; }
    inline void setActive(bool value) { m_active = value; }

    inline bool log(void) { return m_log; }
    inline void setLog(bool value) { m_log = value; }

    inline qint32 debounce(void) { return m_debounce; }
    inline void setDebounce(qint32 value) { m_debounce = value; }

    inline qint64 lastTriggered(void) { return m_lastTriggered; }
    inline void setLastTriggered(qint64 value) { m_lastTriggered = value; }
    inline void updateLastTriggered(void) { m_lastTriggered = QDateTime::currentMSecsSinceEpoch(); }

    inline qint64 counter(void) { return m_counter; }
    inline void updateCounter(void) { m_counter++; }

    inline QList <Trigger> &triggers(void) { return m_triggers; }
    inline QList <Condition> &conditions(void) { return m_conditions; }
    inline ActionList &actions(void) { return m_actions; }

    Q_ENUM(Mode)

private:

    Mode m_mode;
    QString m_uuid, m_name, m_note;

    bool m_active, m_log;
    qint32 m_debounce;
    qint64 m_lastTriggered, m_counter;

    QList <Trigger> m_triggers;
    QList <Condition> m_conditions;
    ActionList m_actions;

};

class AutomationList : public QObject, public QList <Automation>
{
    Q_OBJECT

public:

    AutomationList(QSettings *config, QObject *parent);
    ~AutomationList(void);

    inline Sun *sun(void) { return m_sun; }

    inline QMap <QString, qint64> &messages(void) { return m_messages; }
    inline QMap <QString, QVariant> &states(void) { return m_states; }

    void init(void);
    void updateSun(void);
    void store(bool sync = false);

    AutomationObject::Mode getMode(const QJsonObject &json);

    Automation byUuid(const QString &uuid, int *index = nullptr);
    Automation byName(const QString &name);
    Automation parse(const QJsonObject &json, bool add = false);

private:

    QTimer *m_timer;
    Sun *m_sun;

    QMetaEnum m_automationModes, m_triggerTypes, m_conditionTypes, m_actionTypes, m_triggerStatements, m_conditionStatements, m_actionStatements;
    QFile m_file;
    qint64 m_telegramChat;
    bool m_sync;

    QList <QString> m_telegramActions;
    QMap <QString, qint64> m_messages;
    QMap <QString, QVariant> m_states;

    QByteArray randomData(int length);
    void parsePattern(const QString &string);

    void unserializeConditions(QList <Condition> &list, const QJsonArray &conditions);
    void unserializeActions(ActionList &list, const QJsonArray &actions, bool add);
    void unserialize(const QJsonArray &automations);

    QJsonArray serializeConditions(const QList <Condition> &list);    
    QJsonArray serializeActions(const ActionList &list);
    QJsonArray serialize(void);

private slots:

    void writeDatabase(void);

signals:

    void addSubscription(const QString &topic);

};

inline QDebug operator << (QDebug debug, const Automation &automation) { return debug << "automation" << automation->name(); }

#endif
