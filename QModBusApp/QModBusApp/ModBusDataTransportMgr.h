#pragma once
//#include "QGenericMgr.h"
#include "ModBusConnectionTask.h"
#include <QPointer>
#include <QTimer>

// This class handles the victron comms logic

class ModBusDataTransportMgr : public QObject
{

	Q_OBJECT

public:

	ModBusDataTransportMgr();

	bool initialize();
	void pause();
	void resume();

public slots:
	void onModBusDataRX(QString name, QSharedDataPointer<VictronDataWrapper> data);
	void onModBusStatus(QString name, QString status);
	void onModBusNoConnectionEvent(int deviceID, int val);
	void onModBusNoDataEvent(int deviceID,int val);

private:
	QList<QPointer<ModBusConnectionTask>> _myTaskList;
	QTimer _1HzTimer;
	VictronDataWrapper _myVictronData;
};

