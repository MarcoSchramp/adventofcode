using System;
using System.Text;
using System.Collections.Generic;

public class Pos {
	public int x;
	public int y;
	public Pos(int x, int y) { this.x = x; this.y = y; }
}



public class Movements {
	Dictionary<string, long> movelist = new Dictionary<string, long>();

	public void AddMovement(string movestring, long count) {
		for (int movecount = 0; movecount < movestring.Length; movecount++) {

			string fromto = movecount < movestring.Length - 1 ? movestring.Substring(movecount, 2) :  movestring.Substring(movecount, 1);
			if (!movelist.ContainsKey(fromto))
				movelist.Add(fromto, 0);
			movelist[fromto] = movelist[fromto] + count;
		}
	}

	public override string ToString() {
		
		StringBuilder sb =  new StringBuilder();
		bool first = true;
		foreach (string key in movelist.Keys) {
			if (!first)
				sb.Append(",");
			sb.AppendFormat("[{0}]={1}", key, movelist[key]);
			first = false;
		}
		return sb.ToString();
	}
	public Movements Expand(KeyPad keypad) {
		Movements movements = new Movements();
		foreach (string key in movelist.Keys) {
			string expanded = key.Length == 2 ? keypad.getSingleMoveSeries(key): key;
			Console.WriteLine ("{0} --> {1}", key, expanded);
			movements.AddMovement(expanded, movelist[key]);
		}
		return movements;
		
	}
	
	
	
}

public abstract class KeyPad {
	string getSingleMove(Pos from, Pos to) {
		if (from.x < to.x) {
			Pos newPos = new Pos(from.x+1, from.y);
			if (isValidPos(newPos))
				return ">" + getSingleMove(newPos, to);
		}
		if (from.x > to.x) {
			Pos newPos = new Pos(from.x-1, from.y);
			if (isValidPos(newPos))
				return "<" + getSingleMove(newPos, to);
		}
		if (from.y < to.y) {
			Pos newPos = new Pos(from.x, from.y+1);
			if (isValidPos(newPos))
				return "V" + getSingleMove(newPos, to);
		}
		if (from.y > to.y) {
			Pos newPos = new Pos(from.x, from.y-1);
			if (isValidPos(newPos))
				return "^" + getSingleMove(newPos, to);
		}
		return "A";
	}

	public string getSingleMove(string from, string to) {
		Pos frompos = getPos(from);
		Pos topos = getPos(to);
		return getSingleMove(frompos, topos);
	}

	public string getSingleMoveSeries(string series) {
		string singlemoveseries = "";
		for (int i = 0; i < series.Length - 1; i++) {

			Pos frompos = getPos(series.Substring(i, 1));
			Pos topos = getPos(series.Substring(i+1,1));
			singlemoveseries = singlemoveseries + getSingleMove(frompos, topos);
		}
		return singlemoveseries;
	}

	List<string> getMoves(Pos from, Pos to) {
		List<string> moves = new List<string>();
		if (from.x == to.x && from.y == to.y) 
			moves.Add("A");
		if (from.x < to.x) {
			Pos newPos = new Pos(from.x+1, from.y);
			if (isValidPos(newPos))
				foreach (string action in getMoves(newPos, to))
					moves.Add(">" + action);
		}
		if (from.x > to.x) {
			Pos newPos = new Pos(from.x-1, from.y);
			if (isValidPos(newPos))
				foreach (string action in getMoves(newPos, to))
				moves.Add("<" + action);
		}
		if (from.y < to.y) {
			Pos newPos = new Pos(from.x, from.y+1);
			if (isValidPos(newPos))
				foreach (string action in getMoves(newPos, to))
					moves.Add("V" + action);
		}
		if (from.y > to.y) {
			Pos newPos = new Pos(from.x, from.y-1);
			if (isValidPos(newPos))
				foreach (string action in getMoves(newPos, to))
				moves.Add("^" + action);
		}
		return moves;
	}

