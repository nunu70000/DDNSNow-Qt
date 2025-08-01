#include "mainwindow.h"
#include "ddnsconfig.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow window;
    DDNSConfig config;
    QObject::connect(&window, &MainWindow::login, &config, &DDNSConfig::login);
    QObject::connect(&config, &DDNSConfig::loginFail, &window, &MainWindow::returnToLogin);
    window.show();
    return a.exec();
}

/*
 * Window emits login
 * DDNSConfig slot function login() will change login info and update.
 * Success->saveToFile()->emit loginSuccess
 * Failure->emit loginFailure
*/
