/* Automation Studio generated header file */
/* Do not edit ! */

#ifndef _BUR_1797947200_1_
#define _BUR_1797947200_1_

#include <bur/plctypes.h>

/* Datatypes and datatypes of function blocks */
typedef struct Heater_typ
{	struct AISignalHandling Temp;
	struct AISignalHandling TempCtrl;
	struct AISignalHandling ConsumptionIn;
	float simTemp;
	float simTempCtrl;
	float simPosSteam;
	float oldTempPrepVal;
	float oldTempCtrlPrepVal;
	float oldConsumptionInPrepVal;
} Heater_typ;

typedef struct Tank_typ
{	struct AISignalHandling Temp;
	struct AISignalHandling Level;
	struct DISignalHandling HighLevelAlarm;
	struct MotorCtrl CtrlMotorMixer;
	struct DISignalHandling MotorMixerFB;
	float simLevel;
	float simTemp;
	float oldLevelPrepVal;
	float oldTempPrepVal;
	unsigned char LevelViz;
} Tank_typ;

typedef struct Pump_typ
{	struct AISignalHandling TempOut;
	struct AISignalHandling PressureOut;
	struct AISignalHandling ConsumptionOut;
	struct MotorCtrl CtrlMotor;
	struct DISignalHandling MotorFB;
	struct DOSignalHandling MotorRun;
	float simTemp;
	float simPressure;
	float oldTempOutPrepVal;
	float oldPressureOutPrepVal;
	float oldConsumptionOutPrepVal;
} Pump_typ;






__asm__(".section \".plc\"");

/* Used IEC files */
__asm__(".ascii \"iecfile \\\"Logical/Global.typ\\\" scope \\\"global\\\"\\n\"");

/* Exported library functions and function blocks */

__asm__(".previous");


#endif /* _BUR_1797947200_1_ */

