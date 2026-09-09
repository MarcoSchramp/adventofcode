using System;
using System.IO;
using System.Collections.Generic;

class Loc {
	public int x;
	public int y;
	public Loc(int x, int y) { this.x = x; this.y = y; }

	public Loc getAntiNode(Loc l, int repeat) {
		return new Loc(x + (x - l.x) * repeat, y + (y - l.y) * repeat);
	}
	override public string ToString() { return string.Format ("({0},{1})", x, y); }
}

class Freq {
	string FreqCode;
	List<Loc> AntennaLoc = new List<Loc>();

	public Freq(string FreqCode)  { this.FreqCode = FreqCode; }
	public void Add(Loc location) { AntennaLoc.Add(location); }
	public List<Loc> getAntiNodes() {
		List<Loc> antiNodes = new List<Loc>();
		for (int i = 0; i < AntennaLoc.Count; i++)
			for(int j = 0; j < AntennaLoc.Count; j++)
			{
				if (i ==j ) continue;
				int repeat = 0;
				Loc target;
				do {
					target = AntennaLoc[i].getAntiNode(AntennaLoc[j], repeat);
					antiNodes.Add(target);
					repeat++;
				} while (M.isOnMap(target));
			}
		return antiNodes;
	}

}

class FreqMap {
	public Dictionary<string, Freq> map = new Dictionary<string, Freq>();
	public void Add(string FreqCode, Loc location) {
		if (!map.ContainsKey(FreqCode))
			map.Add(FreqCode, new Freq(FreqCode));
		map[FreqCode].Add(location);
	}
	public List<Loc> getAntiNodes() {
		List<Loc> antiNodes = new List<Loc>();
		foreach(Freq f in map.Values) 
			antiNodes.AddRange(f.getAntiNodes());
		return antiNodes;
	}
}

public class M {
	static int width = 0;
	static int height = 0;
	static internal bool isOnMap(Loc l) {
		return l.x >= 0 && l.x < width && l.y >= 0 && l.y < height;
	}

	static void markMap(List<string> map, Loc l)
	{
		map[l.y] = map[l.y].Substring(0, l.x) + "@" + map[l.y].Substring(l.x + 1);
	}

	public static void Main() {
		// Read the file
		List<string> map = new List<string>();
		string s;
		while ((s = Console.ReadLine()) != null)
			map.Add(s);

		// Determine matrix size
		width = map[0].Length;
		height = map.Count;

		// Find the location of antennas
		FreqMap freqmap = new FreqMap();
		for(int y = 0; y < map.Count; y++)
			for (int x = 0; x < map[y].Length; x++) {
				string c= map[y].Substring(x, 1);
				if (c != ".")
					freqmap.Add(c, new Loc(x,y));
			}

		// Find the anti Nodes
		List<Loc> antiNodes = freqmap.getAntiNodes();
	

		// Remove locations outside map
		List<Loc> antiNodesInside = new List<Loc>();
		foreach (Loc l in antiNodes)
			if (M.isOnMap(l))
				antiNodesInside.Add(l);

		// Remove duplicate locations
		Dictionary<string, Loc> reducedLoc = new Dictionary<string, Loc>();
		foreach (Loc l in antiNodesInside)
			if (!reducedLoc.ContainsKey(l.ToString()))
				reducedLoc.Add(l.ToString(), l);
		
		// Back to a list and print!
		List<Loc> reducedAntiNodes = new List<Loc>(reducedLoc.Values);
	
		foreach (Loc l in reducedAntiNodes)
			Console.WriteLine(l);

		Console.WriteLine("Count: {0}", reducedAntiNodes.Count);

		List<string> targetmap = new List<string>();
			for (int y = 0 ; y < height; y++)
				targetmap.Add(new string('.', width));

		foreach (Loc l in reducedAntiNodes)
			markMap(targetmap, l);

		foreach (string s1 in targetmap)
			Console.WriteLine(s1);
	}
}	