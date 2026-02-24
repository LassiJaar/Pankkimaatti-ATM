#ifndef BALANCEPAGE_H
#define BALANCEPAGE_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QUrl>

namespace Ui {
class BalancePage;
}

class BalancePage : public QWidget
{
    Q_OBJECT

public:
    explicit BalancePage(QWidget *parent = nullptr);
    ~BalancePage();
    void setAccessToken(const QString &token);
    void getBalance(QString cardId);

    void loadName(const QString &cardId);

signals:
    void changePage(int pageIndex);

private slots:
    void on_BackButton_clicked();

    void onNameReceived();

private:
    Ui::BalancePage *ui;
    QString accessToken;

    QNetworkAccessManager *networkManager;

    void onBalanceReceived();
};

#endif // BALANCEPAGE_H
