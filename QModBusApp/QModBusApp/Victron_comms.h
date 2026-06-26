#ifndef VICTRON_COMMS_H
#define VICTRON_COMMS_H

#include <cstring>
#include <stdint.h>
#include <string>
#include "modbus.h"
#include <iostream>
#include <QThread>
#include <QMap>
#include "VictronGatewayModuleSettings.h"
#include <string>
#include <fstream>


#define ENABLE_VICTRON_COMM_LOGGING

#ifdef ENABLE_VICTRON_COMM_LOGGING
#include <cstdio>
#include <QDateTime>
#include <QString>
#include <QDebug>
#include <QVariant>
#undef LOG

#define LOG(fmt, ...) printf("[ victron_comms - %lu - %s]" fmt , GetCurrentThreadId() , QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm:ss.zzz").toStdString().c_str(), ##__VA_ARGS__)
//#define LOG(fmt, ...) Logger(fmt, ##__VA_ARGS__)

#else
#define LOG(...) (void)0
#endif
/*
TODO/notes/issues
------------------
- Unable to get temperature reading from Loan Quattro
- Individual battery data
- Tank_Status return value of 52428 instead of 1 @ Open Circuit , seems to be a bug in GX.
  Tank level will return 0 if open circuit
- update the for new devices ModBusDataTransportMgr::sendModuleHealthStatus()
- change myBattStatus.batt_State to myBattStatus.batt_Status 


2024-09-01 - initial version
2024-09-23  - tested reconnect
2024-09-30 - added Batt_Status definitions and tested most of the state
2024-10-01 - multiple same alarms to return highest value only
		   - Alarm_LowBattery(tested,Cebro GX LCD will return "Low battery voltage" )
		   - Alarm_HighTemperature (tested only with External Sensor connected to Quattro, Cebro GX LCD will return "Temperature sense error")
2024-10-02 - add units in comments
		   - device Tank (not tested)
		   - device Blige pump (tested)
2024-10-03  -  Alarm_Victron_No_Comms , warning if >10 read cycles , alarm if > 20 read cycles

2024-10-07  - add RuuviTag wireless temperature & humidity sensor x 2
			- add Energy Meter with 3 devices to measure 1 voltage and 3 currents

2024-10-08  - All Device ID in Config file
			- add 3 x Blige pump

2024-10-14 - Energy meter return -13108 for all current if the comm cable disconnected between EM and GX, code will
			 trigger checkNoData(VictronData, _id) for no data ;
		   - detecting disconneced temperature sensor
		   - detect Quattro no connection

2024-11-14 - add vebus_Energy_AcIn1ToInverter for Raitan testing

2024-11-20 - add BMS data
		   - Batt_Temperature removed as BMS does not return batteries temperature
		   - fix issue with EM return weird values when reading BMS and System by adding a delay between each read and
		   read the same pos twice
		   - Since the Lynx BMS unable to return Fuseblown fault, the system_Relay_1 is configure to trigger on any alarm
		   when there is a fault. Reading the system_Relay_1 will return 2 if there is an alarm
		   User will need to read from the Victron LCD panel in order to find out what alarms triggered as some
		   might not return alarm from modbus
		   - Batt_Status in system redefind as Quattro_Status as BMS have it own Batt_State
		   - removed GXTemperatureSensor initial use for simulating battery temp, since BMS dont return any temperature reading from
		   the temperature sensor will be used by Quattro for balancing compensation. 

2024-12-02 - Alarm_Batt_LowSoc return value 1 instead of 2 , modify ModBusDataTransportMgr for BMS only to return alarm for any value
not 0

2025-04-15 - use temperature port on cebro as float switch sensor
2025-05-06 - added Project_ID , 0 = AGUS , 1= SCDF ,2 = PCG ,see VictronGatewayConfig.ini
		   - For PCG , there are 2 Quattro + GX,  Need to configure for 2 IP address 
           - rename Quattro_ID to Quattro_L1_ID to differentiate between the 2 Quattro
		   - The 1st Quattro will be connected to L1 and 2nd Quattro connect to L2
		   - new error code added 

2025-06-03 -Swap the Float Switch with BilgePump  
           -Digital Input for the BilgePump is used for float switch sensor as this can trigger
	       -the cebro GX onboad relay for warning light
	       -The temperatue sensor ports will be connected to the BilgePump instead		   

2025-06-10 - remove Alarm_Digital_Input_X and Alarm_System from ModuleHealthStatus
		   - Added Quattro_LX_VebusError for 3 phase system  

2025-06-13 - added myBattStatus.Batt_TimeToGo and myBattStatus.Batt_ConsumedAmphours
2025-06-18 - added code for timestamp

*/

///Address 
#define PORT 502 // port number


// Device 27 com.victronenergy.temperature
// Temperature Port on Cebro GX
// Port use for detecting the status of the Float Switch

//#define temperature_ID 24-27 
#define temperature_start_Add 3300
#define temperature_end_Add 3308
#define temperature_Add (3304 -temperature_start_Add)
#define temperature_Status_Add (3305 -temperature_start_Add)

// Device 100  com.victronenergy.system
// Other data from Cebro GX

#define system_ID 100
#define system_start_Add 806
#define system_end_Add 847
#define system_Relay_1_Add (806-system_start_Add)
#define system_Relay_2_Add (807-system_start_Add)
#define system_Batt_Voltage_Add (840 -system_start_Add)
#define system_Batt_Current_Add (841 -system_start_Add)
#define system_Batt_Power_Add (842 -system_start_Add)
#define system_Batt_SOC_Add (843 -system_start_Add)
#define system_Batt_State_Add (844 -system_start_Add)
#define system_Batt_ConsumedAmphours_Add (845 -system_start_Add)
#define system_Batt_TimeToGo_Add (846 -system_start_Add)


//Device 100 com.victronenergy.battery BMS data
#define battery_ID 100
#define battery_start1_Add 258
#define battery_end1_Add 327


#define battery_Power_Add (258 -battery_start1_Add)
#define battery_Voltage_Add (259 -battery_start1_Add)
#define battery_Current_Add (261 -battery_start1_Add)
#define battery_SOC_Add (266 -battery_start1_Add)
#define battery_Alarm_LowVoltage_Add (268 -battery_start1_Add)
#define battery_Alarm_HighVoltage_Add (269 -battery_start1_Add)
#define battery_Alarm_LowSoc_Add (272 -battery_start1_Add)
#define battery_Alarm_LowTemperature_Add (273 -battery_start1_Add)
#define battery_Alarm_HighTemperature_Add (274 -battery_start1_Add)
#define battery_Alarm_MidVoltage_Add (275 -battery_start1_Add)
#define battery_Alarm_FuseBlown_Add (278 -battery_start1_Add)
#define battery_Alarm_HighInternalTemperature_Add (278 -battery_start1_Add)
#define battery_Alarm_HighChargeCurrent_Add (320 -battery_start1_Add)
#define battery_Alarm_HighDischargeCurrent_Add (321 -battery_start1_Add)
#define battery_Alarm_CellImbalance_Add (322 -battery_start1_Add)
#define battery_Alarm_InternalFailure_Add (323 -battery_start1_Add)
#define battery_Alarm_HighChargeTemperature_Add (324 -battery_start1_Add)
#define battery_Alarm_LowChargeTemperature_Add (325 -battery_start1_Add)
#define battery_Alarm_LowCellVoltage_Add (326 -battery_start1_Add)

#define battery_start2_Add 1282
#define battery_end2_Add 1321

#define battery_State_Add (1282 -battery_start2_Add)
#define battery_ErrorCode_Add (1283 -battery_start2_Add)



// Device 100  com.victronenergy.grid Energy meter
// Energy Meter and  Cebro GX share the same ID
#define grid_ID 100
#define grid_start_Add 2600
#define grid_end_Add 2642

