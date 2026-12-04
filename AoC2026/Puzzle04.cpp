#include "stdafx.h"

using namespace std;

static string dummy =
R"()";

namespace Puzzle04_2026_Types
{
}

using namespace Puzzle04_2026_Types;

static bool CanBeDoneInN(const string& known, size_t repeatLen)
{
	string instructions(repeatLen, '?');

	for (size_t i = 0; i < known.size(); i++)
	{
		char newColour = known[i];
		if (newColour == '?')
			continue;

		char existingColour = instructions[i % repeatLen];
		if (existingColour == '?')
		{
			instructions[i % repeatLen] = newColour;
			continue;
		}

		if (newColour != existingColour)
			return false;
	}

	return true;
}

static void Puzzle04_A(const string& filename)
{
	(void)filename;
	ifstream input(filename);
	//istringstream input(dummy);

	size_t answer = 0;
	for (const string& line : ReadAllLines(input))
	{
		size_t oldAnswer = answer;
		for (size_t i = 1; i <= line.size(); i++)
		{
			if (CanBeDoneInN(line, i))
			{
				answer += i;
				break;
			}
		}
		assert(answer != oldAnswer);
	}

	printf("[2026] Puzzle04_A: %" PRId64 "\n", answer);
}

static void Puzzle04_B(const string& filename)
{
	(void)filename;
	ifstream input(filename);
	//istringstream input(dummy);

	string reallyLongBarcode;
	for (const string& line : ReadAllLines(input))
	{
		reallyLongBarcode += line;
	}

	size_t answer = 0;
	for (size_t i = 1; i <= reallyLongBarcode.size(); i++)
	{
		if (CanBeDoneInN(reallyLongBarcode, i))
		{
			answer = i;
			break;
		}
	}

	printf("[2026] Puzzle04_B: %" PRId64 "\n", answer);
}

void Puzzle04_A_2026()
{
	Puzzle04_A(R"(.\AoCInput\2026\Puzzle04.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 4, 1, answer);
}

void Puzzle04_B_2026()
{
	Puzzle04_B(R"(.\AoCInput\2026\Puzzle04.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 4, 2, answer);
}
