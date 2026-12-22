
#include <bur/plctypes.h>
#include <MpUserX.h>
#include <string.h>

#define TRUE 1
#define FALSE 0


#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

void _INIT ProgramInit(void)
{
	mpUserXLogin_0.Enable = TRUE;
	mpUserXLogin_0.MpLink = &gMpLinkUserX; 
	
	guiUserName[0] = '\0';
	guiPassword[0] = '\0';
	currentUser[0] = '\0';
	currentRole[0] = '\0';
}

void _CYCLIC ProgramCyclic(void)
{
	// ---------------------------------------------------------
	// 1. КОМАНДИ ВХОДУ / ВИХОДУ (LOGIN / LOGOUT)
	// ---------------------------------------------------------
	
	if (btnLogin)
	{
		btnLogin = FALSE;
		mpUserXLogin_0.UserName = (STRING*)guiUserName;
		mpUserXLogin_0.Password = (STRING*)guiPassword;
		mpUserXLogin_0.Login = TRUE;
	}
	
	if (btnLogout)
	{
		btnLogout = FALSE;
		mpUserXLogin_0.Logout = TRUE;
	}

	// Виклик функціонального блоку
	MpUserXLogin(&mpUserXLogin_0);

	// ---------------------------------------------------------
	// 2. ОБРОБКА РЕЗУЛЬТАТУ ВИКОНАННЯ
	// ---------------------------------------------------------
	
	// Обробка завершення команди Login
	if (mpUserXLogin_0.Login)
	{
		if (mpUserXLogin_0.CommandDone)
		{
			mpUserXLogin_0.Login = FALSE;
			isUserLoggedIn = TRUE;
			loginError = FALSE;
			
			// Зберігаємо ім'я авторизованого користувача
			strcpy(currentUser, guiUserName);
			guiPassword[0] = '\0'; // Очищаємо пароль з HMI
		}
		else if (mpUserXLogin_0.Error)
		{
			mpUserXLogin_0.Login = FALSE;
			isUserLoggedIn = FALSE;
			loginError = TRUE;
			guiPassword[0] = '\0';
		}
	}

	// Обробка завершення команди Logout
	if (mpUserXLogin_0.Logout)
	{
		if (mpUserXLogin_0.CommandDone || mpUserXLogin_0.Error)
		{
			mpUserXLogin_0.Logout = FALSE;
			isUserLoggedIn = FALSE;
			currentUser[0] = '\0';
			currentRole[0] = '\0';
		}
	}
}

void _EXIT ProgramExit(void)
{

}

