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
    }
    else {
        QJsonDocument response = QJsonDocument::fromJson(reply->readAll());
    }
    reply->deleteLater();
}

void DDNSConfig::loginRequestError() {
    emit loginFail();
}

void DDNSConfig::update() {
    QString url = "https://f5.si/update.php?domain=" + username + "&password=" + password + "&format=json";
    QNetworkReply *reply = manager.get(QNetworkRequest(QUrl(url)));
}
