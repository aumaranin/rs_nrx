#include "nrxgui.h"
#include "ui_nrxgui.h"
#include <QMessageBox>
#include <QJsonObject>
#include <QJsonDocument>
//#include <cstdlib>

NrxGui::NrxGui(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::NrxGui)
{
    ui->setupUi(this);
    connect(ui->info_BTN, SIGNAL(triggered()), &infoGui, SLOT(show()));
    connect(ui->log_BTN, SIGNAL(triggered()), &logForm, SLOT(show()));
    connect(&timer, &QTimer::timeout, [&](){
        measure();
    });
    connect(ui->changeSensor_BTN, &QPushButton::clicked, [&](){
        ui->sensorRefresh_BTN->setStyleSheet("background-color:#FFFF00");
        QMessageBox::warning(nullptr, "Указание оператору", "1) Перенастройте датчик устройства вручную:\n  - На лицевой панели нажмите кнопку System.\n  - Используя курсорные клавиши, выберите кнопку Sensor Manager. Нажмите кнопку Ввод.\n  - В окне Active Sensors выберите первый сенсор, указав курсором на его тип, и на лицевой панели нажмите кнопку Ввод.\n  - Выберите неактивный датчик, у которого в поле Port указано \"-\", нажмите Ввод. Нажмите кнопку Esc 2 раза.\n\n2) Проведите сброс параметров (Preset), установку нуля (Zero). \n\n3) В управляющей программе нажмите кнопку \"Обновить датчик\".");
    });
}

NrxGui::~NrxGui()
{
    delete ui;
}

void NrxGui::on_singleMesurement_BTN_clicked()
{
    ui->selfTest_BTN->setStyleSheet("");
    logForm.addMessage(QString("Нажата кнопка \"%1\".").arg(ui->singleMesurement_BTN->text()));
    measure();
}

void NrxGui::on_selfTest_BTN_clicked()
{
    logForm.addMessage(QString("Нажата кнопка \"%1\".").arg(ui->selfTest_BTN->text()));
    auto response = instrument.selftest();
    if (response == "0\n") {
        logForm.addMessage("Самоконтроль датчиков: успешно завершен.");
        ui->selfTest_BTN->setStyleSheet("background-color:#00FF00;");
    }
    else {
        logForm.addMessage(QString("Самоконтроль датчиков:\n%1.").arg(response));
        ui->selfTest_BTN->setStyleSheet("background-color:#FF0000;");
    }
    QString systemMessages = instrument.getSystemMessages();
    logForm.addMessage(QString("Системные сообщения:\n%1").arg(systemMessages));
    QString errors = instrument.getErrors();
    logForm.addMessage(QString("Ошибки:\n%1").arg(errors));
}

void NrxGui::measure()
{
    auto response = instrument.measure();
    if (response.size()) {
        if (ui->measUnit_CB->currentText() == "дБм")
            ui->statusValue_v_L->setText(QString::number(response.toDouble(), 'f', ui->measRes_CB->currentIndex()) + " " + ui->measUnit_CB->currentText());
        else if (ui->measUnit_CB->currentText() == "Вт") {
            double value = abs(response.toDouble());
            if (value > 1)
                ui->statusValue_v_L->setText(QString::number(response.toDouble(), 'f', ui->measRes_CB->currentIndex()) + " " + ui->measUnit_CB->currentText());
            else if ((value < 1) && (value > 0.001))
                ui->statusValue_v_L->setText(QString::number(response.toDouble() * 1000, 'f', ui->measRes_CB->currentIndex()) + " " + "мВт");
            else if ((value < 0.001) && (value > 0.000001))
                ui->statusValue_v_L->setText(QString::number(response.toDouble() * 1000000, 'f', ui->measRes_CB->currentIndex()) + " " + "мкВт");
            else if (value < 0.000001)
                ui->statusValue_v_L->setText(QString::number(response.toDouble() * 1000000000, 'f', ui->measRes_CB->currentIndex()) + " " + "нВт");
        }
    }
}

