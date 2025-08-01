#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(this->ui->loginButton, &QPushButton::clicked, this, &MainWindow::beginLogin);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::beginLogin() {
    ui->loginButton->setEnabled(false);
    ui->loginButton->setText("Logging In...");
    //Here, should check to see if entered text is valid
    emit login(ui->usernameLineEdit->text(), ui->pwLineEdit->text());
}
