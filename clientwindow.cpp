#include "clientwindow.h"
#include "ui_clientwindow.h"
#include <QMessageBox>
#include <QDateTime>
#include <QScrollBar>

ClientWindow::ClientWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::ClientWindow)
    , tcpSocket(new QTcpSocket(this))
{
    ui->setupUi(this);

    // Setup UI connections
    connect(ui->connectButton, &QPushButton::clicked, this, &ClientWindow::connectToServer);
    connect(ui->disconnectButton, &QPushButton::clicked, this, &ClientWindow::disconnectFromServer);
    connect(ui->sendButton, &QPushButton::clicked, this, &ClientWindow::sendMessage);
    connect(ui->messageEdit, &QLineEdit::returnPressed, this, &ClientWindow::sendMessage);

    // Setup socket connections
    connect(tcpSocket, &QTcpSocket::readyRead, this, &ClientWindow::readyRead);
    connect(tcpSocket, &QTcpSocket::connected, this, &ClientWindow::connected);
    connect(tcpSocket, &QTcpSocket::disconnected, this, &ClientWindow::disconnected);
    connect(tcpSocket, &QTcpSocket::errorOccurred, this, &ClientWindow::errorOccurred);

    // Initial state
    updateConnectionStatus(false);

    // Set default values
    ui->serverEdit->setText("127.0.0.1");
    ui->portEdit->setText("8080");
    clientName = "Mahmoud Ayman";
    ui->nameEdit->setText(clientName);

    logMessage("Client ready. Click 'Connect' to join server.");
}

ClientWindow::~ClientWindow()
{
    delete ui;
}

void ClientWindow::connectToServer()
{
    if (tcpSocket->state() == QAbstractSocket::ConnectedState) {
        return;
    }

    QString server = ui->serverEdit->text();
    quint16 port = ui->portEdit->text().toUShort();
    clientName = ui->nameEdit->text().trimmed();

    if (clientName.isEmpty()) {
        clientName = "Anonymous";
        ui->nameEdit->setText(clientName);
    }

    logMessage("Connecting to " + server + ":" + QString::number(port) + "...");
    tcpSocket->connectToHost(server, port);
}

void ClientWindow::disconnectFromServer()
{
    if (tcpSocket->state() == QAbstractSocket::ConnectedState) {
        tcpSocket->disconnectFromHost();
    }
}

void ClientWindow::sendMessage()
{
    if (tcpSocket->state() != QAbstractSocket::ConnectedState) {
        QMessageBox::warning(this, "Warning", "Not connected to server!");
        return;
    }

    QString message = ui->messageEdit->text().trimmed();
    if (message.isEmpty()) return;

    // Send message with username
    QString fullMessage = "[" + clientName + "] " + message;
    tcpSocket->write(fullMessage.toUtf8());

    // Show in chat
    logMessage("You: " + message);
    ui->messageEdit->clear();
}

void ClientWindow::readyRead()
{
    QByteArray data = tcpSocket->readAll();
    QString message = QString::fromUtf8(data).trimmed();

    if (!message.isEmpty()) {
        logMessage(message);
    }
}

void ClientWindow::connected()
{
    logMessage("Connected to server!");
    updateConnectionStatus(true);

    // Send join notification
    tcpSocket->write(("[" + clientName + "] joined the chat").toUtf8());
}

void ClientWindow::disconnected()
{
    logMessage("Disconnected from server.");
    updateConnectionStatus(false);
}

void ClientWindow::errorOccurred(QAbstractSocket::SocketError error)
{
    QString errorMsg;

    if (error == QAbstractSocket::ConnectionRefusedError) {
        errorMsg = "Connection refused! Server may not be running.";
    } else if (error == QAbstractSocket::HostNotFoundError) {
        errorMsg = "Host not found! Check server address.";
    } else if (error == QAbstractSocket::SocketTimeoutError) {
        errorMsg = "Connection timeout!";
    } else {
        errorMsg = "Error: " + tcpSocket->errorString();
    }

    logMessage(errorMsg);
    updateConnectionStatus(false);
}

void ClientWindow::updateConnectionStatus(bool connected)
{
    ui->connectButton->setEnabled(!connected);
    ui->disconnectButton->setEnabled(connected);
    ui->sendButton->setEnabled(connected);
    ui->messageEdit->setEnabled(connected);

    ui->serverEdit->setEnabled(!connected);
    ui->portEdit->setEnabled(!connected);
    ui->nameEdit->setEnabled(!connected);

    if (connected) {
        ui->statusLabel->setText("Connected");
        ui->statusLabel->setStyleSheet("color: green; font-weight: bold;");
    } else {
        ui->statusLabel->setText("Disconnected");
        ui->statusLabel->setStyleSheet("color: red; font-weight: bold;");
    }
}

void ClientWindow::logMessage(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString logEntry = "[" + timestamp + "] " + message;

    ui->chatText->append(logEntry);

    // Auto-scroll
    QScrollBar *scrollbar = ui->chatText->verticalScrollBar();
    scrollbar->setValue(scrollbar->maximum());
}
