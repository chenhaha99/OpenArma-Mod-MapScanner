// OAMapScanner_Main.c — Entry point for the OA Map Scanner.
// Registers /oamapscan chat command and orchestrates Landmarks + Roads scanning.
// Entity/terrain/water data is handled by OA_MapExporter (Workbench tool).

class OAMapScanner_Main
{
	protected static bool s_bRegistered;
	protected static bool s_bScanning;
	
	protected static BaseWorld s_pWorld;
	protected static MapEntity s_pMapEntity;
	protected static ref OAMapScanner_FileExport s_pExporter;
	protected static float s_fSizeX;
	protected static float s_fSizeZ;
	protected static float s_fOffsetX;
	protected static float s_fOffsetZ;
	protected static int s_iLandmarkCount;
	protected static int s_iRoadCount;
	
	static void Register()
	{
		if (s_bRegistered)
			return;
		
		SCR_ChatPanelManager mgr = SCR_ChatPanelManager.GetInstance();
		if (!mgr)
		{
			Print("[OAMapScanner] ChatPanelManager not available", LogLevel.WARNING);
			return;
		}
		
		ChatCommandInvoker inv = mgr.GetCommandInvoker("oamapscan");
		if (inv)
			inv.Insert(OnCommandScan);
		
		s_bRegistered = true;
		Print("[OAMapScanner] Registered /oamapscan [MapName] command", LogLevel.NORMAL);
	}
	
	static void ChatMsg(string msg)
	{
		SCR_ChatPanelManager mgr = SCR_ChatPanelManager.GetInstance();
		if (mgr)
			mgr.ShowHelpMessage(msg);
		Print("[OAMapScanner] " + msg, LogLevel.NORMAL);
	}
	
	protected static void OnCommandScan(SCR_ChatPanel panel, string data)
	{
		if (s_bScanning)
		{
			ChatMsg("Scan already in progress...");
			return;
		}
		
		s_bScanning = true;
		ChatMsg("=== Starting map scan (Landmarks + Roads only) ===");
		
		s_pWorld = GetGame().GetWorld();
		if (!s_pWorld)
		{
			ChatMsg("ERROR: No world loaded!");
			s_bScanning = false;
			return;
		}
		
		string userMapName = data;
		string mapName = "UnknownMap";
		s_fSizeX = 0;
		s_fSizeZ = 0;
		float maxElev = 0;
		s_fOffsetX = 0;
		s_fOffsetZ = 0;
		
		s_pMapEntity = GetGame().GetMapManager();
		
		float minElev = 0;
		float maxElevPrecise = 0;
		float terrainUnitScale = 1.0;
		
		if (s_pMapEntity)
		{
			vector size = s_pMapEntity.Size();
			s_fSizeX = size[0];
			maxElev = size[1];
			s_fSizeZ = size[2];
			
			vector offset = s_pMapEntity.Offset();
			s_fOffsetX = offset[0];
			s_fOffsetZ = offset[2];
			
			minElev = s_pMapEntity.MinElevation();
			maxElevPrecise = s_pMapEntity.MaxElevation();
			terrainUnitScale = s_pMapEntity.TerrainUnitScale();
			
			if (userMapName != "")
			{
				mapName = userMapName;
				ChatMsg(string.Format("Using user-specified map name: %1", mapName));
			}
			else
			{
				MissionHeader mh = GetGame().GetMissionHeader();
				if (mh)
				{
					string worldPath = mh.GetWorldPath();
					if (worldPath != "")
						mapName = ExtractMapName(worldPath);
				}
			}
			
			ChatMsg(string.Format("Map: %1, Size: %2x%3m", mapName, s_fSizeX, s_fSizeZ));
		}
		else
		{
			ChatMsg("WARNING: MapEntity not found, using defaults (12800x12800)");
			s_fSizeX = 12800;
			s_fSizeZ = 12800;
		}
		
		bool hasOcean = s_pWorld.IsOcean();
		float oceanBaseHeight = 0;
		if (hasOcean)
			oceanBaseHeight = s_pWorld.GetOceanBaseHeight();
		
		vector worldMins, worldMaxs;
		s_pWorld.GetBoundBox(worldMins, worldMaxs);
		
		int entityCount = s_pWorld.GetNumEntities(0);
		
		s_pExporter = new OAMapScanner_FileExport();
		s_pExporter.BeginExport(mapName, s_fSizeX, s_fSizeZ, maxElev, s_fOffsetX, s_fOffsetZ, 
			minElev, maxElevPrecise, terrainUnitScale, hasOcean, oceanBaseHeight,
			worldMins, worldMaxs, entityCount);
		
		GetGame().GetCallqueue().CallLater(Phase1_Landmarks, 200, false);
	}
	
	protected static void Phase1_Landmarks()
	{
		ChatMsg("Phase 1/2: Scanning landmarks...");
		OAMapScanner_Landmarks landmarkScanner = new OAMapScanner_Landmarks();
		s_iLandmarkCount = landmarkScanner.Scan(s_pMapEntity, s_pExporter);
		ChatMsg(string.Format("  Landmarks done: %1 found", s_iLandmarkCount));
		
		s_pExporter.TransitionToRoads();
		
		GetGame().GetCallqueue().CallLater(Phase2_Roads, 200, false);
	}
	
	protected static void Phase2_Roads()
	{
		ChatMsg("Phase 2/2: Scanning roads...");
		OAMapScanner_Roads roadScanner = new OAMapScanner_Roads();
		s_iRoadCount = roadScanner.Scan(s_pWorld, s_pExporter, s_fSizeX, s_fSizeZ, s_fOffsetX, s_fOffsetZ);
		ChatMsg(string.Format("  Roads done: %1 segments", s_iRoadCount));
		
		GetGame().GetCallqueue().CallLater(Phase3_Finish, 200, false);
	}
	
	protected static void Phase3_Finish()
	{
		string outputPath = s_pExporter.FinishExport();
		
		ChatMsg("=== Scan complete! ===");
		ChatMsg(string.Format("Output: %1", outputPath));
		ChatMsg(string.Format("Summary: %1 landmarks, %2 roads", s_iLandmarkCount, s_iRoadCount));
		ChatMsg("NOTE: Entity/terrain/water data should be exported via OA_MapExporter (Workbench tool).");
		
		s_pWorld = null;
		s_pMapEntity = null;
		s_pExporter = null;
		s_bScanning = false;
	}
	
	protected static string ExtractMapName(string path)
	{
		array<string> parts = {};
		path.Split("/", parts, true);
		if (parts.Count() == 0)
			return "UnknownMap";
		
		string last = parts[parts.Count() - 1];
		array<string> dotParts = {};
		last.Split(".", dotParts, true);
		if (dotParts.Count() > 0)
			return dotParts[0];
		
		return last;
	}
}
