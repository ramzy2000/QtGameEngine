#ifndef LOGGERWIDGET_H
#define LOGGERWIDGET_H

#include <QObject>
#include <QTextEdit>
#include <QWidget>
#include <QMutex>
#include "Logger.h"

class LoggerWidget : public QTextEdit
{
    Q_OBJECT
private:
    LoggerWidget(const LoggerWidget&) = delete;
    LoggerWidget& operator=(const LoggerWidget&) = delete;
public:
    explicit LoggerWidget(QWidget* parent = nullptr, Logger* logger = nullptr);
};

#endif // LOGGERWIDGET_H
