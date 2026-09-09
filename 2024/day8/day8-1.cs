using System;
using System.IO;
using System.Collections.Generic;

class Loc {
	public int x;
	public int y;
	public Loc(int x, int y) { this.x = x; this.y = y; }

	public Loc getAntiNode(Loc l) {
		return new Loc(x + x - l.x, y + y - l.y);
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
		for (int i = 0; i < AntennaLoc.Count - 1; i++)
			for(int j = i + 1; j < AntennaLoc.Count; j++)
			{
				antiNodes.Add (AntennaLoc[i].getAntiNode(AntennaLoc[j]));
				antiNodes.Add (AntennaLoc[j].getAntiNode(AntennaLoc[i]));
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
	public static void Main() {
		List<string> map = new List<string>();
		FreqMap freqmap = new FreqMap();
		string s;
		while ((s = Console.ReadLine()) != null)
			map.Add(s);
		for(int y = 0; y < map.Count; y++)
			for (int x = 0; x < map[y].Length; x++) {
				string c= map[y].Substring(x, 1);
				if (c != ".")
					freqmap.Add(c, new Loc(x,y));
			}

		List<Loc> antiNodes = freqmap.getAntiNodes();
	
//		foreach (Loc l in antiNodes)
//			Console.WriteLine(l);

		// Remove locations outside map
		List<Loc> antiNodesInside = new List<Loc>();
		int width = map[0].Length;
		int height = map[0].Length;
//		foreach (Loc l in antiNodes)
//			Console.WriteLine(l);

		// Remove duplicate locations
		foreach (Loc l in antiNodes)
			if (l.x >= 0 && l.x < width && l.y >= 0 && l.y < height)
				antiNodesInside.Add(l);

		Dictionary<string, Loc> reducedLoc = new Dictionary<string, Loc>();
		foreach (Loc l in antiNodesInside)
			if (!reducedLoc.ContainsKey(l.ToString()))
				reducedLoc.Add(l.ToString(), l);
		
		List<Loc> reducedAntiNodes = new List<Loc>(reducedLoc.Values);
	
		foreach (Loc l in reducedAntiNodes)
			Console.WriteLine(l);

		Console.WriteLine("Count: {0}", reducedAntiNodes.Count);
	}
}