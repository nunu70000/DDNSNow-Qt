#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->statusSvgWidget->renderer()->setAspectRatioMode(Qt::KeepAspectRatio);

    ui->statusbar->showMessage("Not logged in");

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

void MainWindow::updateGood(QString ip, QString username) {
    ui->statusLabel->setText("Status: OK");
    ui->statusSvgWidget->load(QString(":/assets/check.svg"));
    ui->statusSvgWidget->show();
    ui->stackedWidget->setCurrentIndex(1);
    ui->statusbar->showMessage(ip + " -> " + username + ".f5.si");
}

void MainWindow::updateBad() {
    if (ui->stackedWidget->currentIndex() == 0) { //Case: Login fail due to remote server
        returnToLogin("Error contacting DDNS Now servers");
        return;
    }
    ui->statusLabel->setText("Status: ERROR");
    ui->statusSvgWidget->load(QString(":/assets/x.svg"));
    ui->statusSvgWidget->show();
    ui->stackedWidget->setCurrentIndex(1);
    ui->statusbar->showMessage("Could not check for updates. The DDNS domain may not match your IP.");
}

void MainWindow::returnToLogin(QString errorText) {
    ui->loginButton->setEnabled(true);
    ui->loginButton->setText("Log In");
    ui->statusbar->showMessage("Not logged in");
    ui->loginFailLabel->setText(errorText);
    ui->usernameLineEdit->clear();
    ui->pwLineEdit->clear();
    ui->stackedWidget->setCurrentIndex(0);
    ui->statusSvgWidget->hide();
}

void MainWindow::closeEvent(QCloseEvent *event) { //override behavior of x button
    hide();
    emit windowClosed();
}
