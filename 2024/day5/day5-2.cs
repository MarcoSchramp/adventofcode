using System;
using System.IO;
using System.Collections.Generic;

public class M {
	static internal List<OrderPair> orderPairs = new List<OrderPair>();
	public static void Main () {
		string line;
		int summiddlepages = 0;

		while ((line = Console.ReadLine()) != "")
			M.orderPairs.Add(new OrderPair(line));
		while ((line = Console.ReadLine()) != null) {
			string[] pagesText = line.Split(',');
			List<Page> pages = new List<Page>();
			foreach (string p in pagesText)
				pages.Add(new Page(p));

			// Sort using IComparable interface
			bool valid = true;
			for (int i = 0; i < pages.Count  - 1; i++)
				for (int j  = i + 1; j < pages.Count; j++)
					if (pages[i] > pages[j])
					{
						Page tmp = pages[i];
						pages[i] = pages[j];
						pages[j] = tmp;

						valid = false;
					}

			if (!valid) {
				Page middlepage = pages[(pages.Count - 1) / 2];
				summiddlepages += middlepage.pagenr;
			}

			Console.WriteLine("{0} valid {1}", line, valid);
		}
		Console.WriteLine("sum  = {0}", summiddlepages);

	}
}

class Page {
	public int pagenr;
	public Page(string p) {
		pagenr = int.Parse(p);
	}

	public static bool operator > (Page p1, Page p2) {
		return p1.CompareTo(p2) > 0;
	}
	public static bool operator < (Page p1, Page p2) {
		return p1.CompareTo(p2) < 0;
	}

	int CompareTo(Page p) {
		if (p.pagenr == this.pagenr)
			return 0;
		foreach (OrderPair op in M.orderPairs) {
			if (op.before == this.pagenr && op.after == p.pagenr) {
//				Console.WriteLine("Page {0} before {1}", this.pagenr, p.pagenr);
				return -1;
			}
			if (op.after == this.pagenr && op.before == p.pagenr) {
//				Console.WriteLine("Page {0} after {1}", this.pagenr, p.pagenr);
				return 1;
			}
		}
		// Cannot be found in the order pairs
		Console.WriteLine ("Unmatched, page {0} {1}", this.pagenr, p.pagenr);
		return 0;
	}

}

class OrderPair {

	public int before;
	public int after;

	public OrderPair(string l)
	{
		string[] pair = l.Split('|');
		before = int.Parse(pair[0]);
		after = int.Parse(pair[1]);
	}
#if false
	public bool findOrderPairUp(int targetPage, int level)
	{
		if (level > M.orderPairs.Count)
			return false;
		if (after == targetPage)
			return true;
		foreach (OrderPair op in M.orderPairs) 
			if (op.before == this.after && op.findOrderPairUp(targetPage, level + 1)) {
				Console.WriteLine("found ({0}, {1})) --> ({2}, {3})" , op.before, op.after, this.before, this.after);
				return true;
		}
		return false;
	}
	public bool findOrderPairDown(int targetPage, int level)
	{
		if (level > M.orderPairs.Count)
			return false;
		if (before == targetPage)
			return true;
		foreach (OrderPair op in M.orderPairs) 
			if (op.after == this.before && op.findOrderPairDown(targetPage, level  + 1)) {
				Console.WriteLine("found ({0}, {1})) <-- ({2}, {3})" , op.before, op.after, this.before, this.after);
				return true;
		}
		return false;
	}
#endif
}