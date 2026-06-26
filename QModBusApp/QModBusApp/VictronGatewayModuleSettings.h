#pragma once
#include <QObject>
#include <QSettings>

class VictronGatewayModuleSettings : public QObject
{

public:
	bool readConfig(QString fileName);

	QString ModBusDeviceIP() const { return _ModBusDeviceIP; }
	void ModBusDeviceIP(QString val) { _ModBusDeviceIP = val; }

	QString ModBusDeviceIP_1() const { return _ModBusDeviceIP_1; }
	void ModBusDeviceIP_1(QString val) { _ModBusDeviceIP_1 = val; }

	QMap<QString, int> DeviceIDMap() const { return _DeviceIDMap; }
	void DeviceIDMap(QMap<QString, int> val) { _DeviceIDMap = val; }

	QMap<QString, int> DeviceIDMap_1() const { return _DeviceIDMap_1; }
	void DeviceIDMap_1(QMap<QString, int> val) { _DeviceIDMap_1 = val; }

	int Project_ID() const { return _Project_ID; }
	void Project_ID(int val) { _Project_ID = val; }

private:

	// Setting - add your setting variable.

	int _Project_ID = 0;
	QString		_ModuleConfigFileName;
	QString		_ModBusDeviceIP;
	QString		_ModBusDeviceIP_1;
	QMap<QString, int> _DeviceIDMap;
	QMap<QString, int> _DeviceIDMap_1;
	QSettings* _pSettings{ nullptr };
};

