
TYPE
	Heater_typ : 	STRUCT 
		Temp : AISignalHandling;
		TempCtrl : AISignalHandling;
		ConsumptionIn : AISignalHandling;
		simTemp : REAL;
		simTempCtrl : REAL;
		simPosSteam : REAL;
		oldTempPrepVal : REAL;
		oldTempCtrlPrepVal : REAL;
		oldConsumptionInPrepVal : REAL;
	END_STRUCT;
	Tank_typ : 	STRUCT 
		Temp : AISignalHandling;
		Level : AISignalHandling;
		HighLevelAlarm : DISignalHandling;
		CtrlMotorMixer : MotorCtrl;
		MotorMixerFB : DISignalHandling;
		simLevel : REAL;
		simTemp : REAL;
		oldLevelPrepVal : REAL;
		oldTempPrepVal : REAL;
		LevelViz : USINT;
	END_STRUCT;
	Pump_typ : 	STRUCT 
		TempOut : AISignalHandling;
		PressureOut : AISignalHandling;
		ConsumptionOut : AISignalHandling;
		CtrlMotor : MotorCtrl;
		MotorFB : DISignalHandling;
		MotorRun : DOSignalHandling;
		simTemp : REAL;
		simPressure : REAL;
		oldTempOutPrepVal : REAL;
		oldPressureOutPrepVal : REAL;
		oldConsumptionOutPrepVal : REAL;
	END_STRUCT;
END_TYPE
