using System;
using System.Collections.Generic;

public class Machine {
	List<string> instructions = null;
	List<string> targetsubset;
	long A;
	long B;
	long C;
	int ip = 0;

	public long getComboValue(string combo) {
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

	public	Machine(long A, long B, long C,  List<string> instructions, List<string> targetsubset)
	{
		this.A = A;
		this.B = B;
		this.C = C;
		this.instructions = instructions;
		this.targetsubset = targetsubset;
		ip = 0;
	}
		
	public List<string> Run() {

		List<string> output = new List<string>();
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
					output.Add(string.Format("{0}", getComboValue(instructions[ip++]) % 8));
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



		return output; // Success --> self-replicating
	}
}



public class M {
	static bool OutputEqual(List<string> output, List<string> instructions)
	{
		if (output.Count != instructions.Count)
			return false;
		for (int i = 0; i < output.Count; i++)
			if (output[i] != instructions[i])
				return false;
		return true;
	}


	public static void Main() {
		long A = long.Parse(Console.ReadLine().Substring(12));
		long B = long.Parse(Console.ReadLine().Substring(12));
		long C = long.Parse(Console.ReadLine().Substring(12));
		Console.ReadLine();
		string[] instructions = Console.ReadLine().Substring(9).Split(',');
		int level = instructions.Length;
		List<long> baseA = new List<long>();
		baseA.Add(0L); // Here's where we start
		while (--level >= 0) {	
			// Find answers
			List<long> newBaseA = new List<long>();

			// Subset we need to find
			List<string> subset = new List<string>();
			for(int j = level; j < instructions.Length; j++)
				subset.Add(instructions[j]);
	
			foreach (long baseAValue in baseA)
			{
				for (long subA = 0; subA < 8; subA++)
				{
					A = baseAValue * 8 + subA;
					Machine m = new Machine (A,B,C,new List<string>(instructions), subset);
					List<string> output =  m.Run();

	
					if (OutputEqual(output, subset)) {
						Console.WriteLine("({0}): {1} --> {2}", A, string.Concat(subset), string.Concat(output));
						newBaseA.Add(A);
					}
				}
			}
			baseA = newBaseA;
	
		}

	}
}