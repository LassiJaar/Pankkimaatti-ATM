#ifndef LOGINPAGE_H
#define LOGINPAGE_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QJsonDocument>
#include <QJsonObject>

#include <QDebug>

namespace Ui {
class LoginPage;
}

class LoginPage : public QWidget
{
    Q_OBJECT

public:
    explicit LoginPage(QWidget *parent = nullptr);
    ~LoginPage();

    void clearAccessToken();
    QString getAccessToken() const;
    QString getCardId();

private slots:
    void on_LogInButton_clicked();

signals:
    void loginSuccessful();

private:
    Ui::LoginPage *ui;
    QNetworkAccessManager *networkManager;
    QString accessToken;
    QString idcard;
    QString idcardOld;
    int incorrectLogIns;

    void login(QString cardId, QString pin);
    void loginReceived();
    void checkIncorrectLogIns();
    void lockCard();
    void requestAccountNumber();
    void onAccountNumberReply();
};

#endif // LOGINPAGE_H
