
#include <bur/plctypes.h>
#include <standard.h>

#define TRUE 1
#define FALSE 0

#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "Heater.h"
#ifdef __cplusplus
	};
#endif
/* TODO: Add your comment here */
void ValveCtrl(struct ValveCtrl* inst)
{
	if(inst == 0) return;

	struct ValveStruct *v = &inst->v;

	/* Оновлюємо входи */
	DISignalHandling(&v->InputOpened);
	DISignalHandling(&v->InputClosed);

	/* Скидання помилок */
	v->Errors.ErrOpen = FALSE;
	v->Errors.ErrClose = FALSE;
	v->Errors.LoseFeedback = FALSE;

	if(!v->Config.Enable)
	{
		v->State = VALVE_CLOSED;

		v->OutputOpen.Signal.LogVal = FALSE;
		v->OutputClose.Signal.LogVal = FALSE;

		DOSignalHandling(&v->OutputOpen);
		DOSignalHandling(&v->OutputClose);

		return;
	}

	// =========================================================================
	// ПРІОРИТЕТНЕ ОПРАЦЮВАННЯ КОМАНД (Закриття перебиває Відкриття)
	// =========================================================================
	
	if(v->InputOpened.Signal.LogVal && v->State != VALVE_CLOSING)
	{
		v->State = VALVE_OPENED;
	}
	else if (v->InputClosed.Signal.LogVal && v->State != VALVE_OPENING)
	{
		v->State = VALVE_CLOSED;
	}
	
	switch (v->Cmd) 
	{
		case VALVE_CMD_CLOSE:
			if (v->State != VALVE_CLOSED)
			{
	  			v->State = VALVE_CLOSING;
			}
			break;
		case VALVE_CMD_OPEN:
			if (v->State != VALVE_OPENED)
			{
				v->State = VALVE_OPENING;
			}
			break;

	}
	
	v->Cmd = VALVE_CMD_NONE;
     
		
//	if (v->Cmd == VALVE_CMD_CLOSE)
//	{
//		if (v->State != VALVE_CLOSED && v->State != VALVE_CLOSING ) //&& v->State != VALVE_ERROR
//		{
//			v->State = VALVE_CLOSING;
//			v->TimerFB = 0.0;
//		}
//	}
//	else if (v->Cmd == VALVE_CMD_OPEN)
//	{
//		// Перехід на відкриття дозволяємо ТІЛЬКИ якщо немає команди закриття
//		// і клапан не знаходиться вже у процесі закриття або закритий
//		if (v->State == VALVE_CLOSED)
//		{
//			v->State = VALVE_OPENING;
//			v->TimerFB = 0.0;
//		}
//	}
	

	switch (v->State)
	{
		case VALVE_CLOSED:
			v->OutputOpen.Signal.LogVal  = FALSE;
			v->OutputClose.Signal.LogVal = FALSE;
			v->TimerFB.IN = FALSE;
			break;

		case VALVE_OPENING:
			v->OutputOpen.Signal.LogVal  = TRUE;
			v->OutputClose.Signal.LogVal = FALSE;
			v->TimerFB.PT = 5000;
			v->TimerFB.IN = TRUE;

			if (v->TimerFB.Q)
			{
				v->State = VALVE_ERROR;      // або VALVE_OPENED, якщо кінцевиків фізично немає
				v->Errors.ErrOpen = TRUE;
				v->TimerFB.IN = FALSE;
			}
			break;

		case VALVE_OPENED:
			v->OutputOpen.Signal.LogVal  = TRUE;
			v->OutputClose.Signal.LogVal = FALSE;
			v->TimerFB.IN = FALSE;
			break;

		case VALVE_CLOSING:
			v->OutputOpen.Signal.LogVal  = FALSE;
			v->OutputClose.Signal.LogVal = TRUE;
			v->TimerFB.PT = 5000;
			v->TimerFB.IN = TRUE;

			if (v->TimerFB.Q)
			{
				v->State = VALVE_ERROR;      // або VALVE_CLOSED, якщо кінцевиків фізично немає
				v->Errors.ErrClose = TRUE;
				v->TimerFB.IN = FALSE;
			}
			break;

		case VALVE_ERROR:
			v->OutputOpen.Signal.LogVal  = FALSE;
			v->OutputClose.Signal.LogVal = FALSE;
			v->TimerFB.IN = FALSE;
			break;
	}
	
	

	/* Команда використана */
	v->Cmd = VALVE_CMD_NONE;

	// =========================================================================
	// АПАРАТНИЙ ВЗАЄМОБЛОК (Interlock): Close перебиває Open на рівнях сигналів
	// =========================================================================
	if (v->OutputClose.Signal.LogVal)
	{
		v->OutputOpen.Signal.LogVal = FALSE;
	}

	DOSignalHandling(&v->OutputOpen);
	DOSignalHandling(&v->OutputClose);
}
