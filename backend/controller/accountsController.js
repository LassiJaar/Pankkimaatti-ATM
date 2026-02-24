const db = require('../database');

// Get all accounts
const getAllAccounts = async (req, res) => {
    try {
        const connection = await db.getConnection();
        const [rows] = await connection.query('SELECT * FROM accounts');
        connection.release();
        res.json(rows);
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Get account by account number
const getAccountByNumber = async (req, res) => {
    try {
        const { account_number } = req.params;
        const connection = await db.getConnection();
        const [rows] = await connection.query(
            'SELECT * FROM accounts WHERE account_number = ?',
            [account_number]
        );
        connection.release();
        
        if (rows.length === 0) {
            return res.status(404).json({ error: 'Account not found' });
        }
        
        res.json(rows[0]);
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Create new account
const createAccount = async (req, res) => {
    try {
        console.log('Request body:', req.body);
        console.log('Content-Type:', req.get('Content-Type'));
        
        if (!req.body || Object.keys(req.body).length === 0) {
            return res.status(400).json({ error: 'Request body is empty. Make sure to send JSON with Content-Type: application/json' });
        }
        
        const { account_number, balance, iduser, creditlimit } = req.body;
        
        if (!account_number) {
            return res.status(400).json({ error: 'account_number is required' });
        }
        
        const connection = await db.getConnection();
        const [result] = await connection.query(
            'INSERT INTO accounts (account_number, balance, iduser, creditlimit) VALUES (?, ?, ? , ?)',
            [account_number, balance || 0.00, iduser || null, creditlimit || 0.00]
        );
        connection.release();
        res.status(201).json({ accountId: result.insertId });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Update account balance
const updateAccountBalance = async (req, res) => {
    try {
        const { account_number } = req.params;
        const { balance } = req.body;

        if (balance === undefined || balance === null) {
            return res.status(400).json({ error: 'balance is required' });
        }

        const connection = await db.getConnection();
        
        // Check if account exists
        const [accounts] = await connection.query(
            'SELECT * FROM accounts WHERE account_number = ?',
            [account_number]
        );
        
        if (accounts.length === 0) {
            connection.release();
            return res.status(404).json({ error: 'Account not found' });
        }

        // Update balance
        await connection.query(
            'UPDATE accounts SET balance = ? WHERE account_number = ?',
            [balance, account_number]
        );
        
        connection.release();
        res.json({ message: 'Balance updated successfully', account_number, balance });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Update account credit limit
const updateAccountCreditLimit = async (req, res) => {
    try {
        const { account_number } = req.params;
        const { creditlimit } = req.body;

        if (creditlimit === undefined || creditlimit === null) {
            return res.status(400).json({ error: 'creditlimit is required' });
        }

        const connection = await db.getConnection();
        
        // Check if account exists
        const [accounts] = await connection.query(
            'SELECT * FROM accounts WHERE account_number = ?',
            [account_number]
        );
        
        if (accounts.length === 0) {
            connection.release();
            return res.status(404).json({ error: 'Account not found' });
        }

        // Update credit limit
        await connection.query(
            'UPDATE accounts SET creditlimit = ? WHERE account_number = ?',
            [creditlimit, account_number]
        );
        
        connection.release();
        res.json({ message: 'Credit limit updated successfully', account_number, creditlimit });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Lock account by card ID
const lockAccount = async (req, res) => {
    try {
        const { idcard } = req.params;
        const connection = await db.getConnection();

        // Check if card exists
        const [cards] = await connection.query(
            'SELECT * FROM card WHERE idcard = ?',
            [idcard]
        );
        
        if (cards.length === 0) {
            connection.release();
            return res.status(404).json({ error: 'Card not found' });
        }

        // Get accounts associated with the card
        const [accounts] = await connection.query(
            'SELECT a.account_number FROM accounts a JOIN card_account ca ON a.account_number = ca.account_number WHERE ca.idcard = ?',
            [idcard]
        );
        
        if (accounts.length === 0) {
            connection.release();
            return res.status(404).json({ error: 'No accounts found for this card' });
        }
        
        // Lock all accounts associated with the card
        await connection.query(
            'UPDATE accounts a JOIN card_account ca ON a.account_number = ca.account_number SET a.isLocked = 1 WHERE ca.idcard = ?',
            [idcard]
        );
        
        connection.release();
        res.json({ 
            message: 'Account(s) locked', 
            idcard, 
            locked_accounts: accounts.map(acc => acc.account_number)
        });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Unlock account by card ID
const unlockAccount = async (req, res) => {
    try {
        const { idcard } = req.params;
        const connection = await db.getConnection();

        // Check if card exists
        const [cards] = await connection.query(
            'SELECT * FROM card WHERE idcard = ?',
            [idcard]
        );
        
        if (cards.length === 0) {
            connection.release();
            return res.status(404).json({ error: 'Card not found' });
        }

        // Get accounts associated with the card
        const [accounts] = await connection.query(
            'SELECT a.account_number FROM accounts a JOIN card_account ca ON a.account_number = ca.account_number WHERE ca.idcard = ?',
            [idcard]
        );
        
        if (accounts.length === 0) {
            connection.release();
            return res.status(404).json({ error: 'No accounts found for this card' });
        }
        
        // Unlock all accounts associated with the card
        await connection.query(
            'UPDATE accounts a JOIN card_account ca ON a.account_number = ca.account_number SET a.isLocked = 0 WHERE ca.idcard = ?',
            [idcard]
        );
        
        connection.release();
        res.json({ 
            message: 'Account(s) unlocked', 
            idcard, 
            unlocked_accounts: accounts.map(acc => acc.account_number)
        });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

module.exports = {
    getAllAccounts,
    getAccountByNumber,
    createAccount,
    updateAccountBalance,
    updateAccountCreditLimit,
    lockAccount,
    unlockAccount
};
