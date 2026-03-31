#include "serverform.h"
#include "ui_serverform.h"
#include <QMessageBox>
#include <QTime>
#include <QDir>

ServerForm::ServerForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ServerForm)
{
    ui->setupUi(this);
    tcpServer = new QTcpServer(this);
    if (!tcpServer->listen(QHostAddress::Any, 5025))
    {
        qDebug() << "Server Error: " << "Unable to start the server: " << tcpServer->errorString();
        exit(EXIT_FAILURE);
    }
    connect(tcpServer, SIGNAL(newConnection()), this, SLOT(slotConnected()));
}

ServerForm::~ServerForm()
{
    delete ui;
}

void ServerForm::slotConnected()
{
    qDebug() << "Server: connected";
    st = tcpServer->nextPendingConnection();
    connect(st, &QTcpSocket::disconnected, [&](){qDebug() << "disconnected";});
    connect(st, SIGNAL(disconnected()), st, SLOT(deleteLater()));
    connect(st, &QTcpSocket::readyRead, this, &ServerForm::slotRead);
}

void ServerForm::slotRead()
{
    QByteArray input = st->readAll();
    qDebug() << "Recieved:\t" << input;
    ui->text_PTE->appendPlainText("Recieved:\t" + input);
    QByteArray output;
    if (input == "*IDN?\n")
        output = "Rohde&Schwarz,NRX,1424.7005k02/100755,02.00.181011801";
    else if (input == "MEASure?\n")
        output = "-7.730862E+01\n"; // -77.31 dBm
    else if (input == "CATalog?\n")
        output = "\"1:NRP18S-103444\"\n";
    else if (input == "READ1?\n")
        output = "-7.087795E+01\n";
    else if (input == "UNIT1:POWer:VALue?\n")
        output = "DBM\n";
    else if (input == "CALCulate1:RESolution?\n")
        output = "OOOI\n";
    else if (input == "*TST?\n")
        output = "0\n";
    else if (input == "SYSTem:PRESet\n")
        output = "0\n";
    else if (input == "CALCulate1:TYPE?\n")
        output = "CONT\n";
    else if (input == "SYSTem:SERRor:ALL?\n")
        output = "0,\"No error\"\n";
    else if (input == "SYSTem:ERRor:ALL?\n")
        output = "0,\"No error\"\n";

    else if (input == "SENSe1:FREQuency:CW?\n")
        output = "5.000000E+07\n";                  // 50 МГц
    else if (input == "CALCulate1:CORRection:OFFSet:STATe?\n")
        output = "1\n";                             // ON
    else if (input == "CALCulate1:CORRection:OFFSet?\n")
        output = "1.000000E+01\n";                  // 10 dBm

    if (output.size()) {
        st->write(output);
        qDebug() << "Sent:\t" << output;
        ui->text_PTE->appendPlainText("Sent:\t" + output);
    }
}
