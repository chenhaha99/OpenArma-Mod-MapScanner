// OAMapScanner_FileExport.c — Exports Landmarks + Roads as JSON to $profile:OA_MapScanner/.
// Lightweight version: entity/terrain/water data is handled by OA_MapExporter.
// Format v2.0: scanner-only data (landmarks + roads).

class OAMapScanner_FileExport
{
	protected ref array<string> m_aLines;
	protected string m_sMapName;
	protected bool m_bFirstLandmark;
	protected bool m_bFirstRoad;
	
	void OAMapScanner_FileExport()
	{
		m_aLines = {};
	}
	
	string GetMapName()
	{
		return m_sMapName;
	}
	
	void BeginExport(string mapName, float sizeX, float sizeZ, float maxElev, float offsetX, float offsetZ, 
		float minElev, float maxElevPrecise, float terrainUnitScale,
		bool hasOcean, float oceanBaseHeight, vector worldMins, vector worldMaxs, int totalEntityCount)
	{
		m_sMapName = mapName;
		m_bFirstLandmark = true;
		m_bFirstRoad = true;
		
		m_aLines.Clear();
		m_aLines.Insert("{");
		m_aLines.Insert("  \"format_version\": \"2.0\",");
		m_aLines.Insert("  \"scanner_version\": \"2.0.0\",");
		m_aLines.Insert("  \"tool\": \"OA_MapScanner\",");
		
		int year, month, day, hour, minute, second;
		System.GetYearMonthDay(year, month, day);
		System.GetHourMinuteSecond(hour, minute, second);
		string dateStr = string.Format("%1-%2-%3T%4:%5:%6Z", 
			year, FormatPad(month), FormatPad(day), FormatPad(hour), FormatPad(minute), FormatPad(second));
		m_aLines.Insert(string.Format("  \"scan_date\": \"%1\",", dateStr));
		
		m_aLines.Insert("  \"map\": {");
		m_aLines.Insert(string.Format("    \"name\": \"%1\",", EscapeJson(mapName)));
		m_aLines.Insert(string.Format("    \"size\": [%1, %2],", sizeX, sizeZ));
		m_aLines.Insert(string.Format("    \"offset\": [%1, %2],", offsetX, offsetZ));
		m_aLines.Insert(string.Format("    \"max_elevation\": %1,", maxElev));
		m_aLines.Insert(string.Format("    \"min_elevation\": %1,", minElev));
		m_aLines.Insert(string.Format("    \"max_elevation_precise\": %1,", maxElevPrecise));
		m_aLines.Insert(string.Format("    \"terrain_unit_scale\": %1,", terrainUnitScale));
		m_aLines.Insert(string.Format("    \"has_ocean\": %1,", BoolStr(hasOcean)));
		m_aLines.Insert(string.Format("    \"ocean_base_height\": %1,", oceanBaseHeight));
		m_aLines.Insert(string.Format("    \"world_bounds_min\": [%1, %2, %3],", worldMins[0], worldMins[1], worldMins[2]));
		m_aLines.Insert(string.Format("    \"world_bounds_max\": [%1, %2, %3],", worldMaxs[0], worldMaxs[1], worldMaxs[2]));
		m_aLines.Insert(string.Format("    \"total_entity_count\": %1", totalEntityCount));
		m_aLines.Insert("  },");
		
		m_aLines.Insert("  \"landmarks\": [");
	}
	
