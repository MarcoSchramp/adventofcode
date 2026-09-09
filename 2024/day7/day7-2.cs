using System;
using System.IO;
using System.Text;
using System.Collections.Generic;

public enum Op { Plus, Mul, Concat };

class Numbers {
	public long total;
	public string partsinstring;
	Queue<long> parts = new Queue<long>();

	public Numbers(string s) {
		string[] leftright = s.Split(':');
		total = long.Parse(leftright[0]);

		partsinstring = leftright[1].Trim();

		string[] fragments = leftright[1].Trim().Split(' ');
		foreach(string f in fragments)
			parts.Enqueue(long.Parse(f));
	}


	public long maxOpCode() {
		long result = 1;
		for(int i = 0; i < parts.Count; i++)
			result *= 3L;
		return result;
	}

	public Queue<Op> buildOperatorList(long l)
	{
		Queue<Op> ops = new Queue<Op>();
		int posrequired = parts.Count - 1;
		for (int i =0; i < posrequired; i++)
		{
			long op = l % 3L;
			l = l / 3L;
			switch (op) {
				case 0: ops.Enqueue(Op.Plus); break;
				case 1: ops.Enqueue(Op.Mul); break;
				case 2: ops.Enqueue(Op.Concat); break;
			}
		}
		return ops;
	}

	public static string OpToString(Queue<Op> input)
	{
		Queue<Op> ops = new Queue<Op>(input);
		StringBuilder s = new StringBuilder();
		while (ops.Count > 0)
		{
			Op op = ops.Dequeue();
			switch (op) {
				case Op.Plus: s.Append(" +"); break;
				case Op.Mul:  s.Append(" *"); break;
				case Op.Concat:  s.Append(" ||"); break;
			}
		}
		return s.ToString();

	}

	public long Eval(Queue<Op> input)
	{
		// Make deep copy!
		Queue<Op> ops = new Queue<Op>(input);
		Queue<long> p = new Queue<long>(parts);
		long v = p.Dequeue();
		while (p.Count > 0)
		{
			Op op = ops.Dequeue();
			long v1 = p.Dequeue();
			switch (op) {
				case Op.Plus: v += v1; break;
				case Op.Mul:  v *= v1; break;
				case Op.Concat: v = long.Parse(string.Format("{0}{1}", v, v1)); break;
			}
		}
		return v;
	}

	public Queue<Op> findOps() {
		long max = maxOpCode();
		for (long i = 0; i < max; i++)
		{
			Queue<Op> ops = buildOperatorList(i);
			long v =  Eval(ops);
			if (v == total)
				return ops;
//			Console.WriteLine("{0} : {1} --> {2} --> {3}", total, partsinstring, Numbers.OpToString(ops), v);
		}
		return null;
	}
}



class AllLines {
	List<Numbers> numbers = new List<Numbers>();
	public void Add(Numbers n) { numbers.Add(n); }
	public long Test() {	

		long total = 0;
		foreach (Numbers n in numbers) {
			Queue<Op> ops = n.findOps();
			if (ops != null)
			{
				Console.WriteLine("{0} : {1} --> {2}", n.total, n.partsinstring, Numbers.OpToString(ops));
				total += n.total;
			}
		}
		return total;
	}
}

public class M {


	public static void Main() {
		AllLines al = new AllLines();
		string s;
		while ((s = Console.ReadLine()) != null)
			al.Add (new Numbers(s));
		Console.WriteLine("{0}", al.Test());
	}
}