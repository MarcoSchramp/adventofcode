using System;
using System.IO;
using System.Collections.Generic;

class Map {
	int [][] heights;
	
	public void readMap() {
		List<string> map = new List<string>();
		string s;
		while ((s = Console.ReadLine()) != null)
			map.Add(s); 
		heights = new int[map.Count][];
		for (int x = 0; x < map.Count; x++)
		{
			s = map[x];
			heights[x] = new int[s.Length];
			for(int y = 0; y < s.Length; y++)
				heights[x][y] = int.Parse(s.Substring(y, 1));
		}
	}

	public void printHeightsMap() {
		for (int x = 0; x < heights.Length; x++) {
			for (int y = 0; y < heights[x].Length; y++)
				Console.Write("{0}", heights[x][y]);
			Console.WriteLine();
		}
	}

	int gotoStep(int x, int y) {
		if (heights[x][y] == 9)
			return 1;
		int count = 0;
		if (x - 1 >= 0                && heights[x-1][y  ] == heights[x][y] + 1) count += gotoStep (x-1,y  );
		if (x + 1 < heights.Length    && heights[x+1][y  ] == heights[x][y] + 1) count += gotoStep (x+1,y  );
		if (y - 1 >= 0                && heights[x  ][y-1] == heights[x][y] + 1) count += gotoStep (x  ,y-1);
		if (y + 1 < heights[x].Length && heights[x  ][y+1] == heights[x][y] + 1) count += gotoStep (x  ,y+1);
		return count;
	}

	public int walkAllStartPoints() {
		int count = 0;
		for (int x = 0; x < heights.Length; x++)
			for (int y = 0; y < heights[x].Length; y++)
				if (heights[x][y] == 0)
				{
					int localcount = gotoStep(x,y);
					count += localcount;
					Console.WriteLine ("Tops reached: {0}", localcount);
				}
		return count;
		
	}
	

}


public class M {
	public static void Main() {
		Map map = new Map();
		map.readMap();

		map.printHeightsMap();
		int count = map.walkAllStartPoints();
		Console.WriteLine("result: {0}" , count);

	}
}