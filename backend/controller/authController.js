const bcrypt = require('bcrypt');
const jwt = require('jsonwebtoken');
const db = require('../database');
const { JWT_SECRET } = require('../auth');

// Register new card
const register = async (req, res) => {
    try {
        const { idcard, PIN_code, card_type } = req.body;

        // Validate 
        if (!idcard || !PIN_code) {
            return res.status(400).json({ error: 'ID card and PIN code are required' });
        }

        const connection = await db.getConnection();

        // Hash PIN code
        const saltRounds = 10;
        const hashedPIN = await bcrypt.hash(PIN_code, saltRounds);

        const [result] = await connection.query(
            'INSERT INTO card (idcard, PIN_code, card_type) VALUES (?, ?, ?)',
            [idcard, hashedPIN, card_type || 'debit']
        );

        connection.release();

        // Generate JWT token 
        const token = jwt.sign(
            { 
                idcard: idcard 
            },
            JWT_SECRET,
            { expiresIn: '24h' }
        );

        res.status(201).json({
            message: 'Card registered successfully',
            token: token,
            card: {
                idcard: idcard,
                card_type: card_type || 'debit'
            }
        });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Login with card
const login = async (req, res) => {
    try {
        const { idcard, PIN_code } = req.body;

        if (!idcard || !PIN_code) {
            return res.status(400).json({ error: 'ID card and PIN code are required' });
        }

        const connection = await db.getConnection();
        const [rows] = await connection.query('SELECT * FROM card WHERE idcard = ?', [idcard]);
        connection.release();

        if (rows.length === 0) {
            return res.status(401).json({ error: 'Invalid credentials' });
        }

        const card = rows[0];

        const validPIN = await bcrypt.compare(PIN_code, card.PIN_code);
        if (!validPIN) {
            return res.status(401).json({ error: 'Invalid credentials' });
        }

        // Check if any account associated with this card is locked
        const connection2 = await db.getConnection();
        const [lockedAccounts] = await connection2.query(
            'SELECT a.account_number FROM accounts a JOIN card_account ca ON a.account_number = ca.account_number WHERE ca.idcard = ? AND a.isLocked = 1',
            [idcard]
        );
        connection2.release();

        if (lockedAccounts.length > 0) {
            return res.status(403).json({ error: 'locked' });
        }

        // Generate JWT token
        const token = jwt.sign(
            { 
                idcard: card.idcard 
            },
            JWT_SECRET,
            { expiresIn: '24h' }
        );

        res.json({
            message: 'Login successful',
            token: token,
            card: {
                idcard: card.idcard,
                card_type: card.card_type
            }
        });
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

module.exports = {
    register,
    login
};
