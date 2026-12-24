/* Automation Studio generated header file */
/* Do not edit ! */

#ifndef _BUR_1798106143_1_
#define _BUR_1798106143_1_

#include <bur/plctypes.h>

/* Constants */
#ifdef _REPLACE_CONST
#else
#endif


/* Variables */
_BUR_LOCAL struct MpRecipeRegPar RegPar[120];
_BUR_LOCAL plcbit cmdSaveRecipe;
_BUR_LOCAL plcbit firstLoadDone;
_BUR_LOCAL struct MpRecipeRegPar RegPar_TempLL;
_BUR_LOCAL struct MpRecipeRegPar RegPar_TempL;
_BUR_LOCAL struct MpRecipeRegPar RegPar_TempHH;
_BUR_LOCAL struct MpRecipeRegPar RegPar_TempH;
_BUR_LOCAL struct MpRecipeXml RecipeXml;





__asm__(".section \".plc\"");

/* Used IEC files */
__asm__(".ascii \"iecfile \\\"Logical/Recipe/Variables.var\\\" scope \\\"local\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/MpRecipe/MpRecipe.fun\\\" scope \\\"global\\\"\\n\"");

/* Exported library functions and function blocks */

__asm__(".previous");


#endif /* _BUR_1798106143_1_ */

