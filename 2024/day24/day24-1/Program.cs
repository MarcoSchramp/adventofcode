using System;
using System.Collections.Generic;
using System.Collections.Immutable;
public enum State { Zero, One, Unknown };
public enum Operation { AND, OR, XOR }
public class Node : IComparable<Node>
{

    State state;
    public readonly string name;

    Gate? gate;

    public Node(string name)
    {
        gate = null;
        state = State.Unknown;
        this.name = name;
    }

    public Node(string name, State s)
    {
        gate = null;
        state = s;
        this.name = name;
    }

    public void setGate(Gate g)
    {
        gate = g;
    }
    public State GetState()
    {
        if (state == State.Unknown)
        {
            if (gate == null) throw new Exception("gate = null!");
            state = gate.GetState();
        }
        return state;
    }

    int IComparable<Node>.CompareTo(Node? other)
    {
        if (other == null) throw new Exception("other == null");
        return name.CompareTo(other.name);
    }

    public override string ToString()
    {
        return string.Format("{0}: {1}", name, state == State.Unknown ? "U" : (state == State.Zero ? "0" : "1"));
    }
}

public class Gate
{

    Operation operation;

    Node Input1;
    Node Input2;

    public Gate(Node i1, Node i2, Operation op)
    {
        Input1 = i1;
        Input2 = i2;
        operation = op;
    }

    public State GetState()
    {
        State i1 = Input1.GetState();
        State i2 = Input2.GetState();
        State result = State.Unknown;
        switch (operation)
        {
            case Operation.AND: result = i1 == State.One && i2 == State.One ? State.One : State.Zero; break;
            case Operation.OR: result = i1 == State.One || i2 == State.One ? State.One : State.Zero; break;
            case Operation.XOR: result = i1 != i2 ? State.One : State.Zero; break;
        }
        return result;
    }

    public override string ToString()
    {
        State st = GetState();
        return string.Format("{0} {1} {2} {3}", Input1, (operation == Operation.AND ? "AND" : (operation == Operation.OR ? "OR" : "XOR")), Input2, st == State.Zero ? "0" : "1");
    }
}

public class M
{
    public static Dictionary<string, Node> nodes = new Dictionary<string, Node>();
    public static List<Gate> gates = new List<Gate>();

    public static Node addNode(string name)
    {
        if (nodes.ContainsKey(name)) return nodes[name];
        Node newNode = new Node(name);
        nodes.Add(name, newNode);
        return newNode;
    }

    public static void Main()
    {
        string? line;
        while ((line = Console.ReadLine()) != "")
        {
            if (line == null) throw new Exception("line == null in preamble");
            string[] leftright = line.Split(": ");
            string nodename = leftright[0];
            State st = leftright[1] == "0" ? State.Zero : State.One;

            Node startnode = new Node(nodename, st);
            nodes.Add(nodename, startnode);
        }
        while ((line = Console.ReadLine()) != null)
        {
            string[] inputoutput = line.Split(" -> ");
            string[] gateopgate = inputoutput[0].Split(" ");
            string in1 = gateopgate[0];
            string op = gateopgate[1];
            string in2 = gateopgate[2];
            Node outnode = addNode(inputoutput[1]);
            Node in1Node = addNode(in1);
            Node in2Node = addNode(in2);
            Operation operation = op == "AND" ? Operation.AND : (op == "OR" ? Operation.OR : Operation.XOR);
            Gate g = new Gate(in1Node, in2Node, operation);
            outnode.setGate(g);
            gates.Add(g);
        }

        List<Node> allNodes = nodes.Values.ToList();
        allNodes.Sort();

        long zcount = 0;
        long mask = 1;
        foreach (Node n in allNodes)
        {
            n.GetState();
            Console.WriteLine(n.ToString());
            if (n.name.StartsWith("z"))
            {
                if (n.GetState() == State.One)
                    zcount = zcount | mask;
                mask = mask << 1;
            }
        }

//        foreach (Gate g in gates)
//        {
//            Console.WriteLine(g.ToString());
//        }

        Console.WriteLine("zcount = {0}", zcount);
    }
}