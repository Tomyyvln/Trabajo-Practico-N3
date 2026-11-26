#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTcpSocket>
#include <QDebug>
#include <ctime>
#include <QDateTime>
#include <QMessageBox>

void MainWindow::separar_bytes(uint16_t data16, uint8_t &byte_alto, uint8_t &byte_bajo) {
    byte_alto = (data16 >> 8) & 0xFF;
    byte_bajo = data16 & 0xFF;
}

uint16_t MainWindow::bitunion(uint8_t bit1, uint8_t bit2){
    uint16_t bit3;
    bit3 = ((uint16_t)bit1 << 8) | bit2;
    return bit3;

}

uint16_t MainWindow::CRC(uint8_t *data, uint16_t len) {
    uint16_t i, j, temp_bit, temp_int, crc;
    crc = 0xFFFF;
    for (i = 0; i < len; i++) {
        temp_int = *data++;
        crc ^= temp_int;
        for (j = 0; j < 8; j++) {
            temp_bit = crc & 0x0001;
            crc >>= 1;
            if (temp_bit != 0)
                crc ^= 0xA001;
        }
    }
    return crc;
}


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    timerVariador = new QTimer(this);
    ui->setupUi(this);

    ui->Comando->setEnabled(false);
    ui->AddressDeInicio->setEnabled(false);
    ui->CantRegistros->setEnabled(false);
    ui->PuntosGrafica->setEnabled(false);
    QSharedPointer<QCPAxisTickerDateTime> tickerTiempo(new QCPAxisTickerDateTime);
    tickerTiempo->setDateTimeFormat("hh:mm:ss");
    ui->Grafica->xAxis->setTicker(tickerTiempo);
    ui->Grafica->xAxis->setTickLabelRotation(15);
    ui->TiempoSolicitud->clear();
    ui->TiempoSolicitud->addItem("2S", 2000);
    ui->TiempoSolicitud->addItem("1S", 1000);
    ui->TiempoSolicitud->addItem("0.5S", 500);
    ui->TiempoSolicitud->addItem("0.1S", 100);
    ui->TiempoSolicitud->addItem("Manual", 0);
    ui->TiempoSolicitud->setCurrentIndex(4);
    ui->SolicitudManual->setDisabled(true);
    ui->Replot->setDisabled(true);
    ui->LimpiarGrafico->setDisabled(true);
    connect(ui->Conectar, &QPushButton::clicked, this, &MainWindow::Conectar);
    connect(ui->CantRegistros,&QLineEdit::editingFinished, this, &MainWindow::CrearGrafico);
    connect(timerVariador, &QTimer::timeout ,this, &MainWindow::SolicitarRegistros);
    connect(ui->SolicitudManual, &QPushButton::clicked,this, &MainWindow::SolicitarRegistros);
    connect(ui->TiempoSolicitud, &QComboBox::currentIndexChanged, this, &MainWindow::Timer);
    connect(ui->Replot, &QPushButton::clicked, this, &MainWindow::ActualizarGrafico);
    connect(ui->LimpiarGrafico, &QPushButton::clicked, this, &MainWindow::LimpiarGrafico);
}

void MainWindow::Timer(){
    int milisegundos = ui->TiempoSolicitud->currentData().toInt();

    if (milisegundos > 0) {
        // --- MODO AUTOMÁTICO ---
        timerVariador->setInterval(milisegundos);

        if (!timerVariador->isActive()) {
            timerVariador->start();
        }

        ui->SolicitudManual->setEnabled(false);

    } else {
        timerVariador->stop();
        ui->SolicitudManual->setEnabled(true);
    }
}


void MainWindow::Conectar(){
    QString IP = ui->Address->text().trimmed();
    QString PuertoStr = ui->Puerto->text().trimmed();

    quint16 Puerto = PuertoStr.toUShort();

    socket.connectToHost(IP, Puerto);


    if(socket.waitForConnected(5000)){

        ui->Conectar->setStyleSheet("background-color: green; color: white;");
        ui->Replot->setEnabled(true);
        ui->LimpiarGrafico->setEnabled(true);

    } else {
        ui->Conectar->setStyleSheet("background-color: red; color: white;");

        qDebug() << "Hubo un error en la conexion y se aborto el enlace:" << socket.errorString();
    }
    ui->Comando->setEnabled(true);
    ui->AddressDeInicio->setEnabled(true);
    ui->CantRegistros->setEnabled(true);
    ui->PuntosGrafica->setEnabled(true);
    ui->SolicitudManual->setDisabled(false);
}

