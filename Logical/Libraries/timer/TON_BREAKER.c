

#include <bur/plctypes.h>
#include <AsDefault.h>
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "trigger.h"
#ifdef __cplusplus
	};
#endif

void TON_BREAKER(struct TON_BREAKER* inst)
{
	if (inst->STOP)
	{
		inst->ton.IN = 0;  
	}
	else
	{
		inst->ton.IN = inst->IN;
	}

	inst->ton.PT = inst->PT;

	TON(&inst->ton);

	inst->Q = inst->ton.Q;
	inst->ET = inst->ton.ET;
}