#define grid_L1_Voltage_Add  (2616 -grid_start_Add)
#define grid_L1_Current_Add  (2617 -grid_start_Add)
#define grid_L1_Power_Add  (2600 -grid_start_Add)

#define grid_L2_Voltage_Add  (2618 -grid_start_Add)
#define grid_L2_Current_Add  (2619 -grid_start_Add)
#define grid_L2_Power_Add  (2601 -grid_start_Add)

#define grid_L3_Voltage_Add  (2620 -grid_start_Add)
#define grid_L3_Current_Add  (2621 -grid_start_Add)
#define grid_L3_Power_Add  (2602 -grid_start_Add)

#define grid_L1_Energy_Forward_Add  (2603 -grid_start_Add)
#define grid_L2_Energy_Forward_Add  (2604 -grid_start_Add)
#define grid_L3_Energy_Forward_Add  (2605 -grid_start_Add)

#define grid_L1_Energy_Reverse_Add  (2606 -grid_start_Add)
#define grid_L2_Energy_Reverse_Add  (2607 -grid_start_Add)
#define grid_L3_Energy_Reverse_Add  (2608 -grid_start_Add)




// Device 227 com.victronenergy.vebus  
// Quattro Inverter 
// Note: The device is not working if all data return 0 

#define vebus_ID 227
#define vebus_start_Add 3
#define vebus_end_Add 109

#define vebus_Batt_Voltage_Add (26 -vebus_start_Add)
#define vebus_Batt_Current_Add (27 -vebus_start_Add)
#define vebus_Batt_Power_Add (76 -vebus_start_Add)
#define vebus_Batt_SOC_Add (30 -vebus_start_Add)
#define vebus_Batt_Status_Add (31 -vebus_start_Add)
#define vebus_Error_Add (32 -vebus_start_Add)
#define vebus_Batt_Temperature_Add (61 -vebus_start_Add)

#define vebus_In_L1_Voltage_Add (3 -vebus_start_Add)
#define vebus_In_L1_Current_Add (6 -vebus_start_Add)
#define vebus_In_L1_Power_Add (12 - vebus_start_Add)
#define vebus_In_L1_Freq_Add (9 - vebus_start_Add)

#define vebus_Out_L1_Voltage_Add (15 -vebus_start_Add)
#define vebus_Out_L1_Current_Add (18 -vebus_start_Add)
#define vebus_Out_L1_Power_Add (23 - vebus_start_Add)
#define vebus_Out_L1_Freq_Add (21 - vebus_start_Add)

#define vebus_Energy_AcIn1ToInverter_Add (76 - vebus_start_Add)
#define vebus_Energy_InverterToAcIn1_Add (86 - vebus_start_Add)


//temperature alarms
#define vebus_Alarm_Quattro_HighTemperature_Add (34 - vebus_start_Add)
#define vebus_Alarm_Quattro_L1_HighTemperature_Add (44 - vebus_start_Add)
#define vebus_Alarm_Quattro_TemperatureSensor_Add (42 - vebus_start_Add)

//Low battery alarms
#define vebus_Alarm_Quattro_LowBattery_Add (35 - vebus_start_Add)
#define vebus_Alarm_Quattro_L1_LowBattery_Add (45 - vebus_start_Add)

//Overload alarms
#define vebus_Alarm_Quattro_Overload_Add (36 - vebus_start_Add)
#define vebus_Alarm_Quattro_L1_Overload_Add (46 - vebus_start_Add)


// Device 23 com.victronenergy.tank
//Fuel Tank 


#define tank_start_Add 3000
#define tank_end_Add 3007

#define tank_Level_Add (3004 - tank_start_Add)
#define tank_Status_Add (3007 - tank_start_Add)


//Monitor float switch  using digitalinput 1
// Device 1 com.victronenergy.digitalinput

#define Digital_Input_start_Add 3420
#define Digital_Input_end_Add 3424

#define Digital_Input_Alarm_Add (3423 - Digital_Input_start_Add)
#define Digital_Input_Status_Add (3422 - Digital_Input_start_Add)


// RuuviTag wireless temperature sensor
// Device 20 and 21 com.victronenergy.temperature 

#define RuuviTag_start_Add 3300
#define RuuviTag_end_Add 3308

#define RuuviTag_Temperature_Add (3304  - RuuviTag_start_Add)
#define RuuviTag_Humidity_Add (3306 - RuuviTag_start_Add)
#define RuuviTag_BatteryVoltage_Add (3307 - RuuviTag_start_Add)


/*
Quattro_Status definitions
------------------------
0=Off;
(tested)
this state when at Alarm_LowBattery

1=Low Power
(tested)
(not working use Alarm_LowBattery instead);

2=Fault;
Inverter fault

3=Bulk;
(tested)
The battery is charged at maximum charge current until the voltage increases to the configured absorption voltage.
The bulk stage duration is dependent on the battery’s level of discharge, the battery capacity and the charge current.
Once the bulk stage is complete, the battery will be approximately 80% charged (or >95% for Li-ion batteries)

4=Absorption;
(tested)
The battery is charged at the configured absorption voltage, with the charge current slowly decreasing as the battery approaches full charge.
The absorption stage duration is adaptive and intelligently varied depending on the battery’s level of discharge – this is determined from the duration of the bulk charge stage.

5=Float;
The battery voltage is maintained at the configured float voltage to prevent discharge.
Once float stage is commenced the battery is fully charged and ready for use.

6=Storage;
The battery voltage is maintained at the configured storage voltage, which is slightly reduced compared to the float voltage to minimise gassing and extend battery life whilst the battery is unused and on continuous charge.

//7=Equalize;
For lead acid battery only, not applicable for Lithium battery

//8=Passthru;
(tested)
 Inverter send power directly from the grid to loads

//9=Inverting;
(tested)
Running on batteries

//10=Power assist;
(tested)
Boost the output of an AC

//11=Power supply;

//244=Sustain;
the Multi/Quattro has gone into sustain mode after the battery voltage has reached the dynamic cut-off voltage during discharge.

//252=External control;
*/

/*  Quattro VebusError (for future upgrade to 3 Phase systems)
0 = No error;
1 = VE.Bus Error 1: Device is switched off because one of the other phases in the system has switched off;
2 = VE.Bus Error 2: New and old types MK2 are mixed in the system;
3 = VE.Bus Error 3: Not all - or more than - the expected devices were found in the system;
4 = VE.Bus Error 4: No other device whatsoever detected;
5 = VE.Bus Error 5: Overvoltage on AC - out;
6 = VE.Bus Error 6: Error in DDC Program;
7 = VE.Bus BMS connected - which requires an Assistant - but no assistant found;
10 = VE.Bus Error 10: System time synchronisation problem occurred;
14 = VE.Bus Error 14: Device cannot transmit data;
16 = VE.Bus Error 16: Dongle missing;
17 = VE.Bus Error 17: One of the devices assumed master status because the original master failed;
18 = VE.Bus Error 18: AC Overvoltage on the output of a slave has occurred while already switched off;
22 = VE.Bus Error 22: This device cannot function as slave;
24 = VE.Bus Error 24: Switch - over system protection initiated;
25 = VE.Bus Error 25: Firmware incompatibility.The firmware of one of the connected device is not sufficiently up to date to operate in conjunction with this device;
26 = VE.Bus Error 26: Internal error
 */

struct struct_Victron {

	// Scalefactor : e.g Batt_Voltage = (uint16_t) 125 , Scalefactor :10 , actual voltage = 12.5V

	//GX: device 100

