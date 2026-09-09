using System;
using System.Collections.Generic;

public class Pos {
	public int x;
	public int y;
	public Pos(int x, int y) { this.x = x; this.y = y; }
}

public abstract class KeyPad {
	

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
		throw new Exception("Illegal Key");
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
		throw new Exception("Illegal Key");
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
	static void printList(List<string> moves) {
		foreach (string move in moves)
			Console.WriteLine("{0}", move);
	}

	static int printshortesList(List<string> moves) {
		int maxLength = moves[0].Length;
		foreach (string move in moves)
			if (move.Length < maxLength)
				maxLength = move.Length;
		
		foreach (string move in moves) 
			if (move.Length == maxLength)
				Console.WriteLine("{0}", move);
		return maxLength;
	}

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
		foreach (string s in strings) {
			List<string> strokes = getStrokes(s, keypad);
			foreach (string stroke in strokes)
				Console.WriteLine ("{0} --> {1}", s, stroke);
			result.AddRange(getStrokes(s, keypad));
		}
		return result;
	}

	static public void Main() {
		string s;
		int totalcount = 0;
		while ((s = Console.ReadLine()) != null)
		{
			Console.WriteLine("{0} -->", s);
			List<string> doorrobotcommands = getStrokes(s, new NumPad());
			Console.WriteLine("{0} -->(1)", s);
			printshortesList(doorrobotcommands);
			List<string> highradiationcommands = getStrokes(doorrobotcommands, new ArrowPad());
			Console.WriteLine("{0} -->(2)", s);
			printshortesList(highradiationcommands);
			List<string> coldrobotcommands = getStrokes(highradiationcommands, new ArrowPad());
			Console.WriteLine("{0} -->(3)", s);

			int maxlength = printshortesList(coldrobotcommands);
			int pos = 0;
			while (char.IsDigit(s[pos]))
				pos++;
			int code = int.Parse(s.Substring(0, pos));
			totalcount += code * maxlength;
		}
		Console.WriteLine("Total: {0}", totalcount );
	}
}