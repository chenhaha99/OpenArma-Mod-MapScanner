// OAMapScanner_Roads.c — Scans the road network via RoadNetworkManager.
// Divides the map into grid cells and queries roads per cell.
// Calculates road length from point distances.

class OAMapScanner_Roads
{
	protected static const float GRID_CELL_SIZE = 2000;
	
	int Scan(BaseWorld world, OAMapScanner_FileExport exporter, float sizeX, float sizeZ, float offsetX, float offsetZ)
	{
		ChimeraAIWorld aiWorld = ChimeraAIWorld.Cast(GetGame().GetAIWorld());
		RoadNetworkManager roadMgr;
		if (aiWorld)
			roadMgr = aiWorld.GetRoadNetworkManager();
		if (!roadMgr)
		{
			OAMapScanner_Main.ChatMsg("  RoadNetworkManager not available, skipping roads");
			return 0;
		}
		
		ref array<BaseRoad> processedRoads = {};
		int totalRoads = 0;
		float totalLength = 0;
		
		int cellsX = Math.Ceil(sizeX / GRID_CELL_SIZE);
		int cellsZ = Math.Ceil(sizeZ / GRID_CELL_SIZE);
		
		OAMapScanner_Main.ChatMsg(string.Format("  Road grid: %1x%2 cells (%3m)", cellsX, cellsZ, GRID_CELL_SIZE));
		
		for (int cx = 0; cx < cellsX; cx++)
		{
			for (int cz = 0; cz < cellsZ; cz++)
			{
				float minX = offsetX + cx * GRID_CELL_SIZE;
				float minZ = offsetZ + cz * GRID_CELL_SIZE;
				float maxX = minX + GRID_CELL_SIZE;
				float maxZ = minZ + GRID_CELL_SIZE;
				
				vector aabbMin = Vector(minX, -1000, minZ);
				vector aabbMax = Vector(maxX, 1000, maxZ);
				
				array<BaseRoad> roads = {};
				int count = roadMgr.GetRoadsInAABB(aabbMin, aabbMax, roads);
				
				for (int i = 0; i < count; i++)
				{
					BaseRoad road = roads[i];
					if (!road)
						continue;
					
					if (processedRoads.Find(road) >= 0)
						continue;
					processedRoads.Insert(road);
					
					float width = road.GetWidth();
					
					array<vector> points = {};
					road.GetPoints(points);
					
					if (points.Count() < 2)
						continue;
					
					string roadType = ClassifyRoad(width);
					
					// Calculate road length from point-to-point distances
					float length = 0;
					array<ref array<float>> pointPairs = {};
					for (int p = 0; p < points.Count(); p++)
					{
						array<float> pair = {};
						pair.Insert(points[p][0]);
						pair.Insert(points[p][2]);
						pointPairs.Insert(pair);
						
						if (p > 0)
						{
							float dx = points[p][0] - points[p - 1][0];
							float dz = points[p][2] - points[p - 1][2];
							length = length + Math.Sqrt(dx * dx + dz * dz);
						}
					}
					
					// Round length to 1 decimal
					int lenRound = Math.Round(length * 10);
					length = lenRound * 0.1;
					
					exporter.AddRoad(roadType, width, length, pointPairs);
					totalRoads++;
					totalLength = totalLength + length;
				}
			}
			
			if (cx % 2 == 0)
				OAMapScanner_Main.ChatMsg(string.Format("  Road scan col %1/%2 (%3 roads, %4m total)", cx, cellsX, totalRoads, Math.Round(totalLength)));
		}
		
		OAMapScanner_Main.ChatMsg(string.Format("  Total: %1 roads, %2m network length", totalRoads, Math.Round(totalLength)));
		return totalRoads;
	}
	
	protected string ClassifyRoad(float width)
	{
		if (width >= 7.0)
			return "main_road";
		if (width >= 4.5)
			return "secondary";
		if (width >= 2.5)
			return "track";
		return "path";
	}
}
