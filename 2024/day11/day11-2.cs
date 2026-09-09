using System;
using System.IO;
using System.Collections.Generic;

public class M {

	public static List<long> applyRules(List<long> input)
	{
		List<long> result = new List<long>();
		foreach (long n in input)
		{
			string formattednumber = string.Format("{0}", n);
			if (n == 0) result.Add(1);
			else if (formattednumber.Length % 2 == 0) {
				string left = formattednumber.Substring(0, formattednumber.Length / 2);
				string right = formattednumber.Substring(formattednumber.Length / 2);
				result.Add (long.Parse(left));
				result.Add (long.Parse(right));
			}
			else
				result.Add (n * 2024L);
		}
		return result;
	}

	public static void print(List<long> list)
	{
		Console.Write("{0}:", list.Count);
		foreach(long l in list)
			Console.Write(" {0}", l);
		Console.WriteLine();
	}

	public static void Main() {
		List<long> numberlist = new List<long>();
		string line = Console.ReadLine();
		string[] numbers = line.Split(' ');
		foreach (string n in numbers) numberlist.Add(long.Parse(n));
		M.print(numberlist);
		for (int i  = 0; i < 15; i++)
		{
			numberlist = applyRules(numberlist);
			Console.WriteLine ("{0}: {1}", i+1, numberlist.Count);
			print(numberlist);
		}

	}
}