#ifndef SYSTRAYICON_H
#define SYSTRAYICON_H

#include <QObject>
#include <QApplication>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QWindow>

class SysTrayIcon : public QSystemTrayIcon
{
    Q_OBJECT
public:
    SysTrayIcon(QApplication &app);
public slots:
    void showMinimizedMessage();
private:
    QMenu trayMenu;
private slots:
    void showWindow();
};

#endif // SYSTRAYICON_H
