const express = require('express');
const { authenticateToken } = require('../auth');
const transactionsController = require('../controller/transactionsController');
const router = express.Router();

router.get('/bank/transactions', authenticateToken, transactionsController.getAllTransactions);

router.get('/bank/transactions/:account_number', authenticateToken, transactionsController.getTransactionsByAccountNumber);

router.post('/bank/transactions', authenticateToken, transactionsController.createTransaction);
module.exports = router;