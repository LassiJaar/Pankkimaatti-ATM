#ifndef MENUPAGE_H
#define MENUPAGE_H

#include <QWidget>

namespace Ui {
class MenuPage;
}

class MenuPage : public QWidget
{
    Q_OBJECT

public:
    explicit MenuPage(QWidget *parent = nullptr);
    ~MenuPage();

signals:
    void showTransactionsRequested();

private slots:
    void on_BalanceButton_clicked();

    void on_WithdrawButton_clicked();

    void on_TransactionsButton_clicked();

    void on_LogOutButton_clicked();

signals:
    void changePage(int pageIndex);
    void logOut();
    void showBalance();

private:
    Ui::MenuPage *ui;
};

#endif // MENUPAGE_H
