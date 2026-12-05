#include "LoggerWidget.h"

LoggerWidget::LoggerWidget(QWidget* parent, Logger* logger) : QTextEdit(parent)
{
    if(logger)
    {
        connect(logger, &Logger::LogMessage, this, &LoggerWidget::append);
    }
    setReadOnly(true);
}
