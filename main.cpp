#include "mainwindow.h"
#include "ddnsconfig.h"
#include "systrayicon.h"

#include <QApplication>
#include <QFile>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setWindowIcon(QIcon(":/assets/icon-512.png"));

    DDNSConfig::setNetworkAccessManager(new QNetworkAccessManager(&app));
    DDNSConfig config;

    QFile accountInfoFile("app.conf");
    config.setConfigFile(accountInfoFile);
    config.readConfigFromFile();

    MainWindow window;
    QObject::connect(&window, &MainWindow::login, &config, &DDNSConfig::login);
    QObject::connect(&window, &MainWindow::logout, &config, [&](){config.logout();});
    QObject::connect(&config, &DDNSConfig::loggedOut, &window, &MainWindow::returnToLogin);
    // QObject::connect(&config, &DDNSConfig::loggedIn, &window, &MainWindow::login);
    QObject::connect(&config, &DDNSConfig::updateSuccess, &window, &MainWindow::updateGood);
    QObject::connect(&config, &DDNSConfig::updateError, &window, &MainWindow::updateBad);
    SysTrayIcon icon(app);
    if (QSystemTrayIcon::isSystemTrayAvailable()) {
        SysTrayIcon icon(app);
        QObject::connect(&window, &MainWindow::windowClosed, &icon, &SysTrayIcon::showMinimizedMessage);
    }

    window.show();
    return app.exec();
}

/*
 * TODO:
 * Make macOS / Windows / Linux icon support maybe
 * Deal with closing to system tray
 * Make timeout (this seems to be working now :D)
 * Update UI when auto logging in
 */
