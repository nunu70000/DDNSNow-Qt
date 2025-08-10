#include "systrayicon.h"

SysTrayIcon::SysTrayIcon() : QSystemTrayIcon(QIcon(":/assets/icon-512.png"), qApp) {
    QApplication *app = qobject_cast<QApplication *>(QCoreApplication::instance()); //can replace this with qApp macro
    Q_ASSERT(app != nullptr);
    // setParent(app);
    // app->setQuitOnLastWindowClosed(false);
    // setIcon(QIcon(":/assets/icon-512.png"));

    trayMenu.addAction("Show Window", this, &SysTrayIcon::showWindow);
    trayMenu.addAction("Exit", this, &QCoreApplication::quit);
    setContextMenu(&trayMenu);
    setToolTip("DDNS Now Client");
    show();
}

void SysTrayIcon::showWindow() {
    qApp->setQuitOnLastWindowClosed(false);
    emit showWindowButtonPressed();
}

void SysTrayIcon::showMinimizedMessage() {
    showMessage("Minimized", "The app is still running. The DDNS client can be shown or closed from the system tray.");
}
