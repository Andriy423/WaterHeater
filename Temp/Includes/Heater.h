/* Automation Studio generated header file */
/* Do not edit ! */
/* Heater  */

#ifndef _HEATER_
#define _HEATER_
#ifdef __cplusplus
extern "C" 
{
#endif

#include <bur/plctypes.h>

#ifndef _BUR_PUBLIC
#define _BUR_PUBLIC
#endif
#ifdef _SG3
		#include "standard.h"
#endif
#ifdef _SG4
		#include "standard.h"
#endif
#ifdef _SGC
		#include "standard.h"
#endif


/* Datatypes and datatypes of function blocks */
typedef enum AISignalTypeEnum
{	AI_TYPE_TEMPERATURE,
	AI_TYPE_STANDARD_MA
} AISignalTypeEnum;

typedef enum MotorCmdEnum
{	MOTOR_CMD_NONE,
	MOTOR_CMD_START,
	MOTOR_CMD_STOP,
	MOTOR_CMD_RESET
} MotorCmdEnum;

typedef enum MotorStateEnum
{	MOTOR_STOPPED,
	MOTOR_STARTING,
	MOTOR_WORKING,
	MOTOR_STOPPING,
	MOTOR_ERROR
} MotorStateEnum;

typedef enum ValveCmdEnum
{	VALVE_CMD_NONE,
	VALVE_CMD_OPEN,
	VALVE_CMD_CLOSE
} ValveCmdEnum;

typedef enum ValveStateEnum
{	VALVE_CLOSED,
	VALVE_OPENING,
	VALVE_OPENED,
	VALVE_CLOSING,
	VALVE_ERROR
} ValveStateEnum;

typedef enum AValveCmdEnum
{	AVALVE_CMD_NONE,
	AVALVE_CMD_OPEN_STEP,
	AVALVE_CMD_CLOSE_STEP
} AValveCmdEnum;

typedef enum AValveStateEnum
{	AVALVE_IN_POSITION,
	AVALVE_OPENING,
	AVALVE_CLOSING,
	AVALVE_ERROR
} AValveStateEnum;

typedef struct DigitalSignal_typ
{	plcbit LogVal;
	plcbit PhysVal;
	plcbit PrepVal;
	plcbit Force;
	plcbit IntermediateValue;
} DigitalSignal_typ;

typedef struct AnalogSignal_typ
{	float LogVal;
	signed short PhysVal;
	float PrepVal;
	plcbit Force;
	float MaVal;
	plcbit HH;
	plcbit H;
	plcbit L;
	plcbit LL;
} AnalogSignal_typ;

typedef struct DigitalSignalConfig_typ
{	plcbit Inverse;
} DigitalSignalConfig_typ;

typedef struct AnalogSignalConfig_typ
{	float LogMin;
	float LogMax;
	float HH;
	float H;
	float L;
	float LL;
	signed short RawMin;
	signed short RawMax;
	float MaMin;
	float MaMax;
	enum AISignalTypeEnum SignalType;
	float Deadband;
} AnalogSignalConfig_typ;

typedef struct MotorConfig
{	plcbit Enable;
	float FeedbackDelay;
} MotorConfig;

typedef struct MotorErrors
{	plcbit Alarm;
	plcbit StartTimeout;
	plcbit LoseFeedback;
	plcbit StopTimeout;
} MotorErrors;

typedef struct DISignalHandling
{
	/* VAR_INPUT (analog) */
	struct DigitalSignal_typ Signal;
	struct DigitalSignalConfig_typ Config;
} DISignalHandling_typ;

typedef struct DOSignalHandling
{
	/* VAR_INPUT (analog) */
	struct DigitalSignal_typ Signal;
	struct DigitalSignalConfig_typ Config;
} DOSignalHandling_typ;

typedef struct MotorStruct
{	enum MotorStateEnum State;
	enum MotorCmdEnum Cmd;
	struct MotorConfig Config;
	struct MotorErrors Errors;
	float TimerFB;
	struct DISignalHandling InputAlarm;
	struct DISignalHandling InputWork;
	struct DISignalHandling InputStopped;
	struct DOSignalHandling OutputStop;
	struct DOSignalHandling OutputRun;
} MotorStruct;

typedef struct ValveConfig
{	plcbit Enable;
	float FeedbackDelay;
} ValveConfig;

typedef struct ValveErrors
{	plcbit ErrOpen;
	plcbit ErrClose;
	plcbit LoseFeedback;
} ValveErrors;

typedef struct ValveStruct
{	enum ValveStateEnum State;
	enum ValveCmdEnum Cmd;
	struct ValveConfig Config;
	struct ValveErrors Errors;
	struct TON TimerFB;
	struct DISignalHandling InputOpened;
	struct DISignalHandling InputClosed;
	struct DOSignalHandling OutputOpen;
	struct DOSignalHandling OutputClose;
} ValveStruct;

typedef struct AValveConfig
{	plcbit Enable;
	float Deadband;
} AValveConfig;

typedef struct AValveStruct
{	enum AValveStateEnum State;
	enum AValveCmdEnum Cmd;
	struct AValveConfig Config;
	float Setpoint;
	signed short CurrentPosition;
	plcbit ManualMode;
	struct DOSignalHandling OutputMore;
	struct DOSignalHandling OutputLess;
} AValveStruct;

typedef struct AISignalHandling
{
	/* VAR_INPUT (analog) */
	struct AnalogSignal_typ Signal;
	struct AnalogSignalConfig_typ Config;
} AISignalHandling_typ;

typedef struct MotorCtrl
{
	/* VAR_INPUT (analog) */
	struct MotorStruct m;
	float dt;
} MotorCtrl_typ;

typedef struct ValveCtrl
{
	/* VAR_INPUT (analog) */
	struct ValveStruct v;
	float dt;
} ValveCtrl_typ;

typedef struct AValveCtrl
{
	/* VAR_INPUT (analog) */
	struct AValveStruct av;
	float dt;
} AValveCtrl_typ;



/* Prototyping of functions and function blocks */
_BUR_PUBLIC void DISignalHandling(struct DISignalHandling* inst);
_BUR_PUBLIC void DOSignalHandling(struct DOSignalHandling* inst);
_BUR_PUBLIC void AISignalHandling(struct AISignalHandling* inst);
_BUR_PUBLIC void MotorCtrl(struct MotorCtrl* inst);
_BUR_PUBLIC void ValveCtrl(struct ValveCtrl* inst);
_BUR_PUBLIC void AValveCtrl(struct AValveCtrl* inst);


#ifdef __cplusplus
};
#endif
#endif /* _HEATER_ */

