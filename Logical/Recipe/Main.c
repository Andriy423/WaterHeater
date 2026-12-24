
#include <bur/plctypes.h>
#include <string.h>

#ifdef _DEFAULT_INCLUDES
	#include <AsDefault.h>
#endif

#define TRUE 1
#define FALSE 0

#include <bur/plctypes.h>
#include <MpRecipe.h>

#ifdef _DEFAULT_INCLUDES
#include <AsDefault.h>
#endif

static const char* const sensors[10] =
	{
	"Heater.Temp",
	"Heater.TempCtrl",
	"Pump.TempOut",
	"Tank.Temp",
	"Pump.PressureOut",
	"Tank.Level",
	"Heater.ConsumptionIn",
	"Pump.ConsumptionOut",
	"PosWaterIn",
	"PosSteamIn"
	};

static const char* const params[12] =
	{
	"Config.H",
	"Config.HH",
	"Config.L",
	"Config.LL",
	"Signal.PrepVal",
	"Config.Deadband",
	"Config.RawMax",
	"Config.RawMin",
	"Config.LogMax",
	"Config.LogMin",
	"Config.MaMax",
	"Config.MaMin"
	};

static char pvNames[120][64];

void _INIT ProgramInit(void)
{
	int s, p, idx;

	RecipeXml.MpLink     = &gRecipeXml;
	RecipeXml.Enable     = TRUE;
	RecipeXml.DeviceName = (UDINT)"USER";
	RecipeXml.FileName   = (UDINT)"SensorLimits";

	idx = 0;
	for (s = 0; s < 10; s++)
	{
		for (p = 0; p < 12; p++)
		{
			strcpy(pvNames[idx], sensors[s]);
			strcat(pvNames[idx], ".");
			strcat(pvNames[idx], params[p]);

			RegPar[idx].MpLink = &gRecipeXml;
			RegPar[idx].Enable = TRUE;
			RegPar[idx].PVName = (UDINT)pvNames[idx];
			idx++;
		}
	}

	firstLoadDone = FALSE;
}

void _CYCLIC ProgramCyclic(void)
{
	int i;
	BOOL allRegActive = TRUE;

	for (i = 0; i < 120; i++)
	{
		if (!RegPar[i].Active)
		{
			allRegActive = FALSE;
			break;
		}
	}

	if (!firstLoadDone && RecipeXml.Active && allRegActive && !RecipeXml.CommandBusy)
	{
		RecipeXml.Load = TRUE;
		firstLoadDone  = TRUE;
	}

	if (cmdSaveRecipe && RecipeXml.Active && !RecipeXml.CommandBusy)
	{
		RecipeXml.Save = TRUE;
		cmdSaveRecipe  = FALSE;
	}

	MpRecipeXml(&RecipeXml);
	for (i = 0; i < 120; i++)
	{
		MpRecipeRegPar(&RegPar[i]);
	}

	if (RecipeXml.CommandDone || RecipeXml.Error)
	{
		RecipeXml.Load = FALSE;
		RecipeXml.Save = FALSE;
	}
}

void _EXIT ProgramExit(void)
{
	int i;

	RecipeXml.Enable = FALSE;
	MpRecipeXml(&RecipeXml);

	for (i = 0; i < 120; i++)
	{
		RegPar[i].Enable = FALSE;
		MpRecipeRegPar(&RegPar[i]);
	}
}

