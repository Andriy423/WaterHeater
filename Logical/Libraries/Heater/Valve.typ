
TYPE
	ValveCmdEnum : 
		(
		VALVE_CMD_NONE,
		VALVE_CMD_OPEN,
		VALVE_CMD_CLOSE
		);
	ValveStateEnum : 
		(
		VALVE_CLOSED,
		VALVE_OPENING,
		VALVE_OPENED,
		VALVE_CLOSING,
		VALVE_ERROR
		);
	ValveConfig : 	STRUCT 
		Enable : BOOL;
		FeedbackDelay : REAL;
	END_STRUCT;
	ValveErrors : 	STRUCT 
		ErrOpen : BOOL;
		ErrClose : BOOL;
		LoseFeedback : BOOL;
	END_STRUCT;
	ValveStruct : 	STRUCT 
		State : ValveStateEnum;
		Cmd : ValveCmdEnum;
		Config : ValveConfig;
		Errors : ValveErrors;
		TimerFB : REAL;
		InputOpened : DISignalHandling;
		InputClosed : DISignalHandling;
		OutputOpen : DOSignalHandling;
		OutputClose : DOSignalHandling;
	END_STRUCT;
END_TYPE
