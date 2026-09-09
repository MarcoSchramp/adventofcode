using System;
using System.Collections.Generic;

public class Pos {
	public int x;
	public int y;
	public Pos(int x, int y) { this.x = x; this.y = y; }
	public Pos nextPos(Dir d) { return new Pos(x + d.dir_x, y + d.dir_y); }
	public override string ToString() { return string.Format("({0},{1}", x, y); }
}

public class Dir {
	public int dir_x;
	public int dir_y;
	public Dir(int dir_x, int dir_y) { this.dir_x = dir_x; this.dir_y = dir_y; }
}
public class M {

	static Pos findRobot(List<char[]> map) {
		for (int y = 0; y < map.Count; y++)
			for (int x = 0; x < map[y].Length; x++)
				if (map[y][x] == '@') {
					map[y][x] = '.'; // Remove robot from map
					return new Pos(x,y);
				}
		throw new Exception("Robot lost");
	}

	static char cell(List<char[]> map, Pos p) { return map[p.y][p.x]; }
	static void swap(List<char[]> map, Pos p1, Pos p2) { char c = map[p1.y][p1.x]; map[p1.y][p1.x] = map[p2.y][p2.x]; map[p2.y][p2.x] = c; }

	static Pos push(List<char[]> map, Pos pos, Dir d)
	{
		Pos newPos = pos.nextPos(d);
		if (cell(map, newPos) == 'O') {
			Pos target = push(map, newPos, d);
			if (target.Equals(newPos))
				return pos;
			else {
				swap(map, pos, newPos);
				return newPos;
			}

		}
		else if (cell(map, newPos) == '#')
			return pos;
		else if (cell(map, newPos) == '.') {
			swap(map, pos, newPos);
			return newPos;
		}
		else 
			throw new Exception("Map error");
	}

	static void printMap(List<char[]> map , Pos robot) {
		for (int y = 0; y < map.Count; y++) {
			for (int x = 0; x < map[0].Length; x++)
				if (robot.x == x && robot.y == y) {
					Console.Write("@");
				}
				else {
					Console.Write(map[y][x]);
				}
			Console.WriteLine();
		}
	}
				
	static long countMap(List<char[]> map) {
		long count = 0;
		for (int y = 0; y < map.Count; y++)
			for (int x = 0; x < map[0].Length; x++)
				if (map[y][x] == 'O') count += x + y*100;
		return count;
	}

	public static void Main() {
		List<char[]> map = new List<char[]>();
		string s;
		while ((s = Console.ReadLine()) != "")
			map.Add(s.ToCharArray());
		Pos p = findRobot(map);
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
			p = push(map, p, d);
		}
		printMap(map, p);
		long c = countMap(map);
		Console.WriteLine("Score = {0}", c);
	}
}