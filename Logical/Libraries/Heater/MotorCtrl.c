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

	m->Errors.Alarm        = FALSE;
	m->Errors.StartTimeout = FALSE;
	m->Errors.LoseFeedback = FALSE;
	m->Errors.StopTimeout  = FALSE;

	// Скидання виходів за замовчуванням
	m->OutputStop.Signal.LogVal = FALSE;
	m->OutputRun.Signal.LogVal  = FALSE;

	if (m->Config.Enable) {

		// 2. Програмний аларм
		if (m->InputAlarm.Signal.LogVal) {
			m->State        = MOTOR_ERROR;
			m->Errors.Alarm = TRUE;
		}

		// 3. Обробка команд
		switch (m->Cmd) {
			case MOTOR_CMD_START:
				if ((m->State == MOTOR_STOPPED || m->State == MOTOR_STOPPING) && !m->InputAlarm.Signal.LogVal) {
					m->State   = MOTOR_STARTING;
					m->TimerFB = 0.0;
				}
				break;

			case MOTOR_CMD_STOP:
				if (m->State == MOTOR_WORKING || m->State == MOTOR_STARTING) {
					m->State   = MOTOR_STOPPING;
					m->TimerFB = 0.0;
				}
				break;

			case MOTOR_CMD_RESET:
				if (m->State == MOTOR_ERROR && !m->InputAlarm.Signal.LogVal) {
					m->State = MOTOR_STOPPED;
				}
				break;

			default:
				break;
		}
		
		m->Cmd = MOTOR_CMD_NONE;

		// 4. Логіка станів
		switch (m->State) {
			
			case MOTOR_STOPPED:
				if (m->InputWork.Signal.LogVal || !m->InputStopped.Signal.LogVal) {
					m->State               = MOTOR_ERROR;
					m->Errors.LoseFeedback = TRUE;
				}
				break;

			case MOTOR_STARTING:
				m->OutputRun.Signal.LogVal = TRUE;

				if (m->InputWork.Signal.LogVal && !m->InputStopped.Signal.LogVal) {
					m->State = MOTOR_WORKING;
				} else {
					m->TimerFB += current_dt;
					if (m->TimerFB >= m->Config.FeedbackDelay) {
						m->State               = MOTOR_ERROR;
						m->Errors.StartTimeout = TRUE;
					}
				}
				break;

			case MOTOR_WORKING:
				m->OutputRun.Signal.LogVal = TRUE;

				if (!m->InputWork.Signal.LogVal || m->InputStopped.Signal.LogVal) {
					m->State               = MOTOR_ERROR;
					m->Errors.LoseFeedback = TRUE;
				}
				break;

			case MOTOR_STOPPING:
				m->OutputStop.Signal.LogVal = TRUE;

				if (m->InputStopped.Signal.LogVal && !m->InputWork.Signal.LogVal) {
					m->State = MOTOR_STOPPED;
				} else {
					m->TimerFB += current_dt;
					if (m->TimerFB >= m->Config.FeedbackDelay) {
						m->State              = MOTOR_ERROR;
						m->Errors.StopTimeout = TRUE;
					}
				}
				break;

			case MOTOR_ERROR:
			default:
				break;
		}

	} else {
		m->State = MOTOR_STOPPED;
		m->Cmd   = MOTOR_CMD_NONE;
	}

	// 5. Обробка виходів IO
	DOSignalHandling(&(m->OutputStop)); // DO 1: Імпульс/сигнал Stop
	DOSignalHandling(&(m->OutputRun));  // DO 2: Вихід роботи (Run)
}