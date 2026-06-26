#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_QModBusApp.h"

class QModBusApp : public QMainWindow
{
    Q_OBJECT

public:
    QModBusApp(QWidget *parent = nullptr);
    ~QModBusApp();


    public slots:
        void on_pushButton_Start_clicked(bool clicked);
		void on_pushButton_Stop_clicked(bool clicked);

private:
    Ui::QModBusAppClass ui;
};

