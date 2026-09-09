using System;
using System.Collections.Generic;

class Node
{
	string Name;
	Dictionary<string, Node> neighbours = new Dictionary<string, Node>();

	public Node(string Name) { this.Name = Name; }
	public void addNeighbour(Node neighbour)
	{
		if (!neighbours.ContainsKey(neighbour.Name))
			neighbours.Add(neighbour.Name, neighbour);
	}

	public bool TServer() {
		return Name.StartsWith("t");
	}

	public int tripleWithT()
	{
		int count = 0;
		Node[] nodeslist = neighbours.Values.ToArray();
		foreach (Node leftnode in nodeslist)
			foreach (Node rightnode in nodeslist)
			{
				if (this.TServer() || leftnode.TServer() || rightnode.TServer())
					if (leftnode.neighbours.ContainsValue(rightnode))
						count++;
			}
		return count;
	}
}


public class M
{
	static Dictionary<string, Node> nodelist = new Dictionary<string, Node>();

	static Node getNode(string name)
	{
		if (nodelist.ContainsKey(name))
			return nodelist[name];
		Node n = new Node(name);
		nodelist.Add(name, n);
		return n;
	}
	public static void Main()
	{
		// Setup the graph
		string? line;
		while ((line = Console.ReadLine()) != null)
		{
			string[] leftright = line.Split("-");
			string left = leftright[0];
			string right = leftright[1];
			Node leftnode = getNode(left);
			Node rightnode = getNode(right);
			leftnode.addNeighbour(rightnode);
			rightnode.addNeighbour(leftnode);
		}

		long count = 0;
		foreach (Node n in nodelist.Values)
		{
			count += n.tripleWithT();
		}
		Console.WriteLine("Nodes {0} --> sets {1}", count, count / 6);


	}
}