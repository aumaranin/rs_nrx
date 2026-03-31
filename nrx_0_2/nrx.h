#ifndef NRX_H
#define NRX_H

#include <QObject>
#include <QTcpSocket>

class Nrx : public QObject
{
    Q_OBJECT
private:
    QTcpSocket socket;
    QString tcpAddress, tcpPort;
    int sensor_port;
    QString vendor, instrumentModel, instrumentSerial, instrumentFirmware;
    QString sensorModel;
    quint32 sensorSerial;
public:
    explicit Nrx(QObject *parent = nullptr);
    void connectInstrument();
    ///
    /// \brief Запрос *IDN? Возвращает необработанную строку идентификации. Заполняет поля vendor, instrumentModel, instrumentSerial, instrumentFirmware.
    /// \return Строка идентификации из прибора.
    ///
    QString identification();
    ///
    /// \brief Запрос CATalog? к прибору, заполнение полей sensorModel, sensorSerial, sensor_port. Возврат необработанной строки.
    /// \return Необработанная строка с обнаруженными сенсорами.
    ///
    QString sensors();
    ///
    /// \brief Выполнение единичного измерения.
    /// \return Возвращает строку с double-значение измерения.
    ///
    QString measure();
    QString getUnit();
    void setUnit(const QString& units);
    QString getResolution();
    QString selftest();
    void reset();
    QString getCalculateType();
    QString getSystemMessages();
    QString getErrors();
    QString getAddress() const;
    QString getPort() const;
    QString getVendor() const;
    QString getInstrumentModel() const;
    QString getInstrumentSerial() const;
    QString getInstrumentFirmware() const;
    QString getFreq();
    void setFreq(const double freq);
    QString getOffsetState();
    void setOffsetState(const int state);
    QString getOffset();
    void setOffset(const double offset);

    QString getSensorModel() const;
    quint32 getSensorSerial() const;
    int getSensor_port() const;

private:
    void writeData(const QString& request);
    QString readData();

signals:

public slots:
};

#endif // NRX_H
