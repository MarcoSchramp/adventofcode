using System;
using System.Collections.Generic;

public class M {
	static List<string> instructions = null;
	static long A;
	static long B;
	static long C;
	static int ip = 0;

	public static long getComboValue(string combo) {
		switch (combo) {
			case "0": return 0;
			case "1": return 1;
			case "2": return 2;
			case "3": return 3;
			case "4": return A;
			case "5": return B;
			case "6": return C;
			case "7": throw new Exception ("Illegal Combo value 7");
			default: throw new Exception ("Impossible combo");
		}
	}

	public static void Main() {
		A = long.Parse(Console.ReadLine().Substring(12));
		B = long.Parse(Console.ReadLine().Substring(12));
		C = long.Parse(Console.ReadLine().Substring(12));
		Console.ReadLine();
		instructions = new List<string>(Console.ReadLine().Substring(9).Split(','));

		while (ip < instructions.Count)
		{
			string opcode = instructions[ip++];
			switch (opcode) {
				case "0":  //adv
					A = A / (1L << (int) getComboValue(instructions[ip++]));
					break;
				case "1": // bxl
					B = B ^ long.Parse(instructions[ip++]);
					break;
				case "2": // bst 
					B = getComboValue(instructions[ip++]) % 8;
					break;
				case "3": // jnz
					if (A == 0)
						ip++; // Just skip the combo
					else {
						ip = int.Parse(instructions[ip]); // don"t increment!
					}
					break;
				case "4":  //bxc
					B = B ^ C;
					ip++;
					break;
				case "5": // out
					Console.Write("{0},", getComboValue(instructions[ip++]) % 8);
					break;
				case "6": // bdv
					B = A / (1L << (int) getComboValue(instructions[ip++]));
					break;
				case "7": // cdv
					C = A / (1L << (int) getComboValue(instructions[ip++]));
					break;
				default:
					throw new Exception ("Impossible instruction");

			}
		}

		Console.WriteLine();
		Console.WriteLine("A = {0}", A);
		Console.WriteLine("B = {0}", B);
		Console.WriteLine("C = {0}", C);
	}
}