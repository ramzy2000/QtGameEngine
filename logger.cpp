#include "logger.h"
#include "loggerwidget.h"

Logger::Logger() {}

LoggerWidget* Logger::loggerWidget = nullptr;
Logger& Logger::instance()
{
    static Logger logger; // C++11 static local init is thread‑safe
    return logger;
}

void Logger::LogMessage(QString message)
{
    // capture the current log widget
    if(loggerWidget)
    {
        loggerWidget->append(message+'\n');
    }
    // post the message to i
}