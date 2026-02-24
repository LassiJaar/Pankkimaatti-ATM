#include "transactions.h"
#include "ui_transactions.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QTableWidgetItem>
#include <QShowEvent>

// Constructor: Initialize the transactions widget
transactions::transactions(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::transactions)
    , networkManager(new QNetworkAccessManager(this))
    , currentOffset(0)
{
    ui->setupUi(this);
    
    // Setup table columns
    ui->transactionsTable->setColumnCount(5);
    QStringList headers;
    headers << "Transaction ID" << "Timestamp" << "Transaction" << "Card ID" << "Account Number";
    ui->transactionsTable->setHorizontalHeaderLabels(headers);
    
    // Configure table appearance and behavior
    ui->transactionsTable->setAlternatingRowColors(true);
    ui->transactionsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->transactionsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->transactionsTable->horizontalHeader()->setStretchLastSection(true);
    ui->transactionsTable->verticalHeader()->setVisible(false);
    ui->transactionsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    
    // Set column widths
    ui->transactionsTable->setColumnWidth(0, 100);
    ui->transactionsTable->setColumnWidth(1, 150);
    ui->transactionsTable->setColumnWidth(2, 100);
    ui->transactionsTable->setColumnWidth(3, 80);
    
    // Apply custom stylesheet for table appearance
    ui->transactionsTable->setStyleSheet(
        "QTableWidget {"
        "    background-color: #ffffff;"
        "    alternate-background-color: #f8f9fa;"
        "    gridline-color: #dee2e6;"
        "    border: 2px solid #adb5bd;"
        "    border-radius: 5px;"
        "    color: #212529;"
        "    font-size: 13px;"
        "}"
        "QTableWidget::item {"
        "    padding: 8px;"
        "    color: #212529;"
        "}"
        "QTableWidget::item:selected {"
        "    background-color: #0d6efd;"
        "    color: #ffffff;"
        "}"
        "QHeaderView::section {"
        "    background-color: #212529;"
        "    color: #ffffff;"
        "    padding: 10px;"
        "    border: none;"
        "    font-weight: bold;"
        "    font-size: 14px;"
        "}"
    );
    
    // Set widget background color
    setStyleSheet("QWidget { background-color: #ffffff; }");
    
    // Initialize navigation buttons
    ui->prevButton->setEnabled(false);
    ui->nextButton->setEnabled(false);
}

// Destructor: Clean up UI
transactions::~transactions()
{
    delete ui;
}

// Called when widget is shown - loads transactions if token is available
void transactions::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);

    // Load transactions when widget becomes visible
    if (!accessToken.isEmpty()) {
        loadTransactions();
    }
}

// Set the access token for API authentication
void transactions::setAccessToken(const QString &token)
{
    accessToken = token;
}

// Set the card ID for fetching transactions
void transactions::setCardId(const QString &id)
{
    cardId = id;
}

// Load transactions from the server
void transactions::loadTransactions()
{
    // Create network request with authorization header
    QNetworkRequest request(QUrl("http://86.50.23.172/bank/transactions/" + cardId));
    QString authHeader = "Bearer " + accessToken;
    request.setRawHeader("Authorization", authHeader.toUtf8());
    
    // Send GET request
    QNetworkReply *reply = networkManager->get(request);
    connect(reply, &QNetworkReply::finished, this, &transactions::onDataReceived);
}

// Handle the response from the server
void transactions::onDataReceived()
{
    QNetworkReply *reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;

    QByteArray responseData = reply->readAll();

    // Check for network errors
    if (reply->error() != QNetworkReply::NoError) {
        reply->deleteLater();
        return;
    }

    // Parse JSON response
    QJsonDocument doc = QJsonDocument::fromJson(responseData);

    // Validate response data
    if (doc.isNull() || (doc.isObject() && doc.object().contains("error"))) {
        reply->deleteLater();
        return;
    }

    // Store transactions and reset to first page
    allTransactions = doc.array();
    currentOffset = 0;

    // Update display
    displayTransactions();
    updateNavigationButtons();

    reply->deleteLater();
}

// Display transactions in the table for the current page
void transactions::displayTransactions()
{
    // Clear existing rows
    ui->transactionsTable->setRowCount(0);

    if (allTransactions.isEmpty()) {
        return;
    }

    // Calculate range for current page
    int start = currentOffset;
    int end = qMin(start + ITEMS_PER_PAGE, allTransactions.size());

    // Populate table with transactions
    for (int i = start; i < end; i++) {
        QJsonObject obj = allTransactions[i].toObject();
        int row = ui->transactionsTable->rowCount();
        ui->transactionsTable->insertRow(row);

        // Convert JSON values to strings
        QString transId = QString::number(obj["transId"].toInt());
        QString accountNumber = QString::number(obj["account_number"].toInt());

        // Add items to table
        ui->transactionsTable->setItem(row, 0, new QTableWidgetItem(transId));
        ui->transactionsTable->setItem(row, 1, new QTableWidgetItem(obj["timestamp"].toString()));
        ui->transactionsTable->setItem(row, 2, new QTableWidgetItem(obj["transaction"].toString()));
        ui->transactionsTable->setItem(row, 3, new QTableWidgetItem(cardId));
        ui->transactionsTable->setItem(row, 4, new QTableWidgetItem(accountNumber));
    }
}

// Update the enabled state of navigation buttons
void transactions::updateNavigationButtons()
{
    // Enable/disable prev button based on current page
    ui->prevButton->setEnabled(currentOffset > 0);
    // Enable/disable next button based on remaining items
    ui->nextButton->setEnabled(currentOffset + ITEMS_PER_PAGE < allTransactions.size());
}

// Refresh button clicked - reload transactions
void transactions::on_refreshButton_clicked()
{
    if (!accessToken.isEmpty()) {
        loadTransactions();
    }
}

// Back button clicked - return to menu
void transactions::on_backButton_clicked()
{
    emit backToMenu();
}

// Previous page button clicked
void transactions::on_prevButton_clicked()
{
    if (currentOffset >= ITEMS_PER_PAGE) {
        // Move to previous page
        currentOffset -= ITEMS_PER_PAGE;
        displayTransactions();
        updateNavigationButtons();
    }
}

// Next page button clicked
void transactions::on_nextButton_clicked()
{
    if (currentOffset + ITEMS_PER_PAGE < allTransactions.size()) {
        // Move to next page
        currentOffset += ITEMS_PER_PAGE;
        displayTransactions();
        updateNavigationButtons();
    }
}
