#include "VictronGatewayModuleSettings.h"
#include <QFileInfo>

bool VictronGatewayModuleSettings::readConfig(QString fileName)
{
	QFileInfo info1(fileName);

	if (_pSettings)
	{
		qDebug() << "not nullptr";
		_pSettings = nullptr;
	}
	else
	{
		qDebug() << "nullptr";
	}

	if (_pSettings == nullptr)
	{
		if (info1.exists())
		{
			_ModuleConfigFileName = fileName;
			_pSettings = new QSettings(fileName, QSettings::IniFormat);

			_pSettings->beginGroup("/VictronGatewayModule_Settings");

			ModBusDeviceIP(_pSettings->value("ModBusDeviceIP", "").toString());

			ModBusDeviceIP_1(_pSettings->value("ModBusDeviceIP_1", "").toString());

			Project_ID(_pSettings->value("Project_ID", 0).toInt());

			_pSettings->endGroup();

			// Settings
			if (Project_ID() == 0)
			{
				_pSettings->beginGroup("/VictronGatewayModule_DeviceID");
				printf("load VictronGatewayModule_DeviceID\n");
			}

			else if (Project_ID() == 1)
			{
				_pSettings->beginGroup("/VictronGatewayModule_DeviceID_1");
				printf("load VictronGatewayModule_DeviceID_1\n");

			}
			else if (Project_ID() == 2)
			{
				_pSettings->beginGroup("/VictronGatewayModule_DeviceID_2");
				printf("load VictronGatewayModule_DeviceID_2\n");

			}

			QStringList ListOfDevice = _pSettings->childKeys();

			_DeviceIDMap.clear(); // clear all the ID

			for (auto it = ListOfDevice.begin(); it != ListOfDevice.end(); it++)
			{
				_DeviceIDMap.insert(*it, _pSettings->value(*it, 0).toInt());
			}

			_pSettings->endGroup();

			//setting for the 2nd GX
			if (Project_ID() == 2)
			{
				// Settings
				_pSettings->beginGroup("/VictronGatewayModule_DeviceID_2_1");
				QStringList ListOfDevice_1 = _pSettings->childKeys();

				_DeviceIDMap_1.clear(); // clear all the ID

				for (auto it = ListOfDevice_1.begin(); it != ListOfDevice_1.end(); it++)
				{
					_DeviceIDMap_1.insert(*it, _pSettings->value(*it, 0).toInt());
				}

				_pSettings->endGroup();

			}
		}

	}
	else
	{
		return false;
	}
	return true;
}


