#pragma once


#include "ModBusDataTransportMgr.h"
#include "VictronGatewayModuleSettings.h"
#include <QPointer>
#include <QSharedDataPointer>
#include <ModBusConnectionTask.h>
#include <QThreadPool>
#include <QDebug>

extern VictronGatewayModuleSettings* theVictronGatewayModuleSettings;

ModBusDataTransportMgr::ModBusDataTransportMgr()
{
	initialize();
}

bool ModBusDataTransportMgr::initialize()
{
	VictronGatewayModuleSettings* mySettings = theVictronGatewayModuleSettings;

	if (_myTaskList.isEmpty())
	{
		QMap<QString, int> myDeviceIDMap = mySettings->DeviceIDMap();
		QMap<QString, int> myDeviceIDMap_1 = mySettings->DeviceIDMap_1();

		QThreadPool::globalInstance()->setMaxThreadCount(myDeviceIDMap.count() + myDeviceIDMap_1.count()); // set the max thread count to the number of ports in config

		for (auto it = myDeviceIDMap.begin(); it != myDeviceIDMap.end(); it++)
		{
			QString IPAddr = mySettings->ModBusDeviceIP();
			int Port = (it.value());


			QPointer<ModBusConnectionTask> myTaskA = new ModBusConnectionTask();
			myTaskA->init(it.key() + " - ModBusThread_" + IPAddr + "_" + QString::number(Port), IPAddr, Port);
			_myTaskList.push_back(myTaskA);

			QString logStr = QString("Creating ModBusConnectionTask for %1 on IP %2 Port %3").arg(it.key()).arg(IPAddr).arg(Port);

			qDebug() << logStr;
			connect(myTaskA, SIGNAL(ModBusDataRX(QString, QSharedDataPointer<VictronDataWrapper>)), this, SLOT(onModBusDataRX(QString, QSharedDataPointer<VictronDataWrapper>)));
			connect(myTaskA, SIGNAL(ModBusStatus(QString, QString)), this, SLOT(onModBusStatus(QString, QString)));
			connect(myTaskA, SIGNAL(ModBusNoConnectionEvent(int, int)), this, SLOT(onModBusNoConnectionEvent(int, int)));
			connect(myTaskA, SIGNAL(ModBusNoDataEvent(int, int)), this, SLOT(onModBusNoDataEvent(int, int)));
	

		}


		for (auto it = myDeviceIDMap_1.begin(); it != myDeviceIDMap_1.end(); it++)
		{
			QString IPAddr = mySettings->ModBusDeviceIP_1();
			int Port = (it.value());


			QPointer<ModBusConnectionTask> myTaskB = new ModBusConnectionTask();
			myTaskB->init(it.key() + " - ModBusThread_" + IPAddr + "_" + QString::number(Port), IPAddr, Port);
			_myTaskList.push_back(myTaskB);

			QString logStr = QString("Creating ModBusConnectionTask for %1 on IP %2 Port %3").arg(it.key()).arg(IPAddr).arg(Port);
			qDebug() << logStr;
			connect(myTaskB, SIGNAL(ModBusDataRX(QString, QSharedDataPointer<VictronDataWrapper>)), this, SLOT(onModBusDataRX(QString, QSharedDataPointer<VictronDataWrapper>)));
			connect(myTaskB, SIGNAL(ModBusStatus(QString, QString)), this, SLOT(onModBusStatus(QString, QString)));
			connect(myTaskB, SIGNAL(ModBusNoConnectionEvent(int, int)), this, SLOT(onModBusNoConnectionEvent(int, int)));
			connect(myTaskB, SIGNAL(ModBusNoDataEvent(int, int)), this, SLOT(onModBusNoDataEvent(int, int)));


		}


		return true;
	}

	else
		return false;


}

void ModBusDataTransportMgr::pause()
{
	for (auto it = _myTaskList.begin(); it != _myTaskList.end(); it++)
	{
		(*it).get()->stop();
	}
	_1HzTimer.stop();
}

void ModBusDataTransportMgr::resume()
{

	for (auto it = _myTaskList.begin(); it != _myTaskList.end(); it++)
	{
		QThreadPool::globalInstance()->start(*it);
	}


	_1HzTimer.start(1000);
}

