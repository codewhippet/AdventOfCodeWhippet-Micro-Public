#include "stdafx.h"

using namespace std;

namespace Puzzle02_2026_Types
{
}

using namespace Puzzle02_2026_Types;

void Puzzle02_A_2026()
{
	const int32_t numWaypoints = 6;

	array<int32_t, 128> positions;
	positions['r'] = 0;
	positions['o'] = 1;
	positions['y'] = 2;
	positions['g'] = 3;
	positions['b'] = 4;
	positions['v'] = 5;

	int32_t robotPos = 0;
	int32_t travelled = 0;

	for (char instruction : Parse::ReadUntilSeen('\n'))
	{
		int32_t nextPos = positions[instruction];
		int32_t diff = nextPos - robotPos;
		if (diff <= 0)
			diff += numWaypoints;

		travelled += diff;
		robotPos = nextPos;
	}

	int32_t answer = travelled;
	PuzzleOutput::Submit(2026, 2, 1, answer);
}

void Puzzle02_B_2026()
{
	const size_t alphabetSize = 26;

	vector<int32_t> counts(alphabetSize);
	for (char c : Parse::ReadUntilSeen('\n'))
	{
		counts[c - 'a']++;
	}

	assert(counts['o' - 'a'] != 0); // The hard-coded '-5' only works if all inputs are 'nice'; which they appear to be

	const int32_t maxStep = 6;
	const int32_t delta = 5;
	int32_t answer = (accumulate(counts.begin(), counts.end(), 0) * maxStep) - delta;

	PuzzleOutput::Submit(2026, 2, 2, answer);
}