	uint16_t  System_Batt_Voltage{ 0 }; //Scalefactor 10 , Range 0 to 6553.5 , unit : V DC
	int16_t   System_Batt_Current{ 0 };  //Scalefactor 10 , Range -3276.8 to 3276.7,  unit : A DC
	int16_t   System_Batt_Power{ 0 };  //Scalefactor 1 , Range -3276.8 to 3276.7,  unit : W DC
	uint16_t  System_Batt_SOC{ 0 };  //Scalefactor 1 , Range 1 to 100,  unit : %
	uint16_t  System_Batt_State{ 0 }; // 0 = idle;1 = charging;2 = discharging
	uint16_t  System_Batt_ConsumedAmphours{ 0 }; //Scalefactor -10 , Range 0 to -6553.6,  unit : Ah
	uint16_t  System_Batt_TimeToGo{ 0 }; //Scalefactor 0.01 , Range 0 to 6553600 ,  unit : s
	uint16_t  Alarm_System{ 0 };//0=Ok;2=Alarm for the Whole victron system

	uint32_t  GX_Timestamp;


	//Quattro Inverter : device 227


	// For 1st Quattro
	uint32_t Quattro_L1_Timestamp; // time when data acquired
	uint16_t Quattro_L1_Status{ 0 }; // See Quattro_Status definitions
	uint16_t In_L1_Voltage{ 0 }; //Scalefactor 10 , Range 0 to 6553.5 ,  unit : V AC
	int16_t In_L1_Current{ 0 }; //Scalefactor 10 , Range -3276.8 to 3276.7,  unit : A AC
	int16_t In_L1_Power{ 0 }; //Scalefactor 0.1 , Range -327680 to 327670, unit : VA or Watts 
	int16_t In_L1_Freq{ 0 }; //Scalefactor 100 , Range -327.68 to 327.67 , unit : Hz

	uint16_t Out_L1_Voltage{ 0 }; //Scalefactor 10 , Range 0 to 6553.5  ,  unit : V AC
	int16_t Out_L1_Current{ 0 }; //Scalefactor 10 , Range -3276.8 to 3276.7 ,  unit : A AC
	int16_t Out_L1_Power{ 0 }; //Scalefactor 0.1 , Range -327680 to 327670, unit : VA or Watts 
	int16_t Out_L1_Freq{ 0 }; //Scalefactor 100 , Range -327.68 to 327.67 , unit : Hz

	// For 2nd Quattro
	uint32_t Quattro_L2_Timestamp; // time when data acquired
	uint16_t Quattro_L2_Status{ 0 }; // For 2nd Quattro See Quattro_Status definitions 

	uint16_t In_L2_Voltage{ 0 }; //Scalefactor 10 , Range 0 to 6553.5 ,  unit : V AC
	int16_t In_L2_Current{ 0 }; //Scalefactor 10 , Range -3276.8 to 3276.7,  unit : A AC
	int16_t In_L2_Power{ 0 }; //Scalefactor 0.1 , Range -327680 to 327670, unit : VA or Watts 
	int16_t In_L2_Freq{ 0 }; //Scalefactor 100 , Range -327.68 to 327.67 , unit : Hz

	uint16_t Out_L2_Voltage{ 0 }; //Scalefactor 10 , Range 0 to 6553.5  ,  unit : V AC
	int16_t Out_L2_Current{ 0 }; //Scalefactor 10 , Range -3276.8 to 3276.7 ,  unit : A AC
	int16_t Out_L2_Power{ 0 }; //Scalefactor 0.1 , Range -327680 to 327670, unit : VA or Watts 
	int16_t Out_L2_Freq{ 0 }; //Scalefactor 100 , Range -327.68 to 327.67 , unit : Hz

	// for Raitan troubleshooting only do not use
	uint32_t InverterToAcIn1{ 0 };  //Scalefactor 100 , Range 0 to 42949672.96 , unit : kWh
	uint32_t AcIn1ToInverter{ 0 }; //Scalefactor 100 , Range 0 to 42949672.96 , unit : kWh

	//Alarms
    // For 1st Quattro
	uint16_t Alarm_Quattro_L1_HighTemperature{ 0 }; //0=Ok;1=Warning;2=Alarm
	uint16_t Alarm_Quattro_L1_LowBattery{ 0 };  //0=Ok;1=Warning;2=Alarm
	uint16_t Alarm_Quattro_L1_Overload{ 0 }; //0=Ok;1=Warning;2=Alarm
	uint16_t Alarm_Quattro_L1_VebusError{ 0 }; // See Quattro VebusError

	// For 2nd Quattro
	uint16_t Alarm_Quattro_L2_HighTemperature{ 0 }; //0=Ok;1=Warning;2=Alarm
	uint16_t Alarm_Quattro_L2_LowBattery{ 0 };  //0=Ok;1=Warning;2=Alarm
	uint16_t Alarm_Quattro_L2_Overload{ 0 }; //0=Ok;1=Warning;2=Alarm
	uint16_t Alarm_Quattro_L2_VebusError{ 0 }; // See Quattro VebusError

	//Digital Input Alarms
	uint16_t Alarm_Digital_Input[4]{ 0 }; //0=Ok;2=Alarm
	uint32_t Alarm_Digital_Input_Timestamp[4]{ 0 }; 

//	uint16_t BligePump_Status[4]{ 0 }; //0 = Low;1 = High;2 = Off;3 = On;

	//Victron no communication Alarms
	uint16_t Alarm_Victron_No_Comms{ 0 }; // 0=Ok;1=Warning;2=Alarm

	// Key = Device ID , 
	// Val = 0=Ok;1=Warning;2=Alarm
	// A Map of No Data Alarms
	QMap<int, int> Alarm_Victron_No_DataMap;

	// Temperature Port on Cebro GX: device 24 to 27
	// this ports use to monitor the status of flow switch
	int16_t GX_TS[4]{ 0 }; // external temperature sensor % Scalefactor 10 , -3276.8 to 3276.7
	uint16_t GX_TS_Status[4]{ 0 }; //0 = OK;1 = Open circuit;2 = Short circuited
	uint32_t GX_TS_Timestamp[4]{ 0 };

	//Tank 
	uint16_t Tank_Level{ 0 }; //Scalefactor 10	, Range 0 to 6553.5, unit :  %
	uint16_t Tank_Status{ 0 }; // Note: Tank_Status return value of 52428 instead of 1 @ Open Circuit  
								// 0=OK;1=Open circuit;2=Short circuited , seems to be bug in GX
	uint32_t  Tank_Timestamp;


	//Wireless RuuviTag
	int16_t  RuuviTag_Temperature[2]{ 0 };  //Temperature sensor , Scalefactor 100, -327.68 to 327.67 , unit : Degree C
	uint16_t RuuviTag_Humidity[2]{ 0 };  //Humidity sensor , Scalefactor 10, 0 to 6553.3, unit : %
	uint16_t RuuviTag_BatteryVoltage[2]{ 0 };  //Battery , Scalefactor 100,  0 to 655.35 , unit : V
	uint32_t RuuviTag_Timestamp;
	uint16_t Alarm_RuuviTag_Batt_Low[2]{ 0 }; //0 = No alarm;2 = Alarm 


	//Energy Meter with 3 devices to measure 1 voltage and 3 currents
	uint16_t EM_Voltage[4]{ 0 }; //Scalefactor 10 , Range 0 to 6553.5 ,  unit : V AC
	int16_t  EM_Current[4]{ 0 }; //Scalefactor 10 , Range -3276.8 to 3276.7,  unit : A AC
	int16_t  EM_Power[4]{ 0 }; //Scalefactor 1 , -32768 to 32767,  unit : W AC
	int16_t  EM_Energy_Forward[4]{ 0 }; //Scalefactor 100 , Range 0 to 655.35,  unit : kWh AC
	int16_t  EM_Energy_Reverse[4]{ 0 }; //Scalefactor 100 , Range 0 to 655.35,  unit : kWh AC
	uint32_t  EM_Timestamp;


	//BMS Battery: device 100
	uint32_t Batt_Timestamp; // time when data acquired
	uint16_t Batt_Voltage{ 0 }; //Scalefactor 10 , Range 0 to 6553.5 , unit : V DC
	int16_t  Batt_Current{ 0 };  //Scalefactor 10 , Range -3276.8 to 3276.7,  unit : A DC
	int16_t  Batt_Power{ 0 }; //Scalefactor 1, Range -32768 to 32767 ,  unit : W DC

