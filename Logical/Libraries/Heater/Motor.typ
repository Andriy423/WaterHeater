
TYPE
	MotorCmdEnum : 
		(
		MOTOR_CMD_NONE,
		MOTOR_CMD_START,
		MOTOR_CMD_STOP,
		MOTOR_CMD_RESET
		);
	MotorConfig : 	STRUCT 
		Enable : BOOL;
		FeedbackDelay : REAL;
	END_STRUCT;
	MotorErrors : 	STRUCT 
		Alarm : BOOL;
		StartTimeout : BOOL;
		LoseFeedback : BOOL;
		StopTimeout : BOOL;
	END_STRUCT;
	MotorStateEnum : 
		(
		MOTOR_STOPPED,
		MOTOR_STARTING,
		MOTOR_WORKING,
		MOTOR_STOPPING,
		MOTOR_ERROR
		);
	MotorStruct : 	STRUCT 
		State : MotorStateEnum;
		Cmd : MotorCmdEnum;
		Config : MotorConfig;
		Errors : MotorErrors;
		TimerFB : REAL;
		InputAlarm : DISignalHandling;
		InputWork : DISignalHandling;
		InputStopped : DISignalHandling;
		OutputStop : DOSignalHandling;
		OutputRun : DOSignalHandling;
	END_STRUCT;
END_TYPE
