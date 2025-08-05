#include "systrayicon.h"

SysTrayIcon::SysTrayIcon(QApplication &app) : QSystemTrayIcon(&app) {
    app.setQuitOnLastWindowClosed(false);
    setIcon(QIcon(":/assets/icon-512.png"));




    show();
}
