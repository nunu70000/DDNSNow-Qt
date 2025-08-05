#ifndef SYSTRAYICON_H
#define SYSTRAYICON_H

#include <QObject>
#include <QApplication>
#include <QSystemTrayIcon>

class SysTrayIcon : public QSystemTrayIcon
{
    Q_OBJECT
public:
    SysTrayIcon(QApplication &app);
private:

};

#endif // SYSTRAYICON_H
