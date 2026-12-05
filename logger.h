#ifndef LOGGER_H
#define LOGGER_H
#include <QString>
#include <QObject>

class Logger : public QObject
{
    Q_OBJECT
public:
    Logger(QObject* object);
signals:
    // log a message to the log widget
    void LogMessage(QString message);
};

#endif // LOGGER_H
