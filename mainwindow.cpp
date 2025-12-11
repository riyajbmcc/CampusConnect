#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QInputDialog>
#include <QDateTime>
#include <QListWidgetItem>



MainWindow::MainWindow(const QString &userName, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_userName(userName)
{
    ui->setupUi(this);
    ui->btnHome->setChecked(true);
    this->resize(800, 520);        // default size
    this->setMinimumSize(780, 500);
    ui->btnDeletePost->setVisible(false);
    ui->btnMessageAuthor->setVisible(false);
    ui->btnReply->setVisible(false);
    ui->labelTitle->setText("HOME");
    loadPosts();
}



MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::loadPosts()
{
    // 1) Clear the posts list first
    ui->listWidgetPosts->clear();

    // 2) Get or open the database connection
    QSqlDatabase db = QSqlDatabase::database();   // default connection

    if (!db.isOpen()) {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("/Users/riyajuddin/Registration.db");  // your DB path

        if (!db.open()) {
            QMessageBox::warning(this,
                                 "Database Error",
                                 "Could not open database:\n" + db.lastError().text());
            return;
        }
    }

    // 3) Query all posts INCLUDING id
    QSqlQuery query(db);
    if (!query.exec("SELECT id, author, content, createdAt "
                    "FROM posts "
                    "ORDER BY datetime(createdAt) DESC")) {

        QMessageBox::warning(this,
                             "Query Error",
                             "Could not load posts:\n" + query.lastError().text());
        return;
    }

    // 4) Display each post in the list
    while (query.next()) {

        int id          = query.value(0).toInt();      // post id
        QString author  = query.value(1).toString();   // post author
        QString content = query.value(2).toString();   // post text
        QString created = query.value(3).toString();   // timestamp

        // FORMAT:     Author  (Time)
        //             Content
        QString postText = QString("%1  (%2)\n%3")
                               .arg(author)
                               .arg(created)
                               .arg(content);

        // Create the list item
        QListWidgetItem *item = new QListWidgetItem(postText);

        // Store id and author INSIDE the list item
        item->setData(Qt::UserRole, id);          // id
        item->setData(Qt::UserRole + 1, author);  // author name

        // >>> Styling: highlight  posts
        // highlight posts written by the current user
        QString me = m_userName.trimmed();
        if (!me.isEmpty() && author == me) {
            item->setBackground(QColor("#e6f4ff"));   // your posts = light blue
        } else {
            item->setBackground(QColor("#ffffff"));   // others' posts = white
        }

        if (author == m_userName) {
            // Make your own posts bold
            QFont f = item->font();
            f.setBold(true);
            item->setFont(f);

            // Light background color for your posts
            item->setBackground(QBrush(QColor(230, 240, 255)));  // pale blue
        }

        // Add item to list
        ui->listWidgetPosts->addItem(item);
    }
}

void MainWindow::loadNotifications()
{
    ui->listWidgetPosts->clear();

    QString me = m_userName.trimmed();
    if (me.isEmpty()) {
        QMessageBox::warning(this, "Notifications",
                             "No logged-in user name.");
        return;
    }

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("/Users/riyajuddin/Registration.db");

        if (!db.open()) {
            QMessageBox::warning(this,
                                 "Database Error",
                                 "Could not open DB:\n" + db.lastError().text());
            return;
        }
    }

    // Only messages where current user is the receiver
    QSqlQuery query(db);
    query.prepare(
        "SELECT sender, content, createdAt "
        "FROM messages "
        "WHERE receiver = ? "
        "ORDER BY datetime(createdAt) DESC"
        );
    query.addBindValue(me);

    if (!query.exec()) {
        QMessageBox::warning(this,
                             "Notifications Error",
                             "Could not load notifications:\n" + query.lastError().text());
        return;
    }

    while (query.next()) {
        QString sender  = query.value(0).toString();
        QString content = query.value(1).toString();
        QString created = query.value(2).toString();

        // Example:
        // New message from Mahadi  (2025-12-03 01:05)
        // hi bro, are you free?
        QString text = QString("New message from %1  (%2)\n%3")
                           .arg(sender)
                           .arg(created)
                           .arg(content);

        ui->listWidgetPosts->addItem(text);
    }

    if (ui->listWidgetPosts->count() == 0) {
        ui->listWidgetPosts->addItem("No notifications yet.");
    }
}


