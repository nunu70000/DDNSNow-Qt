#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "SvgIcons.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->statusSvgWidget->renderer()->setAspectRatioMode(Qt::KeepAspectRatio);

    // ui->statusbar->addPermanentWidget(&ipAddressLabel);
    // MAYBE DELETE IPDADDRESSLABEL

    connect(this->ui->loginButton, &QPushButton::clicked, this, &MainWindow::beginLogin);
    connect(this->ui->logoutButton, &QPushButton::clicked, this, [&]() {this->returnToLogin();}); //Lambda is required to use returnToLogin's default parameter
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

void MainWindow::showMainPanel() {
    ui->stackedWidget->setCurrentIndex(1);
    ui->statusSvgWidget->load(QByteArray::fromRawData(SvgIcons::checkmark, strlen(SvgIcons::checkmark)));
}

void MainWindow::returnToLogin(QString errorText) {
    ui->loginButton->setEnabled(true);
    ui->loginButton->setText("Log In");
    ui->statusbar->showMessage("Logged out");
    ui->loginFailLabel->setText(errorText);
    ui->stackedWidget->setCurrentIndex(0);
}
