const db = require('../database');

// Get all transactions
const getAllTransactions = async (req, res) => {
    try {
        const connection = await db.getConnection();
        const [rows] = await connection.query('SELECT * FROM transactions');
        connection.release();
        res.json(rows);
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Get transactions by account number
const getTransactionsByAccountNumber = async (req, res) => {
    try {
        const account_number = req.params.account_number;
        const connection = await db.getConnection();
        const [rows] = await connection.query('SELECT * FROM transactions WHERE card_id = ?', [account_number]);
        connection.release();
        res.json(rows);
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Create new transaction
const createTransaction = async (req, res) => {
    try {
        const { transId, timestamp, transaction, card_id, account_number } = req.body;
        const connection = await db.getConnection();
        const [result] = await connection.query(
            'INSERT INTO transactions (transId, timestamp, transaction, card_id, account_number) VALUES (?, ?, ?, ?, ?)',
            [transId, timestamp, transaction, card_id, account_number]
        );
        connection.release();
        res.status(201).json({ transactionId: result.insertId });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

module.exports = {
    getAllTransactions,
    getTransactionsByAccountNumber,
    createTransaction
};
