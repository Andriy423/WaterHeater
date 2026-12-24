
#include <bur/plctypes.h>


#define TRUE 1
#define FALSE 0

#define VALVE_STEP 10.0

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
#include "AsDefault.h"
#endif

#include <bur/plctypes.h>

void _INIT ProgramInit(void)
{
	IsSimulation = FALSE;
	BtnLock = TRUE;
	StartProg = EmergencyStop = AutoMode = OldAutoMode = FALSE;
	OpMode = 0; // 0: STOP, 1: AUTO, 2: MANUAL
	ModLock = 1;

	Tank.Temp.Config.SignalType = Heater.Temp.Config.SignalType = Heater.TempCtrl.Config.SignalType = Pump.TempOut.Config.SignalType = AI_TYPE_TEMPERATURE;
	Tank.Temp.Config.LogMin     = Heater.Temp.Config.LogMin     = Heater.TempCtrl.Config.LogMin     = Pump.TempOut.Config.LogMin     = 0.0;
	Tank.Temp.Config.LogMax     = Heater.Temp.Config.LogMax     = Heater.TempCtrl.Config.LogMax     = Pump.TempOut.Config.LogMax     = 100.0;
	Tank.Temp.Config.RawMin     = Heater.Temp.Config.RawMin     = Heater.TempCtrl.Config.RawMin     = Pump.TempOut.Config.RawMin     = 0;
	Tank.Temp.Config.RawMax     = Heater.Temp.Config.RawMax     = Heater.TempCtrl.Config.RawMax     = Pump.TempOut.Config.RawMax     = 1000;
//	Tank.Temp.Config.LL         = Heater.Temp.Config.LL         = Heater.TempCtrl.Config.LL         = Pump.TempOut.Config.LL         = -1.0;
//	Tank.Temp.Config.L          = Heater.Temp.Config.L          = Heater.TempCtrl.Config.L          = Pump.TempOut.Config.L          = -1.0;
//	Tank.Temp.Config.H          = Heater.Temp.Config.H          = Heater.TempCtrl.Config.H          = Pump.TempOut.Config.H          = 99.0;
//	Tank.Temp.Config.HH         = Heater.Temp.Config.HH         = Heater.TempCtrl.Config.HH         = Pump.TempOut.Config.HH         = 99.0;

	Tank.Level.Config.SignalType = AI_TYPE_STANDARD_MA;
	Tank.Level.Config.LogMin     = 0.0;  Tank.Level.Config.LogMax     = 100.0;
	Tank.Level.Config.MaMin      = 4.0;  Tank.Level.Config.MaMax      = 20.0;
	Tank.Level.Config.RawMin     = 6553; Tank.Level.Config.RawMax     = 32767;
	Tank.Level.Config.LL         = -1.0;
	Tank.Level.Config.L          = -1.0;
	Tank.Level.Config.H          = 90.0;
	Tank.Level.Config.HH         = 95.0;

	Pump.PressureOut.Config.SignalType = AI_TYPE_STANDARD_MA;
	Pump.PressureOut.Config.LogMin     = 0.0;  Pump.PressureOut.Config.LogMax     = 10.0;
	Pump.PressureOut.Config.MaMin      = 4.0;  Pump.PressureOut.Config.MaMax      = 20.0;
	Pump.PressureOut.Config.RawMin     = 6553; Pump.PressureOut.Config.RawMax     = 32767;
	Pump.PressureOut.Config.LL         = -1.0;
	Pump.PressureOut.Config.L          = -1.0;
	Pump.PressureOut.Config.H          = 8.0;
	Pump.PressureOut.Config.HH         = 9.0;

	Heater.ConsumptionIn.Config.SignalType = Pump.ConsumptionOut.Config.SignalType = AI_TYPE_STANDARD_MA;
	Heater.ConsumptionIn.Config.LogMin     = Pump.ConsumptionOut.Config.LogMin     = 0.0;
	Heater.ConsumptionIn.Config.LogMax     = Pump.ConsumptionOut.Config.LogMax     = 100.0;
	Heater.ConsumptionIn.Config.MaMin      = Pump.ConsumptionOut.Config.MaMin      = 4.0;
	Heater.ConsumptionIn.Config.MaMax      = Pump.ConsumptionOut.Config.MaMax      = 20.0;
	Heater.ConsumptionIn.Config.RawMin     = Pump.ConsumptionOut.Config.RawMin     = 6553;
	Heater.ConsumptionIn.Config.RawMax     = Pump.ConsumptionOut.Config.RawMax     = 32767;
	Heater.ConsumptionIn.Config.LL         = -1.0;
	Heater.ConsumptionIn.Config.L          = -1.0;
	Heater.ConsumptionIn.Config.H          = 101.0;
	Heater.ConsumptionIn.Config.HH         = 101.0;
	Pump.ConsumptionOut.Config.LL          = -1.0;
	Pump.ConsumptionOut.Config.L           = -1.0;
	Pump.ConsumptionOut.Config.H           = 99.0;
	Pump.ConsumptionOut.Config.HH          = 99.0;

	PosWaterIn.Config.SignalType = PosSteamIn.Config.SignalType = AI_TYPE_STANDARD_MA;
	PosWaterIn.Config.LogMin     = PosSteamIn.Config.LogMin     = 0.0;
	PosWaterIn.Config.LogMax     = PosSteamIn.Config.LogMax     = 100.0;
	PosWaterIn.Config.MaMin      = PosSteamIn.Config.MaMin      = 4.0;
	PosWaterIn.Config.MaMax      = PosSteamIn.Config.MaMax      = 20.0;
	PosWaterIn.Config.RawMin     = PosSteamIn.Config.RawMin     = 6553;
	PosWaterIn.Config.RawMax     = PosSteamIn.Config.RawMax     = 32767;
	PosWaterIn.Config.LL         = PosSteamIn.Config.LL         = -1.0;
	PosWaterIn.Config.L          = PosSteamIn.Config.L          = -1.0;
	PosWaterIn.Config.H          = PosSteamIn.Config.H          = 101.0;
	PosWaterIn.Config.HH         = PosSteamIn.Config.HH         = 101.0;

	dt = 0.1;
	totalVolumeIn = totalVolumeOut = 0.0;

	if (AutoLevelMin == 0.0) AutoLevelMin = 50.0;
	if (AutoTempMin == 0.0)  AutoTempMin  = 60.0;

	ManualTempHeater = 60.0;
	ManualLevel = 25.0;
	EnableManualLevel = EnableManualTemp = OldEnableManualLevel = OldEnableManualTemp = FALSE;
	ManualCmdValveHeater = ManualCmdValveOut1 = ManualCmdValveOut2 = ManualCmdValveOut3 = ManualCmdMotorPump = FALSE;
	ManualPosWater = ManualPosSteam = guiActualPosWater = guiActualPosSteam = 0.0;

	btnValveWaterMore = btnValveWaterLess = btnValveSteamMore = btnValveSteamLess = FALSE;
	btnMotorPumpStart = btnMotorPumpStop = FALSE;
	MaxLevelAlarmLimit = 90.0;

	ctrlValveHeater.dt = ctrlValveOut1.dt = ctrlValveOut2.dt = ctrlValveOut3.dt = dt;
	ctrlValveHeater.v.Config.Enable = ctrlValveOut1.v.Config.Enable = ctrlValveOut2.v.Config.Enable = ctrlValveOut3.v.Config.Enable = TRUE;
	ctrlValveHeater.v.Config.FeedbackDelay = ctrlValveOut1.v.Config.FeedbackDelay = ctrlValveOut2.v.Config.FeedbackDelay = ctrlValveOut3.v.Config.FeedbackDelay = 5.0;

	Pump.CtrlMotor.dt = Tank.CtrlMotorMixer.dt = dt;
	Pump.CtrlMotor.m.Config.Enable = Tank.CtrlMotorMixer.m.Config.Enable = TRUE;
	Pump.CtrlMotor.m.Config.FeedbackDelay = Tank.CtrlMotorMixer.m.Config.FeedbackDelay = 2.0;

	ctrlAValveWater.av.Config.Enable = ctrlAValveSteam.av.Config.Enable = TRUE;
	ctrlAValveWater.av.Config.Deadband = ctrlAValveSteam.av.Config.Deadband = 0.1;
	ctrlAValveWater.av.ManualMode = ctrlAValveSteam.av.ManualMode = FALSE;
	ctrlAValveWater.av.Setpoint = ctrlAValveSteam.av.Setpoint = 0.0;

	Tank.Level.Signal.Force            = FALSE;
	Heater.Temp.Signal.Force           = FALSE;
	Heater.TempCtrl.Signal.Force       = FALSE;
	Tank.Temp.Signal.Force             = FALSE;
	Pump.TempOut.Signal.Force          = FALSE;
	Pump.PressureOut.Signal.Force      = FALSE;
	Tank.HighLevelAlarm.Signal.Force   = FALSE;
	Heater.ConsumptionIn.Signal.Force  = FALSE;
	Pump.ConsumptionOut.Signal.Force   = FALSE;
	PosWaterIn.Signal.Force            = FALSE;
	PosSteamIn.Signal.Force            = FALSE;

	ctrlValveHeater.v.InputOpened.Signal.Force = FALSE;
	ctrlValveHeater.v.InputClosed.Signal.Force = FALSE;
	ctrlValveOut1.v.InputOpened.Signal.Force   = FALSE;
	ctrlValveOut1.v.InputClosed.Signal.Force   = FALSE;
	ctrlValveOut2.v.InputOpened.Signal.Force   = FALSE;
	ctrlValveOut2.v.InputClosed.Signal.Force   = FALSE;
	ctrlValveOut3.v.InputOpened.Signal.Force   = FALSE;
	ctrlValveOut3.v.InputClosed.Signal.Force   = FALSE;

	Pump.CtrlMotor.m.InputAlarm.Signal.Force        = FALSE;
	Pump.CtrlMotor.m.InputWork.Signal.Force         = FALSE;
	Pump.CtrlMotor.m.InputStopped.Signal.Force      = FALSE;
	Tank.CtrlMotorMixer.m.InputAlarm.Signal.Force   = FALSE;
	Tank.CtrlMotorMixer.m.InputWork.Signal.Force    = FALSE;
	Tank.CtrlMotorMixer.m.InputStopped.Signal.Force = FALSE;
	Pump.MotorFB.Signal.Force                       = FALSE;
	Tank.MotorMixerFB.Signal.Force                  = FALSE;

	PID_Heater.Enable = TRUE;
	PID_Heater.MinOut = 0.0;
	PID_Heater.MaxOut = 100.0;
	PID_Heater.Invert = FALSE;
	PID_Heater.PIDParameters.Gain = 4.0;
	PID_Heater.PIDParameters.IntegrationTime = 10.0;
	PID_Heater.PIDParameters.DerivativeTime = 0.5;
	PID_Heater.Update = TRUE;
	MTBasicsPID(&PID_Heater);
	PID_Heater.Update = FALSE;

	PID_Level.Enable = TRUE;
	PID_Level.MinOut = 0.0;
	PID_Level.MaxOut = 100.0;
	PID_Level.Invert = FALSE;
	PID_Level.PIDParameters.Gain = 3.0;
	PID_Level.PIDParameters.IntegrationTime = 10.0;
	PID_Level.PIDParameters.DerivativeTime = 0.5;
	PID_Level.Update = TRUE;
	MTBasicsPID(&PID_Level);
	PID_Level.Update = FALSE;
}