	public List<string> getMoves(string from, string to) {
		Pos frompos = getPos(from);
		Pos topos = getPos(to);
		return getMoves(frompos, topos);
	}

	abstract public Pos getPos (string key);
	abstract public bool isValidPos(Pos p);
}

public class NumPad : KeyPad {
	override public Pos getPos (string key) {
		switch (key) {
			case "A": return new Pos(2,3);
			case "0": return new Pos(1,3);
			case "1": return new Pos(0,2);
			case "2": return new Pos(1,2);
			case "3": return new Pos(2,2);
			case "4": return new Pos(0,1);
			case "5": return new Pos(1,1);
			case "6": return new Pos(2,1);
			case "7": return new Pos(0,0);
			case "8": return new Pos(1,0);
			case "9": return new Pos(2,0);
		}
		throw new Exception(string.Format("Illegal Key {0} in NumPad", key));
	}


	override public bool isValidPos(Pos p)
	{
		if (p.x < 0) return false;
		if (p.y < 0) return false;
		if (p.x > 2) return false;
		if (p.y > 3) return false;
		if (p.x == 0 && p.y == 3) return false;
		return true;
	}
 
}

public class ArrowPad : KeyPad {
	override public Pos getPos (string key) {
		switch (key) {
			case "^": return new Pos(1,0);
			case "A": return new Pos(2,0);
			case "<": return new Pos(0,1);
			case "V": return new Pos(1,1);
			case ">": return new Pos(2,1);
		}
		throw new Exception(string.Format("Illegal Key {0} in ArrowPad", key));
	}


	override public bool isValidPos(Pos p)
	{
		if (p.x < 0) return false;
		if (p.y < 0) return false;
		if (p.x > 2) return false;
		if (p.y > 1) return false;
		if (p.x == 0 && p.y == 0) return false;
		return true;
	}
 
}


public class M {

	static List<string> getStrokes(string s, KeyPad keypad) {
		List<string> strokes = new List<string>();
		string currentpos = "A";
		for (int i = 0; i < s.Length; i++) 
		{
			List<string> newstrokes = new List<string>();
			List<string> moves = keypad.getMoves(currentpos, s.Substring(i, 1));
			foreach (string initial in strokes)
				foreach(string appended in moves)
					newstrokes.Add(initial + appended);
			if (strokes.Count != 0)
				strokes = newstrokes;
			else
				strokes = moves;
			currentpos =  s.Substring(i, 1);
		};
		return strokes;
	}

	static List<string> getStrokes(List<string> strings, KeyPad keypad) {
		List<string> result = new List<string> ();
		foreach (string s in strings)
			result.AddRange(getStrokes(s, keypad));
		return result;
	}


	static public void Main() {
		string s;
		long totalcount = 0;
		while ((s = Console.ReadLine()) != null)
		{
			// Dit zijn de basisbewegingen
			NumPad pad = new NumPad();
			ArrowPad arrowpad = new ArrowPad();
			List<string> commands = getStrokes(s, pad);
			foreach (string command in commands) {
				string movementstring = "A" + command;
				Movements movements = new Movements();
				movements.AddMovement(movementstring, 1);
				Console.WriteLine("movements: {1} --> {0}", movements, command);
				// Aantal iteraties
				for (int i = 0; i < 1; i++) {
					string singlemoveseries = arrowpad.getSingleMoveSeries(movementstring);

					Movements newmovements = movements.Expand(new ArrowPad());
					Console.WriteLine("movements: {0} --> {1}  ( {2})", singlemoveseries, command, newmovements);
					movements = newmovements;
					movementstring = singlemoveseries;
				}
			}

			int pos = 0;
			while (char.IsDigit(s[pos]))
				pos++;
			int code = int.Parse(s.Substring(0, pos));
			totalcount += code /* multiplication needed here */ ;
		}
		Console.WriteLine("Total: {0}", totalcount );
	}
}