#include "login.h"
#include "ui_login.h"
#include "registration.h"
#include "mainwindow.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

Login::Login(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);
}

Login::~Login()
{
    delete ui;
}

// =======================
//  Sign Up button
// =======================
void Login::on_pushButton_clicked()
{
    // Open the registration window
    Registration *reg = new Registration();
    reg->show();
    this->close();
}

// =======================
//  Login button
// =======================
void Login::on_pushButton_2_clicked()
{
    // 1) Read email + password from the login fields
    QString email    = ui->lineEdit_Email->text().trimmed();
    QString password = ui->lineEdit_password->text();

    // Basic empty check
    if (email.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this,
                             "Login Error",
                             "Please enter both email and password.");
        return;
    }

    // 2) Open / get the database connection
    QSqlDatabase db = QSqlDatabase::database();   // default connection
    if (!db.isOpen()) {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("/Users/riyajuddin/Registration.db");   // your DB path

        if (!db.open()) {
            QMessageBox::warning(this,
                                 "Database Error",
                                 "Could not open database:\n" + db.lastError().text());
            return;
        }
    }

    // 3) Check if a user exists with this Email + Password
    //    and also fetch their Name
    QSqlQuery query(db);
    query.prepare("SELECT Name FROM userData "
                  "WHERE Email = ? AND Password = ?");
    query.addBindValue(email);
    query.addBindValue(password);

    if (!query.exec()) {
        QMessageBox::warning(this,
                             "Login Error",
                             "Could not run login query:\n" + query.lastError().text());
        return;
    }

    if (query.next()) {
        // 4) We found a user. Get their Name and pass it to MainWindow
        QString userName = query.value("Name").toString().trimmed();
        if (userName.isEmpty()) {
            userName = "Unknown";
        }

        MainWindow *mainWin = new MainWindow(userName);
        mainWin->show();
        this->close();
    } else {
        // No matching row
        QMessageBox::warning(this,
                             "Login Failed",
                             "Invalid email or password.");
    }
}
