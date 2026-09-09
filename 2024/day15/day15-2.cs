using System;
using System.Collections.Generic;

public class Pos {
	public int x;
	public int y;
	public Pos(int x, int y) { this.x = x; this.y = y; }
	public Pos nextPos(Dir d) { return new Pos(x + d.dir_x, y + d.dir_y); }
	public override string ToString() { return string.Format("({0},{1}", x, y); }
}

public class Box {
	public int x; // Left side of box
	public int y; // Left side of box
	public Box(int x, int y) { this.x = x; this.y = y; }
	public Box(Box b) { this.x = b.x; this.y = b.y; }
	public bool hit(Pos p) { return (p.x == x || p.x == x+1) && p.y == y; }
	public void move(Dir d) { x += d.dir_x; y += d.dir_y; }

	public bool overlap(Box b) { return b.y == y && (b.x == x || b.x - 1 == x || b.x + 1 == x); }
	public bool canBePlaced(List<List<char>> map) { return map[y][x] == '.' && map[y][x+1] == '.'; }
}

public class Dir {
	public int dir_x;
	public int dir_y;
	public Dir(int dir_x, int dir_y) { this.dir_x = dir_x; this.dir_y = dir_y; }
}
public class M {

	static List<List<char>> map = new List<List<char>>();
	static List<Box> boxes = new List<Box>();

	static Pos findRobot() {
		for (int y = 0; y < map.Count; y++)
			for (int x = 0; x < map[y].Count; x++)
				if (map[y][x] == '@') {
					map[y][x] = '.'; // Remove robot from map
					return new Pos(x,y);
				}
		throw new Exception("Robot lost");
	}

	static char cell(List<List<char>> map, Pos p) { return map[p.y][p.x]; }


	static bool testCascadingBoxes(Box box, Dir d)
	{
		Box testBox = new Box(box);
		testBox.move(d);
		if (!testBox.canBePlaced(map))
			return false;
		List<Box> cascadingboxes = new List<Box>();
		foreach (Box b in boxes)
			if (b != box && b.overlap(testBox)) 
				cascadingboxes.Add(b);
		
		foreach (Box b in cascadingboxes)
			if (!testCascadingBoxes(b, d))
				return false;
		return true;
	}

	static void moveCascadingBoxes(Box box, Dir d)
	{
		box.move(d);
		List<Box> cascadingboxes = new List<Box>();
		foreach (Box b in boxes)
			if (b != box && b.overlap(box)) 
				cascadingboxes.Add(b);
		
		foreach (Box b in cascadingboxes)
			moveCascadingBoxes(b, d);
	}
	static Pos push(Pos pos, Dir d)
	{
		Pos newPos = pos.nextPos(d);
		Box box = null;
		foreach (Box b in boxes) { if (b.hit(newPos)) box = b; }
		if (box != null) {
			if (testCascadingBoxes( box, d))
			{
				moveCascadingBoxes(box, d);
				return newPos;
			}
			else
				return pos;
		}
		else if (cell(map, newPos) == '#')
			return pos;
		else if (cell(map, newPos) == '.') {
			return newPos;
		}
		else 
			throw new Exception("Map error");
	}

	static void printMap(Pos robot) {

		// Duplicate map
		List<List<char>> dupmap = new List<List<char>>();
		foreach(List<char> l in map)
			dupmap.Add(new List<char>(l));

		// Draw boxes in map
		foreach(Box b in boxes) {
			dupmap[b.y][b.x] = '[';
			dupmap[b.y][b.x+1] = ']';
		}

		for (int y = 0; y < dupmap.Count; y++) {
			for (int x = 0; x < dupmap[0].Count; x++)
				if (robot.x == x && robot.y == y) {
					Console.Write("@");
				}
				else {
					Console.Write(dupmap[y][x]);
				}
			Console.WriteLine();
		}
	}
				
	static long countMap() {
		long count = 0;
		foreach(Box b in boxes) 
			count += b.x + b.y*100;
		return count;
	}

	public static void Main() {
		string s;
		int y = 0;
		while ((s = Console.ReadLine()) != "")
		{	
			int x = 0;
			List<char> row = new List<char>();
			foreach (char c in s.ToCharArray())
			{
				if (c == 'O') { boxes.Add(new Box(x,y)); row.Add('.'); row.Add('.'); }
				else if (c == '@') { row.Add(c); row.Add('.'); } 
				else { row.Add(c); row.Add(c); }
				x += 2;
			}
			map.Add(row);
			y = y + 1;
		}
		Pos p = findRobot();
		printMap(p);
		int command;
		while ((command = Console.In.Read()) != -1) {
			Dir d;
			switch((char)command) {
				case '^': d = new Dir(0, -1); break;
				case 'v': d = new Dir(0, 1); break;
				case '<': d = new Dir(-1, 0); break;
				case '>': d = new Dir(1, 0); break;
				default: d = null; break;
			}
			if (d == null) continue; // Skip anything unknown
//			Console.WriteLine("Command: {0}", (char) command);
			p = push(p, d);
//			printMap(p);			
		}
		printMap(p);
		long count = countMap();
		Console.WriteLine("Score = {0}", count);
	}
}