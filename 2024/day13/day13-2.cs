using System;
using System.IO;
using System.Collections.Generic;
using System.Text.RegularExpressions; // Just because I'm lazy to build a parser.

/**
A bit of math, which shows there is one solution only, except when:
	- the cross-product of A and B is zero (A & B are in the same direction) (there are infinite fractional solutions, possibly multiple integer solutions)

Assume vector to represent the movement of the claw: Only MoveA and MoveB are unknowns, the others are known
MoveA * AMoveX + MoveB * BMoveX = PrizeX
MoveA * AMoveY + MoveB * BMoveY = PrizeY

--> Take the lower and express MoveB in a term of MoveA

MoveB * BMoveY = PrizeY - MoveA * AMoveY 
MoveB = (PrizeY - MoveA * AMoveY ) / BMoveY 

--> Fill this result in the upper:
MoveA * AMoveX + (PrizeY - MoveA * AMoveY ) / BMoveY * BMoveX = PrizeX

--> Now start extracting MoveX from the expression
MoveA * AMoveX + BMoveX / BMoveY * (PrizeY - MoveA * AMoveY ) = PrizeX --> Devisor BMoveY
BMoveY * MoveA * AMoveX + BMoveX * (PrizeY - MoveA * AMoveY ) = BMoveY * PrizeX --> remove braces
BMoveY * MoveA * AMoveX + BMoveX * PrizeY - BMoveX * MoveA * AMoveY  = BMoveY * PrizeX --> Aggregate MoveA
MoveA * (BMoveY *  AMoveX - BMoveX * AMoveY) + BMoveX * PrizeY   = BMoveY * PrizeX --> Move BMoveX * PrizeY to other side
MoveA * (BMoveY *  AMoveX - BMoveX * AMoveY) = BMoveY * PrizeX - BMoveX * PrizeY --> Extract MoveA
MoveA =  (BMoveY * PrizeX - BMoveX * PrizeY) / (BMoveY *  AMoveX - BMoveX * AMoveY) --> Note that MoveA must be integer, so when calculating the remainder, this must be zero

Also note the cross product BMoveY *  AMoveX - BMoveX * AMoveY --> When this goes to zero, MoveA cannot be determined (infinite solutions!)

**/


class WinningMove {
	public long AMove;
	public long BMove;
	public WinningMove(long AMove, long BMove) { this.AMove = AMove; this.BMove = BMove; }
	public long Cost() { return 3 * AMove + BMove; }
}

class Machine {
	// To simplify the parser
	static Regex exp = new Regex("\\d+");

	// Direction of claw for button A
	long AMoveX;
	long AMoveY;

	// Direction of claw for button B
	long BMoveX;
	long BMoveY;

	// Direction of claw for button B
	long PrizeX;
	long PrizeY;

	Machine(long AMoveX, long AMoveY, long BMoveX, long BMoveY, long PrizeX, long PrizeY) {
		this.AMoveX = AMoveX;
		this.AMoveY = AMoveY;
		this.BMoveX = BMoveX;
		this.BMoveY = BMoveY;
		this.PrizeX = PrizeX;
		this.PrizeY = PrizeY;
	}


	public static Machine Factory(TextReader reader) {
		string line1 = reader.ReadLine();
			if (line1 == null) return null; // End of stream
		string line2 = reader.ReadLine();
		string line3 = reader.ReadLine();
		string line4 = reader.ReadLine();
		System.Text.RegularExpressions.MatchCollection xy;
		xy  =  Machine.exp.Matches(line1); long AMoveX = long.Parse(xy[0].Value); long AMoveY = long.Parse(xy[1].Value);
		xy  =  Machine.exp.Matches(line2); long BMoveX = long.Parse(xy[0].Value); long BMoveY = long.Parse(xy[1].Value);
		xy  =  Machine.exp.Matches(line3); long PrizeX = long.Parse(xy[0].Value); long PrizeY = long.Parse(xy[1].Value);

		return new Machine(AMoveX, AMoveY, BMoveX, BMoveY, PrizeX + 10000000000000L, PrizeY + 10000000000000L) ;
	
	}
	public WinningMove findMoves() {
		// See math above!

		// If this devisor has a remainder of zero, then there is no solution (see math above)
		if ((BMoveY * PrizeX - BMoveX * PrizeY) % (BMoveY * AMoveX  - BMoveX * AMoveY) != 0)
			return null;

		// Calculate the number of moves of A, because the remainer is zero, we can use integer math!
		long MoveA = (BMoveY * PrizeX - BMoveX * PrizeY) / (BMoveY * AMoveX  - BMoveX * AMoveY);

		Console.WriteLine("MoveA = {0}", MoveA);

		// Then the number of moves of B becomes obvious
		long MoveB = (PrizeX - MoveA * AMoveX) / BMoveX;

		Console.WriteLine("Target ({0},{1}) reached at {2}, {3}", PrizeX, PrizeY, MoveA * AMoveX + MoveB * BMoveX, MoveA * AMoveY + MoveB * BMoveY);
		return new WinningMove(MoveA, MoveB);

	}
}
public class M {
	
	public static void Main() {
		Machine m;
		long total = 0;
		while ((m = Machine.Factory(Console.In)) != null) {
			WinningMove winningMove = m.findMoves();

			if (winningMove != null) {
				total += winningMove.Cost();
			}

		}
		Console.WriteLine ("Total cost: {0}",total);
	}
}