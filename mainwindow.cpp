#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "logger.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Engine Editor");
    Logger::loggerWidget = ui->textEdit;
}

MainWindow::~MainWindow()
{
    delete ui;
}
