using System;
using System.Collections.Generic;

public class Node {
	
	public int x;
	public int y;
	public int inittime = 0;
	public Node nextNode { get; set; }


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

	public int dist(Node n) {
		int d = 0;
		if (n.x < x) d = x - n.x; else d= n.x - x;
		if (n.y < y) d+= y - n.y; else d+= n.y - y;
		return d;
	}

	public Node setNextNode(Node previous) {
		if (neightbournodes[0] !=  previous)
			nextNode = neightbournodes[0];
		else if (neightbournodes.Count > 1)
			nextNode = neightbournodes[1];
		else	
			nextNode = null;
		return nextNode;
	}
	public override string ToString() { return string.Format("[{0,3},{1,3}]",x,y); }

}

public class Bridge {
	Node fromNode;
	Node toNode;
	public Bridge(Node A, Node B)
	{	
		if (A.inittime < B.inittime) { fromNode = A; toNode = B; }
		else                         { fromNode = B; toNode = A; }
	}
	public int timediff { get { return toNode.inittime - fromNode.inittime; }}
	public int saving { get { return timediff - dist; }}
	public int dist { get { return fromNode.dist(toNode); }}
	public override string ToString() { return string.Format("{0} --> {1} (d={2},s={3},dt={4})", fromNode, toNode, dist, saving, timediff); }
}

public class M {

	static List<List<Node>> nodemap;
	static List<Bridge> bridges = new List<Bridge>();

	static Node startNode;
	static Node finishNode;
	static int maxDist;

	static void createBridges() {
		Node node = startNode;
		while (node != null) {
			Node nextNode = node.nextNode;
			while (nextNode != null) {
				if (node.dist(nextNode) <= maxDist) {
					Bridge b = new Bridge(node, nextNode);
					if (b.saving > 0)
						bridges.Add(b);
				}
				nextNode = nextNode.nextNode;
					
			}
			node = node.nextNode;
		}
	}
	static void ReadMap() {
		string s;
		List<List<char>> charmap  = new List<List<char>>();
		while ((s = Console.ReadLine()) != null) 
			charmap.Add(new List<char>(s.ToCharArray()));

		// create connected graph
		nodemap  = new List<List<Node>>();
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
	}

	static void setNextNodes() {
		Node node = startNode;
		Node prevNode = null;
		while (node != null)  {
			Node tmpNode = prevNode;
			prevNode = node;
			node = node.setNextNode(tmpNode);
		}
	}

	static void setInitTime() {
		Node node = startNode;
		int inittime = 0;
		while (node != null)  {
			node.inittime = inittime++;
			node = node.nextNode;
		}
	}

	public static void Main(string[] argv) {
		if (argv.Length != 1)
		{
			Console.WriteLine("<maxLength for bridge>");
			return;
		}

		maxDist = int.Parse(argv[0]);
		ReadMap();
		setNextNodes();
		setInitTime();
		createBridges();
		
		int count = 0;
		foreach (Bridge b in bridges) {	
			Console.WriteLine("Bridge {0}", b);
			if (b.saving >= 100)
				count++;
		}

		Console.WriteLine("{0} bridges found", count);
	}


}