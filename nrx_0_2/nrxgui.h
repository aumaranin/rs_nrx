#ifndef NRXGUI_H
#define NRXGUI_H

#include <QMainWindow>
#include <nrx.h>
#include <infogui.h>
#include <QTimer>
#include <logform.h>

namespace Ui {
class NrxGui;
}

class NrxGui : public QMainWindow
{
    Q_OBJECT
    Nrx instrument;
    InfoGui infoGui;
    LogForm logForm;
//    int sensor_port;
    QTimer timer;
    void measure();
public:
    explicit NrxGui(QWidget *parent = nullptr);
    ~NrxGui();

private slots:
    void on_singleMesurement_BTN_clicked();

    void on_selfTest_BTN_clicked();

    void on_sensorRefresh_BTN_clicked();

    void on_continuousMes_BTN_clicked();

    void on_reset_BTN_clicked();

    void on_applySettings_BTN_clicked();

private:
    Ui::NrxGui *ui;

protected:
    void closeEvent(QCloseEvent *) {exit(EXIT_SUCCESS);}
};

#endif // NRXGUI_H