	uint16_t Batt_SOC{ 0 }; // % Scalefactor 10 , Range 0 to 6553.5 , unit : %
//	int16_t  Batt_Temperature{ 0 }; removed as BMS does not return temperature data // % Scalefactor 10 , -3276.8 to 3276.7, unit : Degrees celsius
	
	uint16_t Alarm_Batt_LowVoltage{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_HighVoltage{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_LowSoc{ 0 }; //0 = No alarm;2 = Alarm  (tested, return value 1 instead of 2)
	uint16_t Alarm_Batt_LowTemperature{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_HighTemperature{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_MidVoltage{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_FuseBlown{ 0 }; //0 = No alarm;2 = Alarm  (Not Working , tested by removing fuse from distrib box)
	uint16_t Alarm_Batt_HighInternalTemperature{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_HighChargeCurrent{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_HighDischargeCurrent{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_CellImbalance{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_InternalFailure{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_HighChargeTemperature{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_LowChargeTemperature{ 0 }; //0 = No alarm;2 = Alarm
	uint16_t Alarm_Batt_LowCellVoltage{ 0 }; //0 = No alarm;2 = Alarm (tested by removing the bms cable between battery)


	//uint16_t Batt_Mode{ 0 }; //0 = Open;14 = Standby  (unable to read from this address , use Batt_State instead)
	uint16_t Batt_State { 0 }; //0 = Initializing(Wait start);1 = Initializing(before boot);
	                      //2 = Initializing(Before boot delay);3 = Initializing(Wait boot);
						  // 4 = Initializing;5 = Initializing(Measure battery voltage);
						  // 6 = Initializing(Calculate battery voltage);7 = Initializing(Wait bus voltage);
						  // 8 = Initializing(Wait for lynx shunt);9 = Running;10 = Error(10);
						  // 11 = Unused(11);12 = Shutdown;13 = Slave updating;14 = Standby;
						  // 15 = Going to run;16 = Pre - charging;17 = Contactor check
							
	uint16_t Batt_ErrorCode{ 0 };//(Not Working) // 0 = No error;1 = Battery initialization error;2 = No batteries connected;
						  // 3 = Unknown battery connected;4 = Different battery type;5 = Number of batteries incorrect;
						  // 6 = Lynx Shunt not found;7 = Battery measure error;8 = Internal calculation error;
						  // 9 = Batteries in series not ok;10 = Number of batteries incorrect;
						  // 11 = Hardware error;12 = Watchdog error;13 = Over voltage;14 = Under voltage;
						  // 15 = Over temperature;16 = Under temperature;17 = Hardware fault;18 = Standby shutdown;
						  // 19 = Pre - charge charge error;20 = Safety contactor check error;
						  // 21 = Pre - charge discharge error;22 = ADC error;23 = Slave error;24 = Slave warning;
						  // 25 = Pre - charge error;26 = Safety contactor error;27 = Over current;28 = Slave update failed;
						  // 29 = Slave update unavailable;30 = Calibration data lost;31 = Settings invalid;
						  // 32 = BMS cable;33 = Reference failure;34 = Wrong system voltage;35 = Pre - charge timeout




};


class Victron_Comms
{

public:
	bool init(VictronGatewayModuleSettings* _pSettings);
	bool connect(std::string host, int id);
	bool reconnect();
	bool disconnect();
	bool read_data(struct_Victron* VictronData, int id, QString TaskName);
	bool relay_1(uint16_t state);
	bool checkConnection(struct_Victron* VictronData, int _id);
	void checkNoData(struct_Victron* VictronData, int _id);
	bool no_reconnect{ 0 };

private:
	int _id;
	std::string _host;
	modbus* mb{ nullptr };
	int _No_Comm_Counter{ 0 };
	int _No_Data_Counter{ 0 };
	VictronGatewayModuleSettings* _pSettings{ nullptr };
	// Devices
	int _GXTemperatureSensor_ID_1{ 0 };
	int _GXTemperatureSensor_ID_2{ 0 };
	int _GXTemperatureSensor_ID_3{ 0 };
	int _GXTemperatureSensor_ID_4{ 0 };
	int _Quattro_L1_ID{ 0 }; //1st Quattro
	int _Quattro_L2_ID{ 0 }; //2nd Quattro
	int _Digital_Input_ID_1{ 0 };
	int _Digital_Input_ID_2{ 0 };
	int _Digital_Input_ID_3{ 0 };
	int _Digital_Input_ID_4{ 0 };
	int _RuuviTag_ID_1{ 0 };
	int _RuuviTag_ID_2{ 0 };
	int _Tank_ID{ 0 };
	int _BMS_Energy_Meter_ID{ 0 };
	int _Dev1_counter = { 0 };

};

//! swap unsigned int
inline uint32_t swap_uint32(uint32_t val)
{
//	val = ((val << 8) & 0xFF00FF00) | ((val >> 8) & 0xFF00FF);
	return (val << 16) | (val >> 16);
}

// create a modbus object

//modbus mb = modbus("127.0.0.1", PORT);


inline bool Victron_Comms::init(VictronGatewayModuleSettings* pSettings)
{
	if (pSettings == nullptr)
		return false;

	_pSettings = pSettings;
	// Setting here you initialize setting using the pSetting obj.

	 
	//GX temperature sensor 1 , for float switch 1

	auto it = _pSettings->DeviceIDMap().constFind("GXTemperatureSensor_ID_1");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_GXTemperatureSensor_ID_1 = it.value();
	}
	else
	{
		LOG("Device GXTemperatureSensor_ID_1 not found\n");
	}

	//GX temperature sensor 2, for float switch 2

	it = _pSettings->DeviceIDMap().constFind("GXTemperatureSensor_ID_2");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_GXTemperatureSensor_ID_2 = it.value();
	}
	else
	{
		LOG("Device GXTemperatureSensor_ID_2 not found\n");
	}

	//GX temperature sensor 3, for float switch 3

	it = _pSettings->DeviceIDMap().constFind("GXTemperatureSensor_ID_3");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_GXTemperatureSensor_ID_3 = it.value();
	}
	else
	{
		LOG("Device GXTemperatureSensor_ID_3 not found\n");
	}

	//GX temperature sensor 4,, for float switch 4

	it = _pSettings->DeviceIDMap().constFind("GXTemperatureSensor_ID_4");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_GXTemperatureSensor_ID_4 = it.value();
	}
	else
	{
		LOG("Device GXTemperatureSensor_ID_4 not found\n");
	}

	//1st Quattro
	it = _pSettings->DeviceIDMap().constFind("Quattro_L1_ID");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_Quattro_L1_ID = it.value();
	}
	else
	{
		LOG("Device Quattro_L1_ID not found\n");
	}

	//2nd Quattro
	it = _pSettings->DeviceIDMap_1().constFind("Quattro_L2_ID");

	if (it != _pSettings->DeviceIDMap_1().constEnd())
	{
		_Quattro_L2_ID = it.value();
	}
	else
	{
		LOG("Device Quattro_L2_ID not found\n");
	}


	//Digital_Input_ID_1
	it = _pSettings->DeviceIDMap().constFind("Digital_Input_ID_1");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_Digital_Input_ID_1 = it.value();
	}
	else
	{
		LOG("Device Digital_Input_ID_1 not found\n");
	}

	//Digital_Input_ID_2
	it = _pSettings->DeviceIDMap().constFind("Digital_Input_ID_2");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_Digital_Input_ID_2 = it.value();
	}
	else
	{
		LOG("Device Digital_Input_ID_2 not found\n");
	}

	//Digital_Input_ID_3
	it = _pSettings->DeviceIDMap().constFind("Digital_Input_ID_3");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_Digital_Input_ID_3 = it.value();
	}
	else
	{
		LOG("Device Digital_Input_ID_3 not found\n");
	}

	//Digital_Input_ID_4
	it = _pSettings->DeviceIDMap().constFind("Digital_Input_ID_4");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_Digital_Input_ID_4 = it.value();
	}
	else
	{
		LOG("Device Digital_Input_ID_4 not found\n");
	}


	//RuuviTag_ID_1
	it = _pSettings->DeviceIDMap().constFind("RuuviTag_ID_1");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_RuuviTag_ID_1 = it.value();
	}
	else
	{
		LOG("Device RuuviTag_ID_1 not found\n");
	}

	//RuuviTag_ID_2
	it = _pSettings->DeviceIDMap().constFind("RuuviTag_ID_2");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_RuuviTag_ID_2 = it.value();
	}
	else
	{
		LOG("Device RuuviTag_ID_2 not found\n");
	}

