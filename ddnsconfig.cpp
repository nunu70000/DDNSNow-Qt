#include "ddnsconfig.h"
QNetworkAccessManager *DDNSConfig::manager = nullptr;

DDNSConfig::DDNSConfig() {
    Q_ASSERT(manager != nullptr);
    QObject::connect(manager, &QNetworkAccessManager::finished, this, &DDNSConfig::handleResponse);
    QObject::connect(&this->updateTimer, &QTimer::timeout, this, &DDNSConfig::update);
    updateTimer.setInterval(1000 * 60); // Matching the official Chrome extension, which also checked every
}

void DDNSConfig::setNetworkAccessManager(QNetworkAccessManager *manager) {
    DDNSConfig::manager = manager;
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
    fprintf(stderr, "ENTERED LOGIN\n");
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

    if (response["result"].toString() == "OK") {
        fprintf(stderr, "UPDATETIMER: %d\n", updateTimer.isActive());
        if (!updateTimer.isActive()) {
            updateTimer.start();
            fprintf(stderr, "PROCCED\n");
        }
        emit updateSuccess(currentIP);
        fprintf(stderr, "UPDATE SUCCESS!\n"); //remove later
        reply->deleteLater();
    }
    else {
        QString errorCode = response["errorcode"].toString();
        fprintf(stderr, "ERRORCODE IS %s\n", errorCode.toStdString().c_str());
        if (errorCode == "100") logout("Incorrect password or API Key");
        else if (errorCode == "110") logout("Incorrect username");
        else emit updateError();
    }
    std::fflush(stderr);
    reply->deleteLater();
}

void DDNSConfig::update() {
    QString url = "https://f5.si/update.php?domain=" + username + "&password=" + password + "&format=json";
    manager->get(QNetworkRequest(QUrl(url)));
}

void DDNSConfig::logout(QString reason) {
    fprintf(stderr, "LOGOUT RECV\n");
    fflush(stderr);
    username = "";
    password = "";
    updateTimer.stop();
    emit loggedOut(reason);
}
