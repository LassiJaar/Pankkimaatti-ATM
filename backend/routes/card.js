const express = require('express');
const cardController = require('../controller/cardController');
const router = express.Router();

router.get('/bank/cards', cardController.getAllCards);

router.get('/bank/cards/:account_number', cardController.getCardsByAccountNumber);

router.post('/bank/cards', cardController.createCard);

router.post('/bank/card-account', cardController.linkCardToAccount);

router.get('/bank/card-account/:idcard', cardController.getAccountsByCardId);

router.get('/bank/card-account/joined/:idcard', cardController.getJoinedCardAccountData);

module.exports = router;