	//Tank
	it = _pSettings->DeviceIDMap().constFind("Tank_ID");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_Tank_ID = it.value();
	}
	else
	{
		LOG("Device Tank_ID not found\n");
	}



	//_BMS_Energy_Meter_ID

	it = _pSettings->DeviceIDMap().constFind("BMS_Energy_Meter_ID");

	if (it != _pSettings->DeviceIDMap().constEnd())
	{
		_BMS_Energy_Meter_ID = it.value();
	}
	else
	{
		LOG("Device BMS_Energy_Meter_ID not found\n");
	}

	return true;
}

/*

Connect with Victron

*/

inline bool Victron_Comms::connect(std::string _host, int _id)
{
	
	// filter off the 10,000 from the ID to get Modbus ID  
	_id = _id % 10000;
	LOG("Port open:%d \n", _id);


	if (mb == nullptr)
	{
		mb = new modbus(_host, PORT);
		LOG("Victron_Comms IP= %s , id=%d\n", _host.c_str(), _id);
	}
	else
	{
		LOG("Victron_Comms is already created \n");
		return false;
	}
	// need to set this
	//mb = 
	// set slave id
	mb->modbus_set_slave_id(_id);

	// connect with the server
	return mb->modbus_connect();

}

/*

Reconnect with Victron
if lost communication
*/
inline bool Victron_Comms::reconnect()
{
	if (mb == nullptr)
	{
		LOG("Victron_Comms is not created \n");
		return false;
	}

	LOG("Reconnecting \n");
	return mb->modbus_connect();
}

/*

Reconnect with Victron
if lost communication
*/
inline bool Victron_Comms::disconnect()
{
	LOG("Disconnect Modbus \n");
	mb->modbus_close();
	return 0;
}





