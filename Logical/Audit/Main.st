
PROGRAM _INIT
	(* Insert code here *)
	 
END_PROGRAM

PROGRAM _CYCLIC
	// 1. Налаштування параметрів перед викликом ФБ
	FB_Audit.Enable     := TRUE;
	FB_Audit.MpLink     := ADR(gAuditTrail);
	FB_Audit.DeviceName := ADR('AUDIT');

	// 2. По передньому фронту Trigger запускаємо експорт у файл
	IF EDGEPOS(Trigger) THEN
		FB_Audit.Export := TRUE;
	END_IF

	// 3. Виклик функціонального блоку ПІСЛЯ встановлення всіх входів
	FB_Audit();

	// 4. Тимчасово вимкнено для діагностики (щоб побачити StatusID та CommandDone)
	 IF FB_Audit.CommandDone OR FB_Audit.Error THEN
	 	FB_Audit.Export := FALSE;
	 END_IF

	FB_Audit.ErrorReset := FB_Audit.Error;
	
//	IF ProgState[1] <> oldProgState1 THEN
//		auditType    := "ProgState[1]";
//		auditComment := "";
//
//		IF ProgState[1] THEN
//			auditMsg := "Автоматичний режим увімкнено";
//		ELSE
//			auditMsg := "Автоматичний режим вимкнено";
//		END_IF
//
//		MpAuditCustomEvent(gAuditTrail, auditType, auditMsg, auditComment);
//		oldProgState1 := ProgState[1];
//	END_IF
END_PROGRAM

PROGRAM _EXIT
	(* Insert code here *)
	 
END_PROGRAM

