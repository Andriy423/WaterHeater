
#include <bur/plctypes.h>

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
	if (v->Cmd == VALVE_CMD_CLOSE)
	{
		if (v->State != VALVE_CLOSED && v->State != VALVE_CLOSING && v->State != VALVE_ERROR)
		{
			v->State = VALVE_CLOSING;
			v->TimerFB = 0.0;
		}
	}
	else if (v->Cmd == VALVE_CMD_OPEN)
	{
		// Перехід на відкриття дозволяємо ТІЛЬКИ якщо немає команди закриття
		// і клапан не знаходиться вже у процесі закриття або закритий
		if (v->State == VALVE_CLOSED)
		{
			v->State = VALVE_OPENING;
			v->TimerFB = 0.0;
		}
	}

	switch(v->State)
	{
		case VALVE_CLOSED:

			v->OutputOpen.Signal.LogVal = FALSE;
			v->OutputClose.Signal.LogVal = FALSE;

			break;

		case VALVE_OPENING:

			v->OutputOpen.Signal.LogVal = TRUE;
			v->OutputClose.Signal.LogVal = FALSE;

			if(v->InputOpened.Signal.LogVal)
			{
				v->State = VALVE_OPENED;
				v->TimerFB = 0.0;
			}
			else
			{
				v->TimerFB += inst->dt;

				if(v->TimerFB >= v->Config.FeedbackDelay)
				{
					v->State = VALVE_ERROR;
					v->Errors.ErrOpen = TRUE;
				}
			}

			break;

		case VALVE_OPENED:

			v->OutputOpen.Signal.LogVal = TRUE;
			v->OutputClose.Signal.LogVal = FALSE;

			break;

		case VALVE_CLOSING:

			v->OutputOpen.Signal.LogVal = FALSE;
			v->OutputClose.Signal.LogVal = TRUE;

			if(v->InputClosed.Signal.LogVal)
			{
				v->State = VALVE_CLOSED;
				v->TimerFB = 0.0;
			}
			else
			{
				v->TimerFB += inst->dt;

				if(v->TimerFB >= v->Config.FeedbackDelay)
				{
					v->State = VALVE_ERROR;
					v->Errors.ErrClose = TRUE;
				}
			}

			break;

		case VALVE_ERROR:

			v->OutputOpen.Signal.LogVal = FALSE;
			v->OutputClose.Signal.LogVal = FALSE;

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
