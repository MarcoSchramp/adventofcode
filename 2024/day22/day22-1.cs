using System;
using System.Collections.Generic;

public class M {
	public static void Main() {
		long sumsecret = 0;
		string line = "";
		while ((line = Console.ReadLine()) != null) {
			long secret = long.Parse(line);
			for (int i = 0; i < 2000; i++)
				secret = nextSecret(secret);
			sumsecret += secret;

		}
		Console.WriteLine("{0}", sumsecret);
	}

	public static long nextSecret(long previoussecret) {
		long secret1 = ((previoussecret * 64L) ^ previoussecret) % 16777216;
		long secret2 = ((secret1 / 32L) ^ secret1) % 16777216;
		long secret3 = ((secret2 * 2048L) ^ secret2) % 16777216;
		return secret3;
	}
}