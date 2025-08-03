#ifndef DDNSCONFIG_H
#define DDNSCONFIG_H
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QException>
#include <QTimer>
class DDNSConfig : public QObject
{
    Q_OBJECT
public:
    DDNSConfig();
    void insertToDataStream(QDataStream &stream);
    void extractFromDataStream(QDataStream &stream);
    static void setNetworkAccessManager(QNetworkAccessManager *manager);

private:
    QString username;
    QString password; //Or API Key. They are equivalent for our purposes.
    QString IPv4_addr = "Unknown";
    static QNetworkAccessManager *manager;
    void finishLogin();
    void update();
    QTimer updateTimer;

public slots:
    void login(QString username, QString password);

private slots:
    void handleResponse(QNetworkReply *reply);

signals:
    void updateSuccess();
    void loginFail(QString reason);
    void updateError();
};

#endif // DDNSCONFIG_H

