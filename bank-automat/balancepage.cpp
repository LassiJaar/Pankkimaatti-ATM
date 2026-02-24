#include "balancepage.h"
#include "ui_balancepage.h"

BalancePage::BalancePage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BalancePage)
{
    ui->setupUi(this);
    networkManager = new QNetworkAccessManager(this);
}

BalancePage::~BalancePage()
{
    delete ui;
}

//Set accessToken for requests
void BalancePage::setAccessToken(const QString &token)
{
    accessToken = token;
}

//Retrieve account Holder's name from the API
void BalancePage::loadName(const QString &cardId)
{
    QUrl url("http://86.50.23.172/bank/card-account/joined/" + cardId);
    QNetworkRequest request(url);

    QString authHeader = "Bearer " + accessToken;
    request.setRawHeader("Authorization", authHeader.toUtf8());

    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, &BalancePage::onNameReceived);
}

//If name is received from the API
void BalancePage::onNameReceived()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    QByteArray responseData = reply->readAll();

    if (reply->error() != QNetworkReply::NoError) {
        reply->deleteLater();
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(responseData);

    if (doc.isNull() || !doc.isArray() || doc.array().isEmpty()) {
        reply->deleteLater();
        return;
    }

    QJsonObject obj = doc.array().first().toObject();

    if (!obj.contains("firstname") || !obj.contains("surname")) {
        reply->deleteLater();
        return;
    }

    QString firstname = obj["firstname"].toString();
    QString surname   = obj["surname"].toString();

    ui->OwnerName->setText("Account owner: " + firstname + " " + surname);

    reply->deleteLater();
}

//Request the remaining balance from the API
void BalancePage::getBalance(QString cardId)
{
    QUrl url("http://86.50.23.172/bank/accounts/" + cardId);
    QNetworkRequest request(url);
    QString authHeader = "Bearer " + accessToken;
    request.setRawHeader("Authorization", authHeader.toUtf8());
    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, &BalancePage::onBalanceReceived);
}

//If balance successfully received
void BalancePage::onBalanceReceived()
{

    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    QByteArray responseData = reply->readAll();

    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << "Virhe haussa:" << reply->errorString();
        reply->deleteLater();
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    QJsonObject obj = doc.object();

    if (doc.isNull() || (doc.isObject() && doc.object().contains("error"))) {
        reply->deleteLater();
        return;
    }

    if (obj.contains("balance")) {
        int balance = obj["balance"].toString().toDouble();
        ui->LabelBalance->setText("Balance: " + QString::number(balance) + " €");
    }

    reply->deleteLater();
}

//Back to menu
void BalancePage::on_BackButton_clicked()
{
    emit changePage(1);
}
