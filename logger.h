#ifndef LOGGER_H
#define LOGGER_H
#include <QString>
#include "loggerwidget.h"
class Logger
{
private:
    Logger();
public:
    static Logger& instance();
    static LoggerWidget* loggerWidget;

    // log a message to the log widget
    void LogMessage(QString message);
};

#endif // LOGGER_H
