using System;
using System.Text;
using System.Collections.Generic;

public class Pos {
	public int x;
	public int y;
	public Pos(int x, int y) { this.x = x; this.y = y; }
}

public abstract class KeyPad {
	//Uses a specific path only and doesn't consider alternatives
	string getSingleMove(Pos from, Pos to) {
		if (from.x < to.x) {
			Pos newPos = new Pos(from.x+1, from.y);
			if (isValidPos(newPos))
				return ">" + getSingleMove(newPos, to);
		}
		if (from.x > to.x) {
			Pos newPos = new Pos(from.x-1, from.y);
			if (isValidPos(newPos))
				return "<" + getSingleMove(newPos, to);
		}
		if (from.y < to.y) {
			Pos newPos = new Pos(from.x, from.y+1);
			if (isValidPos(newPos))
				return "V" + getSingleMove(newPos, to);
		}
		if (from.y > to.y) {
			Pos newPos = new Pos(from.x, from.y-1);
			if (isValidPos(newPos))
				return "^" + getSingleMove(newPos, to);
		}
		return "A";
	}

	public string getSingleMove(string from, string to) {
		Pos frompos = getPos(from);
		Pos topos = getPos(to);
		return getSingleMove(frompos, topos);
	}

	public string getSingleMoveSeries(string series) {
		string singlemoveseries = "";
		for (int i = 0; i < series.Length - 1; i++) {

			Pos frompos = getPos(series.Substring(i, 1));
			Pos topos = getPos(series.Substring(i+1,1));
			singlemoveseries = singlemoveseries + getSingleMove(frompos, topos);
		}
		return singlemoveseries;
	}

	//Returns all possible paths to get from to to.
	List<string> getMoves(Pos from, Pos to) {
		List<string> moves = new List<string>();
		if (from.x == to.x && from.y == to.y) 
			moves.Add("A");
		if (from.x < to.x) {
			Pos newPos = new Pos(from.x+1, from.y);
			if (isValidPos(newPos))
				foreach (string action in getMoves(newPos, to))
					moves.Add(">" + action);
		}
		if (from.x > to.x) {
			Pos newPos = new Pos(from.x-1, from.y);
			if (isValidPos(newPos))
				foreach (string action in getMoves(newPos, to))
				moves.Add("<" + action);
		}
		if (from.y < to.y) {
			Pos newPos = new Pos(from.x, from.y+1);
			if (isValidPos(newPos))
				foreach (string action in getMoves(newPos, to))
					moves.Add("V" + action);
		}
		if (from.y > to.y) {
			Pos newPos = new Pos(from.x, from.y-1);
			if (isValidPos(newPos))
				foreach (string action in getMoves(newPos, to))
				moves.Add("^" + action);
		}
		return moves;
	}


	public List<string> getMoves(string from, string to) {
		Pos frompos = getPos(from);
		Pos topos = getPos(to);
		return getMoves(frompos, topos);
	}

	abstract public Pos getPos (string key);
	abstract public bool isValidPos(Pos p);
}

public class NumPad : KeyPad {
	// Design the keyboard layout of numeric keyboard
	override public Pos getPos (string key) {
		switch (key) {
			case "A": return new Pos(2,3);
			case "0": return new Pos(1,3);
			case "1": return new Pos(0,2);
			case "2": return new Pos(1,2);
			case "3": return new Pos(2,2);
			case "4": return new Pos(0,1);
			case "5": return new Pos(1,1);
			case "6": return new Pos(2,1);
			case "7": return new Pos(0,0);
			case "8": return new Pos(1,0);
			case "9": return new Pos(2,0);
		}
		throw new Exception(string.Format("Illegal Key {0} in NumPad", key));
	}


	override public bool isValidPos(Pos p)
	{
		if (p.x < 0) return false;
		if (p.y < 0) return false;
		if (p.x > 2) return false;
		if (p.y > 3) return false;
		if (p.x == 0 && p.y == 3) return false;
		return true;
	}
 
}

