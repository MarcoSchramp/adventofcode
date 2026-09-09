using System;
using System.Text;
using System.Collections.Generic;

public class day21_2 {

	public static string [,] numberKeyboard =
	{	
		{"", "0", "A"},
		{ "1", "2", "3"},
		{ "4" , "5","6"},
		{ "7", "8", "9"}
	};

	public static string [,] pointerboard = 
	{ 
		{"<", "V", ">"},
		{ "", "^", "A"}
	};

	public static string[] dirToKey = {
			"^",
			">",
			"V",
			"<"
		};

	public static Pos APos = new Pos(1,2);
	public static Pos[] arrowPadToPos = {
			new Pos(0,2),
			new Pos(1,1),
			new Pos(0,0),
			new Pos(0,1)
		};

	public class Pos {
		public Pos (int x, int y) { this.x = x; this.y = y;}
		public int x;
		public int y;

		public Pos getNextPos(int dir)
		{
			switch (dir)
			{
				case 0: return new Pos(this.x + 1, this.y);
				case 1: return new Pos(this.x    , this.y + 1);
				case 2: return new Pos(this.x - 1, this.y);
				case 3: return new Pos(this.x    , this.y - 1);
				default: throw new Exception("Cannot");
			}
		}

		public override bool Equals(object obj)
		{
			if (obj == null || GetType() != obj.GetType()) return false;
			
			Pos o = (Pos) obj;
			if (o.x != this.x) return false;
			if (o.y != this.y) return false;
			return true;
		}
		
		// override object.GetHashCode
		public override int GetHashCode()
		{
			return x + y * 100;
		}

		public bool isValidPos(string[,] keyboard) 
		{
			if (x < 0) return false;
			if (y < 0) return false;
			if (x >= keyboard.GetLength(0)) return false;
			if (y >= keyboard.GetLength(1)) return false;
			if (keyboard[x, y] == "") return false;
			return true;
		}
		public override string ToString () {
			return String.Format("Pos({0}, {1})", x,y);
		}
	} 



	static void stepsInChild(int dir, string[,] keyboard)
	{
		Pos A_pos = APos;
		Pos dirPos = arrowPadToPos[dir]; // use lookup table
	}
	// Assume no more than 100 robots in a row

	static void findAllPathsOnBoard (Pos from, Pos to,  string[,] keyboard, Stack<Pos> path, string moves, List<string> moveslist)
	{
		if (from.Equals(to)) {
			// We've found a correct path, press A
			moveslist.Add(moves+"A");
			return;
		}
		for(int dir = 0; dir < 4; dir++) {
			Pos nextPos = from.getNextPos(dir);
			if (nextPos.isValidPos(keyboard)) {
				if (!path.Contains(nextPos)) {
					path.Push(from);
					string newmoves = moves + dirToKey[dir];
					findAllPathsOnBoard(nextPos, to, keyboard, path, newmoves, moveslist);
					path.Pop();
				}
			}
		}
	}

	static Dictionary<string,long>[] pathToLength =  new Dictionary<string,long>[100];
	static long traverseRobots(Pos from, Pos to,  string[,] keyboard, int level)
	{
		// Ensure the cache is in place
		if (pathToLength[level] == null) pathToLength[level] = new Dictionary<string,long>();

		// If in cache, return cache value
		string key = String.Format("{0}-{1}", from.ToString(), to.ToString());
		if (pathToLength[level].ContainsKey(key))
			return pathToLength[level][key];

		// Not in cache, we need to find out

		// Find all possible moves
		List<string> moveslist = new List<string>();
		findAllPathsOnBoard (from, to, keyboard, new Stack<Pos>(),"", moveslist);
		long maxMoves = Int64.MaxValue;
		string maxmovesstring = "";
		foreach (string moves in moveslist)
		{
			if (level > 0) {
				long childmoves = 0;
				string x = "A" + moves;
				for (int i = 0; i < x.Length - 1; i++)
				{
					Pos startkey = keyToPos(x.Substring(i,1), pointerboard);
					Pos finishkey = keyToPos(x.Substring(i+1,1), pointerboard);
					childmoves += traverseRobots(startkey, finishkey,pointerboard, level - 1);
				}
				if (maxMoves > childmoves ) maxMoves = childmoves;
			}
			else {
				// We're at the end of the chain --> count the moves!
				if (maxMoves > moves.Length ) {
					maxMoves = moves.Length;
					maxmovesstring = moves;
				}
			}
		}
		if (level== 0)
			Console.WriteLine("{0} --> {1} ({2})", key, maxmovesstring, maxMoves );
		pathToLength[level].Add(key,maxMoves);
		return maxMoves;
	}

	static Pos keyToPos(string key, string[,] board)
	{
		for (int x = 0; x < board.GetLength(0); x++)
			for (int y = 0; y < board.GetLength(1); y++)
				if (board[x,y] == key) return new Pos(x,y);
		return null; 
	}

	static public void Main() {
		try {
			string[] codes = {
				"169A",
				"279A",
				"540A",
				"869A",
				"789A",
			};
			long complexity = 0;
			foreach (string code in codes)
			{
				string seq = "A" + code;
				long count = 0;
				for (int i = 0; i < seq.Length - 1; i++)
				{
					Pos startkey = keyToPos(seq.Substring(i,1), numberKeyboard);
					Pos finishkey = keyToPos(seq.Substring(i+1,1), numberKeyboard);
					List<string> moveslist = new List<string>();
					count += traverseRobots(startkey, finishkey, numberKeyboard, 25);
				}
				long value = long.Parse(code.Substring(0, code.Length - 1));
				Console.WriteLine("{0} ({2}), --> {1}", code, count, value);
				complexity += value * count;
			}
			Console.WriteLine("Complexity = {0}", complexity);
		}
		catch (Exception e) {
			Console.WriteLine(e.ToString());
		}
	}
}