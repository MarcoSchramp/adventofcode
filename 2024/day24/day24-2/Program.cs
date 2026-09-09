using System;
using System.Collections.Generic;
using System.Collections.Immutable;
using System.Dynamic;
using System.Net;
using System.Security.Cryptography.X509Certificates;
using System.Text;
using System.Xml;
public enum State { Zero, One, Unknown };
public enum Operation { AND, OR, XOR }


public class Node : IComparable<Node>
{
    State state;
    public readonly string name;
    public Gate? inputgate;

    public Node(string name)
    {
        inputgate = null;
        state = State.Unknown;
        this.name = name;
    }

    public Node(string name, State s)
    {
        inputgate = null;
        state = s;
        this.name = name;
    }

    public void setGate(Gate g)
    {
        inputgate = g;
    }

    int IComparable<Node>.CompareTo(Node? other)
    {
        if (other == null) throw new Exception("other == null");
        return name.CompareTo(other.name);
    }

    public override string ToString()
    {
        return string.Format("{0}", name);
    }

    public void EvalTree(StringBuilder sb)
    {
        sb.AppendFormat("{0}", name);
        if (inputgate != null)
            inputgate.evalTree(sb);
//        else
//            sb.AppendFormat("{0}", name);
    }

}

public class Gate
{

    public readonly Operation operation;

    public  Node[] Input = new Node[2];
    public  Node Output;

    public Gate(Node i1, Node i2, Operation op, Node o)
    {
        Input[0] = i1;
        Input[1] = i2;
        Output = o;
        operation = op;
    }

    public override string ToString()
    {
        return string.Format("{0} {1} {2} --> {3}", Input[0], (operation == Operation.AND ? "AND" : (operation == Operation.OR ? "OR" : "XOR")), Input[1], Output);
    }

    public void evalTree(StringBuilder sb)
    {

        sb.Append("[");
        Input[0].EvalTree(sb);
        sb.Append(" ");
        sb.Append(operation == Operation.AND ? "AND" : (operation == Operation.OR ? "OR" : "XOR"));
        sb.Append(" ");
        Input[1].EvalTree(sb);
        sb.Append("]");
    }

}
public class NodePair
{
    public Node n1, n2;
    public string name;
    public Operation op;
    public NodePair(string name, Operation op, Node n1, Node n2) { this.op = op;  this.name = name;  this.n1 = n1; this.n2 = n2; }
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

    static Gate? findGateWithOutputTo(Node n)
    {
        foreach (Gate g in gates)
        {
            if (g.Output == n )
                return g;
        }
        return null;
   }

    static Node? findNode(Node n1, Node n2, Operation op)
    {
        foreach (Gate g in gates)
        {
            if (g.Input.Contains(n1) && g.Input.Contains(n2) && g.operation == op)
                return g.Output;
        }
        return null;
   }

    static Gate? findGate(Node n, Operation op)
    {
        foreach (Gate g in gates)
        {
            if (g.Input.Contains(n) && g.operation == op)
                return g;
        }
        return null;
   }

    static List<Gate> findGates(Node n)
    {
        List<Gate> gates = new();
        foreach (Gate g in gates)
        {
            if (g.Input.Contains(n))
                gates.Add(g);
        }
        return gates;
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
            Gate g = new Gate(in1Node, in2Node, operation, outnode);
            outnode.setGate(g);
            gates.Add(g);
        }

        List<Node> allNodes = nodes.Values.ToList();
        allNodes.Sort();

        Node[] carrylist = new Node[100];