/* ArrowMatrix

             to
    from       A              ^            <            V          >
	A          A              <A           V<<A/<V<A    <VA/V<A    VA
	^          >A             A            V<A          VA         V>A / >VA
	<          >>^A / >^>A    >^A          A            >A         >>A
	V          >^A  / ^>A     ^A           <A           A          >A
	>          ^A             <^A / ^<A    <<A          <A         A

*/
class StateVector {
	static StateVector() {
		arrowmatrix = new Dictionary<string,string[]>();

		//    from/to    A              ^            <            V          >
		//    A          A              <A           V<<A/<V<A    <VA/V<A    VA
		arrowmatrix.Add("AA", new string [] { "AA"} );
		arrowmatrix.Add("A^", new string [] { "A<", "<A"} );
		arrowmatrix.Add("A<", new string [] { "AV", "V<", "<<", "<A"} );
		arrowmatrix.Add("AV", new string [] { "AV", "V<", "<A"} );
		arrowmatrix.Add("A>", new string [] { "AV", "VA"} );

		//    from/to    A              ^            <            V          >
		//    ^          >A             A            V<A          VA         V>A / >VA
		arrowmatrix.Add("^A", new string [] { "A>", ">A"} );
		arrowmatrix.Add("^^", new string [] { "AA"} );
		arrowmatrix.Add("^<", new string [] { "AV", "V<", "<A"} );
		arrowmatrix.Add("^V", new string [] { "AV", "VA"} );
		arrowmatrix.Add("^>", new string [] { "AV", "V>", ">A"} );

		//    from/to    A              ^            <            V          >
		//    <          >>^A / >^>A    >^A          A            >A         >>A
		arrowmatrix.Add("<A", new string [] { "A>", ">>", ">^", "^A"} );
		arrowmatrix.Add("<^", new string [] { "A>", ">^", "^A" } );
		arrowmatrix.Add("<<", new string [] { "AA"} );
		arrowmatrix.Add("<V", new string [] { "A>", ">A"} );
		arrowmatrix.Add("<>", new string [] { "A>", ">>", ">A"} );

		//    from/to    A              ^            <            V          >
		//    V          >^A  / ^>A     ^A           <A           A          >A
		arrowmatrix.Add("VA", new string [] { "A>", ">^", "^A"} );
		arrowmatrix.Add("V^", new string [] { "A^", "^A" } );
		arrowmatrix.Add("V<", new string [] { "A<", "<A"} );
		arrowmatrix.Add("VV", new string [] { "AA" } );
		arrowmatrix.Add("V>", new string [] { "A>", ">A"} );

		//    from/to    A              ^            <            V          >
		//    >          ^A             <^A / ^<A    <<A          <A         A
		arrowmatrix.Add(">A", new string [] { "A^", "^A"} );
		arrowmatrix.Add(">^", new string [] { "A<", "<^", "^A" } );
		arrowmatrix.Add("><", new string [] { "A<", "<<", "<A"} );
		arrowmatrix.Add(">V", new string [] { "A<", "<A" } );
		arrowmatrix.Add(">>", new string [] { "AA" } );

	}
	public StateVector() {

	}

	static Dictionary<string,string[]> arrowmatrix;
	Dictionary<string,long> statevector = new Dictionary<string,long>();

	public void addStroke(string fromto, long count) {
			if (!statevector.ContainsKey(fromto)) statevector.Add(fromto, 0);
			statevector[fromto] = statevector[fromto] + count;
	}
	public void buildVector(string strokes) {
			for(int i = 0; i < strokes.Length  - 1; i++) {
					addStroke(strokes.Substring(i,2),1);
		}
	}

