const express = require('express');
const { authenticateToken } = require('../auth');
const accountsController = require('../controller/accountsController');
const router = express.Router();   

router.get('/bank/accounts', authenticateToken, accountsController.getAllAccounts);

router.get('/bank/accounts/:account_number', authenticateToken, accountsController.getAccountByNumber);

router.post('/bank/accounts', authenticateToken, accountsController.createAccount);

router.put('/bank/accounts/:account_number/balance', authenticateToken, accountsController.updateAccountBalance);

router.put('/bank/accounts/:account_number/creditlimit', authenticateToken, accountsController.updateAccountCreditLimit);

router.put('/bank/accounts/:idcard/lock', accountsController.lockAccount);

router.put('/bank/accounts/:idcard/unlock', accountsController.unlockAccount);

module.exports = router;