/// Имитатор прибора Rohde&Scharz NRX
/// Поддерживает команды:
/// *IDN?
/// MEASure?
/// CATalog?
/// READ1?
/// UNIT1:POWer:VALue?
/// *TST?
/// SYSTem:PRESet
/// CALCulate1:TYPE?
/// SYSTem:SERRor:ALL?
/// SYSTem:ERRor:ALL?
/// SENSe1:FREQuency:CW?
/// CALCulate1:CORRection:OFFSet:STATe?
/// CALCulate1:CORRection:OFFSet?
///


#ifndef SERVERFORM_H
#define SERVERFORM_H

#include <QWidget>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTcpServer>
#include <QTcpSocket>

namespace Ui {
class ServerForm;
}

class ServerForm : public QWidget
{
    Q_OBJECT
private:
    QTcpServer *tcpServer;
    QTcpSocket *st;

public:
    explicit ServerForm(QWidget *parent = nullptr);
    ~ServerForm();

public slots:
    void slotConnected();
    void slotRead();

private:
    Ui::ServerForm *ui;
};

#endif // SERVERFORM_H
