using System.IO;
using System;
	enum States
	{
		Start,
		MFound,
		UFound,
		LFound,
		BraceOpenFound,
		Num1Found,
		CommaFound,
		Num2Found,
		DFound,
		OFound,
		NFound,
		AccentFound,
		TFound,
		BraceOpenDoFound,
		BraceOpenDontFound
	}

public class M {

	public static void Main() {
		string line;
		Parser p = new Parser();
		while ((line = Console.ReadLine()) != null)
		{
			Console.WriteLine(line);
			char[] characters = line.ToCharArray();
			foreach (char c in characters)
				p.nextChar(c);

		}
		Console.WriteLine("Total = {0}", p.total);
	}
}

public class Parser {
	States parserState = States.Start;
	int arg1;
	int arg2;
	bool doActive = true;
	public int total = 0;
	
	public void nextChar(char c) {
		switch (parserState) {
			case States.Start:		nextCharStart(c); break;
			case States.MFound:		nextCharMFound(c); break;
			case States.UFound:		nextCharUFound(c); break;
			case States.LFound:		nextCharLFound(c); break;
			case States.BraceOpenFound:	nextCharBraceOpenFound(c); break;
			case States.Num1Found:		nextCharNum1Found(c); break;
			case States.DFound:		nextCharDFound(c); break;
			case States.OFound:		nextCharOFound(c); break;
			case States.BraceOpenDoFound:	nextCharBraceOpenDoFound(c); break;
			case States.NFound:		nextCharNFound(c); break;
			case States.AccentFound:	nextCharAccentFound(c); break;
			case States.TFound:		nextCharTFound(c); break;
			case States.BraceOpenDontFound:	nextCharBraceOpenDontFound(c); break;
		}
	}
	public void nextCharStart(char c) {
		arg1 = 0;
		arg2 = 0;
		if (c == 'm') parserState = States.MFound;
		else if (c == 'd') parserState = States.DFound;
		else {} // Do nothing
	}
	public void nextCharMFound(char c) {
		if (c == 'u') parserState = States.UFound;
		else parserState = States.Start;
	}
	public void nextCharUFound(char c) {
		if (c == 'l') parserState = States.LFound;
		else parserState = States.Start;
	}
	public void nextCharLFound(char c) {
		if (c == '(') parserState = States.BraceOpenFound;
		else parserState = States.Start;
	}
	public void nextCharBraceOpenFound(char c) {
		if (Char.IsNumber(c)) {
			int n = int.Parse( new string(c,1));
			arg1 = arg1 * 10 + n;
			if (arg1 >= 1000)
				parserState = States.Start;

		}
		else if (c == ',')
			parserState = States.Num1Found;

		else parserState = States.Start;
	}
	public void nextCharNum1Found(char c) {
		if (Char.IsNumber(c)) {
			int n = int.Parse( new string(c,1));
			arg2 = arg2 * 10 + n;
			if (arg2 >= 1000)
				parserState = States.Start;

		}
		else if (c == ')')
		{	
			if (doActive) {
				Console.WriteLine("mul({0},{1})={2}", arg1, arg2, arg1 * arg2);
				total += arg1 * arg2;
			}
			else {
				Console.WriteLine("mul({0},{1})=ignored", arg1, arg2, arg1 * arg2);
			}
			parserState = States.Start;
		}

		else parserState = States.Start;
	}
	public void nextCharDFound(char c) {
		if (c == 'o') parserState = States.OFound;
		else parserState = States.Start;
	}
	public void nextCharOFound(char c) {
		if (c == '(') parserState = States.BraceOpenDoFound;
		else if (c == 'n') parserState = States.NFound;
		else parserState = States.Start;
	}
	public void nextCharBraceOpenDoFound(char c) {
		if (c == ')')  {
			Console.WriteLine("do()");
			doActive = true;
		}
		else {
			Console.WriteLine("NOT do()");
		}
		parserState = States.Start;
	}
	public void nextCharNFound(char c) {
		if (c == '\'')  parserState = States.AccentFound;
		else parserState = States.Start;
	}
	public void nextCharAccentFound(char c) {
		if (c == 't')  parserState = States.TFound;
		else parserState = States.Start;
	}
	public void nextCharTFound(char c) {
		if (c == '(')  parserState = States.BraceOpenDontFound;
		else parserState = States.Start;
	}
	public void nextCharBraceOpenDontFound(char c) {
		if (c == ')') {
			Console.WriteLine("don't()");
			doActive = false;
		}
		parserState = States.Start;
	}
}

