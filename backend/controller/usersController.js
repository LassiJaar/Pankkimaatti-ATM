const db = require('../database');

// Get all users
const getAllUsers = async (req, res) => {
    try {
        const connection = await db.getConnection();
        const [rows] = await connection.query('SELECT * FROM user');
        connection.release();
        res.json(rows);
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

// Get user by ID
const getUserById = async (req, res) => {
    const iduser = req.params.id;
    try {
        const connection = await db.getConnection();
        const [rows] = await connection.query('SELECT * FROM user WHERE id = ?', [iduser]);
        connection.release();
        if (rows.length === 0) {
            return res.status(400).json({ error: 'User not found' });
        }
        res.json(rows[0]);
    } catch (error) {
        res.status(500).json({ error: error.message });
    }
};

module.exports = {
    getAllUsers,
    getUserById
};