void MainWindow::loadInbox()
{
    // 1) Clear the list
    ui->listWidgetPosts->clear();

    // 2) Get or open database
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("/Users/riyajuddin/Registration.db");  // your path

        if (!db.open()) {
            QMessageBox::warning(this,
                                 "Database Error",
                                 "Could not open database:\n" + db.lastError().text());
            return;
        }
    }

    // 3) Load all messages where current user is sender OR receiver
    QSqlQuery query(db);
    query.prepare(
        "SELECT sender, receiver, content, createdAt "
        "FROM messages "
        "WHERE sender = ? OR receiver = ? "
        "ORDER BY datetime(createdAt) DESC"
        );

    // m_userName is the logged-in user’s name
    query.addBindValue(m_userName);
    query.addBindValue(m_userName);

    if (!query.exec()) {
        QMessageBox::warning(this,
                             "Inbox Error",
                             "Could not load messages:\n" + query.lastError().text());
        return;
    }

    // 4) Add each message as a list item
    while (query.next()) {
        QString sender   = query.value(0).toString();
        QString receiver = query.value(1).toString();
        QString content  = query.value(2).toString();
        QString created  = query.value(3).toString();

        // Figure out who the "other person" is
        QString other;
        bool iAmSender = (sender == m_userName);

        if (iAmSender)
            other = receiver;
        else
            other = sender;

        // Example format:
        //   You → habib (2025-12-03 03:12:00)
        //   hi bro
        QString header;
        if (iAmSender)
            header = QString("You → %1  (%2)").arg(other, created);
        else
            header = QString("%1 → You  (%2)").arg(other, created);

        QString text = header + "\n" + content;

        QListWidgetItem *item = new QListWidgetItem(text);

        // store sender and receiver so we can reply later
        item->setData(Qt::UserRole,     sender);
        item->setData(Qt::UserRole + 1, receiver);

        ui->listWidgetPosts->addItem(item);
    }

    if (ui->listWidgetPosts->count() == 0) {
        ui->listWidgetPosts->addItem("No messages yet.");
    }
}



void MainWindow::on_btnNewPost_clicked()
{
    ui->btnHome->setChecked(false);
    ui->btnNewPost->setChecked(true);
    ui->btnNotifications->setChecked(false);
    ui->btnInbox->setChecked(false);
    // 1) Ask the user for the post text
    bool ok = false;
    QString content = QInputDialog::getMultiLineText(
        this,
        "New Post",
        "Write your post:",
        "",
        &ok
        );

    // If user pressed Cancel or left it empty, do nothing
    if (!ok || content.trimmed().isEmpty()) {
        return;
    }

    // 2) Use the logged-in user's name as author
    QString author = m_userName.trimmed();

    if (author.isEmpty()) {
        QMessageBox::warning(this,
                             "Error",
                             "No logged-in user name. Cannot create post.");
        return;
    }

    // 3) Get the existing database connection
    QSqlDatabase db = QSqlDatabase::database();   // default connection
    if (!db.isOpen()) {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("/Users/riyajuddin/Registration.db");  // your DB path

        if (!db.open()) {
            QMessageBox::warning(this,
                                 "Database Error",
                                 "Could not open database:\n" + db.lastError().text());
            return;
        }
    }

    // 4) Insert the post into the posts table
    QSqlQuery query(db);
    query.prepare("INSERT INTO posts (author, content, createdAt) "
                  "VALUES (?, ?, datetime('now'))");
    query.addBindValue(author);
    query.addBindValue(content);

    if (!query.exec()) {
        QMessageBox::warning(this,
                             "Insert Error",
                             "Could not save post:\n" + query.lastError().text());
        return;
    }

    // 5) Reload the posts so the new one appears
    loadPosts();
}

void MainWindow::on_btnHome_clicked()
{
    ui->btnHome->setChecked(true);
    ui->btnNewPost->setChecked(false);
    ui->btnNotifications->setChecked(false);
    ui->btnInbox->setChecked(false);
    ui->labelTitle->setText("HOME");
    ui->btnReply->setVisible(false);

    loadPosts();
}



void MainWindow::on_btnNotifications_clicked()
{
    // Change title
    ui->btnHome->setChecked(false);
    ui->btnNewPost->setChecked(false);
    ui->btnNotifications->setChecked(true);
    ui->btnInbox->setChecked(false);
    ui->labelTitle->setText("NOTIFICATIONS");

    // Hide all action buttons (none should appear until user selects an item)
    ui->btnReply->setVisible(false);
    ui->btnDeletePost->setVisible(false);
    ui->btnMessageAuthor->setVisible(false);

    // Clear list and show placeholder
    ui->listWidgetPosts->clear();
    ui->listWidgetPosts->addItem("No notifications yet.");
}

