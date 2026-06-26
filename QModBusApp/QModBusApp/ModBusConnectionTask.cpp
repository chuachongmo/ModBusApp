#include "ModBusConnectionTask.h"
#include "VictronGatewayModuleSettings.h"
#include <QThread>

extern VictronGatewayModuleSettings* theVictronGatewayModuleSettings;


void ModBusConnectionTask::init(QString TaskName, QString IPAddr, int ID)
{

	_myTaskName = TaskName;
	_IPAddress = IPAddr;
	_ModBusPort = ID;

	_pVictronData = new VictronDataWrapper();
	_Vict.init(theVictronGatewayModuleSettings);
	QRunnable::setAutoDelete(FALSE);
	
}

void ModBusConnectionTask::run()
{
	_isStart = true;
	LOG("_isStart = % d\n", _isStart);
	emit ModBusStatus(_myTaskName, "Connecting...");

	if (!_Vict.connect(_IPAddress.toStdString(), _ModBusPort))
	{
		struct_Victron myData;
		// No Connection - Retry
		while (1)
		{

			emit ModBusStatus(_myTaskName, "Retry...");
			// No Connection
			if (!_Vict.checkConnection(&myData, _ModBusPort))
			{
				emit ModBusNoConnectionEvent(_ModBusPort, myData.Alarm_Victron_No_Comms);
				emit ModBusStatus(_myTaskName, "ModBus Error : Connection For Device ID " + QString::number(_ModBusPort));
				QThread::msleep(1000); // Reconnection happens at most every 1s
			}
			else
			{
				emit ModBusNoConnectionEvent(_ModBusPort, 0);
				break;
			}

		}
	}
		
	emit ModBusStatus(_myTaskName, "Connected");

	
	bool relay_1_state=0;

	while (_isStart)
	{

		// Create a Local Scope Copy of struct_Victron
		struct_Victron myData;

		//		relay_1_state = !relay_1_state;
		//		_Vict.relay_1(!relay_1_state);

		//LOG("myTaskName=%s, ModBusPort=%d\n", _myTaskName.toUtf8().data(), _ModBusPort);
		if (_Vict.read_data(&myData, _ModBusPort, _myTaskName))
		{
			// just copy all no need to check _ModBusPort again
			_pVictronData->setData(myData);
			emit ModBusDataRX(_myTaskName, _pVictronData);
			emit ModBusNoDataEvent(_ModBusPort, 0);
		}
		else
		{
			if (!myData.Alarm_Victron_No_DataMap.isEmpty())
			{
				// No Data... Find the Alarm Value using Device ID
				int alarm = myData.Alarm_Victron_No_DataMap.find(_ModBusPort).value();
				emit ModBusNoDataEvent(_ModBusPort, alarm);
				emit ModBusStatus(_myTaskName, "ModBus Error : No Data for Device ID " + QString::number(_ModBusPort));
				LOG("ModBus Error : No Data for Device ID : %s\n", _myTaskName.toUtf8().data());
				// Force reconnection when no data 
				if (!_Vict.no_reconnect)
				{
					_Vict.reconnect();
				}

				_Vict.no_reconnect = false;
			}
		}

		// No Connection
		if (!_Vict.checkConnection(&myData, _ModBusPort))
		{
			emit ModBusNoConnectionEvent(_ModBusPort, myData.Alarm_Victron_No_Comms);
			emit ModBusStatus(_myTaskName, "ModBus Error : Connection For Device ID " + QString::number(_ModBusPort));

			_Vict.reconnect();

		}
		else
		{
			emit ModBusNoConnectionEvent(_ModBusPort, 0);
		}

	QThread::msleep(1100);

	}

	LOG("Exit thread\n");

	return;
}

void ModBusConnectionTask::stop()
{
	_isStart = false;

}

