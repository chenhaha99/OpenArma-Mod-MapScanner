// OAMapScanner_Init.c — Auto-registers /oamapscan via modded game class.
// No prefab needed — hooks into game start automatically.

modded class SCR_BaseGameMode
{
	override void OnGameModeStart()
	{
		super.OnGameModeStart();
		// Delay 5 seconds to ensure ChatPanelManager is initialized
		GetGame().GetCallqueue().CallLater(OAMapScanner_DeferredRegister, 5000, false);
	}
}

void OAMapScanner_DeferredRegister()
{
	OAMapScanner_Main.Register();
}
