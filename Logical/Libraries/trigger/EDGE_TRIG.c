
#include <bur/plctypes.h>
#ifdef __cplusplus
	extern "C"
	{
#endif
	#include "trigger.h"
#ifdef __cplusplus
	};
#endif
/* TODO: Add your comment here */
void EDGE_TRIG(struct EDGE_TRIG* inst)
{
	inst->Q = 0;
	inst->Rising = 0;
	inst->Falling = 0;

	if (inst->CLK != inst->M)
	{
		inst->Q = 1;

		if (inst->CLK) 
		{
			inst->Rising = 1;
		}
		else
		{
			inst->Falling = 1;
		}
	}

	inst->M = inst->CLK;
}