void MainWindow::on_btnInbox_clicked()
{
    ui->btnHome->setChecked(false);
    ui->btnNewPost->setChecked(false);
    ui->btnNotifications->setChecked(false);
    ui->btnInbox->setChecked(true);
    ui->labelTitle->setText("INBOX");

    ui->listWidgetPosts->clear();

    ui->btnReply->setVisible(false);

    QString me = m_userName.trimmed();
    if (me.isEmpty()) {
        QMessageBox::warning(this, "Inbox", "No logged-in user name.");
        return;
    }

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("/Users/riyajuddin/Registration.db");

        if (!db.open()) {
            QMessageBox::warning(this,
                                 "Database Error",
                                 "Could not open DB:\n" + db.lastError().text());
            return;
        }
    }

    QSqlQuery query(db);
    query.prepare(
        "SELECT sender, receiver, content, createdAt "
        "FROM messages "
        "WHERE sender = ? OR receiver = ? "
        "ORDER BY datetime(createdAt) DESC"
        );

    query.addBindValue(me);
    query.addBindValue(me);

    if (!query.exec()) {
        QMessageBox::warning(this,
                             "Inbox Error",
                             "Could not load messages:\n" + query.lastError().text());
        return;
    }

    while (query.next()) {
        QString sender   = query.value(0).toString();
        QString receiver = query.value(1).toString();
        QString content  = query.value(2).toString();
        QString created  = query.value(3).toString();

        QString other;
        bool iAmSender = (sender == me);

        if (iAmSender)
            other = receiver;
        else
            other = sender;

        QString header;
        if (iAmSender)
            header = QString("You → %1  (%2)").arg(other, created);
        else
            header = QString("%1 → You  (%2)").arg(other, created);

        QString text = header + "\n" + content;

        QListWidgetItem *item = new QListWidgetItem(text);

        // Store sender & receiver for reply system
        item->setData(Qt::UserRole, sender);
        item->setData(Qt::UserRole + 1, receiver);

        ui->listWidgetPosts->addItem(item);
    }

    if (ui->listWidgetPosts->count() == 0) {
        ui->listWidgetPosts->addItem("No messages yet.");
    }
}




void MainWindow::on_btnDeletePost_clicked()
{
    // 1) Get the currently selected post
    QListWidgetItem *item = ui->listWidgetPosts->currentItem();
    if (!item) {
        QMessageBox::information(this,
                                 "Delete Post",
                                 "Please select a post to delete.");
        return;
    }

    // 2) Read the stored id and author from the item
    int postId        = item->data(Qt::UserRole).toInt();          // post id
    QString postAuthor = item->data(Qt::UserRole + 1).toString();  // post author

    // 3) Check ownership: only the author can delete
    if (postAuthor != m_userName) {
        QMessageBox::warning(this,
                             "Not Allowed",
                             "You can only delete your own posts.");
        return;
    }

    // 4) Ask for confirmation
    auto reply = QMessageBox::question(this,
                                       "Delete Post",
                                       "Are you sure you want to delete this post?",
                                       QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) {
        return;
    }

    // 5) Open / get the database connection
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("/Users/riyajuddin/Registration.db");  // your path

        if (!db.open()) {
            QMessageBox::warning(this,
                                 "Database Error",
                                 "Could not open database:\n" + db.lastError().text());
            return;
        }
    }

    // 6) Delete the row. We use BOTH id and author for extra safety
    QSqlQuery query(db);
    query.prepare("DELETE FROM posts WHERE id = ? AND author = ?");
    query.addBindValue(postId);
    query.addBindValue(m_userName);

    if (!query.exec()) {
        QMessageBox::warning(this,
                             "Delete Error",
                             "Could not delete post:\n" + query.lastError().text());
        return;
    }

    // 7) Refresh the list
    loadPosts();
}

void MainWindow::on_btnMessageAuthor_clicked()
{
    // 1) Need a selected item
    QListWidgetItem *item = ui->listWidgetPosts->currentItem();
    if (!item) {
        QMessageBox::information(this,
                                 "Message",
                                 "Please select a post or message first.");
        return;
    }

    QString receiver;

    // Are we on HOME (posts) or INBOX (messages)?
    QString title = ui->labelTitle->text().trimmed();

    if (title == "HOME") {
        // From posts list: receiver = post author
        receiver = item->data(Qt::UserRole + 1).toString().trimmed();

    } else if (title == "INBOX") {
        // From messages list: we stored sender & receiver
        QString sender   = item->data(Qt::UserRole).toString().trimmed();
        QString recv     = item->data(Qt::UserRole + 1).toString().trimmed();

        // If we sent it, reply to receiver; otherwise reply to sender
        if (sender == m_userName)
            receiver = recv;
        else
            receiver = sender;
    } else {
        QMessageBox::warning(this,
                             "Message",
                             "You can only send messages from HOME or INBOX.");
        return;
    }

    if (receiver.isEmpty()) {
        QMessageBox::warning(this,
                             "Error",
                             "Could not find who to send the message to.");
        return;
    }

    // 2) Ask user to type the message
    bool ok = false;
    QString content = QInputDialog::getMultiLineText(
        this,
        "Send Message",
        QString("Message to %1:").arg(receiver),
        "",
        &ok
        );

    if (!ok || content.trimmed().isEmpty()) {
        return;  // cancelled or empty
    }

    // 3) Sender is the logged-in user
    QString senderName = m_userName.trimmed();
    if (senderName.isEmpty()) {
        QMessageBox::warning(this,
                             "Error",
                             "No logged-in user name. Cannot send message.");
        return;
    }

    // 4) Open / get DB connection
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("/Users/riyajuddin/Registration.db");

        if (!db.open()) {
            QMessageBox::warning(this,
                                 "Database Error",
                                 "Could not open database:\n" + db.lastError().text());
            return;
        }
    }

    // 5) Insert into messages
    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO messages (sender, receiver, content, createdAt) "
        "VALUES (?, ?, ?, datetime('now'))"
        );
    query.addBindValue(senderName);
    query.addBindValue(receiver);
    query.addBindValue(content);

    if (!query.exec()) {
        QMessageBox::warning(this,
                             "Send Error",
                             "Could not send message:\n" + query.lastError().text());
        return;
    }

    QMessageBox::information(this,
                             "Message Sent",
                             QString("Your message was sent to %1.").arg(receiver));

    // If we are in INBOX, refresh the list so the new message appears
    if (title == "INBOX") {
        loadInbox();
    }
}

