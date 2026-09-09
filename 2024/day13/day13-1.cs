using System;
using System.IO;
using System.Collections.Generic;
using System.Text.RegularExpressions; // Just because I'm lazy to build a parser.

class WinningMove {
	public int AMove;
	public int BMove;
	public WinningMove(int AMove, int BMove) { this.AMove = AMove; this.BMove = BMove; }
	public int Cost() { return 3 * AMove + BMove; }
	public bool TooLong() { return AMove > 100 || BMove > 100 ; }
}

class Machine {
	static Regex exp = new Regex("\\d+");
	int AMoveX;
	int AMoveY;

	int BMoveX;
	int BMoveY;

	int PrizeX;
	int PrizeY;

	Machine(int AMoveX, int AMoveY, int BMoveX, int BMoveY, int PrizeX, int PrizeY) {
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
		xy  =  Machine.exp.Matches(line1); int AMoveX = int.Parse(xy[0].Value); int AMoveY = int.Parse(xy[1].Value);
		xy  =  Machine.exp.Matches(line2); int BMoveX = int.Parse(xy[0].Value); int BMoveY = int.Parse(xy[1].Value);
		xy  =  Machine.exp.Matches(line3); int PrizeX = int.Parse(xy[0].Value); int PrizeY = int.Parse(xy[1].Value);

		return new Machine(AMoveX, AMoveY, BMoveX, BMoveY, PrizeX, PrizeY) ;
	
	}
	public List<WinningMove> findMoves() {
		List<WinningMove> winningMoves =  new List<WinningMove>();
		for (int APosX = 0, APosY = 0; APosX <= PrizeX && APosY<= PrizeY; APosX+= AMoveX, APosY += AMoveY)
		{
			// We know we're here

			// No move possible to get to exact spot
			int BMove_remainX = (PrizeX - APosX) % BMoveX; 
			int BMove_remainY = (PrizeY - APosY) % BMoveY;
			if (BMove_remainX != 0 || BMove_remainY != 0)
				continue;

			int BStepX = (PrizeX - APosX) / BMoveX;
			int BStepY = (PrizeY - APosY) / BMoveY;
			if (BStepX != BStepY)
				continue;

			int AStepX = APosX / AMoveX;
			// No need to calculate AStepY, must be identical to AStepX anyway due to algorithm

			if (AStepX  <= 100 && BStepX <= 100)
				winningMoves.Add(new WinningMove(AStepX , BStepX));
		}
		return winningMoves;
	}
}
public class M {
	
	public static void Main() {
		Machine m;
		int total = 0;
		WinningMove bestMove = null;
		while ((m = Machine.Factory(Console.In)) != null) {
			List<WinningMove> winningMoves = m.findMoves();

			// No moves --> next
			if (winningMoves.Count==0) {
				continue;
			}

			Console.WriteLine("Machine");
			bestMove = winningMoves[0];
			foreach (WinningMove wm in winningMoves) {
				
				Console.WriteLine("BetterCost {0} < {1}", wm.Cost(), bestMove.Cost());
				if (wm.Cost() < bestMove.Cost()) {
					bestMove = wm;
				}
			}
			total += bestMove.Cost();
		}
		Console.WriteLine ("Total cost: {0}",total);
	}
}