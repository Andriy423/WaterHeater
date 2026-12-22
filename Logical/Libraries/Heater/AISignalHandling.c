
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "Heater.h"
#ifdef __cplusplus
	};
#endif

#define TRUE 1
#define FALSE 0
/* TODO: Add your comment here */
void AISignalHandling(struct AISignalHandling* inst)
{
	if (inst == 0) return;
	
	
	if (inst->Signal.LogVal >= inst->Config.H)
	{
		inst->Signal.H = TRUE;
	}
	if (inst->Signal.LogVal >= inst->Config.HH)
	{
		inst->Signal.HH = TRUE;
	}
	if (inst->Signal.LogVal <= inst->Config.L)
	{
		inst->Signal.L = TRUE;
	}
	if (inst->Signal.LogVal <= inst->Config.LL)
	{
		inst->Signal.LL = TRUE;
	}

	// Перевірка та дефолтні значення для меж струму та коду АЦП, якщо вони не задані
	REAL rawMin = (inst->Config.RawMin == 0 && inst->Config.RawMax == 0) ? 6553.0 : (REAL)inst->Config.RawMin;
	REAL rawMax = (inst->Config.RawMin == 0 && inst->Config.RawMax == 0) ? 32767.0 : (REAL)inst->Config.RawMax;
	
	REAL maMin = (inst->Config.MaMin == 0.0 && inst->Config.MaMax == 0.0) ? 4.0 : inst->Config.MaMin;
	REAL maMax = (inst->Config.MaMin == 0.0 && inst->Config.MaMax == 0.0) ? 20.0 : inst->Config.MaMax;

	REAL logSpan = inst->Config.LogMax - inst->Config.LogMin;
	REAL rawSpan = rawMax - rawMin;
	REAL maSpan = maMax - maMin;

	// =========================================================================
	// 1. Формування PhysVal (INT) у режимі симуляції (Force)
	// =========================================================================
	if (inst->Signal.Force) {
		if (inst->Config.SignalType == AI_TYPE_TEMPERATURE) {
			// Для температури: Код = Температура * 10
			REAL rawCalculated = inst->Signal.PrepVal * 10.0;
			
			if (rawCalculated > 32767.0) rawCalculated = 32767.0;
			if (rawCalculated < -32768.0) rawCalculated = -32768.0;
			
			inst->Signal.PhysVal = (INT)rawCalculated;
		} 
		else { // AI_TYPE_STANDARD_MA (Рівень, тиск, витрата)
			if (logSpan > 0.0) {
				REAL rawCalculated = rawMin + ((inst->Signal.PrepVal - inst->Config.LogMin) / logSpan) * rawSpan;

				if (rawCalculated > 32767.0) rawCalculated = 32767.0;
				if (rawCalculated < -32768.0) rawCalculated = -32768.0;

				inst->Signal.PhysVal = (INT)rawCalculated;
			} else {
				inst->Signal.PhysVal = (INT)inst->Signal.PrepVal;
			}
		}
	}

	// =========================================================================
	// 2. Перетворення PhysVal (INT) -> LogVal (REAL) та розрахунок струму (мА)
	// =========================================================================
	REAL rawVal = (REAL)inst->Signal.PhysVal;

	if (inst->Config.SignalType == AI_TYPE_TEMPERATURE) {
		// Температура: Код / 10 = °C
		inst->Signal.LogVal = rawVal / 10.0;
		
		// Обчислення струму для температури (якщо температура прив'язана до 4..20мА)
		if (logSpan > 0.0 && maSpan > 0.0) {
			inst->Signal.MaVal = maMin + ((inst->Signal.LogVal - inst->Config.LogMin) / logSpan) * maSpan;
		} else {
			inst->Signal.MaVal = 0.0;
		}
	} 
	else { // AI_TYPE_STANDARD_MA (Пропорційно 6553=4мА, 32767=20мА)
		if (rawSpan > 0.0 && logSpan > 0.0) {
			inst->Signal.LogVal = inst->Config.LogMin + ((rawVal - rawMin) / rawSpan) * logSpan;
		} else {
			inst->Signal.LogVal = rawVal;
		}

		// Обчислення фізичного струму мА
		if (rawSpan > 0.0 && maSpan > 0.0) {
			inst->Signal.MaVal = maMin + ((rawVal - rawMin) / rawSpan) * maSpan;
		} else {
			inst->Signal.MaVal = 0.0;
		}
	}

	// =========================================================================
	// 3. Обмеження діапазону LogVal (Clamping)
	// =========================================================================
	if (logSpan > 0.0) {
		if (inst->Signal.LogVal > inst->Config.LogMax) {
			inst->Signal.LogVal = inst->Config.LogMax;
		} else if (inst->Signal.LogVal < inst->Config.LogMin) {
			inst->Signal.LogVal = inst->Config.LogMin;
		}
	}
}
