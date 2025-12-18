#ifndef CLIENTWINDOW_H
#define CLIENTWINDOW_H

#include <QMainWindow>
#include <QTcpSocket>

namespace Ui {
class ClientWindow;
}

class ClientWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit ClientWindow(QWidget *parent = nullptr);
    ~ClientWindow();

private slots:
    void connectToServer();
    void disconnectFromServer();
    void sendMessage();
    void readyRead();
    void connected();
    void disconnected();
    void errorOccurred(QAbstractSocket::SocketError error);

private:
    Ui::ClientWindow *ui;
    QTcpSocket *tcpSocket;
    QString clientName;

    void updateConnectionStatus(bool connected);
    void logMessage(const QString &message);
};

#endif
