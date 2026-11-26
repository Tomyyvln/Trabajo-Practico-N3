/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>
#include "qcustomplot.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QCustomPlot *Grafica;
    QFrame *line;
    QLabel *label;
    QLineEdit *Address;
    QLabel *label_2;
    QLineEdit *Puerto;
    QPushButton *Conectar;
    QLabel *label_3;
    QLineEdit *Comando;
    QLabel *label_4;
    QLineEdit *AddressDeInicio;
    QLineEdit *CantRegistros;
    QLabel *label_5;
    QFrame *line_2;
    QComboBox *TiempoSolicitud;
    QLabel *label_6;
    QPushButton *SolicitudManual;
    QFrame *line_3;
    QLabel *label_7;
    QLabel *label_8;
    QLineEdit *PuntosGrafica;
    QPushButton *Replot;
    QPushButton *LimpiarGrafico;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(844, 632);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        Grafica = new QCustomPlot(centralwidget);
        Grafica->setObjectName("Grafica");
        Grafica->setGeometry(QRect(0, 0, 851, 421));
        line = new QFrame(centralwidget);
        line->setObjectName("line");
        line->setGeometry(QRect(230, 420, 20, 161));
        line->setFrameShape(QFrame::Shape::VLine);
        line->setFrameShadow(QFrame::Shadow::Sunken);
        label = new QLabel(centralwidget);
        label->setObjectName("label");
        label->setGeometry(QRect(10, 510, 49, 16));
        Address = new QLineEdit(centralwidget);
        Address->setObjectName("Address");
        Address->setGeometry(QRect(10, 530, 211, 22));
        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(10, 430, 49, 16));
        Puerto = new QLineEdit(centralwidget);
        Puerto->setObjectName("Puerto");
        Puerto->setGeometry(QRect(10, 450, 131, 22));
        Conectar = new QPushButton(centralwidget);
        Conectar->setObjectName("Conectar");
        Conectar->setGeometry(QRect(150, 440, 75, 71));
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(250, 430, 111, 16));
        Comando = new QLineEdit(centralwidget);
        Comando->setObjectName("Comando");
        Comando->setGeometry(QRect(250, 450, 161, 22));
        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(250, 480, 111, 16));
        AddressDeInicio = new QLineEdit(centralwidget);
        AddressDeInicio->setObjectName("AddressDeInicio");
        AddressDeInicio->setGeometry(QRect(250, 500, 161, 22));
        CantRegistros = new QLineEdit(centralwidget);
        CantRegistros->setObjectName("CantRegistros");
        CantRegistros->setGeometry(QRect(250, 550, 161, 22));
        label_5 = new QLabel(centralwidget);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(250, 530, 131, 16));
        line_2 = new QFrame(centralwidget);
        line_2->setObjectName("line_2");
        line_2->setGeometry(QRect(420, 420, 20, 161));
        line_2->setFrameShape(QFrame::Shape::VLine);
        line_2->setFrameShadow(QFrame::Shadow::Sunken);
        TiempoSolicitud = new QComboBox(centralwidget);
        TiempoSolicitud->addItem(QString());
        TiempoSolicitud->addItem(QString());
        TiempoSolicitud->addItem(QString());
        TiempoSolicitud->addItem(QString());
        TiempoSolicitud->addItem(QString());
        TiempoSolicitud->setObjectName("TiempoSolicitud");
        TiempoSolicitud->setGeometry(QRect(450, 450, 131, 22));
        TiempoSolicitud->setDuplicatesEnabled(false);
        label_6 = new QLabel(centralwidget);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(450, 430, 121, 16));
        SolicitudManual = new QPushButton(centralwidget);
        SolicitudManual->setObjectName("SolicitudManual");
        SolicitudManual->setGeometry(QRect(450, 490, 131, 91));
        line_3 = new QFrame(centralwidget);
        line_3->setObjectName("line_3");
        line_3->setGeometry(QRect(600, 420, 20, 161));
        line_3->setFrameShape(QFrame::Shape::VLine);
        line_3->setFrameShadow(QFrame::Shadow::Sunken);
        label_7 = new QLabel(centralwidget);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(620, 430, 171, 16));
        label_8 = new QLabel(centralwidget);
        label_8->setObjectName("label_8");
        label_8->setGeometry(QRect(620, 460, 101, 16));
        PuntosGrafica = new QLineEdit(centralwidget);
        PuntosGrafica->setObjectName("PuntosGrafica");
        PuntosGrafica->setGeometry(QRect(620, 480, 211, 22));
        Replot = new QPushButton(centralwidget);
        Replot->setObjectName("Replot");
        Replot->setGeometry(QRect(620, 510, 101, 71));
        LimpiarGrafico = new QPushButton(centralwidget);
        LimpiarGrafico->setObjectName("LimpiarGrafico");
        LimpiarGrafico->setGeometry(QRect(734, 510, 101, 71));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 844, 22));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Address", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Port", nullptr));
        Conectar->setText(QCoreApplication::translate("MainWindow", "Conectar", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "Address del variador", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "Address de inicio", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "Cantidad de Registros", nullptr));
        TiempoSolicitud->setItemText(0, QCoreApplication::translate("MainWindow", "2s", nullptr));
        TiempoSolicitud->setItemText(1, QCoreApplication::translate("MainWindow", "1s", nullptr));
        TiempoSolicitud->setItemText(2, QCoreApplication::translate("MainWindow", "0.5s", nullptr));
        TiempoSolicitud->setItemText(3, QCoreApplication::translate("MainWindow", "0.1s", nullptr));
        TiempoSolicitud->setItemText(4, QCoreApplication::translate("MainWindow", "Manual", nullptr));

        TiempoSolicitud->setCurrentText(QCoreApplication::translate("MainWindow", "2s", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "Lectura de Datos", nullptr));
        SolicitudManual->setText(QCoreApplication::translate("MainWindow", "Manual", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "Configuracion del Grafico", nullptr));
        label_8->setText(QCoreApplication::translate("MainWindow", "Puntos de grafica", nullptr));
        Replot->setText(QCoreApplication::translate("MainWindow", "Actualizar", nullptr));
        LimpiarGrafico->setText(QCoreApplication::translate("MainWindow", "Limpiar Grafico", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
