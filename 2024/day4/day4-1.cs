using System.Collections.Generic;
using System.IO;
using System;
using System.Text.RegularExpressions;

public class M {
	static Regex regex = new Regex("XMAS");

	public static void Main()
	{
		Stack<string> linesstack = new Stack<string>();
	
		string s;
		while ((s = Console.ReadLine()) != null)
			linesstack.Push(s + " ");
		linesstack.Push(new string(' ', linesstack.Peek().Length));
		string[] lines = linesstack.ToArray();

		string[] lefttoright = lines;
		string[] righttoleft = mirror(lines);
		string[] toptobottom = transpose(lines);
		string[] bottomtotop = mirror(toptobottom);
		string[] NEtoSW = makediag(lines, -1);
		string[] SEtoNW = makediag(lines, 1);
		string[] SWtoNE = mirror(NEtoSW);
		string[] NWtoSE = mirror(SEtoNW);

		int xmas = 
			countXMAS(lefttoright) +
			countXMAS(righttoleft) +
			countXMAS(toptobottom) +
			countXMAS(bottomtotop) +
			countXMAS(NEtoSW) +
			countXMAS(SEtoNW) +
			countXMAS(SWtoNE) +
			countXMAS(NWtoSE);
		Console.WriteLine("Aantal XMAS =  {0}", xmas);

	}


	static string[] transpose(string[] lines)
	{
		// Assumption on square puzzle!
		string[] target = new string[lines[0].Length];
		for (int i = 0; i < lines[0].Length; i++)
		{
			string t = "";
			for(int j = 0; j < lines.Length; j++)
				t = t + lines[j].Substring(i, 1);
			target[i] =t;
			
		}
		return target;

	}

	static string[] makediag(string[] lines, int dir)
	{
		// Assumption on square puzzle!
		string[] target = new string[lines.Length];
		for (int i = 0; i < lines.Length; i++)
		{
			string t = "";
			for(int j = 0; j < lines[0].Length; j++) {
				int index  = (i+j*dir + lines.Length * lines[0].Length) % lines.Length;
				Console.WriteLine("index = {0}", index);
				t = t + lines[(i+j*dir + lines.Length * lines[0].Length) % lines.Length].Substring(j, 1);
			}
			target[i] =t;
			
		}
		return target;
	}

	static string[] mirror(string[] lines)
	{
		string[] target = new string[lines.Length];
		for (int i = 0; i < lines.Length; i++)
			target[i] = mirror(lines[i]);
		return target;
	}
	static string mirror(string line)
	{
		string target = "";
		foreach (char c in line) target = c + target;
		return target;
	}

	static int countXMAS(string[] lines)
	{
		int count = 0;
		foreach (string line in lines)
			count += countXMAS(line);
		return count;
	}

	static int countXMAS(string line)
	{
		// Bit of strange Count()
		return regex.Split(line).Length - 1;
	}
}

