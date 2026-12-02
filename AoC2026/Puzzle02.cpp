#include "stdafx.h"

using namespace std;

namespace Puzzle02_2026_Types
{
}

using namespace Puzzle02_2026_Types;

void Puzzle02_A_2026()
{
	const size_t maxExpectedInstructions = 1024 + 512;

	vector<char> instructions;
	instructions.reserve(maxExpectedInstructions);
	for (char c : Parse::ReadUntilSeen('\n'))
	{
		instructions.push_back(c);
	}

	const string waypoints = "roygbv";

	int32_t robotPos = 0;
	for (char instruction : instructions)
	{
		robotPos++; // Can't travel a distance of 0

		while (waypoints[robotPos % waypoints.size()] != instruction)
		{
			robotPos++;
		}
	}

	int32_t answer = robotPos;
	PuzzleOutput::Submit(2026, 2, 1, answer);
}

void Puzzle02_B_2026()
{
	const size_t alphabetSize = 128;
	const size_t maxExpectedInstructions = 1024 + 512;

	vector<int32_t> counts(alphabetSize);
	for (char c : Parse::ReadUntilSeen('\n'))
	{
		counts[c]++;
	}

	vector<char> instructions;
	instructions.reserve(maxExpectedInstructions);

	const string waypointOrdering = "rvbgyo";
	for (char instruction : waypointOrdering)
	{
		for (int32_t i = 0; i < counts[instruction]; i++)
		{
			instructions.push_back(instruction);
		}
	}

	const string waypoints = "roygbv";

	int32_t robotPos = 0;
	for (char instruction : instructions)
	{
		robotPos++; // Can't travel a distance of 0

		while (waypoints[robotPos % waypoints.size()] != instruction)
		{
			robotPos++;
		}
	}

	int32_t answer = robotPos;
	PuzzleOutput::Submit(2026, 2, 2, answer);
}
