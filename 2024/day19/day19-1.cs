using System;
using System.Collections.Generic;
using System.Text.RegularExpressions;

public class ChainElement {
	public string matchtext;
	public int pos;
	public List<ChainElement> next = new List<ChainElement>();
	public long permutation =  1;

	public ChainElement (int pos, string matchtext) {
		this.pos = pos;
		this.matchtext = matchtext;
	}
	public int Length { get { return matchtext.Length; }}
}

public class M {

	static string[] basepatterns;

	static public long calcPermutations(List<ChainElement> chainlist)
	{
		if (chainlist.Count == 0)
			return 1;
		long total = 0;
		foreach (ChainElement ce in chainlist) {
			total +=  calcPermutations(ce.next);
		}
		return total;
	}
	
	public static void Main() {
		string s = Console.ReadLine();
		Regex splitter = new Regex(", "); // Just lazy, so I don't have to strip spaces. Regex does this for me

		basepatterns	= splitter.Split(s);
		int matchcount = 0;
		
		Console.ReadLine(); // Skip Empty line
		long totalsuper = 0;
		while ((s = Console.ReadLine()) != null)
		{
			Console.WriteLine("Processing: {0}", s);
			List<List<ChainElement>> allelements = new List<List<ChainElement>>();


			// Decompose in tokens
			for (int pos = 0; pos < s.Length; pos++) {
				List<ChainElement> elements = new List<ChainElement>();
				allelements.Add(elements);
				string start = s.Substring(pos);
			
				foreach (string t in basepatterns)
					if (start.StartsWith(t)) {
						elements.Add(new ChainElement(pos, t));
//						Console.WriteLine("Pattern found at pos {0,2}: {1} in {2}", pos, t, start);
					}
			}
						
			
			// Link the elements
			for (int i = 0; i < allelements.Count; i++) {
				foreach (ChainElement ce  in allelements[i]) {
					if (ce.Length + i < allelements.Count)
						ce.next = allelements[ce.Length + i];
				}
			}

			// prune back
			for (int i = allelements.Count - 1 ; i >= 0 ; i--) {
//				Console.WriteLine("Start end-of-chain detection at pos {0}", i);
				List<ChainElement> toberemoved = new List<ChainElement>();
				foreach (ChainElement ce  in allelements[i]) {
//					Console.WriteLine("Check if pattern \"{0}\" at pos {1,2} has no leafes", ce.matchtext, ce.pos);
					// When pointing to a chain that doesn't have any next, then this element also doesn't have a next
					if (ce.Length + i == allelements.Count) {
//						Console.WriteLine("Matches until end-of-line");
						ce.permutation = 1;
					}
					else if (ce.Length + i < allelements.Count && allelements[ce.Length + i].Count != 0) {
//						Console.WriteLine("Match as {0} successive matches", allelements[ce.Length + i].Count);
					}
					else if (ce.Length + i < allelements.Count && allelements[ce.Length + i].Count == 0) {
//						Console.WriteLine("No follow  : ({0}) {1} in {2} ", i, ce.matchtext, s.Substring(i));
						toberemoved.Add(ce);
					}
					else if (ce.Length + i > allelements.Count ) {
//						Console.WriteLine("This should not happen");
					}
				}

				foreach (ChainElement ce  in toberemoved)
					allelements[i].Remove(ce);
				

				foreach (ChainElement ce  in allelements[i]) {
					long sumperm = 0;
					if (ce.next.Count == 0) sumperm = 1;
					foreach (ChainElement innerce in ce.next)
						sumperm += innerce.permutation;
					ce.permutation *= sumperm;
			
				}
				
			}
			if (allelements[0].Count != 0) {
				long sumperm = 0;
				foreach (ChainElement innerce in allelements[0])
					sumperm += innerce.permutation;
				Console.WriteLine("Match {0,2} : {1}", ++matchcount, s);
				Console.WriteLine("Permutations = {0}", sumperm);
				totalsuper += sumperm;
			}
			else
				Console.WriteLine("No match: {0}", s);
		}
		Console.WriteLine("Total permutations: {0}", totalsuper);
	}
}