        for (int i = 0; i <= 44; i++)
        {

            Console.WriteLine("-------------Next bit {0}", i);

            Node z = nodes[string.Format("z{0}", i.ToString("D2"))];

            StringBuilder sb = new StringBuilder();
            z.EvalTree(sb);
            Console.WriteLine("{0}", sb.ToString());

        }
        for (int i = 0; i <= 44; i++)
        {

            Console.WriteLine("-------------Next bit {0}", i);

            Node x = nodes[string.Format("x{0}", i.ToString("D2"))];
            Node y = nodes[string.Format("y{0}", i.ToString("D2"))];
            Node z = nodes[string.Format("z{0}", i.ToString("D2"))];

            StringBuilder sb = new StringBuilder();
            z.EvalTree(sb);
            Console.WriteLine("{0}", sb.ToString());


            //          Console.WriteLine("Evaluation for z(n) = {0}", z.ToString());
            if (i > 0) // There is no carry for i = 0;
            {
                Node carryIn = carrylist[i - 1];
                if (carryIn == null) {
                    Console.WriteLine("No carry carry in");
                    return;
                }

                Node? XXorYNode = findNode(x, y, Operation.XOR);
                if (XXorYNode == null)
                {
                    Console.WriteLine("(0) fixGates({0}, {1}, Operation.XOR)", x.name, y.name);
                    fixGates(x, y, Operation.XOR);
                    i--; continue;
                }
                else
                {
                    Console.WriteLine ("XXorYNode = x XOR y : {0}= {1} XOR {2}", XXorYNode.name, x.name, y.name);
                    Node? CalculatedZ = findNode(XXorYNode, carryIn, Operation.XOR);
                    if (CalculatedZ == null)
                    {

                        Console.WriteLine("(4) fixGates({0}, {1}, Operation.XOR)", XXorYNode.name, carryIn.name);
                        fixGates(XXorYNode, carryIn, Operation.XOR);
                        i--; 
                        continue;
                    }
                    else
                    {
                        Console.WriteLine ("CalculatedZ = x XOR y : {0}= {1} XOR {2}", CalculatedZ.name, XXorYNode.name, carryIn.name);
                        Node? XAndYNode = findNode(x, y, Operation.AND);
                        if (XAndYNode == null)
                        {
                            Console.WriteLine("(1) fixGates({0}, {1}, Operation.AND)", x.name, y.name);
                            fixGates(x, y, Operation.AND);
                            i--; continue;
                        }
                        else
                        {
                            Console.WriteLine ("XAndYNode = x AND y : {0}= {1} AND {2}", XAndYNode.name, x.name, y.name);

                            Node? XXorYAndCarry = findNode(XXorYNode, carryIn, Operation.AND);
                            if (XXorYAndCarry == null)
                            {
                                Console.WriteLine("(2) fixGates({0}, {1}, Operation.AND)", XXorYNode.name, carryIn.name);
                                fixGates(XXorYNode, carryIn, Operation.AND);
                                i--; 
                                continue;
                            }
                            else
                            {
                                Console.WriteLine ("XXorYAndCarry = XXorYNode AND carryIn : {0}= {1} AND {2}", XXorYAndCarry.name, XXorYNode.name, carryIn.name);

                                Node? CarryOut = findNode(XAndYNode, XXorYAndCarry, Operation.OR);
                                if (CarryOut == null)
                                {
                                    Console.WriteLine("(3) fixGates({0}, {1}, Operation.OR)", XAndYNode.name, XXorYAndCarry.name);
                                    fixGates(XAndYNode, XXorYAndCarry, Operation.OR);
                                    i--; continue;
                                }
                                else 
                                {
                                    if (CalculatedZ != z)
                                    {
                                        Console.WriteLine("(5) fixGates({0}, {1}, Operation.OR)", CarryOut.name, CalculatedZ.name);
                                        CalculatedZ!.inputgate!.Output = z;
                                        CarryOut!.inputgate!.Output = CalculatedZ;
                                        //fixGates(CarryOut, CalculatedZ , Operation.XOR);
                                        //List<Gate> gates  = findGates(CarryOut);
//                                        fixedGates.Add(CalculatedZ.name);
//                                        fixedGates.Add(CarryOut.name);
                                        i--; continue;
                                    }
                                    Console.WriteLine ("CarryOut = XAndYNode OR XXorYAndCarry : {0}= {1} OR {2}", CarryOut.name, XAndYNode.name, XXorYAndCarry.name);

                                    Console.WriteLine("Output is {0} ", CalculatedZ != null ? CalculatedZ.name : "<<null>>");
                                    Console.WriteLine("Carry is {0} ", CarryOut != null ? CarryOut.name : "<<null>>");
                                    if (CarryOut != null)
                                        carrylist[i] = CarryOut;
                                }
                            }
                        }
                    }
                }

//                if (nodePairs.Count > 1)
//                {
//                    Node? candidateFrom2 = findNode(nodePairs[0].n1, nodePairs[0].n2, nodePairs[1].op);
//                    Node? candidateFrom1 = findNode(nodePairs[1].n1, nodePairs[1].n2, nodePairs[0].op);
//
//                   (nodePairs[0].n1.inputgate, nodePairs[0].n2.inputgate) = (nodePairs[0].n2.inputgate, nodePairs[0].n1.inputgate);
//                    i--;
//
 //               }
            }
            else
            {
                Node? XXorYNode = findNode(x, y, Operation.XOR);
                Node? XAndYNode = findNode(x, y, Operation.AND);
                if (XXorYNode == null)
                    Console.WriteLine("No output node");
                else
                    Console.WriteLine("{0}", XXorYNode.ToString());

                if (XAndYNode == null)
                    Console.WriteLine("No carry node");
                else
                {
                    carrylist[0] = XAndYNode;
                    Console.WriteLine("{0}", XAndYNode.ToString());
                }

            }
        }

        fixedGates.Sort();
        Console.WriteLine("Code = {0}", string.Join(",", fixedGates));
    }

    private static List<string> fixedGates = new List<string>();

    private static void fixGates(Node x, Node y, Operation op)
    {
        Gate? g1 = findGate(x, op); // find a gate with x as input and correct operator
        Gate? g2 = findGate(y, op); // find a gate with y as input and correct operator
        if (g1 != null)
        {
            // If such a gate for X can be found, then Y must be incorrect.
            Reconnect(x, y, g1);
        }
        if (g2 != null)
        {
            Reconnect(y, x, g2);
        }
    }

    private static void Reconnect(Node x, Node y, Gate gate)
    {
        Console.WriteLine("Fixing gate  {0}", gate.ToString());
        fixedGates.Add (gate.Output.name);
        if (gate.Input.Contains(x))
        {
            List<Gate> ygates = findGates(y);
            Node tmp = gate.Input.First(q => q != x);
            Replace(y, ygates, tmp);
            Replace(tmp, gate, y);
        }
        Console.WriteLine("Fixed gate g1 {0}", gate.ToString());
    }

    private static void Replace(Node oldNode, List<Gate> ygates, Node newNode)
    {
        foreach (Gate g in ygates)
        {
            Replace(oldNode, g, newNode);
        }
    }
    private static void Replace(Node oldNode, Gate gate, Node newNode)
    {
        if (gate.Input[0] == oldNode)
        {
            gate.Input[0] = newNode;
        }
        else if (gate.Input[1] == oldNode)
            gate.Input[1] = newNode;
    }
}