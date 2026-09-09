using System;
using System.IO;
using System.Collections.Generic;


class Step {
	Pos pos;
	Dir dir;
	public Step(Pos pos, Dir dir) { this.pos = new Pos(pos); this.dir = new Dir(dir); }

	public bool Equal(Step s) {
		return pos.Equal(s.pos) && dir.Equal(s.dir);
	}
	override public string ToString() { return string.Format("Step ({0}, {1})", pos.ToString(), dir.ToString()); }
}

class Trace {
	List<Step> steps = new List<Step>{};
	public void Add(Step s) { 
		steps.Add(s); 
	}

	public bool IsLoop() {
		if (steps.Count == 0) return false;

		bool result = false;
		// Check if the last item is also earlier in the list
		Step lastStep =  steps[steps.Count - 1];
		for (int i = 0; i < steps.Count - 1; i++)
			result = result || steps[i].Equal(lastStep);
		return result;
	}
	public void Print() {
		foreach (Step s in steps)
			Console.WriteLine(s.ToString());
	}
}

class Board {

	List<string> fieldmap =  new List<string>();
	Trace trace = new Trace();
	public Board() {
		string line;
		while ((line = Console.ReadLine()) != null)
			fieldmap.Add(line);
	}
	public Board(Board b) {
		foreach(string line in b.fieldmap)
			this.fieldmap.Add(string.Copy(line));
	}

	public int maxX() { return fieldmap[0].Length; } 
	public int maxY() { return fieldmap.Count; } 

	public bool PosOnBoard(Pos p) {
		if (p.x < 0 ) return false;
		if (p.y < 0 ) return false;
		if (p.x >= maxX()) return false;
		if (p.y >= maxY()) return false;
		return true;
	}

	public bool isWall(Pos p) {
		return fieldmap[p.y][p.x] == '#' || fieldmap[p.y][p.x] == 'O';
	}

	public bool isTouched(Pos p) {
		return fieldmap[p.y][p.x] == '-' || fieldmap[p.y][p.x] == '|' || fieldmap[p.y][p.x] == '+';
	}

	public bool isStopper(Pos p) {
		return fieldmap[p.y][p.x] == 'O';
	}

	public void markTouched (Pos p, Dir d) 
	{
		Step s = new Step(p,d);
		trace.Add(s);
		char current = fieldmap[p.y][p.x];
		fieldmap[p.y] = fieldmap[p.y].Substring(0, p.x) + d.getDirSymbol(current) + fieldmap[p.y].Substring(p.x+1);
	}


	public void markStopper(Pos p) {
		fieldmap[p.y] = fieldmap[p.y].Substring(0, p.x) + "O" + fieldmap[p.y].Substring(p.x+1);
	}

	public Pos findGuard()
	{

		int posx = 0;
		int posy = 0;
		for (posy = 0 ; posy < fieldmap.Count; posy++) {
			posx = fieldmap[posy].IndexOf("^");
			if (posx >= 0) break;
		}
		return new Pos(posx, posy);
	}
	
	public void Print() 
	{
		foreach (string line in fieldmap)
			Console.WriteLine(line);
	}

	public void PrintTrace() 
	{
		trace.Print();
	}

	public bool IsLoop() { return trace.IsLoop(); }
	
}

class Pos {
	public Pos(int x, int y) { this.x = x; this.y = y; }
	public Pos(Pos p) { this.x = p.x; this.y = p.y; }

	public int x;
	public int y;

	public void Printx()
	{
		Console.WriteLine("Pos ({0}, {1})", x,y);
	}
	public bool Equal (Pos p) { return x == p.x && y == p.y; }
	override public string ToString() { return string.Format("({0},{1})", x, y); }	
}

class Dir {
	public enum DirValues { Up, Down, Left, Right }
	public DirValues dirvalue = DirValues.Up;
	public bool Equal (Dir dir) { return  dirvalue == dir.dirvalue; }

	public Dir() {}
	public Dir(Dir d) { dirvalue = d.dirvalue; }

	public Pos nextPos(Pos posin) {
		switch(dirvalue) {
			case DirValues.Up: return new Pos(posin.x, posin.y - 1);
			case DirValues.Down: return new Pos(posin.x, posin.y + 1);
			case DirValues.Left: return new Pos(posin.x - 1, posin.y);
			case DirValues.Right: return new Pos(posin.x + 1, posin.y);
		}
		throw new Exception ("nextPos");
	}

	public void Turn() {
		switch(dirvalue) {
			case DirValues.Up: dirvalue = DirValues.Right; break;
			case DirValues.Down: dirvalue = DirValues.Left; break;
			case DirValues.Left: dirvalue = DirValues.Up; break;
			case DirValues.Right: dirvalue = DirValues.Down; break;
		}
	}
	public string getDirSymbol (char current)
	{
		switch(dirvalue) {
			case DirValues.Up: return current == '-' || current == '+' ? "+" : "|";
			case DirValues.Down: return current == '-' || current == '+' ? "+" : "|";
			case DirValues.Left: return current == '|' || current == '+' ? "+" : "-";
			case DirValues.Right: return current == '|' || current == '+' ? "+" : "-";
		}
		throw new Exception ("getDirSymbol");
	}
	override public string ToString() {
		switch(dirvalue) {
			case DirValues.Up: return "Up"; 
			case DirValues.Down: return "Down"; 
			case DirValues.Left: return "Left"; 
			case DirValues.Right: return "Right"; 
		}
		throw new Exception ("ToString");
	}
}




public class M {
	public static void Main() {
		Board initboard = new Board();

		Board standardroute = new Board(initboard);
		M.WalkBoard(standardroute);

		standardroute.Print();

		Pos guardpos = initboard.findGuard();
		int loopcount = 0;
		for (int x = 0; x < initboard.maxX(); x++)
			for (int y = 0; y < initboard.maxY(); y++)
			{
				Pos stopperPos = new Pos(x,y);
				if (stopperPos.Equal(guardpos))
					continue;
				if (!standardroute.isTouched(stopperPos)) {
					continue; // skip fields that are not on the standard route
				}
				
				Board b = new Board(initboard);
				b.markStopper(stopperPos);
				M.WalkBoard(b);
				bool loop = b.IsLoop();
				Console.WriteLine("Start({0}, {1}): looping {2}",x,y, loop);
				if (loop) {
//					b.Print();
					loopcount++;
				}

			}
		Console.WriteLine("Loops counted = {0}", loopcount);
	}

	static void WalkBoard(Board b) 
	{
		Dir dir = new Dir();
		Pos pos = b.findGuard();
		int stepcount = 0;
		while (b.PosOnBoard(pos) && !b.IsLoop()) {
			stepcount ++;
			b.markTouched(pos, dir);
			Pos newpos = dir.nextPos(pos);
			if (b.PosOnBoard(newpos) && b.isWall(newpos))
				dir.Turn();
			else
				pos = newpos;
		}
	}
}

