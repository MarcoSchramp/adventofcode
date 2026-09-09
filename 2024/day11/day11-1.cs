using System;
using System.IO;
using System.Collections.Generic;

public class M {
	static List<Dictionary<long,long>> cache = new List<Dictionary<long,long>> ();

	public static long applyRule(long input, int level)
	{
		if (level == 0) {
			// recursion termination rule
			return 1;
		}

		// Use cached value;
		if (cache[level].ContainsKey(input))
			return cache[level][input];
		
		string formattednumber = string.Format("{0}", input);
		long result;
		if (input == 0) 
			result = applyRule(1, level - 1);
		else if (formattednumber.Length % 2 == 0) {
			long left = long.Parse(formattednumber.Substring(0, formattednumber.Length / 2));
			long right = long.Parse(formattednumber.Substring(formattednumber.Length / 2));
			result = applyRule(left, level - 1) + applyRule(right, level - 1);
		}
		else
			result = applyRule(input * 2024L, level - 1);

		// Update cache
		cache[level].Add(input, result);
		return result;
	}

	public static void Main() {
		int depth = 500;

		for (int i = 0; i <= depth; i++)
			cache.Add(new Dictionary<long,long>());

		List<long> numberlist = new List<long>();
		string line = Console.ReadLine();
		string[] numbers = line.Split(' ');
		foreach (string n in numbers) numberlist.Add(long.Parse(n));

		long count = 0;
		for (int j = 0; j < numberlist.Count; j++)
		{
			count += applyRule(numberlist[j], depth);
		}
		Console.WriteLine ("{1}: {0}", count, depth);
	}
}