#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonArray>

namespace Ui {
class transactions;
}

class transactions : public QWidget
{
    Q_OBJECT

public:
    explicit transactions(QWidget *parent = nullptr);
    ~transactions();
    void setAccessToken(const QString &token);
    void setCardId(const QString &id);
    void loadTransactions();

signals:
    void backToMenu();

protected:
    void showEvent(QShowEvent *event) override;

private slots:
    void on_refreshButton_clicked();
    void on_backButton_clicked();
    void on_prevButton_clicked();
    void on_nextButton_clicked();
    void onDataReceived();

private:
    Ui::transactions *ui;
    QNetworkAccessManager *networkManager;
    QString accessToken;
    QString cardId;
    QJsonArray allTransactions;
    int currentOffset;
    static const int ITEMS_PER_PAGE = 10;
    
    void displayTransactions();
    void updateNavigationButtons();
};

#endif // TRANSACTIONS_H
