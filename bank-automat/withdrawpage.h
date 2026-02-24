#ifndef WITHDRAWPAGE_H
#define WITHDRAWPAGE_H

#include <QWidget>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrl>

namespace Ui {
class WithdrawPage;
}

class WithdrawPage : public QWidget
{
    Q_OBJECT

public:
    explicit WithdrawPage(QWidget *parent = nullptr);
    ~WithdrawPage();

    void setAccessToken(QString token);
    void setCardId(QString KortId);

private slots:

    void on_FiftyButton_clicked();
    void on_TwentyButton_clicked();
    void on_FortyButton_clicked();
    void on_HundredButton_clicked();
    void on_BackButton_clicked();
    void on_AcceptButton_clicked();
    void on_FiveButton_clicked();
    void on_TenButton_clicked();
    void on_clearSumButton_clicked();
    void onBalanceReceived();

signals:

    void toMenuPage(int pageIndex);

private:
    void changeSum(int changeAmount);
    void clearSum();

    void withdrawRequest(double reqAmount);
    void getBalance();
    void withdrawFromBal(double realBal);
    void withdrawFromCredit(double realBal);

    QString accessToken;
    QString cardId;
    QNetworkAccessManager *networkManager;
    double balance;
    double creditlimit;
    double requestedWithdraw;

    QString totalString;
    double totalDouble;
    Ui::WithdrawPage *ui;
};
#endif // WITHDRAWPAGE_H
