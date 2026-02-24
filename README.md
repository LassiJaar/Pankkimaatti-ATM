# Pankkimaatti

<h4 align="center">The stunning execution of Group 14.</h4>

<p align="center">
  <a href="#installation">Installation</a> •
  <a href="#features">Features</a> •
  <a href="#credits">Credits</a>
</p>

> [!IMPORTANT]  
> [Project Poster Link](https://unioulu.sharepoint.com/:p:/s/Ohjelmistokehityksensovellusprojektitestialusta/IQApXX4akJRxRbiMriWW0VlUAewW1dRu07us074ZRupEALI?e=vPfThb)

---

<table>
<tr>
<td>
  
**Pankkimaatti** is a bank interface built to help an user find all necessary information regarding their bank accounts, cards and remaining credit.

Our service is built on cutting edge **servers** and **databases**, and have been brought to you with the upmost care.

</td>
</tr>
</table>

## Installation

##### Downloading and installing steps:
1. yksi <br>
2. kaksi <br>
3. kolme <br>
        
> [!NOTE]  
> This project is not finished


## backend rest api calls

### Users

#### Get all users
**GET** `/bank/users`

#### Create a new user
**POST** `/bank/users`

Request body:
```json
{
  "iduser": 1,
  "firstname": "John",
  "surname": "Doe",
  "address": "123 Main St",
  "phonenumber": "555-1234"
}
```

---

### Accounts

#### Get all accounts
**GET** `/bank/accounts`

#### Create a new account
**POST** `/bank/accounts`

Request body:
```json
{
  "account_number": 123456,
  "balance": 1000.00,
  "iduser": 1,
  "creditlimit": 500.00
}
```

Response:
```json
{
  "accountId": 1
}
```

---

### Transactions

#### Get transactions for an account
**GET** `/bank/transactions/:account_number`

Example: `GET /bank/transactions/123456`

#### Create a new transaction
**POST** `/bank/transactions`

Request body:
```json
{
  "transId": "123456",
  "timestamp": "2026-01-22",
  "transaction": "k-market",
  "card_id": "1",
  "account_number": 123456
}
```

Response:
```json
{
  "transactionId": 1
}
```

---

### Cards

#### Get cards for a user
**GET** `/bank/cards/:iduser`

Example: `GET /bank/cards/1`

#### Create a new card
**POST** `/bank/cards`

Request body:
```json
{
  "idcard": 1,
  "card_type": "101",
  "PIN_code": "1234"
}
```

Response:
```json
{
  "idcard": 1,
  "message": "Card created successfully"
}
```

---

### Card-Account Linking

#### Link card to account
**POST** `/bank/card-account`

Request body:
```json
{
  "idcard": 1,
  "account_number": 123456
}
```

Response:
```json
{
  "message": "Card linked to account successfully"
}
```

#### Get accounts for a card
**GET** `/bank/card-account/:idcard`

Example: `GET /bank/card-account/1`

---

## Database Schema

### Tables
- `user` - User information
- `account` - Bank accounts
- `card` - Card information
- `card_account` - Links cards to accounts
- `transactions` - Transaction records


### Create an account
```bash
curl -X POST http://86.50.23.172/bank/accounts \
  -H "Content-Type: application/json" \
  -d '{
    "account_number": 123456,
    "balance": 1000.00,
    "iduser": 1,
    "creditlimit": 500.00
  }'
```

### Get transactions
```bash
curl http://86.50.23.172/bank/transactions/123456
```

### Create a card
```bash
curl -X POST http://86.50.23.172/bank/cards \
  -H "Content-Type: application/json" \
  -d '{
    "idcard": 1,
    "card_type": "101",
    "PIN_code": "1234"
  }'
```

## Using jwt tokens

```
POST http://86.50.23.172/bank/auth/login
  json 
  {
  "idcard": "1",
  "PIN_code": "1234",
  "card_type":"101"
  }

POST http://86.50.23.172/bank/auth/register
    json 
  {
  "idcard": "1",
  "PIN_code": "1234",
  "card_type":"101"
  }
```




## Features

|                            |    Pankkimaatti    | Other banks       |
| -------------------------- | :-----------------:| :---------------: |
| Fast connections           |         ✔️         |        ❌        |
| Visually pleasing          |         ✔️         |        ❌        |
| Built for the user         |         ✔️         |        ❌        |
| Made with love             |         ✔️         |        ❌        |
| Toiminto #92               |         ✔️         |        ❌        |


## Credits

| <a href="https://github.com/Milskir"><img src="https://avatars.githubusercontent.com/u/194245674" alt="Milskir" style="width:100px;height:100px"> </a> | <a href="https://github.com/RoopeSalin"><img src="https://avatars.githubusercontent.com/u/74304454" alt="RoopeSalin" style="width:100px;height:100px"> </a> | <a href="https://github.com/jry2014"><img src="https://avatars.githubusercontent.com/u/115207941" alt="jry2014" style="width:100px;height:100px"> </a> | <a href="https://github.com/LassiJaar"><img src="https://avatars.githubusercontent.com/u/74287707" alt="LassiJaar" style="width:100px;height:100px"> </a> |
| :-----------------: | :-----------------: | :-----------------: | :-----------------: |
| Milskir | RoopeSalin | jry2014 | LassiJaar |

<a href="https://github.com/armync/ArminC-AutoExec">README inspiration</a>
