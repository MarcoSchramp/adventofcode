using System;
using System.Collections.Generic;

class Winning {
    public long w;
    public Winning() { w = 0;}
    public void Add(long a) { w += a; }
}
public class M {
	public static void Main() {
		string line = "";
        Dictionary<string, Winning> patternsTotal = new Dictionary<string, Winning>();
		while ((line = Console.ReadLine()) != null) {
            Dictionary<string, Winning> patterns = new Dictionary<string, Winning>();
            long[] pos= new long[4];
			long secret = long.Parse(line);
			for (int i = 0; i < 2000; i++)
            {
    			long next = nextSecret(secret);
                pos[0] = pos[1];
                pos[1] = pos[2];
                pos[2] = pos[3];
                pos[3] = next % 10 - secret % 10;
    			secret = next ; 
                if (i >= 4) {
                    string key = String.Format("{0},{1},{2},{3}", pos[0], pos[1], pos[2], pos[3]);
                    if (!patterns.ContainsKey(key)) {
                        patterns.Add(key,new Winning());
                        long winning = secret % 10;
                        patterns[key].Add(winning);
                    }
                }

            }

            foreach (string k in patterns.Keys) {
                if (!patternsTotal.ContainsKey(k)) {
                    patternsTotal.Add(k,new Winning());
                }
                patternsTotal[k].Add(patterns[k].w);
            }
		}
        long maxwinning = 0;
        foreach (string k in patternsTotal.Keys) {
            if (maxwinning < patternsTotal[k].w)
                maxwinning = patternsTotal[k].w;

        }
		Console.WriteLine("{0}", maxwinning);
	}

	public static long nextSecret(long previoussecret) {
		long secret1 = ((previoussecret * 64L) ^ previoussecret) % 16777216;
		long secret2 = ((secret1 / 32L) ^ secret1) % 16777216;
		long secret3 = ((secret2 * 2048L) ^ secret2) % 16777216;
		return secret3;
	}
}