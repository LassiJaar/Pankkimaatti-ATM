const express = require('express');
const authController = require('../controller/authController');

const router = express.Router();

// Register
router.post('/bank/auth/register', authController.register);

// Login 
router.post('/bank/auth/login', authController.login);

module.exports = router;