void MainWindow::CrearGrafico(){
    // bloque que crea los graficos dependiendo la cantidad de registros solicitados

    int cantidadRegistros = ui->CantRegistros->text().toInt();
    ui->Grafica->clearGraphs();
    QList<QColor> colores = {Qt::red, Qt::blue, Qt::green, Qt::darkYellow, Qt::magenta, Qt::cyan};
    for (int i = 0; i < cantidadRegistros; i++) {
        ui->Grafica->addGraph();
        QColor colorActual = colores[i % colores.size()];
        ui->Grafica->graph(i)->setPen(QPen(colorActual, 2));

        // Nombra cada línea automáticamente (Ej: "Registro 1", "Registro 2")
        ui->Grafica->graph(i)->setName(QString("Registro %1").arg(i + 1));
    }
}
void MainWindow::SolicitarRegistros(){

    if(socket.state() != QAbstractSocket::ConnectedState){
        qDebug() << "No se puede solicitar los registros ya que no hay una conexion establecida";
        return;

    }
    int base=10;
    bool okId, okInicio, okCant;

    uint8_t slaveId  = ui->Comando->text().toUShort(&okId, base);
    uint16_t regInicio = ui->AddressDeInicio->text().toUShort(&okInicio, base);
    uint16_t cantReg   = ui->CantRegistros->text().toUShort(&okCant, base);

    if (okId==false || okInicio==false || okCant==false){
        qDebug()<<"los valores ingresados estan en formato erroneo, vuelva a ingresarlos";
            return;
    }

    uint8_t trama[8];
    uint8_t byteAlto, byteBajo;

    trama[0]=slaveId;
    trama[1]=0x03;
    separar_bytes(regInicio, byteAlto,byteBajo);
    trama[2]=byteAlto;
    trama[3]=byteBajo;
    separar_bytes(cantReg,byteAlto,byteBajo);
    trama[4]=byteAlto;
    trama[5]=byteBajo;
    uint16_t CalculoCRC;
    CalculoCRC = CRC(trama, 6);
    separar_bytes(CalculoCRC,byteAlto,byteBajo);
    trama[6]=byteBajo;
    trama[7]=byteAlto;

    QByteArray tramaQt(reinterpret_cast<const char*>(trama), 8);

    qDebug() << "Trama generada (Hex):" << tramaQt.toHex(' ');


    if (socket.state() == QAbstractSocket::ConnectedState) {
        socket.write(tramaQt);

        if (socket.waitForReadyRead(5000)) {
            QByteArray respuesta = socket.readAll();
            qDebug() << "Respuesta recibida (Hex):" << respuesta.toHex(' ');
            double tiempoActual = QDateTime::currentDateTime().toMSecsSinceEpoch() / 1000.0;
            if (respuesta.size() >= 3) {
                uint8_t bytesDeDatos = static_cast<uint8_t>(respuesta[2]);
                int tamanoEsperado = 3 + bytesDeDatos + 2;

                if (respuesta.size() >= tamanoEsperado) {
                    QString textoResultados = "";

                    if (ui->Grafica->graphCount() != (bytesDeDatos / 2)) {
                        CrearGrafico();
                    }
                        if(respuesta[1] == 0x03){
                            for (int i = 0; i < bytesDeDatos; i += 2) {
                                uint8_t alto = static_cast<uint8_t>(respuesta[3 + i]);
                                uint8_t bajo = static_cast<uint8_t>(respuesta[4 + i]);
                                uint16_t valorRegistro = bitunion(alto, bajo);

                                int numRegistro = regInicio + (i / 2);

                                qDebug() << "Registro" << QString::number(numRegistro, 16).toUpper()
                                         << "=" << valorRegistro;
                                int indiceGrafico = i / 2;

                                if (indiceGrafico < ui->Grafica->graphCount()) {
                                    double valorY = static_cast<double>(valorRegistro);

                                    ui->Grafica->graph(indiceGrafico)->addData(tiempoActual, valorY);
                                    ui->Grafica->graph(indiceGrafico)->data()->removeBefore(tiempoActual - 15);
                                    ui->Grafica->graph(indiceGrafico)->rescaleValueAxis(true);
                                    // Hacer scroll a los últimos 10 segundos
                                    ui->Grafica->xAxis->setRange(tiempoActual, 10, Qt::AlignRight);
                                    // Dibujar los cambios
                                    ui->Grafica->replot();
                                }


                            }
                        }
                         //ui->debug->setText(textoResultados);
                    }
                }
        } else {
            QMessageBox::warning(this, "Timeout", "El variador no respondió a tiempo.");
        }
    } else {
        QMessageBox::warning(this, "Sin conexión", "El socket no está conectado al variador/simulador.");
    }


}
void MainWindow::ActualizarGrafico()
{
    ui->Grafica->rescaleAxes();
    ui->Grafica->replot();
}

void MainWindow::LimpiarGrafico()
{
    ui->Grafica->clearGraphs();
    ui->Grafica->replot();
}
MainWindow::~MainWindow()
{
    delete ui;
}