void NrxGui::on_sensorRefresh_BTN_clicked()
{
    logForm.addMessage(QString("Нажата кнопка \"%1\".").arg(ui->sensorRefresh_BTN->text()));
    ui->sensorRefresh_BTN->setStyleSheet("");
    instrument.connectInstrument();
    auto idn = instrument.identification();
    if (idn.size()) {
        logForm.addMessage(QString("Инструмент обнаружен: %1.").arg(idn.mid(0,idn.size()-1)));
        infoGui.setVendor(instrument.getVendor());
        infoGui.setModel(instrument.getInstrumentModel());
        infoGui.setSerial(instrument.getInstrumentSerial());
        infoGui.setFirmware(instrument.getInstrumentFirmware());
        infoGui.setAddress(instrument.getAddress());
        auto sensors = instrument.sensors();
        if (sensors.size()) {
            logForm.addMessage(QString("Подключен датчик %1: %2-%3.").arg(instrument.getSensor_port() == 1?"A":"B").arg(instrument.getSensorModel()).arg(instrument.getSensorSerial()));
            ui->sensorName_v_L->setText(instrument.getSensorModel() + " - " + QString::number(instrument.getSensorSerial()));
            ui->sensorPort_v_L->setText(instrument.getSensor_port() == 0 ? "---" : (instrument.getSensor_port() == 1 ? "A" : "B"));
            ui->sensorMode_v_L->setText(instrument.getCalculateType());
            QString units = instrument.getUnit();
            if (units == "DBM\n")
                ui->measUnit_CB->setCurrentText("дБм");
            else if (units == "W\n")
                ui->measUnit_CB->setCurrentText("Вт");
            else
                qDebug() << "Недоступные единицы измерения.";
            ui->measRes_CB->setCurrentIndex(instrument.getResolution().size() - 2);
            ui->measFreq_DSB->setValue(instrument.getFreq().toDouble());
            bool state = instrument.getOffsetState() == "1\n" ? true : false;
            ui->measOffsetState_CEB->setChecked(state);
            ui->measOffset_DSB->setValue(state ? instrument.getOffset().toDouble() : 0);
        } else {
            logForm.addMessage("Датчик не обнаружен.");
            ui->sensorPort_v_L->setText("---");
            ui->sensorName_v_L->setText("---");
            ui->sensorMode_v_L->setText("---");
            ui->statusValue_v_L->setText("---");
        }
    }
    else {
        logForm.addMessage(QString("Инструмент по адресу %1 не обнаружен.").arg(instrument.getAddress()));
        infoGui.setVendor("---");
        infoGui.setModel("---");
        infoGui.setSerial("---");
        infoGui.setFirmware("---");
        infoGui.setAddress(instrument.getAddress());
        ui->sensorPort_v_L->setText("---");
        ui->sensorName_v_L->setText("---");
        ui->sensorMode_v_L->setText("---");
        ui->statusValue_v_L->setText("---");
    }
}

void NrxGui::on_continuousMes_BTN_clicked()
{
    ui->selfTest_BTN->setStyleSheet("");
    static bool state = true;
    if (state) {
        logForm.addMessage(QString("Включен режим \"%1\".").arg(ui->continuousMes_BTN->text()));
        on_singleMesurement_BTN_clicked();
        ui->continuousMes_BTN->setStyleSheet("background-color:#00FF00;");
        timer.start(1000);
    } else {
        logForm.addMessage(QString("Выключен режим \"%1\".").arg(ui->continuousMes_BTN->text()));
        ui->continuousMes_BTN->setStyleSheet("");
        timer.stop();
    }
    state = !state;
}

void NrxGui::on_reset_BTN_clicked()
{
    ui->selfTest_BTN->setStyleSheet("");
    logForm.addMessage(QString("Нажата кнопка \"%1\".").arg(ui->reset_BTN->text()));
    instrument.reset();
    on_sensorRefresh_BTN_clicked();
}

void NrxGui::on_applySettings_BTN_clicked()
{
    logForm.addMessage(QString("Единицы измерения: %1.").arg(ui->measUnit_CB->currentText()));
    instrument.setUnit(ui->measUnit_CB->currentText() == "дБм" ? "DBM" : "W");
    logForm.addMessage(QString("Частота несущей: %1.").arg(ui->measFreq_DSB->text()));
    instrument.setFreq(ui->measFreq_DSB->value());
    logForm.addMessage(QString("Смещение состояние: %1.").arg(ui->measOffsetState_CEB->isChecked() ? "включено" : "выключено"));
    instrument.setOffsetState(ui->measOffsetState_CEB->isChecked() ? 1 : 0);
    logForm.addMessage(QString("Смещение значение: %1.").arg(ui->measOffset_DSB->value()));
    instrument.setOffset(ui->measOffset_DSB->value());
}
