#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "logger.h"
#include "gamewindow.h"
#include <QLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Engine Editor");

    logger = new Logger(this);

    gameWindow = new GameWindow(nullptr, logger);
    ui->gameWindowLayout->addWidget(gameWindow);
    gameWindow->setMinimumHeight(600);

    loggerWidget = new LoggerWidget(nullptr, logger);
    ui->loggerLayout->addWidget(loggerWidget);
}

MainWindow::~MainWindow()
{
    delete ui;
}
