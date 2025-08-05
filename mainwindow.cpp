#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->statusSvgWidget->renderer()->setAspectRatioMode(Qt::KeepAspectRatio);

    ui->statusbar->showMessage("Not logged in");
    // ui->statusbar->addPermanentWidget(&ipAddressLabel);
    // MAYBE DELETE IPDADDRESSLABEL

    connect(this->ui->loginButton, &QPushButton::clicked, this, &MainWindow::beginLogin);
    connect(this->ui->logoutButton, &QPushButton::clicked, this, [&](){emit logout();});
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

void MainWindow::updateGood(QString ip) {
    ui->stackedWidget->setCurrentIndex(1);
    ui->statusSvgWidget->load(QString(":/assets/check.svg"));
    ui->statusbar->showMessage(ip + " -> " + ui->usernameLineEdit->text() + ".f5.si");
}

void MainWindow::returnToLogin(QString errorText) {
    ui->loginButton->setEnabled(true);
    ui->loginButton->setText("Log In");
    ui->statusbar->showMessage("Logged out");
    ui->loginFailLabel->setText(errorText);
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::closeEvent(QCloseEvent *event) { //override behavior of x button
    hide();
}
