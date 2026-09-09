using System;
using System.IO;
using System.Collections.Generic;


class File {
	public int id;
	public File (int id) { this.id = id; }
}
class Block {
	public File file;
	public Block(File f) { this.file = f; }
}

public class M {
	static public void Main() 
	{
		string initdisklayout = Console.ReadLine();

		List<Block> blocklist = new List<Block>();
		bool readfile = true;
		int fileid = 0;

		for (int i = 0; i < initdisklayout.Length; i++)
		{
			int size = int.Parse(initdisklayout.Substring(i, 1));
			if (readfile) {
				File f = new File(fileid++);
				while (size-- > 0) {
					blocklist.Add(new Block(f));
				}
			}
			else {
				while (size-- > 0) {
					blocklist.Add(null);
				}
			}
			readfile = !readfile;
		}
		int firstfree = 0;
		int lastused = blocklist.Count - 1;
		do {
			while (blocklist[firstfree] != null) firstfree++;
			while (blocklist[lastused] == null) lastused--;
			if (firstfree > lastused) break;

			// Move
			blocklist[firstfree] = blocklist[lastused];
			blocklist[lastused] = null;
		} while (true);

		long total = 0;

		for (int i= 0; i < blocklist.Count ; i++)
			if (blocklist[i] != null) {
				Console.Write("({0})",blocklist[i].file.id); 
				total += (long) (i * blocklist[i].file.id);
			}
			else
				Console.Write("."); 

		Console.WriteLine("");
		Console.WriteLine("{0}", total);

	}
}