/*

Read Victron Data , return false if no comms or no data

*/
inline bool Victron_Comms::read_data(struct_Victron* VictronData, int _id, QString _TaskName)
{
	//uint16_t buffer;
	uint16_t buffer[400];

	uint16_t temp;

	LOG("_id = %d , _TaskName = %s\n", _id, _TaskName.toUtf8().data());
	if (_id == _GXTemperatureSensor_ID_1)
	{
		LOG("Read Device : GXTemperatureSensor_1 \n");


		if (mb->modbus_read_holding_registers(temperature_start_Add, (temperature_end_Add - temperature_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		memcpy(&VictronData->GX_TS[0], &buffer[temperature_Add], 2);
		memcpy(&VictronData->GX_TS_Status[0], &buffer[temperature_Status_Add], 2);
		VictronData->GX_TS_Timestamp[0] = std::time(0);

		LOG("GXTemperatureSensor_1=%d\n", VictronData->GX_TS_Status[0]);


	}

	if (_id == _GXTemperatureSensor_ID_2)
	{
		LOG("Read Device : GXTemperatureSensor_ID_2 \n");

		if (mb->modbus_read_holding_registers(temperature_start_Add, (temperature_end_Add - temperature_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		memcpy(&VictronData->GX_TS[1], &buffer[temperature_Add], 2);
		memcpy(&VictronData->GX_TS_Status[1], &buffer[temperature_Status_Add], 2);
		VictronData->GX_TS_Timestamp[1] = std::time(0);

		LOG("GXTemperatureSensor_ID_2=%d\n", VictronData->GX_TS_Status[0]);

	}

	if (_id == _GXTemperatureSensor_ID_3)
	{
		LOG("Read Device : GXTemperatureSensor_ID_3 \n");

		if (mb->modbus_read_holding_registers(temperature_start_Add, (temperature_end_Add - temperature_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		memcpy(&VictronData->GX_TS[2], &buffer[temperature_Add], 2);
		memcpy(&VictronData->GX_TS_Status[2], &buffer[temperature_Status_Add], 2);
		VictronData->GX_TS_Timestamp[2] = std::time(0);

		LOG("GXTemperatureSensor_ID_3=%d\n", VictronData->GX_TS_Status[0]);

	}


	if (_id == _GXTemperatureSensor_ID_4)
	{
		LOG("Read Device : GXTemperatureSensor_ID_4 \n");

		if (mb->modbus_read_holding_registers(temperature_start_Add, (temperature_end_Add - temperature_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		memcpy(&VictronData->GX_TS[3], &buffer[temperature_Add], 2);
		memcpy(&VictronData->GX_TS_Status[3], &buffer[temperature_Status_Add], 2);
		VictronData->GX_TS_Timestamp[3] = std::time(0);
		LOG("GXTemperatureSensor_ID_4=%d\n", VictronData->GX_TS_Status[0]);

	}


	//device 100 
	//System , BMS and energy meter use the same device number 100 
	//reading from the holding_registers from different devices sometime cause energy meter to return
	// 0 or weird value. add a delay and read twice seems to solve the issue 

	if (_id == _BMS_Energy_Meter_ID)
	{
		int read_holding = 0;
		int read_delay = 200;

		// for system 
		LOG("Read Device :system \n");

		QThread::msleep(read_delay);
		read_holding = mb->modbus_read_holding_registers(system_start_Add, (system_end_Add - system_start_Add), buffer);
		QThread::msleep(read_delay);
		read_holding = mb->modbus_read_holding_registers(system_start_Add, (system_end_Add - system_start_Add), buffer);

		if (read_holding != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		//use relay1 as a trigger for system alarm
		if (buffer[system_Relay_1_Add]!=0)
		{
			VictronData->Alarm_System = 2;
		}
		else
		{
			VictronData->Alarm_System = 0;
		}

		memcpy(&VictronData->System_Batt_Power, &buffer[system_Batt_Power_Add], 2);
		memcpy(&VictronData->System_Batt_SOC, &buffer[system_Batt_SOC_Add], 2);
		memcpy(&VictronData->System_Batt_Voltage, &buffer[system_Batt_Voltage_Add], 2);
		memcpy(&VictronData->System_Batt_Current, &buffer[system_Batt_Current_Add], 2);
		memcpy(&VictronData->System_Batt_State, &buffer[system_Batt_State_Add], 2);
		memcpy(&VictronData->System_Batt_ConsumedAmphours, &buffer[system_Batt_ConsumedAmphours_Add], 2);
		memcpy(&VictronData->System_Batt_TimeToGo, &buffer[system_Batt_TimeToGo_Add], 2);


//		LOG("------------------ System :  System_Batt_TimeToGo=%d\n", VictronData->System_Batt_TimeToGo);


// For Energy Meter
		LOG("Read Device :Energy meter \n");
		QThread::msleep(read_delay);
		read_holding = mb->modbus_read_holding_registers(grid_start_Add, (grid_end_Add - grid_start_Add), buffer);
		QThread::msleep(read_delay);
		read_holding = mb->modbus_read_holding_registers(grid_start_Add, (grid_end_Add - grid_start_Add), buffer);


		if (read_holding!=0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

	
		VictronData->EM_Timestamp = std::time(0);

		memcpy(&VictronData->EM_Voltage[0], &buffer[grid_L1_Voltage_Add], 2);
		memcpy(&VictronData->EM_Current[0], &buffer[grid_L1_Current_Add], 2);
		memcpy(&VictronData->EM_Power[0], &buffer[grid_L1_Power_Add], 2);
		memcpy(&VictronData->EM_Energy_Forward[0], &buffer[grid_L1_Energy_Forward_Add], 2);
		memcpy(&VictronData->EM_Energy_Reverse[0], &buffer[grid_L1_Energy_Reverse_Add], 2);


		memcpy(&VictronData->EM_Voltage[1], &buffer[grid_L2_Voltage_Add], 2);
		memcpy(&VictronData->EM_Current[1], &buffer[grid_L2_Current_Add], 2);
		memcpy(&VictronData->EM_Power[1], &buffer[grid_L2_Power_Add], 2);
		memcpy(&VictronData->EM_Energy_Forward[1], &buffer[grid_L2_Energy_Forward_Add], 2);
		memcpy(&VictronData->EM_Energy_Reverse[1], &buffer[grid_L2_Energy_Reverse_Add], 2);

		memcpy(&VictronData->EM_Voltage[2], &buffer[grid_L3_Voltage_Add], 2);
		memcpy(&VictronData->EM_Current[2], &buffer[grid_L3_Current_Add], 2);
		memcpy(&VictronData->EM_Power[2], &buffer[grid_L3_Power_Add], 2);
		memcpy(&VictronData->EM_Energy_Forward[2], &buffer[grid_L3_Energy_Forward_Add], 2);
		memcpy(&VictronData->EM_Energy_Reverse[2], &buffer[grid_L3_Energy_Reverse_Add], 2);


		//detect disconnect comms cable between EM and GX 
		//All current return value of -13108
		if (VictronData->EM_Current[0] == -13108 && VictronData->EM_Current[1] == -13108 && VictronData->EM_Current[2] == -13108)
		{
			no_reconnect = true; // prevent modbus from reconnecting due to no data
			checkNoData(VictronData, _id);
			LOG("EM no data\n");
			return false;

		}

		// For BMS battery
		LOG("Read Device : BMS \n");


		//read the 1st chunk of data
		int test_state = 0;
		QThread::msleep(200);
		read_holding = mb->modbus_read_holding_registers(battery_start1_Add, (battery_end1_Add - battery_start1_Add), buffer);
		QThread::msleep(200);
		read_holding = mb->modbus_read_holding_registers(battery_start1_Add, (battery_end1_Add - battery_start1_Add), buffer);
	
		if (read_holding != 0)
		{
			checkNoData(VictronData, _id);
			LOG("BMS no data\n");
			return false;
		}

		memcpy(&VictronData->Batt_Voltage, &buffer[battery_Voltage_Add], 2);
		
		//Batt_Voltage will return 0 if BMS communication cable disconnected from GX

		if (VictronData->Batt_Voltage == 0)
		{
			checkNoData(VictronData, _id);
			LOG("BMS no data\n");
			return false;
		}

		VictronData->Batt_Timestamp= std::time(0);
		LOG("---------------VictronData->Batt_Timestamp=%d\n", VictronData->Batt_Timestamp);

		memcpy(&VictronData->Batt_Current, &buffer[battery_Current_Add], 2);
		memcpy(&VictronData->Batt_Power, &buffer[battery_Power_Add], 2);
		memcpy(&VictronData->Batt_SOC, &buffer[battery_SOC_Add], 2);

		memcpy(&VictronData->Alarm_Batt_LowVoltage, &buffer[battery_Alarm_LowVoltage_Add], 2);
		memcpy(&VictronData->Alarm_Batt_HighVoltage, &buffer[battery_Alarm_HighVoltage_Add], 2);
		memcpy(&VictronData->Alarm_Batt_LowSoc, &buffer[battery_Alarm_LowSoc_Add], 2);
		memcpy(&VictronData->Alarm_Batt_LowTemperature, &buffer[battery_Alarm_LowTemperature_Add], 2);
		memcpy(&VictronData->Alarm_Batt_HighTemperature, &buffer[battery_Alarm_HighTemperature_Add], 2);
		memcpy(&VictronData->Alarm_Batt_MidVoltage, &buffer[battery_Alarm_MidVoltage_Add], 2);
		memcpy(&VictronData->Alarm_Batt_FuseBlown, &buffer[battery_Alarm_FuseBlown_Add], 2);
		memcpy(&VictronData->Alarm_Batt_HighInternalTemperature, &buffer[battery_Alarm_HighInternalTemperature_Add], 2);
		memcpy(&VictronData->Alarm_Batt_HighChargeCurrent, &buffer[battery_Alarm_HighChargeCurrent_Add], 2);
		memcpy(&VictronData->Alarm_Batt_HighDischargeCurrent, &buffer[battery_Alarm_HighDischargeCurrent_Add], 2);
		memcpy(&VictronData->Alarm_Batt_CellImbalance, &buffer[battery_Alarm_CellImbalance_Add], 2);
		memcpy(&VictronData->Alarm_Batt_InternalFailure, &buffer[battery_Alarm_InternalFailure_Add], 2);
		memcpy(&VictronData->Alarm_Batt_HighChargeTemperature, &buffer[battery_Alarm_HighChargeTemperature_Add], 2);
		memcpy(&VictronData->Alarm_Batt_LowChargeTemperature, &buffer[battery_Alarm_LowChargeTemperature_Add], 2);
		memcpy(&VictronData->Alarm_Batt_LowCellVoltage, &buffer[battery_Alarm_LowCellVoltage_Add], 2);

		//read the 2nd chunk of data
		QThread::msleep(200);
		read_holding = mb->modbus_read_holding_registers(battery_start2_Add, (battery_end2_Add - battery_start2_Add), buffer) != 0;
		QThread::msleep(200);
		read_holding = mb->modbus_read_holding_registers(battery_start2_Add, (battery_end2_Add - battery_start2_Add), buffer) != 0;

		if (read_holding != 0)
		{
			checkNoData(VictronData, _id);
			LOG("BMS no data\n");
			return false;
		}
		memcpy(&VictronData->Batt_State, &buffer[battery_State_Add], 2);
		memcpy(&VictronData->Batt_ErrorCode, &buffer[battery_ErrorCode_Add], 2);

		//LOG("BMS battery : Batt_Voltage=%d, Batt_Current=%d, Batt_Power=%d, Batt_SOC=%d, Alarm_Batt_LowSoc=%d, Alarm_Batt_LowCellVoltage=%d, Batt_State=%d\n",
		//	VictronData->Batt_Voltage, VictronData->Batt_Current, VictronData->Batt_Power, VictronData->Batt_SOC, VictronData->Alarm_Batt_LowSoc,
		//	VictronData->Alarm_Batt_LowCellVoltage, VictronData->Batt_State);

	}


	//for 1st Quattro_L1_ID 
	// Note: The device is not working if all data return 0 
	if (_id == _Quattro_L1_ID)
	{
		LOG("Read Device :1st Quattro \n");


		if (mb->modbus_read_holding_registers(vebus_start_Add, (vebus_end_Add - vebus_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		//Quattro DC input
		memcpy(&VictronData->Quattro_L1_Status, &buffer[vebus_Batt_Status_Add], 2);		
//		memcpy(&VictronData->System_Batt_Voltage, &buffer[vebus_Batt_Voltage_Add], 2);
//		memcpy(&VictronData->System_Batt_Current, &buffer[vebus_Batt_Current_Add], 2);

	
		//AC

		memcpy(&VictronData->In_L1_Voltage, &buffer[vebus_In_L1_Voltage_Add], 2);
		memcpy(&VictronData->In_L1_Current, &buffer[vebus_In_L1_Current_Add], 2);
		memcpy(&VictronData->In_L1_Power, &buffer[vebus_In_L1_Power_Add], 2);
		memcpy(&VictronData->In_L1_Freq, &buffer[vebus_In_L1_Freq_Add], 2);

		memcpy(&VictronData->Out_L1_Voltage, &buffer[vebus_Out_L1_Voltage_Add], 2);
		memcpy(&VictronData->Out_L1_Current, &buffer[vebus_Out_L1_Current_Add], 2);
		memcpy(&VictronData->Out_L1_Power, &buffer[vebus_Out_L1_Power_Add], 2);
		memcpy(&VictronData->Out_L1_Freq, &buffer[vebus_Out_L1_Freq_Add], 2);

		//Energy for Raitan Monitoring use only
		memcpy(&VictronData->AcIn1ToInverter, &buffer[vebus_Energy_AcIn1ToInverter_Add], 4);
		VictronData->AcIn1ToInverter = swap_uint32(VictronData->AcIn1ToInverter);

		memcpy(&VictronData->InverterToAcIn1, &buffer[vebus_Energy_InverterToAcIn1_Add], 4);
		VictronData->InverterToAcIn1 = swap_uint32(VictronData->InverterToAcIn1);

		//Alarms 
		// 
		// Vebus error
		memcpy(&VictronData->Alarm_Quattro_L1_VebusError, &buffer[vebus_Error_Add], 2);

		//temperature alarms return the highest value
		VictronData->Alarm_Quattro_L1_HighTemperature = 0;
		memcpy(&temp, &buffer[vebus_Alarm_Quattro_HighTemperature_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L1_HighTemperature) VictronData->Alarm_Quattro_L1_HighTemperature = temp;

		memcpy(&temp, &buffer[vebus_Alarm_Quattro_L1_HighTemperature_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L1_HighTemperature) VictronData->Alarm_Quattro_L1_HighTemperature = temp;

		memcpy(&VictronData->Alarm_Quattro_L1_HighTemperature, &buffer[vebus_Alarm_Quattro_TemperatureSensor_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L1_HighTemperature) VictronData->Alarm_Quattro_L1_HighTemperature = temp;

		//LowBattery alarms return the highest value
		VictronData->Alarm_Quattro_L1_LowBattery = 0;
		memcpy(&temp, &buffer[vebus_Alarm_Quattro_LowBattery_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L1_LowBattery) VictronData->Alarm_Quattro_L1_LowBattery = temp;

		memcpy(&temp, &buffer[vebus_Alarm_Quattro_L1_LowBattery_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L1_LowBattery) VictronData->Alarm_Quattro_L1_LowBattery = temp;


		//Overload alarms return the highest value
		VictronData->Alarm_Quattro_L1_Overload = 0;
		memcpy(&temp, &buffer[vebus_Alarm_Quattro_Overload_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L1_Overload) VictronData->Alarm_Quattro_L1_Overload = temp;

		memcpy(&temp, &buffer[vebus_Alarm_Quattro_L1_Overload_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L1_Overload) VictronData->Alarm_Quattro_L1_Overload = temp;


		//disconnected if all data return 0
		if (VictronData->In_L1_Voltage == 0 && VictronData->In_L1_Current == 0 && VictronData->In_L1_Power ==0 &&
			VictronData->Out_L1_Voltage == 0 && VictronData->Out_L1_Current == 0 && VictronData->Out_L1_Power == 0 )
		{
			no_reconnect = true; // prevent modbus from reconnecting due to no data
			checkNoData(VictronData, _id);
			LOG("Quattro no data\n");
			return false;

		}
		VictronData->Quattro_L1_Timestamp = std::time(0);

		//	LOG("VictronData->In_L1_Voltage=%d\n", VictronData->In_L1_Voltage);

		LOG("Vebus : Alarm_Quattro_L1_Overload=%d, Alarm_Quattro_L1_VebusError=%d\n", VictronData->Alarm_Quattro_L1_Overload, VictronData->Alarm_Quattro_L1_VebusError);
		
		//LOG("Vebus : AcIn1ToInverter=%0.2f Kwh,InverterToAcIn1=%0.2f Kwh\n",   (float) VictronData->AcIn1ToInverter/100.0, (float)VictronData->InverterToAcIn1/100.0);
		
		//Cap the Power to be positive
		if (VictronData->Out_L1_Power < 0) VictronData->Out_L1_Power = 0;
		if (VictronData->In_L1_Power < 0) VictronData->In_L1_Power = 0;

	}


	//for 2nd Quattro_L2_ID 
	// Note: The device is not working if all data return 0 
	if (_id == _Quattro_L2_ID)
	{
		LOG("Read Device :2nd Quattro \n");


		if (mb->modbus_read_holding_registers(vebus_start_Add, (vebus_end_Add - vebus_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		//Quattro DC input
		memcpy(&VictronData->Quattro_L2_Status, &buffer[vebus_Batt_Status_Add], 2);
		//		memcpy(&VictronData->System_Batt_Voltage, &buffer[vebus_Batt_Voltage_Add], 2);
		//		memcpy(&VictronData->System_Batt_Current, &buffer[vebus_Batt_Current_Add], 2);


		//AC
		memcpy(&VictronData->In_L2_Voltage, &buffer[vebus_In_L1_Voltage_Add], 2);
		memcpy(&VictronData->In_L2_Current, &buffer[vebus_In_L1_Current_Add], 2);
		memcpy(&VictronData->In_L2_Power, &buffer[vebus_In_L1_Power_Add], 2);
		memcpy(&VictronData->In_L2_Freq, &buffer[vebus_In_L1_Freq_Add], 2);

		memcpy(&VictronData->Out_L2_Voltage, &buffer[vebus_Out_L1_Voltage_Add], 2);
		memcpy(&VictronData->Out_L2_Current, &buffer[vebus_Out_L1_Current_Add], 2);
		memcpy(&VictronData->Out_L2_Power, &buffer[vebus_Out_L1_Power_Add], 2);
		memcpy(&VictronData->Out_L2_Freq, &buffer[vebus_Out_L1_Freq_Add], 2);


		//Alarms 

		//temperature alarms return the highest value
		VictronData->Alarm_Quattro_L2_HighTemperature = 0;
		memcpy(&temp, &buffer[vebus_Alarm_Quattro_HighTemperature_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L2_HighTemperature) VictronData->Alarm_Quattro_L2_HighTemperature = temp;

		memcpy(&temp, &buffer[vebus_Alarm_Quattro_L1_HighTemperature_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L2_HighTemperature) VictronData->Alarm_Quattro_L2_HighTemperature = temp;

		memcpy(&VictronData->Alarm_Quattro_L2_HighTemperature, &buffer[vebus_Alarm_Quattro_TemperatureSensor_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L2_HighTemperature) VictronData->Alarm_Quattro_L2_HighTemperature = temp;

		//LowBattery alarms return the highest value
		VictronData->Alarm_Quattro_L2_LowBattery = 0;
		memcpy(&temp, &buffer[vebus_Alarm_Quattro_LowBattery_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L2_LowBattery) VictronData->Alarm_Quattro_L2_LowBattery = temp;

		memcpy(&temp, &buffer[vebus_Alarm_Quattro_L1_LowBattery_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L2_LowBattery) VictronData->Alarm_Quattro_L2_LowBattery = temp;


		//Overload alarms return the highest value
		VictronData->Alarm_Quattro_L2_Overload = 0;
		memcpy(&temp, &buffer[vebus_Alarm_Quattro_Overload_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L2_Overload) VictronData->Alarm_Quattro_L2_Overload = temp;

		memcpy(&temp, &buffer[vebus_Alarm_Quattro_L1_Overload_Add], 2);
		if (temp > VictronData->Alarm_Quattro_L2_Overload) VictronData->Alarm_Quattro_L2_Overload = temp;


		//disconnected if all data return 0
		if (VictronData->In_L2_Voltage == 0 && VictronData->In_L2_Current == 0 && VictronData->In_L2_Power == 0 &&
			VictronData->Out_L2_Voltage == 0 && VictronData->Out_L2_Current == 0 && VictronData->Out_L2_Power == 0)
		{
			no_reconnect = true; // prevent modbus from reconnecting due to no data
			checkNoData(VictronData, _id);
			LOG("2nd Quattro no data\n");
			return false;

		}
		VictronData->Quattro_L2_Timestamp = std::time(0);

		//Cap the Power to be positive
		if (VictronData->Out_L2_Power < 0) VictronData->Out_L2_Power = 0;
		if (VictronData->In_L2_Power < 0) VictronData->In_L2_Power = 0;

		//	LOG("VictronData->In_L1_Voltage=%d\n", VictronData->In_L1_Voltage);

		//LOG("Vebus : Alarm_Overload=%d,Batt_Current=%d\n", VictronData->Alarm_Overload, VictronData->Batt_Current);

	}

	//device tank_ID 
	if (_id == _Tank_ID)
	{
		LOG("Read Device :Tank \n");

		if (mb->modbus_read_holding_registers(tank_start_Add, (tank_end_Add - tank_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}
		// for debugging
				/*
				for (int x = 0; x <= 7;x++)
				{
					LOG("tank device %d=%d\n", x, buffer[x]);
				}
		*/

		memcpy(&VictronData->Tank_Level, &buffer[tank_Level_Add], 2);
		memcpy(&VictronData->Tank_Status, &buffer[tank_Status_Add], 2); // can ignore this as data alway 52428
		VictronData->Tank_Timestamp = std::time(0);

	}


	//Digital_Input_ID_1
	if (_id == _Digital_Input_ID_1)
	{
		LOG("Read Device :Digital_Input_ID_1 \n");

		if (mb->modbus_read_holding_registers(Digital_Input_start_Add, (Digital_Input_end_Add - Digital_Input_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		memcpy(&VictronData->Alarm_Digital_Input[0], &buffer[Digital_Input_Alarm_Add], 2);
		VictronData->Alarm_Digital_Input_Timestamp[0] = std::time(0);

	}


	//Digital_Input_ID_2
	if (_id == _Digital_Input_ID_2)
	{
		LOG("Read Device :Digital_Input_ID_2 \n");

		if (mb->modbus_read_holding_registers(Digital_Input_start_Add, (Digital_Input_end_Add - Digital_Input_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		memcpy(&VictronData->Alarm_Digital_Input[1], &buffer[Digital_Input_Alarm_Add], 2);
		VictronData->Alarm_Digital_Input_Timestamp[1] = std::time(0);
	}

	//Digital_Input_ID_3
	if (_id == _Digital_Input_ID_3)
	{
		LOG("Read Device :Digital_Input_ID_3 \n");

		if (mb->modbus_read_holding_registers(Digital_Input_start_Add, (Digital_Input_end_Add - Digital_Input_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		memcpy(&VictronData->Alarm_Digital_Input[2], &buffer[Digital_Input_Alarm_Add], 2);
		VictronData->Alarm_Digital_Input_Timestamp[2] = std::time(0);
	}

	//Digital_Input_ID_4
	if (_id == _Digital_Input_ID_4)
	{
		LOG("Read Device :Digital_Input_ID_4 \n");

		if (mb->modbus_read_holding_registers(Digital_Input_start_Add, (Digital_Input_end_Add - Digital_Input_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		memcpy(&VictronData->Alarm_Digital_Input[3], &buffer[Digital_Input_Alarm_Add], 2);
		VictronData->Alarm_Digital_Input_Timestamp[3] = std::time(0);
	}
	//device RuuviTag_ID_1
	if (_id == _RuuviTag_ID_1)
	{
		LOG("Read Device :RuuviTag_ID 1 \n");

		if (mb->modbus_read_holding_registers(RuuviTag_start_Add, (RuuviTag_end_Add - RuuviTag_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		memcpy(&VictronData->RuuviTag_Temperature[0], &buffer[RuuviTag_Temperature_Add], 2);
		memcpy(&VictronData->RuuviTag_Humidity[0], &buffer[RuuviTag_Humidity_Add], 2);
		memcpy(&VictronData->RuuviTag_BatteryVoltage[0], &buffer[RuuviTag_BatteryVoltage_Add], 2);
		VictronData->RuuviTag_Timestamp = std::time(0);

		//RuuviTag battery less than 1V will trigger alarm

		if (VictronData->RuuviTag_BatteryVoltage[0] < 100)
		{
			VictronData->Alarm_RuuviTag_Batt_Low[0] = 2;
		}
		else
		{
			VictronData->Alarm_RuuviTag_Batt_Low[0] = 0;
		}

	}

	//device RuuviTag_ID_2
	if (_id == _RuuviTag_ID_2)
	{
		LOG("Read Device :RuuviTag_ID 2 \n");

		if (mb->modbus_read_holding_registers(RuuviTag_start_Add, (RuuviTag_end_Add - RuuviTag_start_Add), buffer) != 0)
		{
			checkNoData(VictronData, _id);
			return false;
		}

		memcpy(&VictronData->RuuviTag_Temperature[1], &buffer[RuuviTag_Temperature_Add], 2);
		memcpy(&VictronData->RuuviTag_Humidity[1], &buffer[RuuviTag_Humidity_Add], 2);
		memcpy(&VictronData->RuuviTag_BatteryVoltage[1], &buffer[RuuviTag_BatteryVoltage_Add], 2);
		VictronData->RuuviTag_Timestamp = std::time(0);

		//RuuviTag battery less than 1V will trigger alarm

		if (VictronData->RuuviTag_BatteryVoltage[1] < 100)
		{
			VictronData->Alarm_RuuviTag_Batt_Low[1] = 2;
		}
		else
		{
			VictronData->Alarm_RuuviTag_Batt_Low[1] = 0;
		}
	}

	_No_Data_Counter = 0;
	VictronData->Alarm_Victron_No_DataMap.clear();
	return true;
}




// control relay 1
inline bool Victron_Comms::relay_1(uint16_t state)
{

	LOG("Relay 1=%d\n", state);

	mb->modbus_set_slave_id(100);
	if (mb->modbus_write_register(system_Relay_1_Add, state)) return false;

	return true;
}




inline bool Victron_Comms::checkConnection(struct_Victron* VictronData, int _id)
{
	//if not connected, return false
	if (!mb->is_connected())
	{
		// try to reconnect
		if (!reconnect())
		{
			// if reconnect fails
			_No_Comm_Counter++;

			if (_No_Comm_Counter > 250) _No_Comm_Counter = 250; // prevent overflow of the counter
			if (_No_Comm_Counter > 5)  VictronData->Alarm_Victron_No_Comms = 1; //warning 
			if (_No_Comm_Counter > 10)  VictronData->Alarm_Victron_No_Comms = 2; //alarm

			return false;
		}
		else
		{
			// reconnection successful
			_No_Comm_Counter = 0;
			VictronData->Alarm_Victron_No_Comms = 0;
			return true;
		}

	}
	else
	{
		// if there is comms 
		_No_Comm_Counter = 0;
		VictronData->Alarm_Victron_No_Comms = 0;
		return true;
	}
}

inline void Victron_Comms::checkNoData(struct_Victron* VictronData, int _id)
{
	_No_Data_Counter++;

	if (_No_Data_Counter > 250) _No_Data_Counter = 250; // prevent overflow of the counter
	if (_No_Data_Counter > 10) VictronData->Alarm_Victron_No_DataMap.insert(_id, 1);
	//if (_No_Data_Counter > 2) VictronData->Alarm_Victron_No_DataMap.insert(_id, 1); // testing for data lost
	if (_No_Data_Counter > 20)  VictronData->Alarm_Victron_No_DataMap.insert(_id, 2);
}



#endif //VICTRON_COMMS_Hd