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

    MainWindow window;

    QObject::connect(&window, &MainWindow::login, &config, qOverload<const QString &, const QString &>(&DDNSConfig::login));
    QObject::connect(&window, &MainWindow::logout, &config, [&](){config.logout();});
    QObject::connect(&config, &DDNSConfig::loginStarted, &window, &MainWindow::showLoggingInStatus);
    QObject::connect(&config, &DDNSConfig::loggedOut, &window, &MainWindow::returnToLogin);
    QObject::connect(&config, &DDNSConfig::updateSuccess, &window, &MainWindow::updateGood);
    QObject::connect(&config, &DDNSConfig::updateError, &window, &MainWindow::updateBad);

    QFile accountInfoFile("app.conf");
    config.setConfigFile(accountInfoFile);
    if (config.readConfigFromFile()) config.login();

    std::unique_ptr<SysTrayIcon> icon = QSystemTrayIcon::isSystemTrayAvailable() ? std::make_unique<SysTrayIcon>() : nullptr;
    if (icon != nullptr) {
        QObject::connect(&window, &MainWindow::windowClosed, icon.get(), &SysTrayIcon::showMinimizedMessage);
        QObject::connect(icon.get(), &SysTrayIcon::showWindowButtonPressed, &window, &MainWindow::show);
        QObject::connect(icon.get(), &SysTrayIcon::showWindowButtonPressed, &app, [](){qApp->setQuitOnLastWindowClosed(true);}); //Undoes the "send to systray" button's effect so hitting the X closes the app.
        window.showSysTrayButton();
    }

    window.show();
    return app.exec();
}

/*
 * TODO:
 * Make macOS / Windows / Linux icon support maybe
 * Clean up code
 */
