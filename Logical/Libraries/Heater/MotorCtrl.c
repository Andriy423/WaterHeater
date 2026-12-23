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

void DISignalHandling(struct DISignalHandling* inst);
void DOSignalHandling(struct DOSignalHandling* inst);

/* Головна функція обробки Функціонального Блока */
void MotorCtrl(struct MotorCtrl* inst)
{
	if (inst == 0) return;

	struct MotorStruct* m = &(inst->m);
	REAL current_dt = inst->dt;

	// 1. Обробка входів IO
	DISignalHandling(&(m->InputWork));    // DI 1: Запущено
	DISignalHandling(&(m->InputStopped)); // DI 2: Вимкнено
	DISignalHandling(&(m->InputAlarm));   // Програмний аларм

	if (!m->Config.Enable)
	{
		m->State = MOTOR_STOPPED;
		m->Cmd   = MOTOR_CMD_NONE;
		m->OutputStop.Signal.LogVal = FALSE;
		m->OutputRun.Signal.LogVal  = FALSE;
		m->Errors.Alarm        = FALSE;
		m->Errors.StartTimeout = FALSE;
		m->Errors.StopTimeout  = FALSE;
		m->Errors.LoseFeedback = FALSE;
		m->TimerFB = 0.0;
		DOSignalHandling(&(m->OutputStop));
		DOSignalHandling(&(m->OutputRun));
		return;
	}

	// 2. Програмний аларм
	if (m->InputAlarm.Signal.LogVal)
	{
		m->State        = MOTOR_ERROR;
		m->Errors.Alarm = TRUE;
	}

	// 3. Обробка команд
	if (m->State != MOTOR_ERROR)
	{
		switch (m->Cmd)
		{
			case MOTOR_CMD_START:
				if (m->State != MOTOR_WORKING && m->State != MOTOR_STARTING)
				{
					m->State = MOTOR_STARTING;
					m->Errors.Alarm        = FALSE;
					m->Errors.StartTimeout = FALSE;
					m->Errors.StopTimeout  = FALSE;
					m->Errors.LoseFeedback = FALSE;
					m->TimerFB = 0.0;
				}
				break;

			case MOTOR_CMD_STOP:
				if (m->State != MOTOR_STOPPED && m->State != MOTOR_STOPPING)
				{
					m->State = MOTOR_STOPPING;
					m->Errors.Alarm        = FALSE;
					m->Errors.StartTimeout = FALSE;
					m->Errors.StopTimeout  = FALSE;
					m->Errors.LoseFeedback = FALSE;
					m->TimerFB = 0.0;
				}
				break;

			default:
				break;
		}
	}
	else if (m->Cmd == MOTOR_CMD_RESET && !m->InputAlarm.Signal.LogVal)
	{
		m->State = MOTOR_STOPPED;
		m->Errors.Alarm        = FALSE;
		m->Errors.StartTimeout = FALSE;
		m->Errors.StopTimeout  = FALSE;
		m->Errors.LoseFeedback = FALSE;
		m->TimerFB = 0.0;
	}

	m->Cmd = MOTOR_CMD_NONE;

	// 4. Оновлення стану за зворотним зв'язком (як у ValveCtrl)
	if (m->State != MOTOR_ERROR)
	{
		if (m->InputWork.Signal.LogVal && !m->InputStopped.Signal.LogVal && m->State != MOTOR_STOPPING)
		{
			m->State = MOTOR_WORKING;
		}
		else if (m->InputStopped.Signal.LogVal && !m->InputWork.Signal.LogVal && m->State != MOTOR_STARTING)
		{
			m->State = MOTOR_STOPPED;
		}
	}

	// 5. Логіка станів і виходів
	switch (m->State)
	{
		case MOTOR_STOPPED:
			m->OutputRun.Signal.LogVal  = FALSE;
			m->OutputStop.Signal.LogVal = FALSE;
			m->TimerFB = 0.0;
			break;

		case MOTOR_STARTING:
			m->OutputRun.Signal.LogVal  = TRUE;
			m->OutputStop.Signal.LogVal = FALSE;
			m->TimerFB += current_dt;

			if (m->TimerFB >= m->Config.FeedbackDelay)
			{
				m->State               = MOTOR_ERROR;
				m->Errors.StartTimeout = TRUE;
				m->TimerFB             = 0.0;
			}
			break;

		case MOTOR_WORKING:
			m->OutputRun.Signal.LogVal  = TRUE;
			m->OutputStop.Signal.LogVal = FALSE;
			m->TimerFB = 0.0;

			if (!m->InputWork.Signal.LogVal || m->InputStopped.Signal.LogVal)
			{
				m->State               = MOTOR_ERROR;
				m->Errors.LoseFeedback = TRUE;
			}
			break;

		case MOTOR_STOPPING:
			m->OutputRun.Signal.LogVal  = FALSE;
			m->OutputStop.Signal.LogVal = TRUE;
			m->TimerFB += current_dt;

			if (m->TimerFB >= m->Config.FeedbackDelay)
			{
				m->State              = MOTOR_ERROR;
				m->Errors.StopTimeout = TRUE;
				m->TimerFB            = 0.0;
			}
			break;

		case MOTOR_ERROR:
		default:
			m->OutputRun.Signal.LogVal  = FALSE;
			m->OutputStop.Signal.LogVal = FALSE;
			m->TimerFB = 0.0;
			break;
	}

	// Пріоритет зупинки над запуском
	if (m->OutputStop.Signal.LogVal)
	{
		m->OutputRun.Signal.LogVal = FALSE;
	}

	DOSignalHandling(&(m->OutputStop));
	DOSignalHandling(&(m->OutputRun));
}