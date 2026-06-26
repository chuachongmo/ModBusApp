#pragma once
#include <qshareddata.h>
#include <Victron_comms.h>

// Provides the behind the scenes reference counter.
// To ensure Data is thread safe.

class VictronDataWrapper :
	public QSharedData
{
public:
	// default constructor
	VictronDataWrapper() { }

	// copy constructor
	VictronDataWrapper(const VictronDataWrapper& other)
		: QSharedData(other), _VictronData(other._VictronData) { }

	// a destructor
	~VictronDataWrapper() { }



public:

	//device 27
//	uint16_t getBatt_Temperature() const { return _VictronData.Batt_Temperature; }
//	void setBatt_Temperature(uint16_t val) { _VictronData.Batt_Temperature = val; }
	 
   //device 24 to 27  , temperature sensor on GX as float switch
	uint16_t getGX_TS_Status(uint16_t Num) const { return _VictronData.GX_TS_Status[Num]; }
	void setGX_TS_Status(uint16_t Num, uint16_t val) { _VictronData.GX_TS_Status[Num] = val; }

	uint32_t getGX_TS_Timestamp(uint16_t Num) const { return _VictronData.GX_TS_Timestamp[Num]; }
	void setGX_TS_Timestamp(uint16_t Num, uint32_t val) { _VictronData.GX_TS_Timestamp[Num] = val; }

	//System device 100
	uint16_t getSystem_Batt_Voltage() const { return _VictronData.System_Batt_Voltage; }
	void setSystem_Batt_Voltage(uint16_t val) { _VictronData.System_Batt_Voltage = val; }
	int16_t getSystem_Batt_Current() const { return _VictronData.System_Batt_Current; }
	void setSystem_Batt_Current(int16_t val) { _VictronData.System_Batt_Current = val; }
	int16_t getSystem_Batt_Power() const { return _VictronData.System_Batt_Power; }
	void setSystem_Batt_Power(int16_t val) { _VictronData.System_Batt_Power = val; }
	uint16_t getSystem_Batt_SOC() const { return _VictronData.System_Batt_SOC; }
	void setSystem_Batt_SOC(int16_t val) { _VictronData.System_Batt_SOC = val; }
	uint16_t getSystem_Batt_State() const { return _VictronData.System_Batt_State; }
	void setSystem_Batt_State(int16_t val) { _VictronData.System_Batt_State = val; }
	uint16_t getSystem_Batt_ConsumedAmphours() const { return _VictronData.System_Batt_ConsumedAmphours; }
	void setSystem_Batt_ConsumedAmphours(int16_t val) { _VictronData.System_Batt_ConsumedAmphours = val; }
	uint16_t getSystem_Batt_TimeToGo() const { return _VictronData.System_Batt_TimeToGo; }
	void setSystem_Batt_TimeToGo(int16_t val) { _VictronData.System_Batt_TimeToGo = val; }

	//Alarm System (From 1st Cebro GX)
	uint16_t getAlarm_System() const {return _VictronData.Alarm_System;}
	void setAlarm_System(uint16_t val) { _VictronData.Alarm_System = val; }

	//device 227

	//1st Quattra status and DC input 

	uint16_t getQuattro_L1_Status() const { return _VictronData.Quattro_L1_Status; }
	void setQuattro_L1_Status(uint16_t val) { _VictronData.Quattro_L1_Status = val; }

	uint32_t getQuattro_L1_Timestamp() const { return _VictronData.Quattro_L1_Timestamp; }
	void setQuattro_L1_Timestamp(uint32_t val) { _VictronData.Quattro_L1_Timestamp = val; }

	//Quattra AC
	uint16_t getAC_In_L1_Voltage() const { return _VictronData.In_L1_Voltage; }
	void setAC_In_L1_Voltage(uint16_t val) { _VictronData.In_L1_Voltage = val; }
	int16_t getAC_In_L1_Current() const { return _VictronData.In_L1_Current; }
	void setAC_In_L1_Current(int16_t val) { _VictronData.In_L1_Current = val; }
	int16_t getAC_In_L1_Power() const { return _VictronData.In_L1_Power; }
	void setAC_In_L1_Power(int16_t val) { _VictronData.In_L1_Power = val; }
	int16_t getAC_In_L1_Freq() const { return _VictronData.In_L1_Freq; }
	void setAC_In_L1_Freq(int16_t val) { _VictronData.In_L1_Freq = val; }

	uint16_t getAC_Out_L1_Voltage() const { return _VictronData.Out_L1_Voltage; }
	void setAC_Out_L1_Voltage(uint16_t val) { _VictronData.Out_L1_Voltage = val; }
	int16_t getAC_Out_L1_Current() const { return _VictronData.Out_L1_Current; }
	void setAC_Out_L1_Current(int16_t val) { _VictronData.Out_L1_Current = val; }
	int16_t getAC_Out_L1_Power() const { return _VictronData.Out_L1_Power; }
	void setAC_Out_L1_Power(int16_t val) { _VictronData.Out_L1_Power = val; }
	int16_t getAC_Out_L1_Freq() const { return _VictronData.Out_L1_Freq; }
	void setAC_Out_L1_Freq(int16_t val) { _VictronData.Out_L1_Freq = val; }

	//Quattra Alarm
	uint16_t getAlarm_Quattro_L1_VebusError() const { return _VictronData.Alarm_Quattro_L1_VebusError; }
	void setAlarm_Quattro_L1_VebusError(uint16_t val) { _VictronData.Alarm_Quattro_L1_VebusError = val; }

	uint16_t getAlarm_Quattro_L1_HighTemperature() const { return _VictronData.Alarm_Quattro_L1_HighTemperature; }
	void setAlarm_Quattro_L1_HighTemperature(uint16_t val) { _VictronData.Alarm_Quattro_L1_HighTemperature = val; }
	uint16_t getAlarm_Quattro_L1_LowBattery() const { return _VictronData.Alarm_Quattro_L1_LowBattery; }
	void setAlarm_Quattro_L1_LowBattery(uint16_t val) { _VictronData.Alarm_Quattro_L1_LowBattery = val; }
	uint16_t getAlarm_Quattro_L1_Overload() const { return _VictronData.Alarm_Quattro_L1_Overload; }
	void setAlarm_Quattro_L1_Overload(uint16_t val) { _VictronData.Alarm_Quattro_L1_Overload = val; }



	//2nd Quattra status and DC input 
	uint16_t getQuattro_L2_Status() const { return _VictronData.Quattro_L2_Status; }
	void setQuattro_L2_Status(uint16_t val) { _VictronData.Quattro_L2_Status = val; }

	uint32_t getQuattro_L2_Timestamp() const { return _VictronData.Quattro_L2_Timestamp; }
	void setQuattro_L2_Timestamp(uint32_t val) { _VictronData.Quattro_L2_Timestamp = val; }

	//Quattra AC
	uint16_t getAC_In_L2_Voltage() const { return _VictronData.In_L2_Voltage; }
	void setAC_In_L2_Voltage(uint16_t val) { _VictronData.In_L2_Voltage = val; }
	int16_t getAC_In_L2_Current() const { return _VictronData.In_L2_Current; }
	void setAC_In_L2_Current(int16_t val) { _VictronData.In_L2_Current = val; }
	int16_t getAC_In_L2_Power() const { return _VictronData.In_L2_Power; }
	void setAC_In_L2_Power(int16_t val) { _VictronData.In_L2_Power = val; }
	int16_t getAC_In_L2_Freq() const { return _VictronData.In_L2_Freq; }
	void setAC_In_L2_Freq(int16_t val) { _VictronData.In_L2_Freq = val; }


	uint16_t getAC_Out_L2_Voltage() const { return _VictronData.Out_L2_Voltage; }
	void setAC_Out_L2_Voltage(uint16_t val) { _VictronData.Out_L2_Voltage = val; }
	int16_t getAC_Out_L2_Current() const { return _VictronData.Out_L2_Current; }
	void setAC_Out_L2_Current(int16_t val) { _VictronData.Out_L2_Current = val; }
	int16_t getAC_Out_L2_Power() const { return _VictronData.Out_L2_Power; }
	void setAC_Out_L2_Power(int16_t val) { _VictronData.Out_L2_Power = val; }
	int16_t getAC_Out_L2_Freq() const { return _VictronData.Out_L2_Freq; }
	void setAC_Out_L2_Freq(int16_t val) { _VictronData.Out_L2_Freq = val; }


	//Quattra Alarm
	uint16_t getAlarm_Quattro_L2_VebusError() const { return _VictronData.Alarm_Quattro_L2_VebusError; }
	void setAlarm_Quattro_L2_VebusError(uint16_t val) { _VictronData.Alarm_Quattro_L2_VebusError = val; }
	uint16_t getAlarm_Quattro_L2_HighTemperature() const { return _VictronData.Alarm_Quattro_L2_HighTemperature; }
	void setAlarm_Quattro_L2_HighTemperature(uint16_t val) { _VictronData.Alarm_Quattro_L2_HighTemperature = val; }
	uint16_t getAlarm_Quattro_L2_LowBattery() const { return _VictronData.Alarm_Quattro_L2_LowBattery; }
	void setAlarm_Quattro_L2_LowBattery(uint16_t val) { _VictronData.Alarm_Quattro_L2_LowBattery = val; }
	uint16_t getAlarm_Quattro_L2_Overload() const { return _VictronData.Alarm_Quattro_L2_Overload; }
	void setAlarm_Quattro_L2_Overload(uint16_t val) { _VictronData.Alarm_Quattro_L2_Overload = val; }



	//Tank
	uint16_t getTank_Level() const { return _VictronData.Tank_Level; }
	void setTank_Level(uint16_t val) { _VictronData.Tank_Level = val; }
	uint16_t getTank_Status() const { return _VictronData.Tank_Status; }
	void setTank_Status(uint16_t val) { _VictronData.Tank_Status = val; }
	uint32_t getTank_Timestamp() const { return _VictronData.Tank_Timestamp; }
	void setTank_Timestamp(uint32_t val) { _VictronData.Tank_Timestamp = val; }


	//Digital Input  alarm
	uint16_t getAlarm_Digital_Input(uint16_t Num) const { return _VictronData.Alarm_Digital_Input[Num]; }
	void setAlarm_Digital_Input(uint16_t Num, uint16_t val) { _VictronData.Alarm_Digital_Input[Num] = val; }
	uint32_t getAlarm_Digital_Input_Timestamp(uint32_t Num) const { return _VictronData.Alarm_Digital_Input_Timestamp[Num]; }
	void setAlarm_Digital_Input_Timestamp(uint16_t Num, uint32_t val) { _VictronData.Alarm_Digital_Input_Timestamp[Num] = val; }


	//Wireless RuuviTag 
	uint16_t getRuuviTag_Temperature(uint16_t Num) const { return _VictronData.RuuviTag_Temperature[Num]; }
	void setRuuviTag_Temperature(uint16_t Num, uint16_t val) { _VictronData.RuuviTag_Temperature[Num] = val; }
	uint16_t getRuuviTag_Humidity(uint16_t Num) const { return _VictronData.RuuviTag_Humidity[Num]; }
	void setRuuviTag_Humidity(uint16_t Num, uint16_t val) { _VictronData.RuuviTag_Humidity[Num] = val; }
	uint16_t getRuuviTag_BatteryVoltage(uint16_t Num) const { return _VictronData.RuuviTag_BatteryVoltage[Num]; }
	void setRuuviTag_BatteryVoltage(uint16_t Num, uint16_t val) { _VictronData.RuuviTag_BatteryVoltage[Num] = val; }
	uint32_t getRuuviTag_Timestamp() const { return _VictronData.RuuviTag_Timestamp; }
	void setRuuviTag_Timestamp(uint32_t val) { _VictronData.RuuviTag_Timestamp = val; }

	//Energy Meter
	uint16_t getEM_Voltage(uint16_t Num) const { return _VictronData.EM_Voltage[Num]; }
	void setEM_Voltage(uint16_t Num, uint16_t val) { _VictronData.EM_Voltage[Num] = val; }
	int16_t getEM_Current(uint16_t Num) const { return _VictronData.EM_Current[Num]; }
	void setEM_Current(uint16_t Num, uint16_t val) { _VictronData.EM_Current[Num] = val; }
	int16_t getEM_Power(uint16_t Num) const { return _VictronData.EM_Power[Num]; }
	void setEM_Power(uint16_t Num, uint16_t val) { _VictronData.EM_Power[Num] = val; }
	int16_t getEM_Energy_Forward(uint16_t Num) const { return _VictronData.EM_Energy_Forward[Num]; }
	void setEM_Energy_Forward(uint16_t Num, uint16_t val) { _VictronData.EM_Energy_Forward[Num] = val; }
	int16_t getEM_Energy_Reverse(uint16_t Num) const { return _VictronData.EM_Energy_Reverse[Num]; }
	void setEM_Energy_Reverse(uint16_t Num, uint16_t val) { _VictronData.EM_Energy_Reverse[Num] = val; }
	uint32_t getEM_Timestamp() const { return _VictronData.EM_Timestamp; }
	void setEM_Timestamp(uint32_t val) { _VictronData.EM_Timestamp = val; }


	//BMS Battery data
	uint32_t getBatt_Timestamp() const { return _VictronData.Batt_Timestamp; }
	void setBatt_Timestamp(uint32_t val) { _VictronData.Batt_Timestamp = val; }
	uint16_t getBatt_Voltage() const { return _VictronData.Batt_Voltage; }
	void setBatt_Voltage(uint16_t val) { _VictronData.Batt_Voltage = val; }
	int16_t getBatt_Current() const { return _VictronData.Batt_Current; }
	void setBatt_Current(int16_t val) { _VictronData.Batt_Current = val; }
	int16_t getBatt_Power() const { return _VictronData.Batt_Power; }
	void setBatt_Power(int16_t val) { _VictronData.Batt_Power = val; }
	uint16_t getBatt_SOC() const { return _VictronData.Batt_SOC; }
	void setBatt_SOC(uint16_t val) { _VictronData.Batt_SOC = val; }
	uint16_t getBatt_State() const { return _VictronData.Batt_State; }
	void setBatt_State(uint16_t val) { _VictronData.Batt_State = val; }
	uint16_t getBatt_ErrorCode() const { return _VictronData.Batt_ErrorCode; }
	void setBatt_ErrorCode(uint16_t val) { _VictronData.Batt_ErrorCode = val; }
	uint16_t getBatt_TimeToGo() const { return _VictronData.System_Batt_TimeToGo; }
	void setBatt_TimeToGo(uint16_t val) { _VictronData.System_Batt_TimeToGo = val; }
	uint16_t getBatt_ConsumedAmphours() const { return _VictronData.System_Batt_ConsumedAmphours; }
	void setBatt_ConsumedAmphours(uint16_t val) { _VictronData.System_Batt_ConsumedAmphours = val; }

	//BMS battery alarm
	uint16_t getAlarm_Batt_LowVoltage() const { return _VictronData.Alarm_Batt_LowVoltage; }
	void setAlarm_Batt_LowVoltage(uint16_t val) { _VictronData.Alarm_Batt_LowVoltage = val; }
	uint16_t getAlarm_Batt_HighVoltage() const { return _VictronData.Alarm_Batt_HighVoltage; }
	void setAlarm_Batt_HighVoltage(uint16_t val) { _VictronData.Alarm_Batt_HighVoltage = val; }
	uint16_t getAlarm_Batt_LowSoc() const { return _VictronData.Alarm_Batt_LowSoc; }
	void setAlarm_Batt_LowSoc(uint16_t val) { _VictronData.Alarm_Batt_LowSoc = val; }
	uint16_t getAlarm_Batt_LowTemperature() const { return _VictronData.Alarm_Batt_LowTemperature; }
	void setAlarm_Batt_LowTemperature(uint16_t val) { _VictronData.Alarm_Batt_LowTemperature = val; }
	uint16_t getAlarm_Batt_HighTemperature() const { return _VictronData.Alarm_Batt_HighTemperature; }
	void setAlarm_Batt_HighTemperature(uint16_t val) { _VictronData.Alarm_Batt_HighTemperature = val; }
	uint16_t getAlarm_Batt_MidVoltage() const { return _VictronData.Alarm_Batt_MidVoltage; }
	void setAlarm_Batt_MidVoltage(uint16_t val) { _VictronData.Alarm_Batt_MidVoltage = val; }
	uint16_t getAlarm_Batt_FuseBlown() const { return _VictronData.Alarm_Batt_FuseBlown; }
	void setAlarm_Batt_FuseBlown(uint16_t val) { _VictronData.Alarm_Batt_FuseBlown = val; }
	uint16_t getAlarm_Batt_HighInternalTemperature() const { return _VictronData.Alarm_Batt_HighInternalTemperature; }
	void setAlarm_Batt_HighInternalTemperature(uint16_t val) { _VictronData.Alarm_Batt_HighInternalTemperature = val; }
	uint16_t getAlarm_Batt_HighChargeCurrent() const { return _VictronData.Alarm_Batt_HighChargeCurrent; }
	void setAlarm_Batt_HighChargeCurrent(uint16_t val) { _VictronData.Alarm_Batt_HighChargeCurrent = val; }
	uint16_t getAlarm_Batt_HighDischargeCurrent() const { return _VictronData.Alarm_Batt_HighDischargeCurrent; }
	void setAlarm_Batt_HighDischargeCurrent(uint16_t val) { _VictronData.Alarm_Batt_HighDischargeCurrent = val; }
	uint16_t getAlarm_Batt_CellImbalance() const { return _VictronData.Alarm_Batt_CellImbalance; }
	void setAlarm_Batt_CellImbalance(uint16_t val) { _VictronData.Alarm_Batt_CellImbalance = val; }
	uint16_t getAlarm_Batt_InternalFailure() const { return _VictronData.Alarm_Batt_InternalFailure; }
	void setAlarm_Batt_InternalFailure(uint16_t val) { _VictronData.Alarm_Batt_InternalFailure = val; }
	uint16_t getAlarm_Batt_HighChargeTemperature() const { return _VictronData.Alarm_Batt_HighChargeTemperature; }
	void setAlarm_Batt_HighChargeTemperature(uint16_t val) { _VictronData.Alarm_Batt_HighChargeTemperature = val; }
	uint16_t getAlarm_Batt_LowChargeTemperature() const { return _VictronData.Alarm_Batt_LowChargeTemperature; }
	void setAlarm_Batt_LowChargeTemperature(uint16_t val) { _VictronData.Alarm_Batt_LowChargeTemperature = val; }
	uint16_t getAlarm_Batt_LowCellVoltage() const { return _VictronData.Alarm_Batt_LowCellVoltage; }
	void setAlarm_Batt_LowCellVoltage(uint16_t val) { _VictronData.Alarm_Batt_LowCellVoltage = val; }

	//victron no comms alarm
	uint16_t getAlarm_Victron_No_Comms() const { return _VictronData.Alarm_Victron_No_Comms; }
	void setAlarm_Victron_No_Comms(uint16_t val) { _VictronData.Alarm_Victron_No_Comms = val; }

	//victron no data alarm

	QMap<int, int> getAlarm_Victron_No_Data() const { return _VictronData.Alarm_Victron_No_DataMap; }
	void setAlarm_Victron_No_Data(int key, int val) { _VictronData.Alarm_Victron_No_DataMap.insert(key, val); }
	void clearAlarm_Victron_No_Data(int key) { _VictronData.Alarm_Victron_No_DataMap.remove(key); }

private:
	struct_Victron _VictronData;

public:
	void setData(struct_Victron myData);
};

