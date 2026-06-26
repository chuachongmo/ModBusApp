#include "QModBusApp.h"
#include "ModBusDataTransportMgr.h"

extern ModBusDataTransportMgr* theModBusDataTransportMgr;

QModBusApp::QModBusApp(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
    connect(ui._pushButton_Start, &QPushButton::clicked, this, &QModBusApp::on_pushButton_Start_clicked);
	connect(ui._pushButton_Stop, &QPushButton::clicked, this, &QModBusApp::on_pushButton_Stop_clicked);
}

QModBusApp::~QModBusApp()
{}



void QModBusApp::on_pushButton_Start_clicked(bool clicked)
{
    theModBusDataTransportMgr->resume();
}

void QModBusApp::on_pushButton_Stop_clicked(bool clicked)
{
    theModBusDataTransportMgr->pause();
}