	void AddLandmark(string name, string type, int rawType, int baseType,
		vector pos, int factionIdx, string infoText, int groupType, string imageDef,
		float angle, float range, int priority, array<string> linkTargetNames,
		string nameRaw = "", string nameEn = "", string nameZh = "")
	{
		float x = pos[0], y = pos[1], z = pos[2];
		string prefix = "    ";
		if (!m_bFirstLandmark)
			prefix = "    ,";
		m_bFirstLandmark = false;
		
		string line = prefix + "{";
		line = line + string.Format("\"name\":\"%1\"", EscapeJson(name));
		if (nameRaw != "" && nameRaw != name)
			line = line + string.Format(",\"name_raw\":\"%1\"", EscapeJson(nameRaw));
		if (nameEn != "")
			line = line + string.Format(",\"name_en\":\"%1\"", EscapeJson(nameEn));
		if (nameZh != "")
			line = line + string.Format(",\"name_zh\":\"%1\"", EscapeJson(nameZh));
		line = line + string.Format(",\"type\":\"%1\"", type);
		line = line + string.Format(",\"descriptor_type_raw\":%1", rawType);
		line = line + string.Format(",\"base_type\":%1", baseType);
		line = line + string.Format(",\"pos\":[%1,%2,%3]", x, y, z);
		line = line + string.Format(",\"faction_index\":%1", factionIdx);
		if (infoText != "")
			line = line + string.Format(",\"info_text\":\"%1\"", EscapeJson(infoText));
		line = line + string.Format(",\"group_type\":%1", groupType);
		if (imageDef != "")
			line = line + string.Format(",\"image_def\":\"%1\"", EscapeJson(imageDef));
		line = line + string.Format(",\"angle\":%1", angle);
		line = line + string.Format(",\"range\":%1", range);
		line = line + string.Format(",\"priority\":%1", priority);
		
		if (linkTargetNames && linkTargetNames.Count() > 0)
		{
			line = line + ",\"links\":[";
			for (int li = 0; li < linkTargetNames.Count(); li++)
			{
				if (li > 0)
					line = line + ",";
				line = line + string.Format("\"%1\"", EscapeJson(linkTargetNames[li]));
			}
			line = line + "]";
		}
		
		line = line + "}";
		
		m_aLines.Insert(line);
	}
	
	// Enfusion strings silently truncate around ~8192 chars.
	// Roads with many points easily exceed this, so we split across multiple lines.
	static const int ROAD_CHUNK_LIMIT = 6000;
	
	void AddRoad(string type, float width, float length, array<ref array<float>> points)
	{
		string prefix = "    ";
		if (!m_bFirstRoad)
			prefix = "    ,";
		m_bFirstRoad = false;
		
		string header = prefix + "{";
		header = header + string.Format("\"type\":\"%1\"", type);
		header = header + string.Format(",\"width\":%1", width);
		header = header + string.Format(",\"length\":%1", length);
		header = header + ",\"points\":[";
		
		string chunk = header;
		for (int i = 0; i < points.Count(); i++)
		{
			string pt;
			if (i > 0)
				pt = string.Format(",[%1,%2]", points[i][0], points[i][1]);
			else
				pt = string.Format("[%1,%2]", points[i][0], points[i][1]);
			
			if (chunk.Length() + pt.Length() > ROAD_CHUNK_LIMIT)
			{
				m_aLines.Insert(chunk);
				chunk = pt;
			}
			else
			{
				chunk = chunk + pt;
			}
		}
		
		chunk = chunk + "]}";
		m_aLines.Insert(chunk);
	}
	
	void TransitionToRoads()
	{
		m_aLines.Insert("  ],");
		m_aLines.Insert("  \"roads\": [");
		m_bFirstRoad = true;
	}
	
	string FinishExport()
	{
		m_aLines.Insert("  ]");
		m_aLines.Insert("}");
		
		string basePath = "$profile:OA_MapScanner";
		FileIO.MakeDirectory(basePath);
		string dirPath = string.Format("%1/%2", basePath, m_sMapName);
		FileIO.MakeDirectory(dirPath);
		
		string filePath = string.Format("%1/%2_mapdata.json", dirPath, m_sMapName);
		
		FileHandle fh = FileIO.OpenFile(filePath, FileMode.WRITE);
		if (!fh)
		{
			Print(string.Format("[OAMapScanner] ERROR: Failed to open %1 for writing", filePath), LogLevel.ERROR);
			OAMapScanner_Main.ChatMsg("ERROR: Cannot write file! Check path.");
			return "WRITE_FAILED";
		}
		
		for (int i = 0; i < m_aLines.Count(); i++)
		{
			fh.WriteLine(m_aLines[i]);
		}
		fh.Close();
		
		OAMapScanner_Main.ChatMsg(string.Format("File written: %1 (%2 lines)", filePath, m_aLines.Count()));
		return filePath;
	}
	
	protected string EscapeJson(string input)
	{
		string result = input;
		string bs = "\\";
		string qt = "\"";
		result.Replace(bs, bs + bs);
		result.Replace(qt, bs + qt);
		return result;
	}
	
	protected string FormatPad(int val)
	{
		if (val < 10)
			return "0" + val.ToString();
		return val.ToString();
	}
	
	protected string BoolStr(bool val)
	{
		if (val)
			return "true";
		return "false";
	}
}
