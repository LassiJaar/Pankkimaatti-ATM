#include "menupage.h"
#include "ui_menupage.h"

MenuPage::MenuPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MenuPage)
{
    ui->setupUi(this);
}

MenuPage::~MenuPage()
{
    delete ui;
}

void MenuPage::on_BalanceButton_clicked()
{
    emit showBalance();
}


void MenuPage::on_WithdrawButton_clicked()
{
    emit changePage(2);
}


void MenuPage::on_TransactionsButton_clicked()
{
    emit showTransactionsRequested();
}


void MenuPage::on_LogOutButton_clicked()
{
    emit logOut();
}

