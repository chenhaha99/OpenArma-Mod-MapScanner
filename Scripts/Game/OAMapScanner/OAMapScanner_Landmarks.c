// OAMapScanner_Landmarks.c — Scans all map descriptor types via MapEntity.GetByType().
// Extracts landmarks with full metadata: position, name, type, angle, range, priority, links.

class OAMapScanner_Landmarks
{
	static const int MDT_NAME_CITY = 1;
	static const int MDT_NAME_VILLAGE = 2;
	static const int MDT_NAME_TOWN = 3;
	static const int MDT_NAME_SETTLEMENT = 4;
	static const int MDT_NAME_HILL = 5;
	static const int MDT_NAME_RIDGE = 6;
	static const int MDT_NAME_VALLEY = 7;
	static const int MDT_NAME_ISLAND = 8;
	static const int MDT_NAME_LOCAL = 9;
	static const int MDT_NAME_GENERIC = 10;
	static const int MDT_NAME_WATER_MINOR = 11;
	static const int MDT_NAME_WATER_MAJOR = 12;
	static const int MDT_NAME_SEA_MINOR = 13;
	static const int MDT_NAME_SEA_MAJOR = 14;
	static const int MDT_AIRPORT = 30;
	static const int MDT_PORT = 31;
	static const int MDT_BASE = 32;
	static const int MDT_BUNKER = 33;
	static const int MDT_FORTRESS = 34;
	static const int MDT_CHURCH = 40;
	static const int MDT_TOWER = 41;
	static const int MDT_VIEWTOWER = 42;
	static const int MDT_WATERTOWER = 43;
	static const int MDT_LIGHTHOUSE = 44;
	static const int MDT_BUILDING = 45;
	static const int MDT_HOUSE = 46;
	static const int MDT_MONUMENT = 47;
	static const int MDT_RUIN = 48;
	static const int MDT_FUELSTATION = 50;
	static const int MDT_HOSPITAL = 51;
	static const int MDT_POLICE = 52;
	static const int MDT_FIREDEP = 53;
	static const int MDT_STORE = 54;
	static const int MDT_HOTEL = 55;
	static const int MDT_PUB = 56;
	static const int MDT_MAINROAD = 60;
	static const int MDT_ROAD = 61;
	static const int MDT_TRACK = 62;
	static const int MDT_RAILWAY = 63;
	static const int MDT_BUSSTOP = 64;
	static const int MDT_BUSSTATION = 65;
	static const int MDT_PARKING = 66;
	static const int MDT_POWER_LINE = 16;
	static const int MDT_CROSS = 17;
	static const int MDT_ROCK = 19;
	static const int MDT_TREE = 20;
	static const int MDT_BUSH = 21;
	static const int MDT_FENCE = 22;
	static const int MDT_WELL = 25;
	static const int MDT_POWER_POLE = 26;
	static const int MDT_CAMP = 35;
	static const int MDT_SHELTER = 36;
	static const int MDT_FLAG = 37;
	static const int MDT_GATE = 38;
	static const int MDT_CASTLE = 39;
	static const int MDT_NAMED_AREA = 58;
	static const int MDT_NAMED_SETTLEMENT = 59;
	static const int MDT_LAKE_NAMED = 67;
	static const int MDT_BAY_NAMED = 68;
	static const int MDT_SEA_NAMED = 69;
	static const int MDT_CAVE = 70;
	static const int MDT_LANDMARK = 71;
	static const int MDT_VIEWPOINT = 72;
	
	protected int m_iLinkCount;
	
	static const int MDT_SCAN_MAX = 100;
	
	protected void BuildKnownTypes(out set<int> known)
	{
		known = new set<int>();
		known.Insert(MDT_NAME_CITY); known.Insert(MDT_NAME_VILLAGE); known.Insert(MDT_NAME_TOWN);
		known.Insert(MDT_NAME_SETTLEMENT); known.Insert(MDT_NAME_HILL); known.Insert(MDT_NAME_RIDGE);
		known.Insert(MDT_NAME_VALLEY); known.Insert(MDT_NAME_ISLAND); known.Insert(MDT_NAME_LOCAL);
		known.Insert(MDT_NAME_GENERIC); known.Insert(MDT_NAME_WATER_MINOR); known.Insert(MDT_NAME_WATER_MAJOR);
		known.Insert(MDT_NAME_SEA_MINOR); known.Insert(MDT_NAME_SEA_MAJOR);
		known.Insert(MDT_AIRPORT); known.Insert(MDT_PORT); known.Insert(MDT_BASE);
		known.Insert(MDT_BUNKER); known.Insert(MDT_FORTRESS);
		known.Insert(MDT_CHURCH); known.Insert(MDT_TOWER); known.Insert(MDT_VIEWTOWER);
		known.Insert(MDT_WATERTOWER); known.Insert(MDT_LIGHTHOUSE); known.Insert(MDT_MONUMENT);
		known.Insert(MDT_RUIN); known.Insert(MDT_CAVE); known.Insert(MDT_LANDMARK);
		known.Insert(MDT_VIEWPOINT);
		known.Insert(MDT_FUELSTATION); known.Insert(MDT_HOSPITAL); known.Insert(MDT_POLICE);
		known.Insert(MDT_FIREDEP); known.Insert(MDT_STORE); known.Insert(MDT_HOTEL); known.Insert(MDT_PUB);
		known.Insert(MDT_BUSSTOP); known.Insert(MDT_BUSSTATION); known.Insert(MDT_PARKING);
		known.Insert(MDT_RAILWAY); known.Insert(MDT_MAINROAD); known.Insert(MDT_ROAD); known.Insert(MDT_TRACK);
		known.Insert(MDT_BUILDING); known.Insert(MDT_HOUSE);
		known.Insert(MDT_POWER_LINE); known.Insert(MDT_CROSS); known.Insert(MDT_ROCK);
		known.Insert(MDT_TREE); known.Insert(MDT_BUSH); known.Insert(MDT_FENCE);
		known.Insert(MDT_WELL); known.Insert(MDT_POWER_POLE);
		known.Insert(MDT_CAMP); known.Insert(MDT_SHELTER); known.Insert(MDT_FLAG);
		known.Insert(MDT_GATE); known.Insert(MDT_CASTLE);
		known.Insert(MDT_NAMED_AREA); known.Insert(MDT_NAMED_SETTLEMENT);
		known.Insert(MDT_LAKE_NAMED); known.Insert(MDT_BAY_NAMED); known.Insert(MDT_SEA_NAMED);
	}
	
