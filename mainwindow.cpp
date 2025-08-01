#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QLabel *ipAddressLabel = new QLabel("Current IP:");
    ui->statusbar->addPermanentWidget(ipAddressLabel);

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

void MainWindow::showMainPanel() {
    ui->stackedWidget->setCurrentIndex(1);
    ui->statusSvgWidget->load(QString("check.svg"));
}

void MainWindow::returnToLogin(QString errorText) {
    ui->loginButton->setEnabled(true);
    ui->loginButton->setText("Log In");
    ui->statusbar->showMessage("Logged out");
    ui->loginFailLabel->setText(errorText);
    ui->stackedWidget->setCurrentIndex(0);
}
