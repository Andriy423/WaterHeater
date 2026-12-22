
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

#define TRUE 1
#define FALSE 0

#define VALVE_STEP 10.0

void _INIT ProgramInit(void)
{
	
}

void _CYCLIC SimulationCyclic(void)
{
	if (!IsSimulation) {
		return;
	}

	REAL valveSpeed = 10.0 * dt;

	if (AValveColdWaterMore.Signal.PhysVal) simPosWaterIn += valveSpeed;
	if (AValveColdWaterLess.Signal.PhysVal) simPosWaterIn -= valveSpeed;
	if (AValveSteamMore.Signal.PhysVal)     simPosSteamIn += valveSpeed;
	if (AValveSteamLess.Signal.PhysVal)     simPosSteamIn -= valveSpeed;

	if (EmergencyStop || !StartProg) {
		if (simPosWaterIn > 0.0) simPosWaterIn -= (valveSpeed * 2.0);
		if (simPosSteamIn > 0.0) simPosSteamIn -= (valveSpeed * 2.0);
	}

	if (simPosWaterIn > 100.0) simPosWaterIn = 100.0; else if (simPosWaterIn < 0.0) simPosWaterIn = 0.0;
	if (simPosSteamIn > 100.0) simPosSteamIn = 100.0; else if (simPosSteamIn < 0.0) simPosSteamIn = 0.0;

	guiActualPosWater = PosWaterIn.Signal.LogVal;
	guiActualPosSteam = PosSteamIn.Signal.LogVal;

	if (ctrlValveHeater.v.OutputOpen.Signal.LogVal) {
		flowIn = (PosWaterIn.Signal.LogVal <= 50.0)
			? (PosWaterIn.Signal.LogVal / 50.0) * (Heater.ConsumptionIn.Config.LogMax * 0.35)
			: (Heater.ConsumptionIn.Config.LogMax * 0.35) + ((PosWaterIn.Signal.LogVal - 50.0) / 50.0) * (Heater.ConsumptionIn.Config.LogMax * 0.65);
	} else {
		flowIn = 0.0;
	}

	REAL openOutCount = (ctrlValveOut2.v.OutputOpen.Signal.LogVal ? 1.0 : 0.0) + (ctrlValveOut3.v.OutputOpen.Signal.LogVal ? 1.0 : 0.0);

	if (Pump.CtrlMotor.m.OutputRun.Signal.LogVal && ctrlValveOut1.v.OutputOpen.Signal.LogVal) {
		flowOut = (openOutCount == 1.0)
			? (Pump.ConsumptionOut.Config.LogMax * 0.5)
			: ((openOutCount == 2.0) ? (Pump.ConsumptionOut.Config.LogMax * 0.8) : 0.0);
	} else {
		flowOut = 0.0;
	}

	REAL simTimeFactor = 15.0;
	REAL deltaFlow = (flowIn - flowOut) / 3600.0;

	Tank.simLevel += deltaFlow * dt * simTimeFactor;

	if (Tank.simLevel > Tank.Level.Config.LogMax) Tank.simLevel = Tank.Level.Config.LogMax;
	else if (Tank.simLevel < Tank.Level.Config.LogMin) Tank.simLevel = Tank.Level.Config.LogMin;

	Tank.HighLevelAlarm.Signal.PrepVal = (Tank.simLevel >= MaxLevelAlarmLimit);

	steamPower = PosSteamIn.Signal.LogVal * 12.0;

	REAL targetHeaterTemp = TempColdWaterIn + (steamPower / ((flowIn * 0.05) + 1.0));
	if (targetHeaterTemp > Heater.Temp.Config.LogMax) targetHeaterTemp = Heater.Temp.Config.LogMax;

	Heater.simTemp += (targetHeaterTemp - Heater.simTemp) * 0.5 * dt;

	if (Heater.simTemp > Heater.Temp.Config.LogMax) Heater.simTemp = Heater.Temp.Config.LogMax;
	else if (Heater.simTemp < TempColdWaterIn) Heater.simTemp = TempColdWaterIn;

	Heater.simTempCtrl += (Heater.simTemp - Heater.simTempCtrl) * 0.8 * dt;
	if (Heater.simTempCtrl > Heater.TempCtrl.Config.LogMax) Heater.simTempCtrl = Heater.TempCtrl.Config.LogMax;
	else if (Heater.simTempCtrl < TempColdWaterIn) Heater.simTempCtrl = TempColdWaterIn;

	REAL tankVolume = Tank.simLevel;
	if (tankVolume < 5.0) tankVolume = 5.0;

	REAL mixFactor = Tank.CtrlMotorMixer.m.OutputRun.Signal.LogVal ? 1.0 : 0.3;

	if (flowIn > 0.01) {
		REAL tempRate = (flowIn * (Heater.simTemp - Tank.simTemp)) / tankVolume;
		Tank.simTemp += tempRate * 0.005 * dt * mixFactor;
	} else if (steamPower > 0.0) {
		Tank.simTemp += (steamPower / tankVolume) * 0.005 * dt * mixFactor;
	}

	Tank.simTemp -= (Tank.simTemp - TempColdWaterIn) * 0.001 * dt;

	if (Tank.simTemp < TempColdWaterIn) Tank.simTemp = TempColdWaterIn;
	else if (Tank.simTemp > Tank.Temp.Config.LogMax) Tank.simTemp = Tank.Temp.Config.LogMax;

	REAL targetPressure = Pump.CtrlMotor.m.OutputRun.Signal.LogVal
		? ((!ctrlValveOut1.v.OutputOpen.Signal.LogVal || openOutCount == 0.0)
		? (Pump.PressureOut.Config.LogMax * 0.6)
		: (Pump.PressureOut.Config.LogMax * 0.35 - openOutCount * 0.05 * Pump.PressureOut.Config.LogMax))
		: 0.0;
	Pump.simPressure += (targetPressure - Pump.simPressure) * 0.5 * dt;

	if (Pump.CtrlMotor.m.OutputRun.Signal.LogVal) Pump.simTemp += (Tank.simTemp - Pump.simTemp) * 0.4 * dt;
	else Pump.simTemp -= (Pump.simTemp - TempColdWaterIn) * 0.01 * dt;

	Pump.CtrlMotor.m.InputWork.Signal.PrepVal    = Pump.CtrlMotor.m.OutputRun.Signal.LogVal;
	Pump.CtrlMotor.m.InputStopped.Signal.PrepVal = !Pump.CtrlMotor.m.OutputRun.Signal.LogVal;
	Pump.CtrlMotor.m.InputAlarm.Signal.PrepVal   = 0;

	Tank.CtrlMotorMixer.m.InputWork.Signal.PrepVal    = Tank.CtrlMotorMixer.m.OutputRun.Signal.LogVal;
	Tank.CtrlMotorMixer.m.InputStopped.Signal.PrepVal = !Tank.CtrlMotorMixer.m.OutputRun.Signal.LogVal;
	Tank.CtrlMotorMixer.m.InputAlarm.Signal.PrepVal   = 0;

	ctrlValveHeater.v.InputOpened.Signal.PrepVal = ctrlValveHeater.v.OutputOpen.Signal.LogVal;
	ctrlValveHeater.v.InputClosed.Signal.PrepVal = !ctrlValveHeater.v.OutputOpen.Signal.LogVal;

	ctrlValveOut1.v.InputOpened.Signal.PrepVal   = ctrlValveOut1.v.OutputOpen.Signal.LogVal;
	ctrlValveOut1.v.InputClosed.Signal.PrepVal   = !ctrlValveOut1.v.OutputOpen.Signal.LogVal;

	ctrlValveOut2.v.InputOpened.Signal.PrepVal   = ctrlValveOut2.v.OutputOpen.Signal.LogVal;
	ctrlValveOut2.v.InputClosed.Signal.PrepVal   = !ctrlValveOut2.v.OutputOpen.Signal.LogVal;

	ctrlValveOut3.v.InputOpened.Signal.PrepVal   = ctrlValveOut3.v.OutputOpen.Signal.LogVal;
	ctrlValveOut3.v.InputClosed.Signal.PrepVal   = !ctrlValveOut3.v.OutputOpen.Signal.LogVal;

	Pump.MotorFB.Signal.PrepVal       = Pump.CtrlMotor.m.InputWork.Signal.PrepVal;
	Tank.MotorMixerFB.Signal.PrepVal  = Tank.CtrlMotorMixer.m.InputWork.Signal.PrepVal;
}

void _EXIT ProgramExit(void)
{

}