	public StateVector getNextStateVector() {
			StateVector newvector = new StateVector();
			foreach (string key in statevector.Keys) {
				string[] expanded = null;	
				try {
					expanded = arrowmatrix[key];	
				} catch (Exception e) {
					Console.WriteLine("Cannot find key [\"{0}\"] in arrowmatrix", key);
					throw;
				}
				long count = statevector[key];
				foreach(string e in expanded) {
					newvector.addStroke(e, count);
					Console.WriteLine("Expanding key {0}[{1}] --> {2}[{3}]",key, count, e, count);
				}
			}
			return newvector;
	}

	public long getCount() {
		long count = 0;
		foreach (long value in statevector.Values) count += value;
		return count;
	}

	public override string ToString() {
		StringBuilder sb = new StringBuilder();
		bool first = true;
		foreach (string key in statevector.Keys) {
			if (!first) sb.Append(",");
			sb.AppendFormat("[{0}]={1}", key, statevector[key]);
			first = false;
		}
		return sb.ToString();
	}

}

public class ArrowPad : KeyPad {
	// Design the keyboard layout of arrow keyboard
	override public Pos getPos (string key) {
		switch (key) {
			case "^": return new Pos(1,0);
			case "A": return new Pos(2,0);
			case "<": return new Pos(0,1);
			case "V": return new Pos(1,1);
			case ">": return new Pos(2,1);
		}
		throw new Exception(string.Format("Illegal Key {0} in ArrowPad", key));
	}


	override public bool isValidPos(Pos p)
	{
		if (p.x < 0) return false;
		if (p.y < 0) return false;
		if (p.x > 2) return false;
		if (p.y > 1) return false;
		if (p.x == 0 && p.y == 0) return false;
		return true;
	}
 
}


public class M {

	// S is a complete sequence of keystrokes on a keypad
	static List<string> getStrokes(string s, KeyPad keypad) {

		// This will contain the list of alternative paths that can be followed to enter the code.
		List<string> strokes = new List<string>();
		strokes.Add("");
		// The hand hovers over A initially.
		string currentpos = "A";
		for (int i = 0; i < s.Length; i++) 
		{
			// Determine the next to to be hit on the keyboard
			string nextkey = s.Substring(i, 1);

			// Get the moves to get from one key to the next
			List<string> moves = keypad.getMoves(currentpos, nextkey);

			Console.WriteLine("getMoves {0} to {1} returns {2} items", currentpos, nextkey, moves.Count);
			// The alternative paths is the combination of each earlier path with all next possible paths.
			List<string> newstrokes = new List<string>();
			foreach (string initial in strokes)
				foreach(string appended in moves)
					newstrokes.Add(initial + appended);
			strokes = newstrokes;

			// The arm is now hovering on a new position.
			currentpos =  s.Substring(i, 1);
		};

		// Return the strokes
		return strokes;
	}

	static public void Main() {
		string s;
		long totalcount = 0;
		while ((s = Console.ReadLine()) != null)
		{
			// Dit zijn de basisbewegingen
			long bestcount = long.MaxValue;
			NumPad pad = new NumPad();

			// Get the first set of possible movements, based on the numeric keyboard and the password provided
			List<string> commands = getStrokes(s, pad);

			Console.WriteLine("code= {1}, command={0}", commands.Count, s);
			foreach (string command in commands) {
				string movementstring = "A" + command;
				Console.WriteLine("command={0}", movementstring);
				StateVector sv = new StateVector();
				sv.buildVector(movementstring);
				Console.WriteLine("sv={0}", sv);
				// Aantal iteraties
				for (int i = 0; i < 24; i++) {
					//string singlemoveseries = arrowpad.getSingleMoveSeries(movementstring);
					sv = sv.getNextStateVector();
					Console.WriteLine("Step {1}: sv={0}", sv, i+1);
				}
				long count = sv.getCount();
				if (count < bestcount)
					bestcount = count;
			}

			int pos = 0;
			while (char.IsDigit(s[pos]))
				pos++;
			int code = int.Parse(s.Substring(0, pos));
			totalcount += code * bestcount /* multiplication needed here */ ;
		}
		Console.WriteLine("Total: {0}", totalcount );
	}
}