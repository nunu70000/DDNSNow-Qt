#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QByteArray>
#include <QSvgRenderer>
#include <QLabel>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    QLabel ipAddressLabel;
    static const char *checkSvgIcon;

signals:
    void login(QString username, QString password);

public slots:
    void showMainPanel();
    void returnToLogin(QString errorText = "");
private slots:
    void beginLogin();
};

#endif // MAINWINDOW_H
