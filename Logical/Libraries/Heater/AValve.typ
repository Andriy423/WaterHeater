
TYPE
	AValveCmdEnum : 
		(
		AVALVE_CMD_NONE,
		AVALVE_CMD_OPEN_STEP,
		AVALVE_CMD_CLOSE_STEP
		);
	AValveStateEnum : 
		(
		AVALVE_IN_POSITION,
		AVALVE_OPENING,
		AVALVE_CLOSING,
		AVALVE_ERROR
		);
	AValveConfig : 	STRUCT 
		Enable : BOOL;
		Deadband : REAL;
	END_STRUCT;
	AValveStruct : 	STRUCT 
		State : AValveStateEnum;
		Cmd : AValveCmdEnum;
		Config : AValveConfig;
		Setpoint : REAL;
		CurrentPosition : INT;
		ManualMode : BOOL;
		OutputMore : DOSignalHandling;
		OutputLess : DOSignalHandling;
	END_STRUCT;
END_TYPE
