using System;
using System.Collections.Generic;

//public enum Dir { North, East, South, West, Stop };

class Node {
	
	public int x;
	public int y;	
	public long optvalue = long.MaxValue; // Reachable with N steps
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

	public override string ToString() { return String.Format("Node ({0} {1} [block time={2}, opt ={3}])", x, y, blocktime, optvalue); }
}

class Walker {
	public Node node;
	public Walker(Node node,long time) { this.node = node; this.time = time;}
	int stepcount = 0;
	public long time;

	public Walker stepNext(Node prevNode) { 
	
		long targettime = time + 1;
		while (stepcount < node.neightbournodes.Count)
		{
			// Only reach next node when not blocked by falling byte
			Node targetNode = node.neightbournodes[stepcount++];
			if ( targetNode.blocktime == long.MaxValue /* not hit */ || targetNode.blocktime > M.maxdrop)
				return new Walker(targetNode, targettime );
//			Console.WriteLine("Skipping {0} --> {1} ({2})", node, targetNode, stepcount);
		}
		return null;

	}

	public bool Equals(Walker w) { return w.node == node; }

	public override string ToString() { return string.Format("Walker ({0}, walker time {1}, stepcount = {2})", node, time, stepcount); }
}


public class M {
	static Node startNode;
	static Node finishNode;
	static long bestscore = long.MaxValue;
	static List<List<Node>> nodemap;

	static Stack<Walker> path = new Stack<Walker>();
	public static long maxdrop = 0;

	// Don't use recursion --> may run out of stackspace
	// There may be more than one winning path.
	static List<List<Walker>> winningPaths = new List<List<Walker>>();

	// There may be a smarter way (e.g. a dictionary), but let's do this for now.
	static bool inPath(Walker walker)
	{
		foreach (Walker w in path)
			if (w.Equals(walker)) return true;
		return false;
	}


	static void printPath()
	{
		foreach (Walker w in path)
			Console.Write("{0}", w);
	}

	static void findPath() {
		Node startDirNode = new Node(null, null, startNode.x - 1,startNode.y); // (to fix starting direction)
		Walker walker = new Walker(startNode, 0);
		do
		{	
			bool otherpath = walker.node.optvalue < walker.time;
			// Mark field as optimal
			if (!otherpath) {
				walker.node.optvalue = walker.time;
				Console.WriteLine("Optimized node {0}", walker.node);
			}

			if (otherpath) {
				Console.Write("time on other path =  less {0} : ", walker);
				walker = path.Pop();
//				Console.WriteLine("Backtracking to {0}", walker);
			}
			else if (walker.node == finishNode) {
				// Yeah, finish, find score and see if this is best
				Console.Write("Finish found {0} : ", walker);
				if (walker.time < bestscore) {
					bestscore = walker.time;
					// Remove all previous winning paths
					winningPaths.Clear();
				}

				// Multiple paths can have the same score
				if (walker.time == bestscore) {
					// Add current path to list of winning paths, temporary add finish to list (start is already on it)
					path.Push(walker);
					winningPaths.Add(new List<Walker>(path));

					printMazeSolution(path);

					path.Pop();

				}
				Console.WriteLine("Finished(!) {0}", walker);
				

				walker = path.Pop();
//				Console.WriteLine("Backtracking to {0}", walker);
			}
			else if (walker.time > bestscore)  {
				// no need to look any further, we've found a better path overall
//				Console.Write("To much time (!) {0}: ", walker);
				walker = path.Pop();
//				Console.WriteLine("Backtracking to {0}", walker);
			}
			else if (inPath(walker))  {
				// no need to look any further, we're running in circles
//				Console.Write("Running in circles (!) {0}: ", walker);
				walker = path.Pop();
//				Console.WriteLine("Backtracking to {0}", walker);
			}

	
			Walker next = path.Count == 0 ?  walker.stepNext(startDirNode) : walker.stepNext(path.Peek().node);
			while (path.Count > 0 && next == null) {
//				Console.Write("No next node found {0}: ", walker);
				walker = path.Pop();
//				Console.WriteLine("Backtracking to {0}", walker);
				next = path.Count == 0 ?  walker.stepNext(startDirNode) : walker.stepNext(path.Peek().node);
			} 
			if (next != null) {
//				Console.WriteLine("Next step {0} --> {1}", walker, next);
				if (next.time < next.node.optvalue) 
					next.node.optvalue = next.time;
			
				path.Push(walker);
			}
			walker = next;
		}
		while (walker != null);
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
		long blocktime = 0;
		while ((s = Console.ReadLine()) != null) {
			string [] xy = s.Split(',');
			nodemap[int.Parse(xy[1])][int.Parse(xy[0])].blocktime = ++blocktime;
		}

		finishNode =  nodemap[0][0];
		startNode =  nodemap[height -1][width - 1];
	}



	static List<Node> aggregateWinningPaths() {
		List<Node> result =  new List<Node>();
		foreach (List<Walker> path in winningPaths) 
			foreach(Walker w in path) 
				if (!result.Contains(w.node))
					result.Add(w.node);
		return result;
	}

	
	static void printMap ()
	{
		foreach (List<Node> row in nodemap) {
			foreach (Node cell in row)
				Console.Write("[{0,3} .. {1}]", cell.blocktime == long.MaxValue ? 0 : cell.blocktime, cell.neightbournodes.Count);
			Console.WriteLine();
		}
	}

	static void printMaze ()
	{
		foreach (List<Node> row in nodemap) {
			foreach (Node cell in row)
				Console.Write("{0}", cell.blocktime == long.MaxValue  || cell.blocktime > M. maxdrop ? "." : "#");
			Console.WriteLine();
		}
	}


	static bool inPath(Stack<Walker> path, Node cell)
	{
		foreach (Walker w in path)
			if (w.node == cell) return true;
		return false;
	}

	static void printMazeSolution (Stack<Walker> path)
	{
		foreach (List<Node> row in nodemap) {
			foreach (Node cell in row)
				Console.Write("{0}", cell.blocktime == long.MaxValue  || cell.blocktime > M. maxdrop ?
					 (inPath(path, cell) ? "O" : ".") :
					 "#");
			Console.WriteLine();
		}
	}

	static void PrintPath(List<Walker> path) {
		foreach (Walker w in path) {
			Console.Write(" --> [{0},{1}]", w.node.x, w.node.y);
		}
		Console.WriteLine();
	}

	static void PrintWinningPaths() {
		foreach (List<Walker> path in winningPaths) {
			PrintPath(path);
		}
	}

	static public void Main(string[] argv) {
		if (argv.Length != 3)
		{
			Console.WriteLine("Usage: <width> <height> <maxdrop>");
			return;
		}
		int width = int.Parse(argv[0]);
		int height = int.Parse(argv[1]);
		maxdrop = long.Parse(argv[2]);
		
		ReadMap(width, height);
		printMap();
		printMaze();
		findPath();
		PrintWinningPaths();
		Console.WriteLine("Min time = {0}", finishNode.optvalue);
		Console.WriteLine("Best seats = {0}", aggregateWinningPaths().Count);
	}

}