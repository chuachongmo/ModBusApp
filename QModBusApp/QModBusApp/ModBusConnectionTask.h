#pragma once
#include "Victron_comms.h"
#include "VictronDataWrapper.h"
#include <QObject>
#include <QRunnable>
#include <QSharedDataPointer>


class ModBusConnectionTask  : public QObject , public QRunnable
{
	Q_OBJECT


public:
	void init(QString TaskName, QString IPAddr, int ID);
	void run();
	void stop();

signals:
	void ModBusDataRX(QString taskName, QSharedDataPointer<VictronDataWrapper> data);
	void ModBusStatus(QString taskName, QString status);
	void ModBusNoConnectionEvent(int deviceID, int val);
	void ModBusNoDataEvent(int deviceID,int val);

private:
	QString			_myTaskName;
	QString			_IPAddress;
	int				_ModBusPort;
	Victron_Comms	_Vict;
	bool			_isStart{ false };

	QSharedDataPointer<VictronDataWrapper> _pVictronData;
};
