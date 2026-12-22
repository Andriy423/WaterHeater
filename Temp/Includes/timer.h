/* Automation Studio generated header file */
/* Do not edit ! */
/* timer  */

#ifndef _TIMER_
#define _TIMER_
#ifdef __cplusplus
extern "C" 
{
#endif

#include <bur/plctypes.h>

#ifndef _BUR_PUBLIC
#define _BUR_PUBLIC
#endif
/* Datatypes and datatypes of function blocks */
typedef struct TON_BREAKER
{
	/* VAR_INPUT (analog) */
	plctime PT;
	/* VAR_OUTPUT (analog) */
	plctime ET;
	/* VAR (analog) */
	struct TON ton;
	/* VAR_INPUT (digital) */
	plcbit IN;
	plcbit STOP;
	/* VAR_OUTPUT (digital) */
	plcbit Q;
} TON_BREAKER_typ;



/* Prototyping of functions and function blocks */
_BUR_PUBLIC void TON_BREAKER(struct TON_BREAKER* inst);


#ifdef __cplusplus
};
#endif
#endif /* _TIMER_ */

