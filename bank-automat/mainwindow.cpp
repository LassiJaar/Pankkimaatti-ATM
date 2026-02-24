#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "transactions.h"
#include "loginpage.h"
#include "menupage.h"
#include "withdrawpage.h"
#include <iostream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setupInactivityTimer();
    setupPages();
}

MainWindow::~MainWindow()
{
    delete ui;
}

//Setup all pages and connect necessary signals
void MainWindow::setupPages()
{
    loginPage = new LoginPage(this);
    menuPage = new MenuPage(this);
    transactionsPage = new transactions(this);
    withdrawPage = new WithdrawPage(this);
    balancePage = new BalancePage(this);

    ui->stackedWidget->addWidget(loginPage);
    ui->stackedWidget->addWidget(menuPage);
    ui->stackedWidget->addWidget(transactionsPage);
    ui->stackedWidget->addWidget(withdrawPage);
    ui->stackedWidget->addWidget(balancePage);

    ui->stackedWidget->setCurrentWidget(loginPage);

    connect(loginPage, &LoginPage::loginSuccessful, this, &MainWindow::onLoginSuccess);
    connect(menuPage, &MenuPage::showTransactionsRequested, this, &MainWindow::showTransactions);
    connect(transactionsPage, &transactions::backToMenu, this, &MainWindow::onLoginSuccess);
    connect(menuPage, &MenuPage::changePage, this, &MainWindow::ChangePage);
    connect(menuPage, &MenuPage::logOut, this, &MainWindow::logOut);
    connect(withdrawPage, &WithdrawPage::toMenuPage, this, &MainWindow::ChangePage);
    connect(balancePage, &BalancePage::changePage, this, &MainWindow::ChangePage);
    connect(menuPage, &MenuPage::showBalance, this, &MainWindow::showBalance);
}

//Change to main menu and forward token and ID
void MainWindow::onLoginSuccess()
{
    accessToken = loginPage->getAccessToken();
    cardId = loginPage->getCardId();
    ChangePage(1);


    withdrawPage->setCardId(cardId);
    withdrawPage->setAccessToken(accessToken);
}

//Change to transactionsPage and forward token and ID
void MainWindow::showTransactions()
{
    // Pass the access token and card ID from login page to transactions page
    QString token = loginPage->getAccessToken();
    QString cardId = loginPage->getCardId();
    transactionsPage->setAccessToken(token);
    transactionsPage->setCardId(cardId);
    ui->stackedWidget->setCurrentWidget(transactionsPage);
}

//Change to balancePage and forward necessary info
void MainWindow::showBalance()
{
    QString token = loginPage->getAccessToken();
    balancePage->setAccessToken(token);

    QString cardId = loginPage->getCardId();
    balancePage->loadName(cardId);

    balancePage->getBalance(cardId);
    ChangePage(3);
}

//Log out and clear all information of user
void MainWindow::logOut()
{
    loginPage->clearAccessToken();
    accessToken.clear();
    cardId.clear();
    ChangePage(0);
}

//Change page to specified index
void MainWindow::ChangePage(int pageIndex)
{
    clearFields();

    switch(pageIndex){
    case 0:
        ui->stackedWidget->setCurrentWidget(loginPage);
        break;
    case 1:
        ui->stackedWidget->setCurrentWidget(menuPage);
        break;
    case 2:
        ui->stackedWidget->setCurrentWidget(withdrawPage);
        break;
    case 3:
        ui->stackedWidget->setCurrentWidget(balancePage);
        break;
    default:
        std::cout << "Invalid Page ID " << pageIndex;
        break;
    }
}

//Clear all lineEdits from all children
void MainWindow::clearFields()
{
    QList<QLineEdit*> lineEdits = this->findChildren<QLineEdit*>();
    for (const auto &lineEdit : std::as_const(lineEdits)) {
        lineEdit->clear();
    }
}

//Set up timer for inactivity
void MainWindow::setupInactivityTimer()
{
    inactivityTimer.setSingleShot(true);
    inactivityTimer.setInterval(30'000);
    connect(&inactivityTimer, &QTimer::timeout,
            this, &MainWindow::logOut);

    connect(ui->stackedWidget, &QStackedWidget::currentChanged,
            this, &MainWindow::resetInactivityTimer);

    qApp->installEventFilter(this);
    inactivityTimer.start();
}

//Reset timer
void MainWindow::resetInactivityTimer()
{
    inactivityTimer.start();
}

//Check if event warrants the reset of the Inactivity timer
bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    switch (event->type()) {
        case QEvent::MouseButtonPress:
        case QEvent::KeyPress:
            resetInactivityTimer();
            break;
        default:
            break;
    }

    return false;
}
