#include "stdafx.h"
#include <math.h>

using namespace std;

namespace Puzzle08_2026_Types
{
	struct Puzzle
	{
		vector<char> Seed;
		int64_t Start;
		int64_t Length;
	};
}

using namespace Puzzle08_2026_Types;

static Puzzle ParsePuzzle()
{
	const size_t expectedMaxSeedLength = 32;

	Puzzle p;
	p.Seed.reserve(expectedMaxSeedLength);
	
	Parse::DiscardExpected("Seed: ");
	ranges::copy(Parse::ReadUntilSeen('\n'), back_inserter(p.Seed));

	p.Start = Parse::GetInt32();
	p.Length = Parse::GetInt32();

	return p;
}

static int64_t ReduceIndex(int64_t seedSize, int64_t index)
{
	while (index > seedSize)
	{
		int64_t n = index - seedSize;

		// Largest triangular number less than n
		double eightTnPlusOne = static_cast<double>(((n - 1) << 3) + 1);
		double sqrtEightTnPlusOne = sqrt(eightTnPlusOne);
		double twoI = sqrtEightTnPlusOne - 1.0;

		int64_t i = static_cast<int64_t>(twoI) >> 1;
		int64_t t = (i * (i + 1)) >> 1;

		int64_t macroBlock = i + 1;

		// Index within triangular block
		int64_t blockIndex = n - t;
		index = (macroBlock << 1) - blockIndex;
	}

	return index;
}

void Puzzle08_A_2026()
{
	Puzzle p = ParsePuzzle();

	const size_t requiredLength = p.Length + p.Start;
	vector<char> password = p.Seed;
	password.reserve(requiredLength);

	int64_t n = 1;
	while (password.size() < requiredLength)
	{
		int64_t offset = n - 1;
		for (int64_t i = offset + n - 1; i >= offset; i--)
		{
			password.push_back(password[i]);
		}
		n++;
	}

	string answer;
	answer.reserve(p.Length);
	for (int64_t i = p.Start - 1; i < p.Start - 1 + p.Length; i++)
	{
		answer += password[i];
	}

	PuzzleOutput::Submit(2026, 8, 1, answer.c_str());
}

void Puzzle08_B_2026()
{
	const int64_t passwordOffset = 100000000000000;

	Puzzle p = ParsePuzzle();
	p.Start += passwordOffset;

	int64_t passwordBegin = p.Start;
	int64_t passwordEnd = passwordBegin + p.Length;

	string answer;
	for (int64_t passwordIndex = passwordBegin; passwordIndex < passwordEnd; passwordIndex++)
	{
		int64_t seedIndex = ReduceIndex(p.Seed.size(), passwordIndex);
		answer += p.Seed[seedIndex - 1];
	}

	PuzzleOutput::Submit(2026, 8, 2, answer.c_str());
}
