using System.IO;
using System;
using System.Collections.Generic;
using System.Text.RegularExpressions;


public class MyClass {
	public static int Main() {

		Regex regex = new Regex("\\s+");
		string line;


		while ((line = System.Console.ReadLine())!= null)
		{
			System.Console.WriteLine(line);
			string[] leftright = regex.Split(line);
			int leftval = int.Parse(leftright[0]);
			int rightval = int.Parse(leftright[1]);

			left.Add(leftval);
			if (right.ContainsKey(rightval))
				right[rightval]++;
			else
				right.Add(rightval, 1);
			
		}
		int total = 0;
		foreach (int l in left)
		{
			Console.WriteLine(l);
			total += (right.ContainsKey(l) ? right[l] :0)*l;
		}
		Console.WriteLine(total);
		return 0;
	}
}