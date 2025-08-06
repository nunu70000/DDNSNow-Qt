#include "systrayicon.h"

SysTrayIcon::SysTrayIcon(QApplication &app) : QSystemTrayIcon(&app) {
    app.setQuitOnLastWindowClosed(false);
    setIcon(QIcon(":/assets/icon-512.png"));

    fprintf(stderr, "WHAT");
    trayMenu.addAction("Show Window", this, &SysTrayIcon::showWindow);
    trayMenu.addAction("Exit", this, &QCoreApplication::quit);
    setContextMenu(&trayMenu);
    setToolTip("DDNS Now Client");
    show();
}

void SysTrayIcon::showWindow() {
    //At this time, there's only one top level window. If that changes, this may need to be updated.
    QWindowList windowList = QGuiApplication::topLevelWindows();
    for (QWindow *window: windowList) window->show();
}

void SysTrayIcon::showMinimizedMessage() {
    showMessage("Minimized", "The app is still running. The DDNS client can be shown or closed from the system tray.");
}
