#ifndef DDNSCONFIG_H
#define DDNSCONFIG_H
#include <QObject>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
class DDNSConfig : public QObject
{
    Q_OBJECT
public:
    DDNSConfig();
    void insertToDataStream(QDataStream &stream);
    void extractFromDataStream(QDataStream &stream);

private:
    QString username;
    QString password; //Or API Key. They are equivalent for our purposes.
    QString IPv4_addr = "Unknown";
    static QNetworkAccessManager manager;
    void finishLogin();
    void update();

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

/*
 * Before continuing, plan how DDNSConfig works.
*/
