#include "withdrawpage.h"
#include "ui_withdrawpage.h"

WithdrawPage::WithdrawPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WithdrawPage)
    , networkManager(new QNetworkAccessManager(this))
{
    ui->setupUi(this);
}

WithdrawPage::~WithdrawPage(){
    delete ui;
}

void WithdrawPage::on_FiveButton_clicked()
{
    changeSum(5);
}

void WithdrawPage::on_TenButton_clicked()
{
    changeSum(10);
}

void WithdrawPage::on_TwentyButton_clicked()
{
    changeSum(20);
}

void WithdrawPage::on_FortyButton_clicked()
{
    changeSum(40);
}

void WithdrawPage::on_FiftyButton_clicked()
{
    changeSum(50);
}

void WithdrawPage::on_HundredButton_clicked()
{
    changeSum(100);
}

//Clear sum and return to menu
void WithdrawPage::on_BackButton_clicked()
{
    clearSum();
    emit toMenuPage(1);
}

void WithdrawPage::on_clearSumButton_clicked()
{
    clearSum();
}

//Change sum by specified amount
void WithdrawPage::changeSum(int byAmount)
{
    totalDouble += byAmount;
    totalString = QString::number(totalDouble, 'f', 2);
    ui->withSum->setText(totalString);
    ui->errLabel->clear();
}

//Clear requested amount and sum
void WithdrawPage::clearSum()
{
    requestedWithdraw = 0;
    ui->errLabel->clear();
    totalDouble = 0;
    totalString = QString::number(totalDouble, 'f', 2);
    ui->withSum->setText(totalString);
}

//Check if requested amount is acceptable.
void WithdrawPage::on_AcceptButton_clicked()
{
    if(totalDouble < 5){
        ui->errLabel->setText("Please enter an amount.");
        return;
    }
    else{
        withdrawRequest(totalDouble);
    }
}

//Set prerequisites for the request
void WithdrawPage::withdrawRequest(double reqAmount)
{
    requestedWithdraw = reqAmount;
    getBalance();
}

//Make an API request for the balance
void WithdrawPage::getBalance()
{
    QString urlString = "http://86.50.23.172/bank/accounts/" + cardId;
    QUrl url(urlString);

    QNetworkRequest request(url);
    QString authHeader = "Bearer " + accessToken;
    request.setRawHeader("Authorization", authHeader.toUtf8());
    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, &WithdrawPage::onBalanceReceived);
}

//Called upon receiving balance from networkManager
void WithdrawPage::onBalanceReceived()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    QByteArray responseData = reply->readAll();

    if (reply->error() != QNetworkReply::NoError) {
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
        balance = obj["balance"].toString().toDouble();
    }

    if (obj.contains("creditlimit")) {
        creditlimit = obj["creditlimit"].toString().toDouble();
    }

    //Ask which limit to withdraw from.
    QMessageBox msgBox;
    msgBox.setText("You are about to withdraw " + QString::number(requestedWithdraw, 'f', 2) + "€");
    msgBox.setInformativeText("Debit Limit: " + QString::number(balance, 'f', 2) + "€\n" + "Credit Limit: " + QString::number(creditlimit, 'f', 2) + "€");
    QPushButton *debitButton = msgBox.addButton(tr("From Debit"), QMessageBox::ActionRole);
    QPushButton *creditButton = msgBox.addButton(tr("From Credit"), QMessageBox::ActionRole);
    QPushButton *cancelButton = msgBox.addButton(tr("Cancel"), QMessageBox::ActionRole);
    msgBox.exec();
    if (msgBox.clickedButton() == creditButton) {
        withdrawFromCredit(creditlimit);
    }
    else if (msgBox.clickedButton() == debitButton) {
        withdrawFromBal(balance);
    }
    else if (msgBox.clickedButton() == cancelButton) {
        QMessageBox msgBox;
        msgBox.setText("Process cancelled.");
        msgBox.exec();
        reply->deleteLater();
        clearSum();
        requestedWithdraw = 0;
        return;
    }

    reply->deleteLater();
}

//Withdraw from debit
void WithdrawPage::withdrawFromBal(double realBal)
{
    double newBal = realBal - requestedWithdraw;

    // Muunnos merkkijonoksi kahdella desimaalilla
    QString balAsString = QString::number(newBal, 'f', 2);

    QUrl url("http://86.50.23.172/bank/accounts/" + cardId + "/balance");
    QNetworkRequest request(url);
    request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["balance"] = balAsString;

    QNetworkReply *reply = networkManager->put(request, QJsonDocument(json).toJson());

    // Kytketään vastaus automaattiseen tuhoamiseen
    connect(reply, &QNetworkReply::finished, reply, &QNetworkReply::deleteLater);
    QMessageBox msgBox;
    msgBox.setText("You have successfully withdrawn " + QString::number(requestedWithdraw, 'f', 2) + "€ from debit.");
    msgBox.exec();
    requestedWithdraw = 0;
    emit toMenuPage(1);
    clearSum();
}

//Withdraw from credit
void WithdrawPage::withdrawFromCredit(double realBal)
{
    double newBal = realBal - requestedWithdraw;

    // Muunnos merkkijonoksi kahdella desimaalilla
    QString balAsString = QString::number(newBal, 'f', 2);

    QUrl url("http://86.50.23.172/bank/accounts/" + cardId + "/creditlimit");
    QNetworkRequest request(url);
    request.setRawHeader("Authorization", "Bearer " + accessToken.toUtf8());
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject json;
    json["creditlimit"] = balAsString;

    QNetworkReply *reply = networkManager->put(request, QJsonDocument(json).toJson());

    // Kytketään vastaus automaattiseen tuhoamiseen
    connect(reply, &QNetworkReply::finished, reply, &QNetworkReply::deleteLater);
    QMessageBox msgBox;
    msgBox.setText("You have successfully withdrawn " + QString::number(requestedWithdraw, 'f', 2) + "€ from credit.");
    msgBox.exec();
    requestedWithdraw = 0;
    emit toMenuPage(1);
    clearSum();
}

//Set accessToken & Card ID (Needed for requests)
void WithdrawPage::setAccessToken(QString token){
    accessToken = token;
}

void WithdrawPage::setCardId(QString kortId){
    cardId = kortId;
}
