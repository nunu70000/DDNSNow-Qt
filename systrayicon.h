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
    SysTrayIcon();
public slots:
    void showMinimizedMessage();
private:
    QMenu trayMenu;
private slots:
    void showWindow();
signals:
    void showWindowButtonPressed();
};

#endif // SYSTRAYICON_H
