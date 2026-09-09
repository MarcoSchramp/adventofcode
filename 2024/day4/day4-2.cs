using System.Collections.Generic;
using System.IO;
using System;
using System.Text.RegularExpressions;

public class M {
	public static void Main()
	{
		Stack<string> linesstack = new Stack<string>();
	
		string s;
		while ((s = Console.ReadLine()) != null)
			linesstack.Push(s );
		string[] lines = linesstack.ToArray();
		int xmas = findMAS(lines);


		Console.WriteLine("Aantal XMAS =  {0}", xmas);

	}


	static int findMAS(string[] lines)
	{
		// Assume rectangular and at least 3x3 size
		int count =0;
		for (int x = 1; x <  lines.Length - 1; x++)
			for (int y = 1; y <  lines[0].Length - 1; y++)
				count += findMAS(lines, x, y);
		return count;
	}


	static int findMAS(string[] lines,int x, int y)
	{
		bool NEFound  = findMAS(lines, x, y, 1, 1);
		bool SEFound  = findMAS(lines, x, y, -1, 1);
		bool NWFound  = findMAS(lines, x, y, 1, -1);
		bool SWFound  = findMAS(lines, x, y, -1, -1);

		bool NESWfound = NEFound || SWFound;
		bool NWSEfound = NWFound || SEFound;

		bool diacross = NESWfound && NWSEfound;

		return (diacross? 1 : 0);

	}

	static bool findMAS(string[] lines,int x, int y, int dirx, int diry)
	{
			return lines[x-dirx].Substring(y - diry,1) == "M" && lines[x].Substring(y,1) == "A" && lines[x+dirx].Substring(y + diry,1) == "S";
	}
}

