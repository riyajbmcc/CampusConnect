# CampusConnect – Database Setup Guide

This document explains how to set up the SQLite database required to run the
CampusConnect project on a new machine.

This guide is intended for instructors or reviewers who want to run the
application locally.

---

## 1. Database Technology Used
- **Database:** SQLite
- **Driver:** QSQLITE (built into Qt)
- **External server:** Not required

---

## 2. Database File Name

The application expects a database file named:

Registration.db
---

## 3. Database File Location 

The database file **must be placed in the same directory where the program is executed**.

When using Qt Creator:
- This is usually the **build folder**
- Example:
If the database file is missing, login and registration will fail.

---

## 4. Required Tables Overview

The database contains **three main tables**:

1. `userData` – stores registered users  
2. `posts` – stores posts shown in the home feed  
3. `messages` – stores private messages between users  

---

## 5. Table Structures

### 5.1 userData Table

Stores user registration and login information.

| Column   | Type    | Description |
|--------|--------|-------------|
| Id     | INTEGER | Primary Key (AUTOINCREMENT) |
| Name   | TEXT    | User full name |
| Email  | TEXT    | User email (used for login) |
| Phone  | TEXT    | User phone number |
| Password | TEXT  | User password |

**SQL Statement:**
```sql
CREATE TABLE userData (
  Id INTEGER PRIMARY KEY AUTOINCREMENT,
  Name TEXT,
  Email TEXT,
  Phone TEXT,
  Password TEXT
);



5.2 posts Table

Stores posts displayed in the home feed.

Column	Type	Description
id	INTEGER	Primary Key (AUTOINCREMENT)
author	TEXT	Email of the user who created the post
content	TEXT	Post content
createdAt	DATETIME	Timestamp

SQL Statement:

CREATE TABLE posts (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    author TEXT,
    content TEXT,
    createdAt DATETIME
);


5.3 messages Table

Stores private messages between users.

Column	Type	Description
id	INTEGER	Primary Key (AUTOINCREMENT)
sender	TEXT	Sender email
receiver	TEXT	Receiver email
content	TEXT	Message text
createdAt	TEXT	Timestamp

SQL Statement:

CREATE TABLE messages (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    sender TEXT,
    receiver TEXT,
    content TEXT,
    createdAt TEXT
);


7. Recommended Tool for Setup

To create or edit the database manually:
DB Browser for SQLite
https://sqlitebrowser.org/

Steps:

Create a new database named Registration.db
Create the three tables using the SQL above
Save the database
Place it in the build directory
Run the application
8. How the Application Uses the Database
Login queries the userData table
Registration inserts new rows into userData
Posts are stored and read from posts
Messages are stored and read from messages
Database access is handled using QSqlDatabase and QSqlQuery
