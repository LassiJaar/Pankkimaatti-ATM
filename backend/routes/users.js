const express = require('express');
const { authenticateToken } = require('../auth');
const usersController = require('../controller/usersController');
const router = express.Router();   

router.get('/bank/users', authenticateToken, usersController.getAllUsers);

router.get('/bank/users/:id', authenticateToken, usersController.getUserById);



module.exports = router;