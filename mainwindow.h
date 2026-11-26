#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QTcpSocket>
#include <qcustomplot.h>
#include <QTimer>

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
    QTcpSocket socket;
    void separar_bytes(uint16_t data16, uint8_t &byte_alto, uint8_t &byte_bajo);
    uint16_t CRC(uint8_t *data, uint16_t len);
    uint16_t bitunion(uint8_t bit1, uint8_t bit2);

public slots:
    void Conectar();
    void SolicitarRegistros();
    void CrearGrafico();
    void Timer();
    void ActualizarGrafico();
    void LimpiarGrafico();



private:
    QTimer *timerVariador;
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
