#include "registration.h"
#include "ui_registration.h"
#include "login.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

Registration::Registration(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Registration)
{
    ui->setupUi(this);

    // Open SQLite database once
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("/Users/riyajuddin/Registration.db");

    if (!db.open()) {
        QMessageBox::warning(this,
                             "Database Error",
                             "Could not open database:\n" + db.lastError().text());
    }
}



Registration::~Registration()
{
    delete ui;
}

void Registration::on_pushButton_clicked()
{
    QString name       = ui->Name->text().trimmed();
    QString email      = ui->Email->text().trimmed();
    QString phone      = ui->Phone->text().trimmed();     // optional
    QString password   = ui->Password->text();
    QString repassword = ui->RePassword->text();

    // 1) Check required fields (Name, Email, Password, Re-Password)
    if (name.isEmpty() || email.isEmpty() ||
        password.isEmpty() || repassword.isEmpty())
    {
        QMessageBox::warning(this,
                             "Missing information",
                             "Name, Email, Password and Re-Password are required.");
        return;
    }

    // 2) Check password match
    if (password != repassword) {
        QMessageBox::warning(this, "Password Error", "Passwords do not match!");
        return;
    }

    // 3) Open database
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("/Users/riyajuddin/Registration.db");

    if (!db.open()) {
        QMessageBox::warning(this, "Database Error",
                             "Could not open database:\n" + db.lastError().text());
        return;
    }

    // 4) Insert ONLY when all checks passed
    QSqlQuery query(db);
    query.prepare("INSERT INTO userData (Name, Email, Phone, Password) "
                  "VALUES (?, ?, ?, ?)");

    query.addBindValue(name);
    query.addBindValue(email);
    query.addBindValue(phone);     // can be empty string, that’s fine
    query.addBindValue(password);

    if (!query.exec()) {
        QMessageBox::warning(this, "Insert Error",
                             "Could not save user.\nError: " + query.lastError().text());
        return;
    }

    QMessageBox::information(this, "Success", "User registered successfully!");

    // Back to Login
    Login *login = new Login();
    login->show();
    this->close();
}