void MainWindow::on_listWidgetPosts_itemSelectionChanged()
{
    QListWidgetItem *item = ui->listWidgetPosts->currentItem();

    if (!item) {
        ui->btnDeletePost->setVisible(false);
        ui->btnMessageAuthor->setVisible(false);
        ui->btnReply->setVisible(false);
        return;
    }

    QString mode = ui->labelTitle->text();  // "HOME", "INBOX", "NOTIFICATIONS"

    if (mode == "HOME") {
        // Home: user can delete their own post or message the author
        ui->btnDeletePost->setVisible(true);
        ui->btnMessageAuthor->setVisible(true);
        ui->btnReply->setVisible(false);     // no reply button on Home
    }
    else if (mode == "INBOX") {
        // Inbox: user can reply (and, if you want, also delete/message)
        ui->btnReply->setVisible(true);
        ui->btnDeletePost->setVisible(true);     // keep or remove as you like
        ui->btnMessageAuthor->setVisible(true);  // keep or remove as you like
    }
    else {
        // Notifications or anything else: no actions
        ui->btnDeletePost->setVisible(false);
        ui->btnMessageAuthor->setVisible(false);
        ui->btnReply->setVisible(false);
    }
}



void MainWindow::on_btnReply_clicked()
{
    // Reply only makes sense in INBOX
    if (ui->labelTitle->text().trimmed() != "INBOX") {
        QMessageBox::information(this, "Reply", "You can only reply from the Inbox.");
        return;
    }

    // Need a selected message
    QListWidgetItem *item = ui->listWidgetPosts->currentItem();
    if (!item) {
        QMessageBox::information(this, "Reply", "Please select a message first.");
        return;
    }

    // We stored sender and receiver in the item in on_btnInbox_clicked()
    QString sender   = item->data(Qt::UserRole).toString().trimmed();
    QString receiver = item->data(Qt::UserRole + 1).toString().trimmed();

    // Figure out who the *other person* is
    QString other;
    if (sender == m_userName)
        other = receiver;
    else
        other = sender;

    if (other.isEmpty()) {
        QMessageBox::warning(this, "Reply", "Could not determine who to reply to.");
        return;
    }

    // Ask user for reply text
    bool ok = false;
    QString content = QInputDialog::getMultiLineText(
        this,
        "Reply",
        QString("Reply to %1:").arg(other),
        "",
        &ok
        );

    if (!ok || content.trimmed().isEmpty()) {
        // cancelled or empty
        return;
    }

    // Sender is the logged-in user
    QString senderName = m_userName.trimmed();
    if (senderName.isEmpty()) {
        QMessageBox::warning(this, "Reply", "No logged-in user name.");
        return;
    }

    // Open / get DB connection
    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        db = QSqlDatabase::addDatabase("QSQLITE");
        db.setDatabaseName("/Users/riyajuddin/Registration.db");

        if (!db.open()) {
            QMessageBox::warning(this,
                                 "Database Error",
                                 "Could not open database:\n" + db.lastError().text());
            return;
        }
    }

    // Insert reply into messages
    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO messages (sender, receiver, content, createdAt) "
        "VALUES (?, ?, ?, datetime('now'))"
        );
    query.addBindValue(senderName);
    query.addBindValue(other);
    query.addBindValue(content);

    if (!query.exec()) {
        QMessageBox::warning(this,
                             "Send Error",
                             "Could not send reply:\n" + query.lastError().text());
        return;
    }

    QMessageBox::information(this,
                             "Reply Sent",
                             QString("Your reply was sent to %1.").arg(other));

    // Refresh inbox so the new reply appears
    on_btnInbox_clicked();
}

