const db = require('../database');

// Get all cards
const getAllCards = async (req, res) => {
    try {
        const connection = await db.getConnection();
        const [rows] = await connection.query('SELECT * FROM card');
        connection.release();
        res.json(rows);
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Get cards by account number
const getCardsByAccountNumber = async (req, res) => {
    try {
        const account_number = req.params.account_number;
        const connection = await db.getConnection();
        const [rows] = await connection.query(
            'SELECT c.* FROM card c JOIN card_account ca ON c.idcard = ca.idcard WHERE ca.account_number = ?',
            [account_number]
        );
        connection.release();
        res.json(rows);
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Create new card
const createCard = async (req, res) => {
    try {
        const { idcard, card_type, PIN_code } = req.body;
        const connection = await db.getConnection();
        const [result] = await connection.query(
            'INSERT INTO card (idcard, card_type, PIN_code) VALUES (?, ?, ?)',
            [idcard, card_type, PIN_code]
        );
        connection.release();
        res.status(201).json({ idcard: result.insertId, message: 'Card created successfully' });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Link card to account
const linkCardToAccount = async (req, res) => {
    try {
        const { idcard, account_number } = req.body;
        const connection = await db.getConnection();
        const [result] = await connection.query(
            'INSERT INTO card_account (idcard, account_number) VALUES (?, ?)',
            [idcard, account_number]
        );
        connection.release();
        res.status(201).json({ message: 'Card linked to account successfully' });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Get accounts by card ID
const getAccountsByCardId = async (req, res) => {
    try {
        const idcard = req.params.idcard;
        const connection = await db.getConnection();
        const [rows] = await connection.query(
            'SELECT a.* FROM accounts a JOIN card_account ca ON a.account_number = ca.account_number WHERE ca.idcard = ?',
            [idcard]
        );
        connection.release();
        res.json(rows);
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Get joined card account data
const getJoinedCardAccountData = async (req, res) => {
    try {
        const idcard = req.params.idcard;
        const connection = await db.getConnection();
        const [rows] = await connection.query(
            `SELECT 
            ca.idcard,
            a.account_number,
            u.iduser, 
            u.firstname,
            u.surname,
            u.address,
            u.phonenumber
            FROM card_account ca left join accounts a on ca.account_number = a.account_number 
            left join user u on a.iduser = u.iduser where ca.idcard = ?`,
            [idcard]
        );
        connection.release();
        res.json(rows);
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

module.exports = {
    getAllCards,
    getCardsByAccountNumber,
    createCard,
    linkCardToAccount,
    getAccountsByCardId,
    getJoinedCardAccountData
};