void ModBusDataTransportMgr::onModBusDataRX(QString name, QSharedDataPointer<VictronDataWrapper> data)
{
	VictronGatewayModuleSettings* mySettings = static_cast<VictronGatewayModuleSettings*>(theVictronGatewayModuleSettings);

	//Victon no comms alarm
	_myVictronData.setAlarm_Victron_No_Comms(data->getAlarm_Victron_No_Comms());

	QString logStr = "onModBusDataRX - " + name;


	//for device GXTemperatureSensor_ID_1 as float switch 1
	if (name.toStdString().find("GXTemperatureSensor_ID_1") != -1)
	{

		//		_myVictronData.setBatt_Temperature(data->getBatt_Temperature());
		//		LOG("data->getBatt_Temperature()=%d\n", data->getBatt_Temperature());
		_myVictronData.setGX_TS_Status(0, data->getGX_TS_Status(0));
		_myVictronData.setGX_TS_Timestamp(0, data->getGX_TS_Timestamp(0));

		QString logStr = QString("getGX_TS_Status(0)=%1\n").arg(data->getGX_TS_Status(0));


	}

	//for device GXTemperatureSensor_ID_2 as float switch 2
	if (name.toStdString().find("GXTemperatureSensor_ID_2") != -1)
	{

		_myVictronData.setGX_TS_Status(1, data->getGX_TS_Status(1));
		_myVictronData.setGX_TS_Timestamp(1, data->getGX_TS_Timestamp(1));

		QString logStr = QString("getGX_TS_Status(1)=%1\n").arg(data->getGX_TS_Status(1));



	}

	//for device GXTemperatureSensor_ID_3 as float switch 3
	if (name.toStdString().find("GXTemperatureSensor_ID_3") != -1)
	{

		_myVictronData.setGX_TS_Status(2, data->getGX_TS_Status(2));
		_myVictronData.setGX_TS_Timestamp(2, data->getGX_TS_Timestamp(2));

		QString logStr = QString("getGX_TS_Status(2)=%1\n").arg(data->getGX_TS_Status(2));


	}

	//for device GXTemperatureSensor_ID_4 as float switch 4
	if (name.toStdString().find("GXTemperatureSensor_ID_4") != -1)
	{

		_myVictronData.setGX_TS_Status(3, data->getGX_TS_Status(3));
		_myVictronData.setGX_TS_Timestamp(3, data->getGX_TS_Timestamp(3));
		QString logStr = QString("getGX_TS_Status(3)=%1\n").arg(data->getGX_TS_Status(3));



	}

	//for device  1st Quattro_L1_ID
	if (name.toStdString().find("Quattro_L1_ID") != -1)

	{

		_myVictronData.setQuattro_L1_Timestamp(data->getQuattro_L1_Timestamp());

		//1st Quattro_L1_ID System Status and DC voltage
		_myVictronData.setQuattro_L1_Status(data->getQuattro_L1_Status());

		//temperature
//		_myVictronData.setBatt_Temperature(data->getBatt_Temperature());

		//AC
		_myVictronData.setAC_In_L1_Voltage(data->getAC_In_L1_Voltage());
		_myVictronData.setAC_In_L1_Current(data->getAC_In_L1_Current());
		_myVictronData.setAC_In_L1_Power(data->getAC_In_L1_Power());
		_myVictronData.setAC_In_L1_Freq(data->getAC_In_L1_Freq());

		_myVictronData.setAC_Out_L1_Voltage(data->getAC_Out_L1_Voltage());
		_myVictronData.setAC_Out_L1_Current(data->getAC_Out_L1_Current());
		_myVictronData.setAC_Out_L1_Power(data->getAC_Out_L1_Power());
		_myVictronData.setAC_Out_L1_Freq(data->getAC_Out_L1_Freq());

		//Alarm
		_myVictronData.setAlarm_Quattro_L1_VebusError(data->getAlarm_Quattro_L1_VebusError());
		_myVictronData.setAlarm_Quattro_L1_HighTemperature(data->getAlarm_Quattro_L1_HighTemperature());
		_myVictronData.setAlarm_Quattro_L1_LowBattery(data->getAlarm_Quattro_L1_LowBattery());
		_myVictronData.setAlarm_Quattro_L1_Overload(data->getAlarm_Quattro_L1_Overload());


		QString logStr;

		logStr = QString("Alarm_Victron_No_Comms=%1\n").arg(_myVictronData.getAlarm_Victron_No_Comms());


		logStr = QString("System_Batt_Voltage=%1,System_Batt_Current=%2,Quattro_L1_Status=%3\n")
			.arg(_myVictronData.getSystem_Batt_Voltage())
			.arg(_myVictronData.getSystem_Batt_Current())
			.arg(_myVictronData.getQuattro_L1_Status());


		logStr = QString("In_L1_Voltage=%1,In_L1_Current=%2,L1_Power=%3,In_L1_Freq=%4\n")
			.arg(_myVictronData.getAC_In_L1_Voltage())
			.arg(_myVictronData.getAC_In_L1_Current())
			.arg(_myVictronData.getAC_In_L1_Power())
			.arg(_myVictronData.getAC_In_L1_Freq());


		logStr = QString("Out_L1_Voltage=%1,Out_L1_Current=%2,L1_Power=%3,Out_L1_Freq=%4\n")
			.arg(_myVictronData.getAC_Out_L1_Voltage())
			.arg(_myVictronData.getAC_Out_L1_Current())
			.arg(_myVictronData.getAC_Out_L1_Power())
			.arg(_myVictronData.getAC_Out_L1_Freq());


		logStr = QString("Alarm_Quattro_L1_HighTemperature=%1,Alarm_Quattro_L1_LowBattery=%2,Alarm_Quattro_L1_Overload=%3\n")
			.arg(_myVictronData.getAlarm_Quattro_L1_HighTemperature())
			.arg(_myVictronData.getAlarm_Quattro_L1_LowBattery())
			.arg(_myVictronData.getAlarm_Quattro_L1_Overload());


	}

	//for device  2nd Quattro_L2_ID
	if (name.toStdString().find("Quattro_L2_ID") != -1)

	{
		_myVictronData.setQuattro_L2_Timestamp(data->getQuattro_L2_Timestamp());

		//1st Quattro_L2_ID System Status and DC voltage
		_myVictronData.setQuattro_L2_Status(data->getQuattro_L2_Status());


		//AC
		_myVictronData.setAC_In_L2_Voltage(data->getAC_In_L2_Voltage());
		_myVictronData.setAC_In_L2_Current(data->getAC_In_L2_Current());
		_myVictronData.setAC_In_L2_Power(data->getAC_In_L2_Power());
		_myVictronData.setAC_In_L2_Freq(data->getAC_In_L2_Freq());

		_myVictronData.setAC_Out_L2_Voltage(data->getAC_Out_L2_Voltage());
		_myVictronData.setAC_Out_L2_Current(data->getAC_Out_L2_Current());
		_myVictronData.setAC_Out_L2_Power(data->getAC_Out_L2_Power());
		_myVictronData.setAC_Out_L2_Freq(data->getAC_Out_L2_Freq());

		//Alarm
		_myVictronData.setAlarm_Quattro_L2_VebusError(data->getAlarm_Quattro_L2_VebusError());
		_myVictronData.setAlarm_Quattro_L2_HighTemperature(data->getAlarm_Quattro_L2_HighTemperature());
		_myVictronData.setAlarm_Quattro_L2_LowBattery(data->getAlarm_Quattro_L2_LowBattery());
		_myVictronData.setAlarm_Quattro_L2_Overload(data->getAlarm_Quattro_L2_Overload());

		QString logStr;

		logStr = QString("Quattro_L2_Status=%1\n").arg(_myVictronData.getQuattro_L2_Status());


		logStr = QString("In_L2_Voltage=%1,In_L2_Current=%2,L2_Power=%3,In_L2_Freq=%4\n")
			.arg(_myVictronData.getAC_In_L2_Voltage())
			.arg(_myVictronData.getAC_In_L2_Current())
			.arg(_myVictronData.getAC_In_L2_Power())
			.arg(_myVictronData.getAC_In_L2_Freq());


		logStr = QString("Out_L2_Voltage=%1,Out_L2_Current=%2,L2_Power=%3,Out_L2_Freq=%4\n")
			.arg(_myVictronData.getAC_Out_L2_Voltage())
			.arg(_myVictronData.getAC_Out_L2_Current())
			.arg(_myVictronData.getAC_Out_L2_Power())
			.arg(_myVictronData.getAC_Out_L2_Freq());


		logStr = QString("Alarm_Quattro_L2_HighTemperature=%1,Alarm_Quattro_L2_LowBattery=%2,Alarm_Quattro_L2_Overload=%3\n")
			.arg(_myVictronData.getAlarm_Quattro_L2_HighTemperature())
			.arg(_myVictronData.getAlarm_Quattro_L2_LowBattery())
			.arg(_myVictronData.getAlarm_Quattro_L2_Overload());



	}

	//for device Tank
	if (name.toStdString().find("Tank_ID") != -1)
	{

		_myVictronData.setTank_Level((data->getTank_Level()));
		_myVictronData.setTank_Status((data->getTank_Status()));
		_myVictronData.setTank_Timestamp(data->getTank_Timestamp());

		QString logStr;

		logStr = QString("Tank_Level=%1,Tank_Status=%2\n")
			.arg(_myVictronData.getTank_Level())
			.arg(_myVictronData.getTank_Status());

	}

	//for device  Digital_Input_ID_1
	if (name.toStdString().find("Digital_Input_ID_1") != -1)
	{

		_myVictronData.setAlarm_Digital_Input(0, data->getAlarm_Digital_Input(0));
		_myVictronData.setAlarm_Digital_Input_Timestamp(0, data->getAlarm_Digital_Input_Timestamp(0));

		QString logStr;

		logStr = QString("Alarm_Digital_Input 1=%1 \n").arg(_myVictronData.getAlarm_Digital_Input(0));


	}

	//for device  Digital_Input_ID_2
	if (name.toStdString().find("Digital_Input_ID_2") != -1)
	{

		_myVictronData.setAlarm_Digital_Input(1, data->getAlarm_Digital_Input(1));
		_myVictronData.setAlarm_Digital_Input_Timestamp(1, data->getAlarm_Digital_Input_Timestamp(1));
		QString logStr;
		logStr = QString("Alarm_Digital_Input 2=%1 \n").arg(_myVictronData.getAlarm_Digital_Input(1));


	}

	//for device  Digital_Input_ID_3
	if (name.toStdString().find("Digital_Input_ID_3") != -1)
	{

		_myVictronData.setAlarm_Digital_Input(2, data->getAlarm_Digital_Input(2));
		_myVictronData.setAlarm_Digital_Input_Timestamp(2, data->getAlarm_Digital_Input_Timestamp(2));

		QString logStr;

		logStr = QString("Alarm_Digital_Input 3=%1 \n").arg(_myVictronData.getAlarm_Digital_Input(2));


	}

	//for device  Digital_Input_ID_4
	if (name.toStdString().find("Digital_Input_ID_4") != -1)
	{

		_myVictronData.setAlarm_Digital_Input(3, data->getAlarm_Digital_Input(3));
		_myVictronData.setAlarm_Digital_Input_Timestamp(3, data->getAlarm_Digital_Input_Timestamp(3));

		QString logStr;

		logStr = QString("Alarm_Digital_Input 4=%1 \n").arg(_myVictronData.getAlarm_Digital_Input(3));



	}
	//for device RuuviTag_ID_1
	if (name.toStdString().find("RuuviTag_ID_1") != -1)
	{
		_myVictronData.setRuuviTag_Timestamp(data->getRuuviTag_Timestamp());
		_myVictronData.setRuuviTag_Temperature(0, data->getRuuviTag_Temperature(0));
		_myVictronData.setRuuviTag_Humidity(0, data->getRuuviTag_Humidity(0));
		_myVictronData.setRuuviTag_BatteryVoltage(0, data->getRuuviTag_BatteryVoltage(0));

		QString logStr;

		logStr = QString("RuuviTag 1 Temperature=%1,Humidity =%2,BatteryVoltage=%3 \n")
			.arg(_myVictronData.getRuuviTag_Temperature(0))
			.arg(_myVictronData.getRuuviTag_Humidity(0))
			.arg(_myVictronData.getRuuviTag_BatteryVoltage(0));


	}

	//for device 21 : RuuviTag 2
	if (name.toStdString().find("RuuviTag_ID_2") != -1)
	{
		_myVictronData.setRuuviTag_Timestamp(data->getRuuviTag_Timestamp());
		_myVictronData.setRuuviTag_Temperature(1, data->getRuuviTag_Temperature(1));
		_myVictronData.setRuuviTag_Humidity(1, data->getRuuviTag_Humidity(1));
		_myVictronData.setRuuviTag_BatteryVoltage(1, data->getRuuviTag_BatteryVoltage(1));

		QString logStr;

		logStr = QString("RuuviTag 2 Temperature=%1,Humidity =%2,BatteryVoltage=%3 \n")
			.arg(_myVictronData.getRuuviTag_Temperature(1))
			.arg(_myVictronData.getRuuviTag_Humidity(1))
			.arg(_myVictronData.getRuuviTag_BatteryVoltage(1));


	}

	

	//for device system ,BMS and Energy Meter
	if (name.toStdString().find("BMS_Energy_Meter_ID") != -1)
	{

		_myVictronData.setSystem_Batt_Voltage(data->getSystem_Batt_Voltage());
		_myVictronData.setSystem_Batt_Current(data->getSystem_Batt_Current());
		_myVictronData.setSystem_Batt_Power(data->getSystem_Batt_Power());
		_myVictronData.setSystem_Batt_SOC(data->getSystem_Batt_SOC());
		_myVictronData.setSystem_Batt_State(data->getSystem_Batt_State());
		_myVictronData.setSystem_Batt_ConsumedAmphours(data->getSystem_Batt_ConsumedAmphours());
		_myVictronData.setSystem_Batt_TimeToGo(data->getSystem_Batt_TimeToGo());

		QString logStr;

		logStr = QString("System Voltage=%1,Current=%2,Power=%3,SOC=%4,State=%5,ConsumedAmphours=%6,TimeToGO=%7 \n")
			.arg(_myVictronData.getSystem_Batt_Voltage())
			.arg(_myVictronData.getSystem_Batt_Current())
			.arg(_myVictronData.getSystem_Batt_Power())
			.arg(_myVictronData.getSystem_Batt_SOC())
			.arg(_myVictronData.getSystem_Batt_State())
			.arg(_myVictronData.getSystem_Batt_ConsumedAmphours())
			.arg(_myVictronData.getSystem_Batt_TimeToGo());


		_myVictronData.setEM_Timestamp(data->getEM_Timestamp());

		_myVictronData.setEM_Voltage(0,data->getEM_Voltage(0));
		_myVictronData.setEM_Voltage(1, data->getEM_Voltage(1)); 
		_myVictronData.setEM_Voltage(2, data->getEM_Voltage(2));

		_myVictronData.setEM_Current(0, data->getEM_Current(0));
		_myVictronData.setEM_Current(1, data->getEM_Current(1));
		_myVictronData.setEM_Current(2, data->getEM_Current(2));

		_myVictronData.setEM_Power(0, data->getEM_Power(0));
		_myVictronData.setEM_Power(1, data->getEM_Power(1));
		_myVictronData.setEM_Power(2, data->getEM_Power(2));

		_myVictronData.setEM_Energy_Forward(0, data->getEM_Energy_Forward(0));
		_myVictronData.setEM_Energy_Forward(1, data->getEM_Energy_Forward(1));
		_myVictronData.setEM_Energy_Forward(2, data->getEM_Energy_Forward(2));

		_myVictronData.setEM_Energy_Reverse(0, data->getEM_Energy_Reverse(0));
		_myVictronData.setEM_Energy_Reverse(1, data->getEM_Energy_Reverse(1));
		_myVictronData.setEM_Energy_Reverse(2, data->getEM_Energy_Reverse(2));

		logStr = QString("Energy Meter Voltage[0]=%1,Current[0]=%2,Power[0]=%3, Energy_Forward=%4,Energy_Reverse=%5,\n")
			.arg(_myVictronData.getEM_Voltage(0))
			.arg(_myVictronData.getEM_Current(0))
			.arg(_myVictronData.getEM_Power(0))
			.arg(_myVictronData.getEM_Energy_Forward(0))
			.arg(_myVictronData.getEM_Energy_Reverse(0));


		logStr = QString("Energy Meter Voltage[1]=%1,Current[1]=%2,Power[1]=%3, Energy_Forward=%4,Energy_Reverse=%5,\n")
			.arg(_myVictronData.getEM_Voltage(1))
			.arg(_myVictronData.getEM_Current(1))
			.arg(_myVictronData.getEM_Power(1))
			.arg(_myVictronData.getEM_Energy_Forward(1))
			.arg(_myVictronData.getEM_Energy_Reverse(1));



		logStr = QString("Energy Meter Voltage[2]=%1,Current[2]=%2,Power[2]=%3, Energy_Forward=%4,Energy_Reverse=%5,\n")
			.arg(_myVictronData.getEM_Voltage(2))
			.arg(_myVictronData.getEM_Current(2))
			.arg(_myVictronData.getEM_Power(2))
			.arg(_myVictronData.getEM_Energy_Forward(2))
			.arg(_myVictronData.getEM_Energy_Reverse(2));


		//BMS battery
		_myVictronData.setBatt_Timestamp(data->getBatt_Timestamp());
		_myVictronData.setBatt_Voltage(data->getBatt_Voltage());
		_myVictronData.setBatt_Current(data->getBatt_Current());
		_myVictronData.setBatt_Power(data->getBatt_Power());
		_myVictronData.setBatt_SOC(data->getBatt_SOC());
		_myVictronData.setBatt_State(data->getBatt_State());

		//BMS Alarm
		_myVictronData.setAlarm_Batt_LowVoltage(data->getAlarm_Batt_LowVoltage());
		_myVictronData.setAlarm_Batt_HighVoltage(data->getAlarm_Batt_HighVoltage());
		_myVictronData.setAlarm_Batt_LowSoc(data->getAlarm_Batt_LowSoc());
		_myVictronData.setAlarm_Batt_LowTemperature(data->getAlarm_Batt_LowTemperature());
		_myVictronData.setAlarm_Batt_HighTemperature(data->getAlarm_Batt_HighTemperature());
		_myVictronData.setAlarm_Batt_MidVoltage(data->getAlarm_Batt_MidVoltage());
		_myVictronData.setAlarm_Batt_FuseBlown(data->getAlarm_Batt_FuseBlown());
		_myVictronData.setAlarm_Batt_HighInternalTemperature(data->getAlarm_Batt_HighInternalTemperature());
		_myVictronData.setAlarm_Batt_HighChargeCurrent(data->getAlarm_Batt_HighChargeCurrent());
		_myVictronData.setAlarm_Batt_HighDischargeCurrent(data->getAlarm_Batt_HighDischargeCurrent());
		_myVictronData.setAlarm_Batt_CellImbalance(data->getAlarm_Batt_CellImbalance());
		_myVictronData.setAlarm_Batt_InternalFailure(data->getAlarm_Batt_InternalFailure());
		_myVictronData.setAlarm_Batt_HighChargeTemperature(data->getAlarm_Batt_HighChargeTemperature());
		_myVictronData.setAlarm_Batt_LowChargeTemperature(data->getAlarm_Batt_LowChargeTemperature());
		_myVictronData.setAlarm_Batt_LowCellVoltage(data->getAlarm_Batt_LowCellVoltage());

		//Alarm System
		_myVictronData.setAlarm_System(data->getAlarm_System());
		
		logStr = QString("Alarm_System=%1\n").arg(_myVictronData.getAlarm_System());

		logStr = QString("Batt_Voltage=%1,Batt_Current=%2,Batt_Power=%3,Batt_SOC=%4,Batt_Status=%5,Alarm_Batt_LowCellVoltage=%6, Batt_State=%7\n")
			.arg(_myVictronData.getBatt_Voltage())
			.arg(_myVictronData.getBatt_Current())
			.arg(_myVictronData.getBatt_Power())
			.arg(_myVictronData.getBatt_SOC())
			.arg(_myVictronData.getBatt_State())
			.arg(_myVictronData.getAlarm_Batt_LowCellVoltage())
			.arg(_myVictronData.getBatt_State());
	}

	// qDebug() << name << " - onModBusDataRX - Batt_Voltage = " << data->getBatt_Voltage();
	//	QString str = name + " - onModBusDataRX - Batt_Voltage = " + QVariant(data->getBatt_Voltage()).toString() + "- Batt_Temperature = " + QVariant(data->getBatt_Temperature()).toString();

	//	theModule->UpdateUI_TextEdit(str);
}

void ModBusDataTransportMgr::onModBusStatus(QString name, QString status)
{

}

void ModBusDataTransportMgr::onModBusNoConnectionEvent(int deviceID, int val)
{
	_myVictronData.setAlarm_Victron_No_Comms(val);
}

void ModBusDataTransportMgr::onModBusNoDataEvent(int devicID, int val)
{
	if (val == 0)
	{
		_myVictronData.clearAlarm_Victron_No_Data(devicID);
	}
	else
	{
		_myVictronData.setAlarm_Victron_No_Data(devicID, val);
	}
}

