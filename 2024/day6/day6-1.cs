using System;
using System.IO;
using System.Collections.Generic;


class Board {
	List<string> fieldmap =  new List<string>();
	public Board() {
		string line;
		while ((line = Console.ReadLine()) != null)
			fieldmap.Add(line);
	}

	public bool PosOnBoard(Pos p) {
		if (p.x < 0 ) return false;
		if (p.y < 0 ) return false;
		if (p.x >= fieldmap[0].Length ) return false;
		if (p.y >= fieldmap.Count) return false;
		return true;
	}

	public bool isWall(Pos p) {
		return fieldmap[p.y][p.x] == '#';
	}

	public void markTouched (Pos p) {
	
		fieldmap[p.y] = fieldmap[p.y].Substring(0, p.x) + "X" + fieldmap[p.y].Substring(p.x+1);
	}

	public int countMarked() {
		int count = 0;
		foreach (string line in fieldmap)
			foreach (char c in line)
				if (c == 'X')
					count++;
		return count;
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
	
}

class Pos {
	public Pos(int x, int y) { this.x = x; this.y = y; }

	public int x;
	public int y;

	public void Print()
	{
		Console.WriteLine("Pos ({0}, {1})", x,y);
	}
}

class Dir {
	public enum DirValues { Up, Down, Left, Right }
	DirValues dirvalue = DirValues.Up;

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
}


public class M {
	public static void Main() {
		Board b = new Board();
		Dir dir = new Dir();
		Pos pos = b.findGuard();
		while (b.PosOnBoard(pos)) {
			pos.Print();
			b.markTouched(pos);
			Pos newpos = dir.nextPos(pos);
			if (b.PosOnBoard(newpos) && b.isWall(newpos))
				dir.Turn();
			else
				pos = newpos;
		}
		b.Print();
		Console.WriteLine("marked fields = {0}", b.countMarked());

	}
}

