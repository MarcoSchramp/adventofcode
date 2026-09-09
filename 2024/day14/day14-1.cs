using System;
using System.Collections.Generic;
using System.Text.RegularExpressions;

class Robot {
	static Regex regex = new Regex("\\-{0,1}\\d+");
	public long p_x;
	public long p_y;
	long v_x;
	long v_y;

	public Robot(string s)
	{
		System.Text.RegularExpressions.MatchCollection xv = regex.Matches(s);
		p_x =  long.Parse(xv[0].Value);
		p_y =  long.Parse(xv[1].Value);
		v_x =  long.Parse(xv[2].Value);
		v_y =  long.Parse(xv[3].Value);

		// Make all v positive
		while (v_x < 0) v_x += M.width; // Modulo correction to get into positive range
		while (v_y < 0) v_y += M.height; //
	}
	
	public void step(long repeat) {
		p_x = (p_x + v_x * repeat) % M.width;
		p_y = (p_y + v_y * repeat) % M.height;
	}

	public bool inQuadrant(long min_x, long max_x, long min_y, long max_y)
		{ return min_x <= p_x && p_x < max_x && min_y <= p_y && p_y < max_y; }
}

public class M
{
	public static long width;
	public static long height;
	static long repeat;

	static void Print(List<Robot> robots)
	{
		int[,] map = new int[width,height];
		foreach (Robot r in robots)
			map[r.p_x, r.p_y]++;
		for (int y = 0; y < M.height; y++) {
			for(int x = 0 ; x < M.width; x++)
			{
				if (map[x,y] > 0)
					Console.Write("{0}", map[x,y]);	
				else
					Console.Write(" ");	
			}
			Console.WriteLine();
		}
			
	}
	public static void Main(string[] argv) 
	{
		width = long.Parse(argv[0]);
		height = long.Parse(argv[1]);
		repeat = long.Parse(argv[2]);
		List<Robot> robots = new List<Robot>();
		string s;
		while ((s = Console.ReadLine()) != null)
			robots.Add(new Robot(s));
	
		for (long i = 0;i < repeat; i++)
		{
			foreach (Robot r in robots)
			{
				r.step(1);
			}
			Console.WriteLine("Step {0}", i);
			int count = 0;
			foreach (Robot r in robots) if (r.inQuadrant(0        , 20 , 0,        20)) count++;
			if (count < 10) {
	
				Print (robots);
			}
		}

		long sep_x = width / 2; // rely on round down!
		long sep_y = height / 2; // rely on round down!
		int count1 = 0;
		int count2 = 0;
		int count3 = 0;
		int count4  = 0;
		foreach (Robot r in robots) if (r.inQuadrant(0        , sep_x , 0,        sep_y)) count1++;
		foreach (Robot r in robots) if (r.inQuadrant(sep_x + 1, width , 0,         sep_y)) count2++;
		foreach (Robot r in robots) if (r.inQuadrant(0        , sep_x , sep_y + 1, height)) count3++;
		foreach (Robot r in robots) if (r.inQuadrant(sep_x + 1, width , sep_y + 1, height)) count4++;
		Console.WriteLine("Safety Factor = {0}", count1 * count2 * count3 * count4);

			
	}
}