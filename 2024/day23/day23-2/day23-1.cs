using System.Runtime.CompilerServices;
using System.Text;
using MathNet.Numerics.LinearAlgebra;
using MathNet.Numerics.LinearAlgebra.Complex;

public class Node : IComparer<Node>, IComparable<Node>
{
    int IComparable<Node>.CompareTo(Node? other)
    {
		if (other == null) throw new NullReferenceException("a");
        return Name.CompareTo(other.Name);
    }
	int IComparer<Node>.Compare(Node? a, Node? b)
	{
		if (a == null) throw new NullReferenceException("a");
		if (b == null) throw new NullReferenceException("b");
		return a.Name.CompareTo(b.Name);
	}

    public override string ToString()
    {
        return Name	;
    }

	public string Name;
	public int Index = 0;
	public List<Connector> connectors = new List<Connector>();
	public Node(string Name) { this.Name = Name; }

	public void addConnector(Connector c) { connectors.Add(c); }
	public List<Node> getNeighbours()
	{
		List<Node> n = new List<Node>();
		foreach (Connector c in connectors)
			n.Add(c.b);
		return n;
	}
}

public class Connector
{
	public readonly Node a;
	public readonly Node b;
	public Connector(Node a, Node b)
	{
		this.a = a;
		this.b = b;
		a.connectors.Add(this);
	}

    public override string ToString()
    {
        return String.Format("{0} --> {1}", a.Name, b.Name);
    }
}

public class M
{
	static Dictionary<string, Node> nodelistdict = new Dictionary<string, Node>();
	static List<Node> nodelist = new List<Node>();
	static List<Connector> connectors = new List<Connector>();

	static List<Node> CrossSection(List<Node> a, List<Node> b)
	{
		List<Node> result = new List<Node>();
		foreach (Node n in a)
			if (b.Contains(n))
				result.Add(n);
		return result;
	}
	static Node getNode(string name)
	{

		if (nodelistdict.ContainsKey(name))
			return nodelistdict[name];
		Node n = new Node(name);
		nodelistdict.Add(name, n);
		return n;
	}

	static  string ConnectorListToString(List<Connector> list)
	{
		StringBuilder sb = new StringBuilder();
		{
			for (int i = 0; i < list.Count; i++)
				sb.AppendFormat("{0}{1}", i == 0 ? "" : ",", list[i]);
		}
		return sb.ToString();
	}
	static string NodeListToString(List<Node> list)
	{
		StringBuilder sb = new StringBuilder();
		{
			for (int i = 0; i < list.Count; i++)
				sb.AppendFormat("{0}{1}", i == 0 ? "" : ",", list[i]);
		}
		return sb.ToString();
	}

	static List<Node> longest = new List<Node>();
	static void BronKerbosch1(List<Node> R, List<Node> P, List<Node> X)
	{

		//Console.WriteLine("BronKerbosch1({0}, {1}, {2})", NodeListToString(R), NodeListToString(P), NodeListToString(X));

		if (P.Count == 0 && X.Count == 0)
		{
			if (longest.Count < R.Count)
				longest = R;
			Console.WriteLine(NodeListToString(R)); //	report R as a maximal clique
		}
		//	for each vertex v in P do
		else
		{
			List<Node> pin = P.ToList();
			while (pin.Count > 0)
			{
				Node v = pin[0];
				//	BronKerbosch1(R ⋃ { v} (Rv), P ⋂ N(v) (Pv), X ⋂ N(v) (Xv))
				List<Node> Rv = R.ToList();
				Rv.Add(v);
				List<Node> vNeighbours = v.getNeighbours();
				List<Node> Nv = CrossSection(pin, vNeighbours);
				List<Node> Xv = CrossSection(X, vNeighbours);
				BronKerbosch1(Rv, Nv, Xv);

				// P:= P \ { v }
				pin.Remove(v);
				X.Add(v);
				// X:= X ⋃ { v}
			}
		}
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
			Connector c1 = new Connector(leftnode, rightnode);
			Connector c2 = new Connector(rightnode, leftnode);
			connectors.Add(c1);
			connectors.Add(c2);
		}

		nodelist = nodelistdict.Values.ToList();

		BronKerbosch1(new List<Node>(), nodelist, new List<Node>());

		longest.Sort();

		Console.WriteLine("Longest = {0}", NodeListToString(longest));

	}
}