	int Scan(MapEntity mapEntity, OAMapScanner_FileExport exporter)
	{
		if (!mapEntity)
		{
			OAMapScanner_Main.ChatMsg("  WARNING: No MapEntity, skipping landmarks");
			return 0;
		}
		
		m_iLinkCount = 0;
		int totalCount = 0;
		
		totalCount += ScanType(mapEntity, MDT_NAME_CITY, "city", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_TOWN, "town", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_VILLAGE, "village", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_SETTLEMENT, "settlement", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_HILL, "hill", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_RIDGE, "ridge", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_VALLEY, "valley", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_ISLAND, "island", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_LOCAL, "local", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_GENERIC, "generic_name", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_WATER_MINOR, "river", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_WATER_MAJOR, "lake", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_SEA_MINOR, "bay", exporter);
		totalCount += ScanType(mapEntity, MDT_NAME_SEA_MAJOR, "sea", exporter);
		
		totalCount += ScanType(mapEntity, MDT_AIRPORT, "airport", exporter);
		totalCount += ScanType(mapEntity, MDT_PORT, "port", exporter);
		totalCount += ScanType(mapEntity, MDT_BASE, "military_base", exporter);
		totalCount += ScanType(mapEntity, MDT_BUNKER, "bunker", exporter);
		totalCount += ScanType(mapEntity, MDT_FORTRESS, "fortress", exporter);
		
		totalCount += ScanType(mapEntity, MDT_CHURCH, "church", exporter);
		totalCount += ScanType(mapEntity, MDT_TOWER, "tower", exporter);
		totalCount += ScanType(mapEntity, MDT_VIEWTOWER, "viewtower", exporter);
		totalCount += ScanType(mapEntity, MDT_WATERTOWER, "watertower", exporter);
		totalCount += ScanType(mapEntity, MDT_LIGHTHOUSE, "lighthouse", exporter);
		totalCount += ScanType(mapEntity, MDT_MONUMENT, "monument", exporter);
		totalCount += ScanType(mapEntity, MDT_RUIN, "ruin", exporter);
		totalCount += ScanType(mapEntity, MDT_CAVE, "cave", exporter);
		totalCount += ScanType(mapEntity, MDT_LANDMARK, "landmark", exporter);
		totalCount += ScanType(mapEntity, MDT_VIEWPOINT, "viewpoint", exporter);
		
		totalCount += ScanType(mapEntity, MDT_FUELSTATION, "fuel_station", exporter);
		totalCount += ScanType(mapEntity, MDT_HOSPITAL, "hospital", exporter);
		totalCount += ScanType(mapEntity, MDT_POLICE, "police_station", exporter);
		totalCount += ScanType(mapEntity, MDT_FIREDEP, "fire_station", exporter);
		totalCount += ScanType(mapEntity, MDT_STORE, "store", exporter);
		totalCount += ScanType(mapEntity, MDT_HOTEL, "hotel", exporter);
		totalCount += ScanType(mapEntity, MDT_PUB, "pub", exporter);
		
		totalCount += ScanType(mapEntity, MDT_BUSSTOP, "bus_stop", exporter);
		totalCount += ScanType(mapEntity, MDT_BUSSTATION, "bus_station", exporter);
		totalCount += ScanType(mapEntity, MDT_PARKING, "parking", exporter);
		totalCount += ScanType(mapEntity, MDT_RAILWAY, "railway", exporter);
		
		totalCount += ScanType(mapEntity, MDT_POWER_LINE, "power_line", exporter);
		totalCount += ScanType(mapEntity, MDT_CROSS, "crossroad", exporter);
		totalCount += ScanType(mapEntity, MDT_ROCK, "rock", exporter);
		totalCount += ScanType(mapEntity, MDT_TREE, "tree", exporter);
		totalCount += ScanType(mapEntity, MDT_BUSH, "bush", exporter);
		totalCount += ScanType(mapEntity, MDT_FENCE, "fence", exporter);
		totalCount += ScanType(mapEntity, MDT_WELL, "well", exporter);
		totalCount += ScanType(mapEntity, MDT_POWER_POLE, "power_pole", exporter);
		totalCount += ScanType(mapEntity, MDT_CAMP, "camp", exporter);
		totalCount += ScanType(mapEntity, MDT_SHELTER, "shelter", exporter);
		totalCount += ScanType(mapEntity, MDT_FLAG, "flag", exporter);
		totalCount += ScanType(mapEntity, MDT_GATE, "gate", exporter);
		totalCount += ScanType(mapEntity, MDT_CASTLE, "castle", exporter);
		totalCount += ScanType(mapEntity, MDT_NAMED_AREA, "named_area", exporter);
		totalCount += ScanType(mapEntity, MDT_NAMED_SETTLEMENT, "named_settlement", exporter);
		totalCount += ScanType(mapEntity, MDT_LAKE_NAMED, "lake_named", exporter);
		totalCount += ScanType(mapEntity, MDT_BAY_NAMED, "bay_named", exporter);
		totalCount += ScanType(mapEntity, MDT_SEA_NAMED, "sea_named", exporter);
		
		// Discovery: exhaustive scan of all descriptor types 0..MDT_SCAN_MAX
		set<int> knownTypes;
		BuildKnownTypes(knownTypes);
		int discoveredCount = 0;
		
		for (int t = 0; t <= MDT_SCAN_MAX; t++)
		{
			if (knownTypes.Contains(t))
				continue;
			
			array<MapItem> probeItems = {};
			int probeCount = mapEntity.GetByType(probeItems, t);
			if (probeCount <= 0)
				continue;
			
			string typeName = string.Format("mdt_%1", t);
			totalCount += ScanType(mapEntity, t, typeName, exporter);
			discoveredCount += probeCount;
			OAMapScanner_Main.ChatMsg(string.Format("  DISCOVERED mdt_%1: %2 items", t, probeCount));
		}
		
		if (discoveredCount > 0)
			OAMapScanner_Main.ChatMsg(string.Format("  Discovery total: %1 items in unknown types", discoveredCount));
		
		if (m_iLinkCount > 0)
			OAMapScanner_Main.ChatMsg(string.Format("  Links found: %1", m_iLinkCount));
		
		return totalCount;
	}
	
