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
		Num2Found
	}
	enum token {
		M,
		U,
		L,
		BraceOpen,
		num,
		Comma,
		BraceClose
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
	public int total = 0;
	
	public void nextChar(char c) {
		switch (parserState) {
			case States.Start:		nextCharStart(c); break;
			case States.MFound:		nextCharMFound(c); break;
			case States.UFound:		nextCharUFound(c); break;
			case States.LFound:		nextCharLFound(c); break;
			case States.BraceOpenFound:	nextCharBraceOpenFound(c); break;
			case States.Num1Found:		nextCharNum1Found(c); break;

		}
	}
	public void nextCharStart(char c) {
		arg1 = 0;
		arg2 = 0;
		if (c == 'm') parserState = States.MFound;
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
			Console.WriteLine("mul({0},{1})={2}", arg1, arg2, arg1 * arg2);
			total += arg1 * arg2;
			parserState = States.Start;
		}

		else parserState = States.Start;
	}
	
}

