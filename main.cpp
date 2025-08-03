#include "mainwindow.h"
#include "ddnsconfig.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    DDNSConfig::setNetworkAccessManager(new QNetworkAccessManager(&a));
    MainWindow window;
    DDNSConfig config;
    QObject::connect(&window, &MainWindow::login, &config, &DDNSConfig::login);
    QObject::connect(&config, &DDNSConfig::loginFail, &window, &MainWindow::returnToLogin);
    QObject::connect(&config, &DDNSConfig::updateSuccess, &window, &MainWindow::showMainPanel);
    //TODO change showMainPanel and add functionality:
    // IP -> host.f5.si (make updateSuccess give both the IP and host [username])
        // QObject::connect(&config, &DDNSConfig::updateError, &window, &MainWindow::updateFail)
    window.show();
    return a.exec();
}

/*
 * Window emits login
 * DDNSConfig slot function login() will change login info and update.
 * Success->saveToFile()->emit loginSuccess
 * Failure->emit loginFailure
*/
