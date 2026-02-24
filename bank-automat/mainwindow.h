#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "loginpage.h"
#include "menupage.h"
#include "balancepage.h"

#include <QMainWindow>
#include <QLineEdit>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class LoginPage;
class MenuPage;
class transactions;
class WithdrawPage;
class BalancePage;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void showTransactions();

protected:
    bool eventFilter(QObject *, QEvent *);
    
private:
    Ui::MainWindow *ui;

    LoginPage* loginPage = nullptr;
    MenuPage* menuPage  = nullptr;
    transactions* transactionsPage = nullptr;
    WithdrawPage* withdrawPage  = nullptr;
    BalancePage* balancePage = nullptr;

    void setupPages();
    void ChangePage(int pageIndex);
    void onLoginSuccess();

    void showBalance();

    void logOut();

    void clearFields();

    void setupInactivityTimer();
    void resetInactivityTimer();

    QTimer inactivityTimer;
    QString accessToken;
    QString cardId;

};

#endif // MAINWINDOW_H
