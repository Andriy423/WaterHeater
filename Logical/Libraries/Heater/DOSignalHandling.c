
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "Heater.h"
#ifdef __cplusplus
	};
#endif
/* TODO: Add your comment here */
void DOSignalHandling(struct DOSignalHandling* inst)
{
	if (inst == 0) return;

	if (inst->Signal.Force) {
		// У режимі Force значення LogVal береться з PrepVal (оператор/HMI керують вручну)
		inst->Signal.LogVal = inst->Signal.PrepVal;
	} else {
		// У нормальному режимі PrepVal синхронізується з робочим значенням програми
		inst->Signal.PrepVal = inst->Signal.LogVal;
	}
	
	inst->Signal.PhysVal = inst->Signal.LogVal;
}