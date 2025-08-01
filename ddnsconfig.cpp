#include "ddnsconfig.h"
QNetworkAccessManager DDNSConfig::manager;

DDNSConfig::DDNSConfig() {
    QObject::connect(&manager, &QNetworkAccessManager::finished, this, &DDNSConfig::handleResponse);
}

void DDNSConfig::insertToDataStream(QDataStream &stream) {
    stream << username;
    stream << password;
}

void DDNSConfig::extractFromDataStream(QDataStream &stream) {
    stream >> username;
    stream >> password;
}

void DDNSConfig::login(QString username, QString password) {
    fprintf(stderr, "ENTERED LOGIN");
    //Slot function to log-in using API
    this->username = username;
    this->password = password;
    update();
}

void DDNSConfig::handleResponse(QNetworkReply *reply) {
    //Review the response; get IPv4 address from the JSON response if successful.
    if (reply->error() != QNetworkReply::NoError) {
        std::fprintf(stderr, "ERROR\n");
        reply->deleteLater();
        return;
    }

    QJsonDocument responseDoc = QJsonDocument::fromJson(reply->readAll());
    if (responseDoc.isNull() || !responseDoc.isObject()) {
        emit updateError();
        reply->deleteLater();
        return;
    }
    QJsonObject response = responseDoc.object();

    //At this time, we do not discriminate on the errors (other than auth)

    QString currentIP = response["remote_ip"].toString();

    if (!currentIP.isNull()) IPv4_addr = currentIP;

    fprintf(stderr, "GOT IP! IT IS: %s\n", IPv4_addr.toStdString().c_str()); //REMOVE LATER

    QString errorCode = response["errorcode"].toString();
    if (errorCode == "400") emit updateSuccess();
    else if (errorCode == "100") emit loginFail("Incorrect password or API token");
    else if (errorCode == "110") emit loginFail("Incorrect username");
    else emit updateError();
    reply->deleteLater();
}

void DDNSConfig::update() {
    QString url = "https://f5.si/update.php?domain=" + username + "&password=" + password + "&format=json";
    QNetworkReply *reply = manager.get(QNetworkRequest(QUrl(url)));
}
