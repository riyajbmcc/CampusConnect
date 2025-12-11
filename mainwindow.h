#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(const QString &userName, QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void on_btnNewPost_clicked();

    void on_btnHome_clicked();

    void on_btnNotifications_clicked();

    void on_btnInbox_clicked();

    void on_btnDeletePost_clicked();

    void on_btnMessageAuthor_clicked();

    void on_listWidgetPosts_itemSelectionChanged();

    void on_btnReply_clicked();

private:
    Ui::MainWindow *ui;
    QString m_userName;
    void loadPosts();
    void loadInbox();
    void loadNotifications();
};
#endif // MAINWINDOW_H
