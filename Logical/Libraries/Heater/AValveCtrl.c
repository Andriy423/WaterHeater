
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
void AValveCtrl(struct AValveCtrl* inst)
{
	if (inst == 0) return;

	struct AValveStruct* av = &(inst->av);

	// Скидаємо виходи за замовчуванням перед кожним розрахунком
	av->OutputMore.Signal.LogVal = FALSE;
	av->OutputLess.Signal.LogVal = FALSE;

	if (!av->Config.Enable) {
		av->State = AVALVE_IN_POSITION;
		av->Cmd = AVALVE_CMD_NONE;
		DOSignalHandling(&(av->OutputMore));
		DOSignalHandling(&(av->OutputLess));
		return;
	}

	// 1. ОБРОБКА РУЧНОГО РЕЖИМУ (Імпульсні покрокові команди)
	if (av->ManualMode) {
		switch (av->Cmd) {
			case AVALVE_CMD_OPEN_STEP:
				if (av->CurrentPosition < 100.0) {
					av->OutputMore.Signal.LogVal = TRUE;
				}
				break;

			case AVALVE_CMD_CLOSE_STEP:
				if (av->CurrentPosition > 0.0) {
					av->OutputLess.Signal.LogVal = TRUE;
				}
				break;

			default:
				break;
		}
		av->Cmd = AVALVE_CMD_NONE;
	}
		// 2. ОБРОБКА АВТОМАТИЧНОГО РЕЖИМУ (Слідкування за уставкою Setpoint)
	else {
		REAL error = av->Setpoint - (REAL)av->CurrentPosition;

		// Tight Shut-off: якщо уставка <= 0.1%, дотискаємо клапан до 0.0% без урахування Deadband
		if (av->Setpoint <= 0.1) {
			if (av->CurrentPosition > 0.0) {
				av->OutputLess.Signal.LogVal = TRUE;
			}
		}
			// Full Open: якщо уставка >= 99.9%, дотискаємо до 100.0%
		else if (av->Setpoint >= 99.9) {
			if (av->CurrentPosition < 100.0) {
				av->OutputMore.Signal.LogVal = TRUE;
			}
		}
			// Звичайне регулювання з зоною нечутливості (Deadband)
		else {
			if (error > av->Config.Deadband && av->CurrentPosition < 100.0) {
				av->OutputMore.Signal.LogVal = TRUE;
			}
			else if (error < -av->Config.Deadband && av->CurrentPosition > 0.0) {
				av->OutputLess.Signal.LogVal = TRUE;
			}
		}
	}

	// 3. РОЗРАХУНОК СТАНІВ НА ОСНОВІ ПОЛОЖЕННЯ
	if (av->CurrentPosition <= 0.0 || av->CurrentPosition >= 100.0) {
		av->State = AVALVE_IN_POSITION;
	}
	else {
		av->State = AVALVE_OPENING;
	}

	// 4. Виклик драйверів дискретних виходів
	DOSignalHandling(&(av->OutputMore));
	DOSignalHandling(&(av->OutputLess));
}
