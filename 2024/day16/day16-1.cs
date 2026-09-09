using System;
using System.Collections.Generic;

//public enum Dir { North, East, South, West, Stop };

class Node {
	
	public int x;
	public int y;	
	public long cost = Int64.MaxValue;
	public bool isDeadEnd = false;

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

	public override string ToString() { return String.Format("Node ({0} {1} --> node cost {2})", x, y, cost); }
}

class Walker {
	public Node node;
	public Walker(Node node,long cost) { this.node = node; this.cost = cost;}
	int stepcount = 0;
	public long cost;

	public Walker stepNext(Node prevNode) { 
	
		if (stepcount >= node.neightbournodes.Count)
			return null;

		Node targetNode = node.neightbournodes[stepcount++]; 
		long targetcost = cost + 1;
		if (!((node.x == prevNode.x && node.x == targetNode.x) || (node.y == prevNode.y && node.y == targetNode.y)))  {
			targetcost += 1000;
			// The corner element also gets assigned the additional 1000 points!

		}
		return new Walker(targetNode, targetcost );

	}

	public bool Equals(Walker w) { return w.node == node; }

	public override string ToString() { return string.Format("Walker ({0}, walker cost {1})", node, cost); }
}


public class M {
	static Node startNode;
	static Node finishNode;
	static long bestscore = long.MaxValue;

	static Stack<Walker> path = new Stack<Walker>();

	static List<List<Walker>> winningPaths = new List<List<Walker>>();

	// Don't use recursion --> may run out of stackspace

	// There way be a smarter way (e.g. a dictionary), but let's do this for now.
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
			if (walker.node.cost < walker.cost - 1001) {
				// Other path is better, but there may be a corner difference on cross-section nodes --> don't prune to deep into the tree.
//				Console.WriteLine("cost on other path =  less {0}", walker);
				walker = path.Pop();
			}
			else if (walker.node == finishNode) {
				// Yeah, finish, find score and see if this is best
				if (walker.cost < bestscore) {
					bestscore = walker.cost;
					// Remove all previous winning paths
					winningPaths.Clear();
				}

				// Multiple paths can have the same score
				if (walker.cost == bestscore) {
					// Add current path to list of winning paths, temporary add finish to list (start is already on it)
					path.Push(walker);
					winningPaths.Add(new List<Walker>(path));
					path.Pop();
				}
//				printPath();
//				Console.WriteLine("Finished(!) {0}", walker);
				

				walker = path.Pop();
			}
			else if (walker.cost > bestscore)  {
				// no need to look any further, we've found a better path overall
				walker = path.Pop();
//				Console.WriteLine("To much cost (!) {0}", walker);
			}
			else if (inPath(walker))  {
				// no need to look any further, we're running in circles
				walker = path.Pop();
//				Console.WriteLine("Running in circles (!) {0}", walker);
			}
	
			Walker next = path.Count == 0 ?  walker.stepNext(startDirNode) : walker.stepNext(path.Peek().node);
			while (path.Count > 0 && next == null) {
				walker = path.Pop();
				next = path.Count == 0 ?  walker.stepNext(startDirNode) : walker.stepNext(path.Peek().node);
			} 
			if (next != null) {
//				Console.WriteLine("Next step {0} --> {1}", walker, next);
				if (next.cost < next.node.cost) 
					next.node.cost = next.cost;
			
				path.Push(walker);
			}
			walker = next;
		}
		while (walker != null);
	}

	static void eliminateDeadEnds(List<List<Node>> nodemap, List<List<char>> charmap)
	{
		int deadendcount = 0;
		do {
			deadendcount = 0;
			for (int y = 0; y < nodemap.Count; y++)
				for (int x = 0; x < nodemap[y].Count; x++) {
					if (nodemap[y][x] == null) continue;
					if (nodemap[y][x] == startNode) continue;
					if (nodemap[y][x] == finishNode) continue;
					if (nodemap[y][x].neightbournodes.Count == 1) { 
						nodemap[y][x].neightbournodes[0].neightbournodes.Remove(nodemap[y][x]);
						nodemap[y][x] = null;
						charmap[y][x] = '#';
						deadendcount++;
					}
				}
			Console.WriteLine("{0} dead ends removed!", deadendcount);
		} while (deadendcount > 0);
	}
	

	static void ReadMap() {
		string s;
		List<List<char>> charmap  = new List<List<char>>();
		while ((s = Console.ReadLine()) != null) 
			charmap.Add(new List<char>(s.ToCharArray()));

		// create connected graph
		List<List<Node>> nodemap  = new List<List<Node>>();
		for (int y = 0; y < charmap.Count; y++) {
			nodemap.Add(new List<Node>());
			for (int x = 0; x  < charmap[y].Count; x++) {
				Console.Write(charmap[y][x]);
				if (charmap[y][x] != '#') { // Not a wall 
					Node newNode = new Node(nodemap[y-1][x], nodemap[y][x-1], x, y);
					nodemap[y].Add(newNode);
					if (charmap[y][x] == 'S') startNode = newNode;
					if (charmap[y][x] == 'E') finishNode = newNode;
				}
				else
					nodemap[y].Add(null);
			}
			Console.WriteLine();
		}

		eliminateDeadEnds(nodemap, charmap);

		for (int y = 0; y < charmap.Count; y++) {
			nodemap.Add(new List<Node>());
			for (int x = 0; x  < charmap[y].Count; x++) {
				Console.Write(charmap[y][x]);
			}
			Console.WriteLine();
		}
	}



	static List<Node> aggregateWinningPaths() {
		List<Node> result =  new List<Node>();
		foreach (List<Walker> path in winningPaths) 
			foreach(Walker w in path) 
				if (!result.Contains(w.node))
					result.Add(w.node);
		return result;
	}

	static public void Main() {
		
		ReadMap();
		findPath();
		Console.WriteLine("Min cost = {0}", finishNode.cost);
		Console.WriteLine("Best seats = {0}", aggregateWinningPaths().Count);
	}

}