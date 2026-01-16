#include "ddnsconfig.h"
#include <iostream>
//This manager must be initialized before object creation and cannot be changed once set
QNetworkAccessManager *DDNSConfig::manager = nullptr;

DDNSConfig::DDNSConfig() {
    Q_ASSERT(manager != nullptr);
    QObject::connect(manager, &QNetworkAccessManager::finished, this, &DDNSConfig::handleResponse);
    QObject::connect(&this->updateTimer, &QTimer::timeout, this, &DDNSConfig::update);
    updateTimer.setInterval(1000 * 60); // Matching the official Chrome extension, which also checked every minute
}

void DDNSConfig::setNetworkAccessManager(QNetworkAccessManager *manager) {
    if (DDNSConfig::manager == nullptr) {
        DDNSConfig::manager = manager;
    }
}

void DDNSConfig::insertToDataStream(QDataStream &stream) {
    stream << username;
    stream << password;
}

void DDNSConfig::extractFromDataStream(QDataStream &stream) {
    username.clear();
    password.clear();
    stream >> username;
    stream >> password;
}

void DDNSConfig::setConfigFile(QFile &file) {
    configFile = &file;
}

bool DDNSConfig::readConfigFromFile() {
    if (!configFile->open(QIODeviceBase::ReadOnly)) return false;
    QDataStream ds(configFile);
    extractFromDataStream(ds);
    configFile->close();
    return !(username.isEmpty() || password.isEmpty());
}

void DDNSConfig::writeConfigToFile() {
    if (!configFile->open(QIODeviceBase::Truncate | QIODeviceBase::WriteOnly)) return;
    QDataStream ds(configFile);
    insertToDataStream(ds);
    configFile->flush();
    configFile->close();
}

void DDNSConfig::login(const QString &username, const QString &password) {
    emit loginStarted();
    this->username = username;
    this->password = password;
    update();
}

void DDNSConfig::login() {
    emit loginStarted();
    update();
}

void DDNSConfig::loginSuccess() {
    if (isLoggedIn) return;
    isLoggedIn = true;
    updateTimer.start();
    writeConfigToFile();
}

void DDNSConfig::logout(QString reason) {
    isLoggedIn = false;
    std::cerr << "Logging out\n";
    username = "";
    password = "";
    updateTimer.stop();
    configFile->remove();
    emit loggedOut(reason);
}

void DDNSConfig::update() {
    QString url = "https://f5.si/update.php?domain=" + username + "&password=" + password + "&format=json";
    QNetworkRequest request((QUrl(url)));
    request.setTransferTimeout(1000 * 10); //10 second timeout
    manager->get(request);
}

void DDNSConfig::handleResponse(QNetworkReply *reply) {
    if (reply->error() != QNetworkReply::NoError) {
        std::cerr << "NetworkReply Error\n";
        emit updateError();
        reply->deleteLater();
    }

    QJsonDocument responseDoc = QJsonDocument::fromJson(reply->readAll());
    if (responseDoc.isNull() || !responseDoc.isObject()) {
        emit updateError();
        reply->deleteLater();
        return;
    }
    QJsonObject response = responseDoc.object();

    //At this time, we do not differentiate between the errors the errors (other than auth)

    QString currentIP = response["remote_ip"].toString();

    { /* Log In Check */
        QString errorCode = response["errorcode"].toString();
        if (errorCode == "100") {
            logout("Incorrect password or API Key");
            return;
        }
        else if (errorCode == "110") {
            logout("Incorrect username");
            return;
        }
        else loginSuccess();
    }

    if (response["result"].toString() == "OK") emit updateSuccess(currentIP, username);
    else emit updateError();
    std::cerr << "Error updating IP";

    reply->deleteLater();
}

