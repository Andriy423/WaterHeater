
TYPE
	DigitalSignal_typ : 	STRUCT 
		LogVal : BOOL;
		PhysVal : BOOL;
		PrepVal : BOOL;
		Force : BOOL;
		IntermediateValue : BOOL;
	END_STRUCT;
	AISignalTypeEnum : 
		(
		AI_TYPE_TEMPERATURE,
		AI_TYPE_STANDARD_MA
		);
	AnalogSignal_typ : 	STRUCT 
		LogVal : REAL;
		PhysVal : INT;
		PrepVal : REAL;
		Force : BOOL;
		MaVal : REAL;
		HH : BOOL;
		H : BOOL;
		L : BOOL;
		LL : BOOL;
	END_STRUCT;
	DigitalSignalConfig_typ : 	STRUCT 
		Inverse : BOOL;
	END_STRUCT;
	AnalogSignalConfig_typ : 	STRUCT 
		LogMin : REAL;
		LogMax : REAL;
		HH : REAL;
		H : REAL;
		L : REAL;
		LL : REAL;
		RawMin : INT;
		RawMax : INT;
		MaMin : REAL;
		MaMax : REAL;
		SignalType : AISignalTypeEnum;
		Deadband : REAL;
	END_STRUCT;
END_TYPE
