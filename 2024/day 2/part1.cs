using System.IO;
using System;
using System.Collections.Generic;
using System.Text.RegularExpressions;


public class MyClass {
	public static int Main() {

		Regex regex = new Regex("\\s+");
		string line;

		int countline = 0;
		while ((line = System.Console.ReadLine())!= null)
		{
			System.Console.WriteLine(line);
			string[] numberstext = regex.Split(line);
			bool safe = isSafe(numberstext);
			for (int i = 0; i < numberstext.Length && !safe; i++ ) {
				string[] subnumberstext =new string[numberstext.Length - 1];
				// Same sorted array, but element [i] removed
				int k= 0;
				for (int j = 0; j < numberstext.Length; j++)
					if (j != i)
						subnumberstext[k++] = numberstext[j];

				safe = isSafe(subnumberstext);
			}
			
			if (safe) countline++;
			
		}
		Console.WriteLine ("Safe lines: {0}", countline);
		return 0;
	}
	public static bool isSafe(string[] numberstext)
	{
		bool increasing = false;
		bool decreasing = false;
		bool distance = false;
		bool equals = false;
		for (int i = 0; i < numberstext.Length - 1; i++)
		{
			int left = int.Parse(numberstext[i]);
			int right = int.Parse(numberstext[i+1]);
			increasing |= left < right;
			decreasing |= left > right;
			distance |= (left - right  >= 4) | (right - left >= 4);
			equals |=  left == right;
		}
		bool safe = !distance && !equals && ((increasing && !decreasing) || (!increasing && decreasing));
		return safe;
	}
}