using System;
using System.Text;


public class M {
	static int count = 0;
	static char[] TrimStartInput = new char[] { '0' };

	public static void applyRule(string input)
	{
		count++;
		string formattednumber = string.Format("{0}", input);
		if (input == "0") {
			Console.Write("1");
		}
		else if (input.Length % 2 == 0) {
			string left = input.Substring(0, formattednumber.Length / 2);
			string right = input.Substring(formattednumber.Length / 2).TrimStart(TrimStartInput);
			if (right.Length == 0) right = "0";
				
			Console.Write(left);
			Console.Write(" ");
			Console.Write(right);
			count++;
		}
		else
		{
			Console.Write(long.Parse(input) * 2024L);
		}
	}

	public static void Main() {
		int cread;
		StringBuilder num = new StringBuilder();
		bool notfirst = false;
		while ((cread = Console.Read()) != -1)
		{
			char c = Convert.ToChar(cread);
			if (cread == 13 || cread == 10) continue; // skip CRLF
			if (cread == 32 /* space */) {
				if (notfirst)
					Console.Write(" ");
				applyRule(num.ToString());
				notfirst = true;
				num.Clear();
			}
			else 
				num.Append(c);
		}
		if (notfirst)
			Console.Write(" ");

		applyRule(num.ToString());
		Console.Error.WriteLine("Number output: {0}", count);
	}
}