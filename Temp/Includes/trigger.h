/* Automation Studio generated header file */
/* Do not edit ! */
/* trigger  */

#ifndef _TRIGGER_
#define _TRIGGER_
#ifdef __cplusplus
extern "C" 
{
#endif

#include <bur/plctypes.h>

#ifndef _BUR_PUBLIC
#define _BUR_PUBLIC
#endif
/* Datatypes and datatypes of function blocks */
typedef struct EDGE_TRIG
{
	/* VAR_INPUT (digital) */
	plcbit CLK;
	/* VAR_OUTPUT (digital) */
	plcbit Q;
	plcbit Rising;
	plcbit Falling;
	/* VAR (digital) */
	plcbit M;
} EDGE_TRIG_typ;



/* Prototyping of functions and function blocks */
_BUR_PUBLIC void EDGE_TRIG(struct EDGE_TRIG* inst);


#ifdef __cplusplus
};
#endif
#endif /* _TRIGGER_ */

