#include "mainwindow.h"
#include "ddnsconfig.h"
#include "systrayicon.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setWindowIcon(QIcon(":/assets/icon-512.png"));
    DDNSConfig::setNetworkAccessManager(new QNetworkAccessManager(&app));
    DDNSConfig config;
    MainWindow window;
    QObject::connect(&window, &MainWindow::login, &config, &DDNSConfig::login);
    QObject::connect(&window, &MainWindow::logout, &config, [&](){config.logout();});
    QObject::connect(&config, &DDNSConfig::loggedOut, &window, &MainWindow::returnToLogin);
    QObject::connect(&config, &DDNSConfig::updateSuccess, &window, &MainWindow::updateGood);

    if (QSystemTrayIcon::isSystemTrayAvailable()) {
        QSystemTrayIcon trayIcon(&app);
        trayIcon.setIcon(QIcon(":/assets/icon-512.png"));
        trayIcon.show();
        app.setQuitOnLastWindowClosed(false);
    }

    window.show();
    return app.exec();
}

/*
 * TODO:
 * Handle update fail screen
 * SysTray
 * Serialization
 */
