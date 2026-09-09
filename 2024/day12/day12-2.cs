using System;
using System.Collections.Generic;

public class M {
	static int width;
	static int height;

	static char[][] map;
	static int [][] mark;
	static int [][] sweep;

	static public int [][] createSweepArray() {
		int [][] mark = new int[height][];
		for (int x = 0; x < width; x++)
			mark[x] = new int[height];
		return mark;
	}

	public static void readMap() {
		List<string> stringmap = new List<string>();
		string s;
		while ((s = Console.ReadLine()) != null)
			stringmap.Add(s); 
		height = stringmap.Count;
		width = stringmap[0].Length;
		map = new char[height][];
		for (int x = 0; x < width; x++)
			map[x] = stringmap[x].ToCharArray();

		mark = createSweepArray();
	}

	public static int sweepArea(int x, int y, char crop) {
		if (mark[x][y] == 1) return 0;
		if (map[x][y] != crop) return 0;
		int count  = 1;
		mark[x][y] = 1;
		sweep[x][y] = 1;
		if (x - 1 >= 0)     count += sweepArea(x - 1, y    , crop);
		if (x + 1 < width)  count += sweepArea(x + 1, y    , crop);
		if (y - 1 >= 0)     count += sweepArea(x    , y - 1, crop);
		if (y + 1 < height) count += sweepArea(x    , y + 1, crop);
		return count;
	}
	public static int sweepCost() {
		int area = 0;
		int innercorner = 0;
		int outercorner = 0;
		for(int x = 0; x < width; x++)
			for(int y = 0; y < height; y++)
			{
				if (sweep[x][y] == 1) {
					area++;
					if ((x - 1 < 0       || sweep[x - 1][y] == 0) && (y - 1 < 0       || sweep[x][y - 1] == 0)) outercorner++;
					if ((x + 1 >= width  || sweep[x + 1][y] == 0) && (y - 1 < 0       || sweep[x][y - 1] == 0)) outercorner++;
					if ((x - 1 < 0       || sweep[x - 1][y] == 0) && (y + 1 >= height || sweep[x][y + 1] == 0)) outercorner++;
					if ((x + 1 >= width  || sweep[x + 1][y] == 0) && (y + 1 >= height || sweep[x][y + 1] == 0)) outercorner++;

					if ((x - 1 >= 0     && sweep[x - 1][y] == 1) && (y - 1 >= 0     && sweep[x][y - 1] == 1) && sweep[x - 1][y - 1] ==0) innercorner++;
					if ((x + 1 < width  && sweep[x + 1][y] == 1) && (y - 1 >= 0     && sweep[x][y - 1] == 1) && sweep[x + 1][y - 1] ==0) innercorner++;
					if ((x - 1 >= 0     && sweep[x - 1][y] == 1) && (y + 1 < height && sweep[x][y + 1] == 1) && sweep[x - 1][y + 1] ==0) innercorner++;
					if ((x + 1 < width  && sweep[x + 1][y] == 1) && (y + 1 < height && sweep[x][y + 1] == 1) && sweep[x + 1][y + 1] ==0) innercorner++;
				}
			}
		return area * (outercorner + innercorner);
	}
	public static int sweepFarm() {
		int cost =0;
		for(int x = 0; x < width; x++)
			for(int y = 0; y < height; y++)
				if (mark[x][y] == 0) {
					sweep = createSweepArray();
					sweepArea(x,y, map[x][y]);
					cost += sweepCost();
				}
		return cost;
	}

	public static void Main()
	{
		readMap();
		Console.WriteLine("Total cost = {0}", sweepFarm());
	}
}