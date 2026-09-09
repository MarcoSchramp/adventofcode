using System;
using System.Collections.Generic;

//public enum Dir { North, East, South, West, Stop };

class Node {
	
	public int x;
	public int y;	
	public long reachcount = long.MaxValue; // Reachable with N steps
	public long blocktime = long.MaxValue; // Blocked after blocktime nanoseconds

	public List<Node> neightbournodes = new List<Node>();
	
	public Node(Node north, Node west, int x, int y) {
		if (north != null) {
			neightbournodes.Add(north);
			north.neightbournodes.Add(this);
		}
		if (west != null) {
			neightbournodes.Add(west);
			west.neightbournodes.Add(this);
		}
		this.x = x;
		this.y = y;
	}

	public void reset() {
		reachcount = long.MaxValue;
	}

	public override string ToString() { return String.Format("Node ({0} {1} [block time={2}, reachcount ={3}])", x, y, blocktime, reachcount); }
}

public class M {
	static Node startNode;
	static Node finishNode;
	static List<List<Node>> nodemap;
	public static long maxdrop = 0;
	public static long maxmaxdrop = 0;

	static long sweepnext(List<List<Node>> nodemap, int step) {
		long sweepcount = 0;
		foreach (List<Node> row in nodemap)
			foreach (Node node in row)
			{
				if (node.reachcount == step) {
					foreach (Node neighbournode in node.neightbournodes) {
						if (neighbournode.blocktime > M.maxdrop && neighbournode.reachcount > step) {	
							neighbournode.reachcount = step + 1;
							sweepcount ++;
						}
							
					}
				}
			}

		return sweepcount;
	}


		
	static void ReadMap(int width, int height) {

		// create connected graph
		nodemap  = new List<List<Node>>();
		for (int y = 0; y < height; y++) {
			nodemap.Add(new List<Node>());
			for (int x = 0; x  < width; x++) {

				Node north = y == 0 ? null : nodemap[y-1][x];
				Node west  = x == 0 ? null : nodemap[y][x-1];
				nodemap[y].Add(new Node(north, west, x, y));
			}
			Console.WriteLine();
		}
		
		string s;
		maxmaxdrop = 0;
		while ((s = Console.ReadLine()) != null) {
			string [] xy = s.Split(',');
			nodemap[int.Parse(xy[1])][int.Parse(xy[0])].blocktime = ++maxmaxdrop;
		}

		finishNode =  nodemap[0][0];
		startNode =  nodemap[height -1][width - 1];
		startNode.reachcount = 0;
	}



	static void printMaze ()
	{
		foreach (List<Node> row in nodemap) {
			foreach (Node cell in row)
				Console.Write("[{0,3}]", cell.reachcount != long.MaxValue  ? string.Format("{0}", cell.reachcount) : "" );
			Console.WriteLine();
		}
	}


	static void resetMaze ()
	{
		foreach (List<Node> row in nodemap) 
			foreach (Node cell in row)
				cell.reset();
	}


	static Node findNode (long droptime)
	{
		foreach (List<Node> row in nodemap)
			foreach (Node cell in row)
				if (cell.blocktime == droptime)
					return cell;
		return null;
	}


	static public void Main(string[] argv) {
		if (argv.Length != 2)
		{
			Console.WriteLine("Usage: <width> <height>");
			return;
		}
		int width = int.Parse(argv[0]);
		int height = int.Parse(argv[1]);
		
		ReadMap(width, height);
		for (maxdrop = 1 ; maxdrop < maxmaxdrop; maxdrop++)
		{
			resetMaze();
			startNode.reachcount = 0;
			int step = 0;
			while (sweepnext(nodemap, step++) > 0);
			Node n = findNode(maxdrop);

//			printMaze();
			if (finishNode.reachcount != long.MaxValue)
				Console.WriteLine("After drop {0} the finish is reached in {1} steps", n, finishNode.reachcount );
			else
				Console.WriteLine("After drop {0} the finish cannot be reached.", n);		
		}
	}

}