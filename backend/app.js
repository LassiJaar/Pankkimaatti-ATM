const express = require('express');
const authRouter = require('./routes/auth');
const usersRouter = require('./routes/users');
const accountsRouter = require('./routes/accounts');
const transactionsRouter = require('./routes/transactions');
const cardRouter = require('./routes/card');

const app = express();
const PORT = process.env.PORT || 3000;


app.use(express.json());
app.use(express.urlencoded({ extended: true }));


app.use(authRouter); 
app.use(usersRouter);
app.use(accountsRouter);
app.use(transactionsRouter);
app.use(cardRouter);

// Health check 
app.get('/bank', (req, res) => {
    res.json({ status: 'Server is running', message: 'Welcome to Pankkimaatti API' });
    console.log('Health check endpoint accessed');
});


app.use((err, req, res, next) => {
    console.error(err.stack);
    res.status(500).json({ error: 'Something went wrong!' });
});

app.listen(PORT, () => {
    console.log(`Server is running on port ${PORT}`);
});

module.exports = app;
