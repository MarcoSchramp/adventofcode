using System;
using System.IO;
using System.Collections.Generic;


class Chain {
	public int id;
	public int size;

	// Double linked list!
	public Chain next;
	public Chain previous;

	public Chain (int id, int size, Chain previous, Chain next) { this.id = id;  this.size = size; this.previous = previous; this.next = next; }
	public bool isFree { get { return id < 0; }}

	public override string ToString() { return string.Format("(id={0}, size={1})", id, size); }
	
}

class ChainList {
	Chain chainlist = null;
	Chain chainlistlast = null;
	public ChainList() {  }

	public void appendFile(int fileid, int size)
	{
		if (size == 0)
			return;
		if (chainlist == null) { chainlist = new Chain(fileid, size, null, null); chainlistlast = chainlist; }
		else {
			Chain c = new Chain(fileid, size, chainlistlast, null);
			chainlistlast.next = c;
			chainlistlast = c;
		}
	}
	public void appendFree(int size)
	{
		if (size == 0)
			return;
		Chain c = new Chain(-1, size, chainlistlast, null);
		chainlistlast.next = c;
		chainlistlast = c;
	}

	Chain findFree(Chain before) {
		Chain c = chainlist;
		while(c != null)
		{
			if (c == before)
				return null;
			if (c.size >= before.size && c.isFree) {
//				Console.WriteLine("Found {1}: {0}", c, before);
				return c;
			}
//			Console.WriteLine("Skipping {1}: {0}", c, before);
			c = c.next;
		}
		return null;
	}
	void moveFile(Chain file, Chain free)
	{
		if (free.size < file.size) throw new Exception ("Target too small");
		if (free.size > file.size) {
			// Not Perfect fit. --> split of remainder
			Chain remainder = new Chain (free.id, free.size - file.size, free, free.next);
			// link remainder into the chain after the current free
			remainder.next.previous = remainder;
			remainder.previous.next = remainder;
			free.size = file.size;
		}

		// Free now refers to perfect size Chain
		int tmp_id = free.id;
		free.id = file.id;
		file.id = tmp_id;
	}

	public void reorg()
	{
		// Walk the chain backwards, 
		Chain c = chainlistlast;
		while (c != null)
		{
			if (!c.isFree) {
				Chain freechain = findFree(c);
				if (freechain != null) {
					moveFile(c, freechain);
//					print();
				}
			}
			c = c.previous;
		}
	}

	public long calc()
	{
		Chain c = chainlist;
		long result = 0;
		long pos = 0;
		while (c != null)
		{
			int s = c.size;
			while (s-- > 0)
				result += pos++ * (c.isFree ? 0 : c. id);
			
			c = c.next;
		}
		return result;
	}

	public void print()
	{
		Chain c = chainlist;
		while (c != null)
		{
			int s = c.size;
			while (s-- > 0)
				Console.Write("[{0,4}]", c.isFree ? "." : c. id.ToString());
			
			c = c.next;
		}
		Console.WriteLine();
	}

	
}

public class M {
	static public void Main() 
	{
		ChainList chainlist = new ChainList();
		string initdisklayout = Console.ReadLine();

		bool readfile = true;
		int fileid = 0;

		for (int i = 0; i < initdisklayout.Length; i++)
		{
			int size = int.Parse(initdisklayout.Substring(i, 1));
			if (readfile)
				chainlist.appendFile(fileid++, size);
			else
				chainlist.appendFree(size);
			readfile = !readfile;
		}

		chainlist.reorg();

		long total = chainlist.calc();

		Console.WriteLine("{0}", total);

	}
}