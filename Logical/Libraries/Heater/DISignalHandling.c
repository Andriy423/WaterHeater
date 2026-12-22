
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
void DISignalHandling(struct DISignalHandling* inst)
{
	if (inst == 0) return;

	// якщо симул€ц≥€ (Force), беремо штучне значенн€ з PrepVal, ≥накше Ч з реального зал≥за
	if (inst->Signal.Force) {
		inst->Signal.IntermediateValue = inst->Signal.PrepVal;
	} else {
		inst->Signal.IntermediateValue = inst->Signal.PhysVal;
	}

	// ќбробка ≥нверс≥њ
	if (inst->Config.Inverse) {
		inst->Signal.LogVal = !inst->Signal.IntermediateValue;
	} else {
		inst->Signal.LogVal = inst->Signal.IntermediateValue;
	}

	// —инхрон≥зуЇмо PhysVal в режим≥ симул€ц≥њ, щоб бачити стан у зал≥з≥
	if (inst->Signal.Force) {
		inst->Signal.PhysVal = inst->Signal.IntermediateValue;
	}
}
