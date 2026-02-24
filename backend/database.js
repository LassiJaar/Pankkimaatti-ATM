require('dotenv').config();
var mysql = require('mysql2/promise');

var connection = mysql.createPool({
  host: '127.0.0.1',
  user: process.env.MYSQL_USER,
  password: process.env.MYSQL_PASSWORD,
  database: process.env.MYSQL_DATABASE
});

module.exports = connection;