void _CYCLIC ProgramCyclic(void)
{
	int i;

	// 1. Блокування інтерфейсу та перевірка апаратної справності модулів
	BtnLock = (OpMode == 2) ? 1 : 0;
	ModLock = EmergencyStop ? FALSE : TRUE;

	BOOL moduleError = (!ModuleState[0] || !ModuleState[1] || !ModuleState[2] ||
		!ModuleState[3] || !ModuleState[4] || !ModuleState[5] ||
		!ModuleState[6]);

	if (EmergencyStop || moduleError)
	{
		OpMode = 0;
	}

	// 2. Вибір режиму роботи
	switch (OpMode)
	{
		case 1: // Автоматичний режим
			StartProg    = TRUE;
			AutoMode     = TRUE;
			ProgState[0] = 0;
			ProgState[1] = 1;
			ProgState[2] = 0;
			break;

		case 2: // Ручний режим
			StartProg    = TRUE;
			AutoMode     = FALSE;
			ProgState[0] = 0;
			ProgState[1] = 0;
			ProgState[2] = 1;
			break;

		case 0: // Зупинено
		default:
			StartProg    = FALSE;
			AutoMode     = FALSE;
			ProgState[0] = 1;
			ProgState[1] = 0;
			ProgState[2] = 0;
			break;
	}

	AutoModInverse = !AutoMode;

	// Глобальний дозвіл роботи виконавчих механізмів
	BOOL systemActive = StartProg && !EmergencyStop && !moduleError;

	// 3. Обробка фронтів кнопок (OPC UA momentaryButton)
	static BOOL oldBtnWaterMore = FALSE, oldBtnWaterLess = FALSE;
	static BOOL oldBtnSteamMore = FALSE, oldBtnSteamLess = FALSE;
	static BOOL oldBtnPumpStart = FALSE, oldBtnPumpStop  = FALSE;

	BOOL btnWaterMoreRising = btnValveWaterMore && !oldBtnWaterMore;
	BOOL btnWaterLessRising = btnValveWaterLess && !oldBtnWaterLess;
	BOOL btnSteamMoreRising = btnValveSteamMore && !oldBtnSteamMore;
	BOOL btnSteamLessRising = btnValveSteamLess && !oldBtnSteamLess;

	BOOL btnPumpStartRising = btnMotorPumpStart && !oldBtnPumpStart;
	BOOL btnPumpStopRising  = btnMotorPumpStop  && !oldBtnPumpStop;

	oldBtnWaterMore = btnValveWaterMore;
	oldBtnWaterLess = btnValveWaterLess;
	oldBtnSteamMore = btnValveSteamMore;
	oldBtnSteamLess = btnValveSteamLess;
	oldBtnPumpStart = btnMotorPumpStart;
	oldBtnPumpStop  = btnMotorPumpStop;

	static BOOL oldManHeater = FALSE, oldManOut1 = FALSE, oldManOut2 = FALSE, oldManOut3 = FALSE;

	// 4. Обробка аналогових і дискретних входів
	AISignalHandling(&Tank.Level);
	AISignalHandling(&Heater.Temp);
	AISignalHandling(&Heater.TempCtrl);
	AISignalHandling(&Tank.Temp);
	AISignalHandling(&Pump.TempOut);
	AISignalHandling(&Pump.PressureOut);
	AISignalHandling(&Heater.ConsumptionIn);
	AISignalHandling(&Pump.ConsumptionOut);
	AISignalHandling(&PosWaterIn);
	AISignalHandling(&PosSteamIn);

	guiActualPosWater = PosWaterIn.Signal.LogVal;
	guiActualPosSteam = PosSteamIn.Signal.LogVal;

	// Входи моторів (InputWork, InputStopped, InputAlarm) обробляються всередині MotorCtrl
	DISignalHandling(&Pump.MotorFB);
	DISignalHandling(&Tank.MotorMixerFB);
	DISignalHandling(&Tank.HighLevelAlarm);

	// 5. Лічильники об'єму
	if (systemActive)
	{
		totalVolumeIn  += (Heater.ConsumptionIn.Signal.LogVal / 3600.0) * dt;
		totalVolumeOut += (Pump.ConsumptionOut.Signal.LogVal  / 3600.0) * dt;
	}

	REAL targetWaterSetpoint = 0.0, targetSteamSetpoint = 0.0;
	BOOL reqPump = FALSE;

	// 6. Основна логіка режимів
	if (!systemActive)
	{
		AutoMode = FALSE;
		ManualCmdValveHeater = ManualCmdValveOut1 = ManualCmdValveOut2 = ManualCmdValveOut3 = FALSE;
		oldManHeater = oldManOut1 = oldManOut2 = oldManOut3 = FALSE;
		ManualCmdMotorPump = FALSE;
		ManualPosWater = ManualPosSteam = 0.0;

		// При зупинці програми повністю блокуємо всі блоки керування
		ctrlValveHeater.v.Cmd = VALVE_CMD_NONE;
		ctrlValveOut1.v.Cmd   = VALVE_CMD_NONE;
		ctrlValveOut2.v.Cmd   = VALVE_CMD_NONE;
		ctrlValveOut3.v.Cmd   = VALVE_CMD_NONE;

		PID_Heater.EnableTracking = TRUE;
		PID_Heater.TrackingValue  = 0.0;
		PID_Level.EnableTracking  = TRUE;
		PID_Level.TrackingValue   = 0.0;

		targetWaterSetpoint = 0.0;
		targetSteamSetpoint = 0.0;
	}
	else if (AutoMode)
	{
		// Обмеження уставок
		if (AutoLevelMin < Tank.Level.Config.LogMin)      AutoLevelMin = Tank.Level.Config.LogMin;
		else if (AutoLevelMin > Tank.Level.Config.LogMax) AutoLevelMin = Tank.Level.Config.LogMax;

		if (AutoTempMin < 0.0)        AutoTempMin = 0.0;
		else if (AutoTempMin > 100.0) AutoTempMin = 100.0;

		// Автоматичне відкриття базових клапанів
		if (ctrlValveHeater.v.State == VALVE_CLOSED) ctrlValveHeater.v.Cmd = VALVE_CMD_OPEN;
		if (ctrlValveOut1.v.State   == VALVE_CLOSED) ctrlValveOut1.v.Cmd   = VALVE_CMD_OPEN;

		// Ручне керування вихідними клапанами 2 і 3 в авторежимі
		if (ManualCmdValveOut2 != oldManOut2)
		{
			ctrlValveOut2.v.Cmd = ManualCmdValveOut2 ? VALVE_CMD_OPEN : VALVE_CMD_CLOSE;
			oldManOut2 = ManualCmdValveOut2;
		}
		if (ManualCmdValveOut3 != oldManOut3)
		{
			ctrlValveOut3.v.Cmd = ManualCmdValveOut3 ? VALVE_CMD_OPEN : VALVE_CMD_CLOSE;
			oldManOut3 = ManualCmdValveOut3;
		}

		reqPump = TRUE;

		ManualCmdValveHeater = TRUE;
		ManualCmdValveOut1   = TRUE;
		oldManHeater         = TRUE;
		oldManOut1           = TRUE;
		ManualCmdMotorPump   = reqPump;

		ManualPosWater = ctrlAValveWater.av.Setpoint;
		ManualPosSteam = ctrlAValveSteam.av.Setpoint;

		PID_Level.ActValue       = Tank.Level.Signal.LogVal;
		PID_Level.SetValue       = AutoLevelMin;
		PID_Level.EnableTracking = FALSE;

		PID_Heater.ActValue       = Tank.Temp.Signal.LogVal;
		PID_Heater.SetValue       = AutoTempMin;
		PID_Heater.EnableTracking = FALSE;
	}
	else // Ручний режим
	{
		// Безшовний перехід з Auto в Manual
		if (OldAutoMode)
		{
			ManualCmdValveHeater = (ctrlValveHeater.v.State == VALVE_OPENED || ctrlValveHeater.v.State == VALVE_OPENING);
			ManualCmdValveOut1   = (ctrlValveOut1.v.State   == VALVE_OPENED || ctrlValveOut1.v.State   == VALVE_OPENING);
			ManualCmdValveOut2   = (ctrlValveOut2.v.State   == VALVE_OPENED || ctrlValveOut2.v.State   == VALVE_OPENING);
			ManualCmdValveOut3   = (ctrlValveOut3.v.State   == VALVE_OPENED || ctrlValveOut3.v.State   == VALVE_OPENING);

			oldManHeater = ManualCmdValveHeater;
			oldManOut1   = ManualCmdValveOut1;
			oldManOut2   = ManualCmdValveOut2;
			oldManOut3   = ManualCmdValveOut3;

			ManualPosWater = ctrlAValveWater.av.Setpoint;
			ManualPosSteam = ctrlAValveSteam.av.Setpoint;
		}

		// Команди на дискретні клапани
		if (ManualCmdValveHeater != oldManHeater)
		{
			ctrlValveHeater.v.Cmd = ManualCmdValveHeater ? VALVE_CMD_OPEN : VALVE_CMD_CLOSE;
			oldManHeater = ManualCmdValveHeater;
		}
		if (ManualCmdValveOut1 != oldManOut1)
		{
			ctrlValveOut1.v.Cmd = ManualCmdValveOut1 ? VALVE_CMD_OPEN : VALVE_CMD_CLOSE;
			oldManOut1 = ManualCmdValveOut1;
		}
		if (ManualCmdValveOut2 != oldManOut2)
		{
			ctrlValveOut2.v.Cmd = ManualCmdValveOut2 ? VALVE_CMD_OPEN : VALVE_CMD_CLOSE;
			oldManOut2 = ManualCmdValveOut2;
		}
		if (ManualCmdValveOut3 != oldManOut3)
		{
			ctrlValveOut3.v.Cmd = ManualCmdValveOut3 ? VALVE_CMD_OPEN : VALVE_CMD_CLOSE;
			oldManOut3 = ManualCmdValveOut3;
		}

		// Керування насосом: працює і від momentaryButton (OPC UA), і напряму через ManualCmdMotorPump
		if (btnPumpStartRising) ManualCmdMotorPump = TRUE;
		if (btnPumpStopRising)  ManualCmdMotorPump = FALSE;
		reqPump = ManualCmdMotorPump;

		// Керування аналоговими клапанами кроками
		if (btnWaterMoreRising) ManualPosWater += VALVE_STEP;
		if (btnWaterLessRising) ManualPosWater = (ManualPosWater <= VALVE_STEP) ? 0.0 : (ManualPosWater - VALVE_STEP);
		if (ManualPosWater > 100.0)     ManualPosWater = 100.0;
		else if (ManualPosWater < 0.0)  ManualPosWater = 0.0;

		if (btnSteamMoreRising) ManualPosSteam += VALVE_STEP;
		if (btnSteamLessRising) ManualPosSteam = (ManualPosSteam <= VALVE_STEP) ? 0.0 : (ManualPosSteam - VALVE_STEP);
		if (ManualPosSteam > 100.0)     ManualPosSteam = 100.0;
		else if (ManualPosSteam < 0.0)  ManualPosSteam = 0.0;

		targetWaterSetpoint = ManualPosWater;
		targetSteamSetpoint = ManualPosSteam;

		PID_Heater.EnableTracking = TRUE;
		PID_Heater.TrackingValue  = ManualPosSteam;
		PID_Level.EnableTracking  = TRUE;
		PID_Level.TrackingValue   = ManualPosWater;
	}

	// 7. Блокування насоса при першому відкритті клапанів Out2/Out3
	static BOOL oldOut23Off = TRUE;
	BOOL isOut2Active = (ctrlValveOut2.v.Cmd == VALVE_CMD_OPEN || ctrlValveOut2.v.State == VALVE_OPENED || ctrlValveOut2.v.State == VALVE_OPENING);
	BOOL isOut3Active = (ctrlValveOut3.v.Cmd == VALVE_CMD_OPEN || ctrlValveOut3.v.State == VALVE_OPENED || ctrlValveOut3.v.State == VALVE_OPENING);
	BOOL out23OffNow  = (!isOut2Active && !isOut3Active);

	if (oldOut23Off && !out23OffNow)
	{
		ManualCmdMotorPump = FALSE;
		reqPump = FALSE;
	}
	oldOut23Off = out23OffNow;

	// 8. ПІД-регулятори та обмеження по температурі
	MTBasicsPID(&PID_Level);
	MTBasicsPID(&PID_Heater);

	if (systemActive && AutoMode && !PID_Level.TrackingActive)
	{
		targetWaterSetpoint = (PID_Level.Out < 1.5) ? 0.0 : PID_Level.Out;
	}

	if (systemActive && AutoMode && !PID_Heater.TrackingActive)
	{
		targetSteamSetpoint = (PID_Heater.Out < 1.5) ? 0.0 : PID_Heater.Out;

		REAL maxHeaterTemp = (Heater.Temp.Signal.LogVal > Heater.TempCtrl.Signal.LogVal)
			? Heater.Temp.Signal.LogVal
			: Heater.TempCtrl.Signal.LogVal;

		if (maxHeaterTemp >= 95.0)
		{
			targetSteamSetpoint = 0.0;
		}
		else if (maxHeaterTemp > 85.0)
		{
			REAL limitOut = (95.0 - maxHeaterTemp) * 10.0;
			if (targetSteamSetpoint > limitOut) targetSteamSetpoint = limitOut;
		}
	}

	// 9. Технологічні захисти (сухий хід, закрита магістраль, перелив)
	REAL minLevelLimit = Tank.Level.Config.LogMin + (Tank.Level.Config.LogMax - Tank.Level.Config.LogMin) * 0.05;
	if (Tank.Level.Signal.LogVal < minLevelLimit)
	{
		reqPump = FALSE;
		ManualCmdMotorPump = FALSE;
	}

	BOOL isOutOpen = (ctrlValveOut1.v.Cmd == VALVE_CMD_OPEN || ctrlValveOut1.v.State == VALVE_OPENED || ctrlValveOut1.v.State == VALVE_OPENING) &&
		(isOut2Active || isOut3Active);

	if (reqPump && !isOutOpen)
	{
		reqPump = FALSE;
		ManualCmdMotorPump = FALSE;
	}

	if (Tank.HighLevelAlarm.Signal.LogVal)
	{
		if (ctrlValveHeater.v.State != VALVE_CLOSED && ctrlValveHeater.v.State != VALVE_CLOSING)
			ctrlValveHeater.v.Cmd = VALVE_CMD_CLOSE;

		ManualCmdValveHeater = FALSE;
		oldManHeater         = FALSE;
		targetWaterSetpoint  = 0.0;

		PID_Level.EnableTracking = TRUE;
		PID_Level.TrackingValue  = 0.0;
	}

	// 10. Формування команд для моторів (Pump та Mixer)
	if (!systemActive)
	{
		reqPump = FALSE;
		Pump.CtrlMotor.m.Cmd      = MOTOR_CMD_NONE;
		Tank.CtrlMotorMixer.m.Cmd = MOTOR_CMD_NONE;
	}
	else
	{
		if (Pump.CtrlMotor.m.State == MOTOR_ERROR)
		{
			if (!reqPump || btnPumpStopRising)
				Pump.CtrlMotor.m.Cmd = MOTOR_CMD_RESET;
		}
		else if (reqPump)
		{
			if (Pump.CtrlMotor.m.State == MOTOR_STOPPED || Pump.CtrlMotor.m.State == MOTOR_STOPPING)
				Pump.CtrlMotor.m.Cmd = MOTOR_CMD_START;
		}
		else
		{
			if (Pump.CtrlMotor.m.State == MOTOR_WORKING || Pump.CtrlMotor.m.State == MOTOR_STARTING)
				Pump.CtrlMotor.m.Cmd = MOTOR_CMD_STOP;
		}

		BOOL reqMixer = (Tank.Level.Signal.LogVal >= minLevelLimit);

		if (Tank.CtrlMotorMixer.m.State == MOTOR_ERROR)
		{
			if (!reqMixer)
				Tank.CtrlMotorMixer.m.Cmd = MOTOR_CMD_RESET;
		}
		else if (reqMixer)
		{
			if (Tank.CtrlMotorMixer.m.State == MOTOR_STOPPED || Tank.CtrlMotorMixer.m.State == MOTOR_STOPPING)
				Tank.CtrlMotorMixer.m.Cmd = MOTOR_CMD_START;
		}
		else
		{
			if (Tank.CtrlMotorMixer.m.State == MOTOR_WORKING || Tank.CtrlMotorMixer.m.State == MOTOR_STARTING)
				Tank.CtrlMotorMixer.m.Cmd = MOTOR_CMD_STOP;
		}
	}

	// 11. Передача дозволу Enable та виклик функціональних блоків виконавчих механізмів
	ctrlValveHeater.v.Config.Enable = systemActive;
	ctrlValveOut1.v.Config.Enable   = systemActive;
	ctrlValveOut2.v.Config.Enable   = systemActive;
	ctrlValveOut3.v.Config.Enable   = systemActive;

	Pump.CtrlMotor.m.Config.Enable      = systemActive;
	Tank.CtrlMotorMixer.m.Config.Enable = systemActive;

	ctrlAValveWater.av.Setpoint = (targetWaterSetpoint > 100.0) ? 100.0 : ((targetWaterSetpoint < 0.0) ? 0.0 : targetWaterSetpoint);
	ctrlAValveSteam.av.Setpoint = (targetSteamSetpoint > 100.0) ? 100.0 : ((targetSteamSetpoint < 0.0) ? 0.0 : targetSteamSetpoint);

	OldAutoMode = AutoMode;

	ctrlAValveWater.av.CurrentPosition = PosWaterIn.Signal.LogVal;
	ctrlAValveSteam.av.CurrentPosition = PosSteamIn.Signal.LogVal;

	ValveCtrl(&ctrlValveHeater);
	ValveCtrl(&ctrlValveOut1);
	ValveCtrl(&ctrlValveOut2);
	ValveCtrl(&ctrlValveOut3);

	MotorCtrl(&Pump.CtrlMotor);
	MotorCtrl(&Tank.CtrlMotorMixer);

	AValveCtrl(&ctrlAValveWater);
	AValveCtrl(&ctrlAValveSteam);

	// 12. Примусове дозакриття аналогових клапанів при нульовій уставці (лише коли програма активна)
	if (systemActive)
	{
		if (ctrlAValveWater.av.Setpoint <= 0.1 && PosWaterIn.Signal.LogVal > 0.0)
		{
			ctrlAValveWater.av.OutputMore.Signal.LogVal = FALSE;
			ctrlAValveWater.av.OutputLess.Signal.LogVal = TRUE;
		}

		if (ctrlAValveSteam.av.Setpoint <= 0.1 && PosSteamIn.Signal.LogVal > 0.0)
		{
			ctrlAValveSteam.av.OutputMore.Signal.LogVal = FALSE;
			ctrlAValveSteam.av.OutputLess.Signal.LogVal = TRUE;
		}
	}

	// 13. Оновлення дискретних виходів із жорстким блокуванням при зупинці програми
	if (!systemActive)
	{
		ctrlValveHeater.v.OutputOpen.Signal.LogVal  = FALSE;
		ctrlValveHeater.v.OutputClose.Signal.LogVal = FALSE;
		ctrlValveOut1.v.OutputOpen.Signal.LogVal    = FALSE;
		ctrlValveOut1.v.OutputClose.Signal.LogVal   = FALSE;
		ctrlValveOut2.v.OutputOpen.Signal.LogVal    = FALSE;
		ctrlValveOut2.v.OutputClose.Signal.LogVal   = FALSE;
		ctrlValveOut3.v.OutputOpen.Signal.LogVal    = FALSE;
		ctrlValveOut3.v.OutputClose.Signal.LogVal   = FALSE;

		AValveColdWaterMore.Signal.LogVal = FALSE;
		AValveColdWaterLess.Signal.LogVal = FALSE;
		AValveSteamMore.Signal.LogVal     = FALSE;
		AValveSteamLess.Signal.LogVal     = FALSE;
		MotorPumpRun.Signal.LogVal        = FALSE;
		MotorMixerRun.Signal.LogVal       = FALSE;
	}
	else
	{
		AValveColdWaterMore.Signal.LogVal = ctrlAValveWater.av.OutputMore.Signal.LogVal;
		AValveColdWaterLess.Signal.LogVal = ctrlAValveWater.av.OutputLess.Signal.LogVal;
		AValveSteamMore.Signal.LogVal     = ctrlAValveSteam.av.OutputMore.Signal.LogVal;
		AValveSteamLess.Signal.LogVal     = ctrlAValveSteam.av.OutputLess.Signal.LogVal;
		MotorPumpRun.Signal.LogVal        = Pump.CtrlMotor.m.OutputRun.Signal.LogVal;
		MotorMixerRun.Signal.LogVal       = Tank.CtrlMotorMixer.m.OutputRun.Signal.LogVal;
	}

	DOSignalHandling(&AValveColdWaterMore);
	DOSignalHandling(&AValveColdWaterLess);
	DOSignalHandling(&AValveSteamMore);
	DOSignalHandling(&AValveSteamLess);
	DOSignalHandling(&MotorPumpRun);
	DOSignalHandling(&MotorMixerRun);

	// 14. Візуалізація рівня та аварійних індикаторів
	REAL levelRange = Tank.Level.Config.LogMax - Tank.Level.Config.LogMin;
	REAL levelPct   = (levelRange > 0.0)
		? (((Tank.Level.Signal.LogVal - Tank.Level.Config.LogMin) / levelRange) * 100.0)
		: 0.0;

	if (levelPct < 0.0)        levelPct = 0.0;
	else if (levelPct > 100.0) levelPct = 100.0;

	Tank.LevelViz = (USINT)levelPct;

	rectAlarm[0] = (Heater.TempCtrl.Signal.LogVal >= Heater.TempCtrl.Config.H) ||
		(Heater.TempCtrl.Signal.LogVal <= Heater.TempCtrl.Config.L);

	rectAlarm[1] = (Tank.Temp.Signal.LogVal >= Tank.Temp.Config.H) ||
		(Tank.Temp.Signal.LogVal <= Tank.Temp.Config.L);

	rectAlarm[2] = (Pump.TempOut.Signal.LogVal >= Pump.TempOut.Config.H) ||
		(Pump.TempOut.Signal.LogVal <= Pump.TempOut.Config.L);

	rectAlarm[3] = (Pump.PressureOut.Signal.LogVal >= Pump.PressureOut.Config.H) ||
		(Pump.PressureOut.Signal.LogVal <= Pump.PressureOut.Config.L);

	rectAlarm[4] = (Heater.ConsumptionIn.Signal.LogVal >= Heater.ConsumptionIn.Config.H) ||
		(Heater.ConsumptionIn.Signal.LogVal <= Heater.ConsumptionIn.Config.L);

	rectAlarm[5] = (Pump.ConsumptionOut.Signal.LogVal >= Pump.ConsumptionOut.Config.H) ||
		(Pump.ConsumptionOut.Signal.LogVal <= Pump.ConsumptionOut.Config.L);

	for (i = 0; i < 6; i++)
	{
		rectNormal[i] = !rectAlarm[i];
	}
}


void _EXIT ProgramExit(void)
{

}

