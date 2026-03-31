#include "nrx.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>

// TODO:
// 1) Добавить загрузку переменных адреса и порта из переменных среды

const int TIMEOUT = 10000;

Nrx::Nrx(QObject *parent) : QObject(parent)
{
    QFile settingsFile(":/settings.json");
    if (settingsFile.open(QIODevice::ReadOnly))
    {
        QJsonObject jobj = QJsonDocument::fromJson(settingsFile.readAll()).object();
        settingsFile.close();
        // TODO: Добавить загрузку адреса и порта из переменных среды
        tcpAddress = jobj["address"].toString();
        tcpPort = jobj["port"].toString();
    }
    else
    {
        qDebug() << "Файл \"settings.json\" не найден.";
        exit(EXIT_FAILURE);
    }
    sensor_port = 0;
}

void Nrx::connectInstrument()
{
    socket.connectToHost(tcpAddress, tcpPort.toInt());
    socket.waitForConnected(TIMEOUT);
}

QString Nrx::getAddress() const
{
    return tcpAddress;
}

QString Nrx::getPort() const
{
    return tcpPort;
}

QString Nrx::identification()
{
    QString request = "*IDN?\n";
    QString response;
    writeData(request);
    response = readData();
    QStringList ll = response.split(",");
    if (ll.size() == 4) {
        vendor =  ll[0];
        instrumentModel =  ll[1];
        instrumentSerial =  ll[2];
        instrumentFirmware =  ll[3].mid(0, ll[3].size() - 1);
    }
    else {
        vendor =  "---";
        instrumentModel =  "---";
        instrumentSerial =  "---";
        instrumentFirmware =  "---";
    }
    return response;
}

QString Nrx::sensors()
{
    QString request = "CATalog?\n";
    QString response;
    writeData(request);
    response = readData();
    if (response.size() != 0) {
        auto ll = response.split(":");
        auto size = ll[1].size();
        auto tire = ll[1].indexOf("-");
        sensorModel = ll[1].mid(0, ll[1].indexOf("-"));
        sensorSerial = ll[1].mid(ll[1].indexOf("-") + 1, 6).toLong();
        sensor_port = ll[0]=="\"1"?1:2;
    }
    else {
        sensorModel = "---";
        sensor_port = 0;
    }
    return response;
}

QString Nrx::measure()
{
    QString response;
    writeData(QString("READ%1?\n").arg(sensor_port));
    response = readData();
    return response;
}

QString Nrx::getUnit()
{
    QString response;
    writeData(QString("UNIT%1:POWer:VALue?\n").arg(sensor_port));
    response = readData();
    return response;
}

void Nrx::setUnit(const QString &units)
{
    writeData(QString("UNIT%1:POWer:VALue %2\n").arg(sensor_port).arg(units));
}

QString Nrx::getResolution()
{
    writeData(QString("CALCulate%1:RESolution?\n").arg(sensor_port));
    QString response = readData();
    return response;
}

QString Nrx::selftest()
{
    QString request = "*TST?\n";
    writeData(request);
    QString response = readData();
    return response;
}

void Nrx::reset()
{
    QString request = "SYSTem:PRESet\n";
    writeData(request);
}

QString Nrx::getCalculateType()
{
    writeData(QString("CALCulate%1:TYPE?\n").arg(sensor_port));
    QString response = readData();
    if (response.size() == 0)
        response = "---";
    else if (response == "CONT\n")
        response = "Непрерывное среднее";
    return response;
}

QString Nrx::getSystemMessages()
{
    writeData("SYSTem:SERRor:ALL?\n");
    QString response = readData();
    return response;
}

QString Nrx::getErrors()
{
    writeData("SYSTem:ERRor:ALL?\n");
    QString response = readData();
    return response;
}


QString Nrx::getVendor() const
{
    return vendor;
}

QString Nrx::getInstrumentModel() const
{
    return instrumentModel;
}

QString Nrx::getInstrumentSerial() const
{
    return instrumentSerial;
}

QString Nrx::getInstrumentFirmware() const
{
    return instrumentFirmware;
}

QString Nrx::getFreq()
{
    QString response;
    writeData(QString("SENSe%1:FREQuency:CW?\n").arg(sensor_port));
    response = readData();
    return response;
}

void Nrx::setFreq(const double freq)
{
    writeData(QString("SENSe%1:FREQuency:CW %2\n").arg(sensor_port).arg(freq));
}

QString Nrx::getOffsetState()
{
    writeData(QString("CALCulate%1:CORRection:OFFSet:STATe?\n").arg(sensor_port));
    QString response = readData();
    return response;
}

void Nrx::setOffsetState(const int state)
{
    writeData(QString("CALCulate%1:CORRection:OFFSet:STATe %2\n").arg(sensor_port).arg(state));
}

QString Nrx::getOffset()
{
    writeData(QString("CALCulate%1:CORRection:OFFSet?\n").arg(sensor_port));
    QString response = readData();
    return response;
}

void Nrx::setOffset(const double offset)
{
    writeData(QString("CALCulate%1:CORRection:OFFSet %2\n").arg(sensor_port).arg(offset));
}

QString Nrx::getSensorModel() const
{
    return sensorModel;
}

quint32 Nrx::getSensorSerial() const
{
    return sensorSerial;
}

int Nrx::getSensor_port() const
{
    return sensor_port;
}


void Nrx::writeData(const QString &request)
{
    if (socket.state() == QAbstractSocket::ConnectedState) {
        socket.write(request.toUtf8());
        socket.waitForBytesWritten(TIMEOUT);
    }
}

QString Nrx::readData()
{
    socket.waitForReadyRead(TIMEOUT);
    QByteArray reply;
    if (socket.state() == QAbstractSocket::ConnectedState)
        reply = socket.readAll();
    return reply;
}