	protected int ScanType(MapEntity mapEntity, int descriptorType, string typeName, OAMapScanner_FileExport exporter)
	{
		array<MapItem> items = {};
		int count = mapEntity.GetByType(items, descriptorType);
		
		if (count == 0)
			return 0;
		
		for (int i = 0; i < count; i++)
		{
			MapItem item = items[i];
			if (!item)
				continue;
			
			vector pos = item.GetPos();
			string name = item.GetDisplayName();
			int factionIdx = item.GetFactionIndex();
			string infoText = item.GetInfoText();
			int groupType = item.GetGroupType();
			string imageDef = item.GetImageDef();
			
			int baseType = item.GetBaseType();
			float angle = item.GetAngle();
			float range = item.GetRange();
			int priority = item.GetPriority();
			
			// Resolve StringTable IDs to localized names (en + zh-Hans)
			string nameRaw = "";
			string nameEn = "";
			string nameZh = "";
			if (name.StartsWith("#"))
			{
				nameRaw = name;
				
				string origLang;
				WidgetManager.GetLanguage(origLang);
				
				WidgetManager.SetLanguage("en_us");
				string enResult = WidgetManager.Translate(name);
				if (enResult != "" && enResult != name)
					nameEn = enResult;
				
				WidgetManager.SetLanguage("zh_cn");
				string zhResult = WidgetManager.Translate(name);
				if (zhResult != "" && zhResult != name && zhResult != nameEn)
					nameZh = zhResult;
				
				WidgetManager.SetLanguage(origLang);
				
				if (nameEn != "")
					name = nameEn;
			}
			
			// Collect links
			array<MapLink> links = {};
			int linkCount = item.GetLinks(links);
			
			array<string> linkTargetNames = {};
			for (int li = 0; li < linkCount; li++)
			{
				MapLink link = links[li];
				if (!link)
					continue;
				MapItem target = link.Target();
				if (target)
				{
					string targetName = target.GetDisplayName();
					if (targetName != "")
					{
						if (targetName.StartsWith("#"))
						{
							string tEn = WidgetManager.Translate(targetName);
							if (tEn != "" && tEn != targetName)
								targetName = tEn;
						}
						linkTargetNames.Insert(targetName);
					}
				}
				m_iLinkCount++;
			}
			
			exporter.AddLandmark(name, typeName, descriptorType, baseType,
				pos, factionIdx, infoText, groupType, imageDef,
				angle, range, priority, linkTargetNames, nameRaw, nameEn, nameZh);
		}
		
		OAMapScanner_Main.ChatMsg(string.Format("  %1: %2", typeName, count));
		
		return count;
	}
}
