#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QByteArray>
#include <QSvgRenderer>
#include <QLabel>
#include <QCloseEvent>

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
    void showSysTrayButton();

private:
    Ui::MainWindow *ui;
    QLabel ipAddressLabel;
    static const char *checkSvgIcon;

// protected:
//     void closeEvent(QCloseEvent *event) override;

signals:
    void login(const QString &username, const QString &password);
    void windowClosed();
    void logout();

public slots:
    void updateGood(const QString &ip, const QString &username);
    void returnToLogin(QString errorText = "");
    void updateBad();
    void showLoggingInStatus();
private slots:
    void loginButtonPressed();
    void closeWithoutExitingApp();
};

#endif // MAINWINDOW_H
