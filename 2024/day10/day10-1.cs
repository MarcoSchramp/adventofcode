using System;
using System.IO;
using System.Collections.Generic;

class Map {
	int [][] heights;
	int [][] mark;
	
	public void readMap() {
		List<string> map = new List<string>();
		string s;
		while ((s = Console.ReadLine()) != null)
			map.Add(s); 
		heights = new int[map.Count][];
		mark = new int[map.Count][];
		for (int x = 0; x < map.Count; x++)
		{
			s = map[x];
			heights[x] = new int[s.Length];
			mark[x] = new int[s.Length];
			for(int y = 0; y < s.Length; y++)
				heights[x][y] = int.Parse(s.Substring(y, 1));
		}
	}

	public void markClear() {
		for (int x = 0; x < mark.Length; x++)
			for (int y = 0; y < mark[x].Length; y++)
				mark[x][y] = -1; 
	}

	public void markStart(int x, int y) {
		mark[x][y] = 0; 
	}

	public int[][] markDup() {
		int[][] targetmark = new int[mark.Length][];
		for (int x = 0; x < mark.Length; x++)
		{
			targetmark[x] = new int[mark[x].Length];
			for (int y = 0; y < mark[x].Length; y++)
				targetmark[x][y] = mark[x][y]; 
		}
		return targetmark;
	}

	int markNeighbour(int [][] mark, int level, int x, int y, int height)
	{
		// In range
		if (x < 0) return 0;
		if (y < 0) return 0;
		if (x >= mark.Length) return 0;
		if (y >= mark[x].Length) return 0;

		// Already marked
		if (mark[x][y] != -1 || (mark[x][y] >= 0 && mark[x][y] < level))
			return 0; // already reached

		// Heightdiff OK?
		int diff = height - heights[x][y];
		if (diff != -1 ) // we go only up!
			return 0; // cannot step 

		mark[x][y] = level;
		return 1;
	}


	public int markLevel(int level) {
		int markcount = 0;
		int [][] targetMark = markDup();
		for (int x = 0; x < mark.Length; x++)
			for (int y = 0; y < mark[x].Length; y++)
				if (mark[x][y] != -1) {
					markcount += markNeighbour(targetMark, level, x + 1, y + 0 , heights[x][y]);
					markcount += markNeighbour(targetMark, level, x + 0, y + 1, heights[x][y]);
					markcount += markNeighbour(targetMark, level, x - 1, y + 0 , heights[x][y]);
					markcount += markNeighbour(targetMark, level, x + 0, y - 1, heights[x][y]);
				}
		mark = targetMark;
		return markcount;
	}

	public void printHeightsMap() {
		for (int x = 0; x < mark.Length; x++) {
			for (int y = 0; y < mark[x].Length; y++)
				Console.Write("{0}", heights[x][y]);
			Console.WriteLine();
			}
		
	}

	public void printMarkMap() {
		for (int x = 0; x < mark.Length; x++) {
			for (int y = 0; y < mark[x].Length; y++)
				Console.Write("{0,3} ", mark[x][y]);
			Console.WriteLine();
			}
		
		Console.WriteLine();
	}

	public int countMarkedTops() {
		int count = 0;
		for (int x = 0; x < mark.Length; x++) 
			for (int y = 0; y < mark[x].Length; y++)
				if (mark[x][y] != -1 && heights[x][y] == 9) count++;
		return count;
	}
	public int walkAllStartPoints() {
		int count = 0;
		for (int x = 0; x < heights.Length; x++)
			for (int y = 0; y < heights[x].Length; y++)
				if (heights[x][y] == 0)
				{
					markClear();
					markStart(x,y);
					int level = 1;
					while (markLevel(level++) > 0) ;
					int localcount = countMarkedTops();
					count += localcount;
					printMarkMap();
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