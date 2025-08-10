#ifndef DDNSCONFIG_H
#define DDNSCONFIG_H
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QException>
#include <QTimer>
#include <QFile>
class DDNSConfig : public QObject
{
    Q_OBJECT
public:
    DDNSConfig();
    QString getCurrentIP();
    void readConfigFromFile();
    void writeConfigToFile();
    void update();
    static void setNetworkAccessManager(QNetworkAccessManager *manager);
    void setConfigFile(QFile &file);

private:
    QString username;
    QString password; //Or API Key. They are equivalent for our purposes.
    QTimer updateTimer;
    QFile  *configFile = nullptr;
    bool isLoggedIn = false;
    static QNetworkAccessManager *manager;
    void finishLogin();
    void insertToDataStream(QDataStream &stream);
    void extractFromDataStream(QDataStream &stream);
    void loginSuccess();

public slots:
    void login(const QString &username, const QString &password);
    void login();
    void logout(QString reason = "");

private slots:
    void handleResponse(QNetworkReply *reply);

signals:
    void updateSuccess(QString &ip, QString &username);
    void loginFail(QString &reason);
    void loggedOut(QString &reason);
    void updateError();
    void loginStarted();
};

#endif // DDNSCONFIG_H

