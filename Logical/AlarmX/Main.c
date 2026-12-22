
#include <bur/plctypes.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

#define TRUE	1
#define FALSE	0



void _INIT ProgramInit(void)
{
	/* --- Група 1 --- */
	MpAlarmXCore_0.Enable		= TRUE;
	MpAlarmXHistory_0.Enable	= TRUE;
	MpAlarmXQuery_0.Enable		= TRUE;
	MpAlarmXHistory_0.Language	= "EN";

	/* --- Група 2 --- */
	MpAlarmXCore_1.Enable		= TRUE;
	MpAlarmXHistory_1.Enable	= TRUE;
	MpAlarmXQuery_1.Enable		= TRUE;
	MpAlarmXHistory_1.Language	= "EN";
}

void _CYCLIC ProgramCyclic(void)
{	
	/* ===================================================
	   ГРУПА 1 (gAlarmXCore / gAlarmXHistory)
	   =================================================== */
	MpAlarmXQuery_0.MpLink 		= &gAlarmXCore;
	MpAlarmXCore_0.MpLink 		= &gAlarmXCore;
	MpAlarmXHistory_0.MpLink	= &gAlarmXHistory;
	
	MpAlarmXHistory_0.Language	= LanguageCode;
	MpAlarmXHistory_0.DeviceName = "EXPORT_ALARMS";
	
	if (MpAlarmXHistory_0.Export && (MpAlarmXHistory_0.CommandDone || MpAlarmXHistory_0.Error))
	{
		MpAlarmXHistory_0.Export = FALSE;
	}

	/* Таймер та запит Query для 1-ї групи */
	QueryDelay.IN				= !MpAlarmXQuery_0.CommandDone;
	QueryDelay.PT				= 1000; // 1s delay
	MpAlarmXQuery_0.Execute 	= QueryDelay.Q;
	
	MpAlarmXQuery_0.Name		= "ActiveAlarms";
	MpAlarmXQuery_0.Language	= "EN";
	MpAlarmXQuery_0.ErrorReset	= MpAlarmXQuery_0.Error;
	
	TON(&QueryDelay); 
	MpAlarmXCore(&MpAlarmXCore_0);
	MpAlarmXHistory(&MpAlarmXHistory_0);
	MpAlarmXQuery(&MpAlarmXQuery_0);


	/* ===================================================
	   ГРУПА 2 (gAlarmXCore_1 / gAlarmXHistory_1)
	   =================================================== */
	MpAlarmXQuery_1.MpLink 		= &gAlarmXCore_1;
	MpAlarmXCore_1.MpLink 		= &gAlarmXCore_1;
	MpAlarmXHistory_1.MpLink	= &gAlarmXHistory_1;
	
	MpAlarmXHistory_1.Language	= LanguageCode;
	MpAlarmXHistory_1.DeviceName = "EXPORT_ACTIONS";
	
	if (MpAlarmXHistory_1.Export && (MpAlarmXHistory_1.CommandDone || MpAlarmXHistory_1.Error))
	{
		MpAlarmXHistory_1.Export = FALSE;
	}

	/* Окремий таймер та запит Query для 2-ї групи */
	QueryDelay_1.IN				= !MpAlarmXQuery_1.CommandDone;
	QueryDelay_1.PT				= 1000;
	MpAlarmXQuery_1.Execute 	= QueryDelay_1.Q;
	
	MpAlarmXQuery_1.Name		= "ActiveAlarms";
	MpAlarmXQuery_1.Language	= "EN";
	MpAlarmXQuery_1.ErrorReset	= MpAlarmXQuery_1.Error;
	
	TON(&QueryDelay_1); 
	MpAlarmXCore(&MpAlarmXCore_1);
	MpAlarmXHistory(&MpAlarmXHistory_1);
	MpAlarmXQuery(&MpAlarmXQuery_1);
}

void _EXIT ProgramExit(void)
{
	/* --- Група 1 --- */
	MpAlarmXCore_0.Enable		= FALSE;
	MpAlarmXHistory_0.Enable	= FALSE;
	MpAlarmXQuery_0.Enable		= FALSE;

	/* --- Група 2 --- */
	MpAlarmXCore_1.Enable		= FALSE;
	MpAlarmXHistory_1.Enable	= FALSE;
	MpAlarmXQuery_1.Enable		= FALSE;
}

