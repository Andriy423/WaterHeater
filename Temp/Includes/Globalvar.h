/* Automation Studio generated header file */
/* Do not edit ! */

#ifndef _BUR_1795599468_1_
#define _BUR_1795599468_1_

#include <bur/plctypes.h>

/* Constants */
#ifdef _REPLACE_CONST
#else
#endif


/* Variables */
_GLOBAL unsigned char ModLock;
_GLOBAL plcbit BtnLock;
_GLOBAL plcbit ProgState[3];
_GLOBAL unsigned char OutValveMode;
_GLOBAL unsigned char OpMode;
_GLOBAL float valveSpeed;
_GLOBAL plcbit v3;
_GLOBAL plcbit v2;
_GLOBAL plcbit V2;
_GLOBAL plcbit v1;
_GLOBAL plcbit V1;
_GLOBAL float totalVolumeOut;
_GLOBAL float totalVolumeIn;
_GLOBAL float TempColdWaterIn;
_GLOBAL float targetPressure;
_GLOBAL float targetHeaterTemp;
_GLOBAL float steamPower;
_GLOBAL float simTempTank;
_GLOBAL float simTempPump;
_GLOBAL float simTempHeaterCtrl;
_GLOBAL float simTempHeater;
_GLOBAL float simPressure;
_GLOBAL float simPosWaterIn;
_GLOBAL float simPosSteamIn;
_GLOBAL float simLevel;
_GLOBAL plcbit rectNormal[6];
_GLOBAL plcbit rectAlarm[6];
_GLOBAL signed short Pressure;
_GLOBAL struct MTBasicsPID PID_Heater;
_GLOBAL float openOutCount;
_GLOBAL float OldTempTankPrepVal;
_GLOBAL float OldTempOutPrepVal;
_GLOBAL float OldTempHeaterPrepVal;
_GLOBAL float OldTempHeaterCtrlPrepVal;
_GLOBAL float OldPressureOutPrepVal;
_GLOBAL float OldLevelTankPrepVal;
_GLOBAL float OldConsumptionOutPrepVal;
_GLOBAL float OldConsumptionInPrepVal;
_GLOBAL plcbit ModuleState[7];
_GLOBAL float ManualPosWater;
_GLOBAL float ManualPosSteam;
_GLOBAL plcbit ManualCmdValveOut3;
_GLOBAL plcbit ManualCmdValveOut2;
_GLOBAL plcbit ManualCmdValveOut1;
_GLOBAL plcbit ManualCmdValveHeater;
_GLOBAL plcbit ManualCmdMotorPump;
_GLOBAL float guiActualPosWater;
_GLOBAL float guiActualPosSteam;
_GLOBAL float flowOut;
_GLOBAL float flowIn;
_GLOBAL plcbit EmergencyStop;
_GLOBAL float dt;
_GLOBAL plcbit btnValveWaterMore;
_GLOBAL plcbit btnValveWaterLess;
_GLOBAL plcbit btnValveSteamMore;
_GLOBAL plcbit btnValveSteamLess;
_GLOBAL plcbit AutoModInverse;
_GLOBAL struct MTBasicsPID PID_Level;
_GLOBAL struct DISignalHandling ValveOut3Opened;
_GLOBAL struct DOSignalHandling ValveOut3Open;
_GLOBAL struct ValveCtrl ValveOut3Ctrl;
_GLOBAL struct DISignalHandling ValveOut3Closed;
_GLOBAL struct DISignalHandling ValveOut2Opened;
_GLOBAL struct DOSignalHandling ValveOut2Open;
_GLOBAL struct ValveCtrl ValveOut2Ctrl;
_GLOBAL struct DISignalHandling ValveOut2Closed;
_GLOBAL struct DISignalHandling ValveOut1Opened;
_GLOBAL struct DOSignalHandling ValveOut1Open;
_GLOBAL struct ValveCtrl ValveOut1Ctrl;
_GLOBAL struct DISignalHandling ValveOut1Closed;
_GLOBAL struct DISignalHandling ValveHeaterToTankOpened;
_GLOBAL struct DOSignalHandling ValveHeaterToTankOpen;
_GLOBAL struct DISignalHandling ValveHeaterToTankClosed;
_GLOBAL struct ValveCtrl ValveHeaterCtrl;
_GLOBAL struct AISignalHandling TempTank;
_GLOBAL struct AISignalHandling TempOut;
_GLOBAL struct AISignalHandling TempHeaterCtrl;
_GLOBAL struct AISignalHandling TempHeater;
_GLOBAL struct Tank_typ Tank;
_GLOBAL plcbit StartProg;
_GLOBAL struct Pump_typ Pump;
_GLOBAL struct AISignalHandling PressureOut;
_GLOBAL struct AISignalHandling PosWaterIn;
_GLOBAL struct AISignalHandling PosSteamIn;
_GLOBAL float OldPosWaterInPrepVal;
_GLOBAL float OldPosSteamInPrepVal;
_GLOBAL plcbit OldEnableManualTemp;
_GLOBAL plcbit OldEnableManualLevel;
_GLOBAL plcbit OldAutoMode;
_GLOBAL struct DOSignalHandling MotorPumpRun;
_GLOBAL struct DISignalHandling MotorPumpFB;
_GLOBAL struct MotorCtrl MotorPumpCtrl;
_GLOBAL struct DOSignalHandling MotorMixerRun;
_GLOBAL struct DISignalHandling MotorMixerFB;
_GLOBAL struct MotorCtrl MotorMixerCtrl;
_GLOBAL float MaxLevelAlarmLimit;
_GLOBAL float ManualTempHeater;
_GLOBAL float ManualLevel;
_GLOBAL unsigned char LevelTankViz;
_GLOBAL struct AISignalHandling LevelTank;
_GLOBAL plcbit IsSimulation;
_GLOBAL struct LCContinServo instContinServoWater;
_GLOBAL struct LCContinServo instContinServoSteam;
_GLOBAL struct DISignalHandling HighLevelAlarm;
_GLOBAL struct Heater_typ Heater;
_GLOBAL struct MpComIdentType gMpLinkUserX;
_GLOBAL plcbit EnableManualTemp;
_GLOBAL plcbit EnableManualLevel;
_GLOBAL struct ValveCtrl ctrlValveOut3;
_GLOBAL struct ValveCtrl ctrlValveOut2;
_GLOBAL struct ValveCtrl ctrlValveOut1;
_GLOBAL struct ValveCtrl ctrlValveHeater;
_GLOBAL struct MotorCtrl ctrlMotorPump;
_GLOBAL struct MotorCtrl ctrlMotorMixer;
_GLOBAL struct AValveCtrl ctrlAValveWater;
_GLOBAL struct AValveCtrl ctrlAValveSteam;
_GLOBAL struct AISignalHandling ConsumptionOut;
_GLOBAL struct AISignalHandling ConsumptionIn;
_GLOBAL plcbit btnMotorPumpStop;
_GLOBAL plcbit btnMotorPumpStart;
_GLOBAL struct DOSignalHandling AValveSteamMore;
_GLOBAL struct DOSignalHandling AValveSteamLess;
_GLOBAL struct AValveCtrl AValveSteamCtrl;
_GLOBAL struct DOSignalHandling AValveColdWaterMore;
_GLOBAL struct DOSignalHandling AValveColdWaterLess;
_GLOBAL struct AValveCtrl AValveColdWaterCtrl;
_GLOBAL float AutoTempMin;
_GLOBAL float AutoTempMax;
_GLOBAL plcbit AutoMode;
_GLOBAL float AutoLevelMin;
_GLOBAL float AutoLevelMax;
_GLOBAL struct DOSignalHandling AllowWaterIn;
_GLOBAL struct DOSignalHandling AllowSteamIn;





__asm__(".section \".plc\"");

/* Used IEC files */
__asm__(".ascii \"iecfile \\\"Logical/Global.var\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/MTBasics/MTBasics.fun\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/Heater/Heater.fun\\\" scope \\\"global\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/LoopCont/LoopCont.fun\\\" scope \\\"global\\\"\\n\"");

/* Exported library functions and function blocks */

__asm__(".previous");


#endif /* _BUR_1795599468_1_ */

