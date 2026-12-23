/* Automation Studio generated header file */
/* Do not edit ! */

#ifndef _BUR_1798039973_9_
#define _BUR_1798039973_9_

#include <bur/plctypes.h>

/* Constants */
#ifdef _REPLACE_CONST
#else
#endif


/* Variables */
_BUR_LOCAL plcbit loginError;
_BUR_LOCAL plcbit isUserLoggedIn;
_BUR_LOCAL plcstring currentRole[51];
_BUR_LOCAL plcstring currentUser[51];
_BUR_LOCAL plcbit btnLogout;
_BUR_LOCAL plcbit btnLogin;
_BUR_LOCAL plcstring guiPassword[51];
_BUR_LOCAL plcstring guiUserName[51];
_BUR_LOCAL struct MpUserXLogin mpUserXLogin_0;





__asm__(".section \".plc\"");

/* Used IEC files */
__asm__(".ascii \"iecfile \\\"Logical/UserManagment/Variables.var\\\" scope \\\"local\\\"\\n\"");
__asm__(".ascii \"iecfile \\\"Logical/Libraries/MpUserX/MpUserX.fun\\\" scope \\\"global\\\"\\n\"");

/* Exported library functions and function blocks */

__asm__(".previous");


#endif /* _BUR_1798039973_9_ */

