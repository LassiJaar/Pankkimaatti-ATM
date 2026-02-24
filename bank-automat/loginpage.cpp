#include "loginpage.h"
#include "ui_loginpage.h"

LoginPage::LoginPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::LoginPage)
    , networkManager(new QNetworkAccessManager(this))
{
    ui->setupUi(this);
}

LoginPage::~LoginPage()
{
    delete ui;
}

//Check if all information was given
void LoginPage::on_LogInButton_clicked()
{
    idcard = ui->CardIdInput->text();
    QString PIN_code = ui->PinCodeInput->text();

    if (idcard.isEmpty() || PIN_code.isEmpty()) {
        ui->ErrorLabel->setText("Please fill in all fields.");
        return;
    }

    if (idcard != idcardOld) {
        incorrectLogIns = 0;
        idcardOld = idcard;
    }

    login(idcard, PIN_code);
}

//Request the login from API
void LoginPage::login(QString idcard, QString PIN_code)
{
    QJsonObject json;
    json["idcard"] = idcard;
    json["PIN_code"] = PIN_code;

    static QNetworkAccessManager manager;

    QUrl url("http://86.50.23.172/bank/auth/login");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonDocument doc(json);
    QByteArray data = doc.toJson();

    QNetworkReply *reply = manager.post(request, data);
    connect(reply, &QNetworkReply::finished, this, &LoginPage::loginReceived);
}

//If Login request was successful, change to menuPage
void LoginPage::loginReceived()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    QByteArray responseData = reply->readAll();

    if (reply->error() != QNetworkReply::NoError) {
        if (reply->errorString() == "Host requires authentication") {
            ui->ErrorLabel->setText("Incorrect Card Id or PIN code");
            incorrectLogIns++;
            checkIncorrectLogIns();
        } else if (responseData == "{\"error\":\"locked\"}") {
            ui->ErrorLabel->setText("Failed to log in:\naccount has been locked.");
        } else {
            ui->ErrorLabel->setText("Failed to log in: " + reply->errorString());
        }
        reply->deleteLater();
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    QJsonObject obj = doc.object();

    if (obj.contains("error")) {
        QString error = obj["error"].toString();
        ui->ErrorLabel->setText("Failed to login: " + error);
        reply->deleteLater();
        return;
    }

    if (obj.contains("token")) {
        accessToken = obj["token"].toString();
    } else {
        ui->ErrorLabel->setText("Failed to login: No token received from login");
        reply->deleteLater();
        return;
    }

    if (reply->error() == QNetworkReply::NoError) {
        idcardOld = "";
        incorrectLogIns = 0;
        emit loginSuccessful();
    }

    reply->deleteLater();
}

// Check if there has been three or more incorrect log in tries
void LoginPage::checkIncorrectLogIns()
{
    if (incorrectLogIns >= 3) {
        lockCard();
        ui->ErrorLabel->setText("Too many failed log in attempts;\naccount has been locked");
    }
}

// Send request to lock the card to API
void LoginPage::lockCard()
{
    QUrl url("http://86.50.23.172/bank/accounts/" + idcard + "/lock");
    QNetworkRequest request(url);

    request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QNetworkReply *reply = networkManager->put(request, QByteArray());

    connect(reply, &QNetworkReply::finished, this, [reply]() {
        reply->deleteLater();
    });
}

//Clear token
void LoginPage::clearAccessToken()
{
    accessToken = "";
}

//Return token or ID
QString LoginPage::getAccessToken() const
{
    return accessToken;
}

// Return card id
QString LoginPage::getCardId()
{
    return idcard;
}
