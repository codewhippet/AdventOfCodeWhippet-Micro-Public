#include "stdafx.h"

using namespace std;

namespace Puzzle17_2022_Types
{
	enum : int32_t
	{
		RockLibrarySize = 5
	};

	struct Rock
	{
		array<uint8_t, 4> Shape = {}; // Shape[0] is bottom, Shape[3] is top. Shape data is bottom aligned
		int32_t MaxOffset = 0;

		int32_t CurrentOffset = 0;
	};

	struct Puzzle
	{
		array<Rock, RockLibrarySize> RockLibrary;

		vector<char> WindPattern;
		int32_t WindIndex = 0;

		vector<uint8_t> SettledRocks;
		int32_t MaxHeight = 0;
	};
}

using namespace Puzzle17_2022_Types;

static vector<char> ReadWindPattern()
{
	const size_t expectedMaxWindLength = 11 * 1000;
	vector<char> pattern;
	pattern.reserve(expectedMaxWindLength);

	for (char c : Parse::ReadUntilSeen('\n'))
	{
		pattern.push_back(c);
	}

	return pattern;
}

static void CreateRockLibrary(Puzzle* p)
{
	p->RockLibrary[0] = { { 0b00111100, 0b00000000, 0b00000000, 0b00000000 }, 3, 2 };
	p->RockLibrary[1] = { { 0b00010000, 0b00111000, 0b00010000, 0b00000000 }, 4, 2 };
	p->RockLibrary[2] = { { 0b00111000, 0b00001000, 0b00001000, 0b00000000 }, 4, 2 };
	p->RockLibrary[3] = { { 0b00100000, 0b00100000, 0b00100000, 0b00100000 }, 6, 2 };
	p->RockLibrary[4] = { { 0b00110000, 0b00110000, 0b00000000, 0b00000000 }, 5, 2 };
}

static Rock Spawn(const Puzzle& p, int32_t rockIndex)
{
	return p.RockLibrary[rockIndex % RockLibrarySize];
}

static Rock MoveWithWind(const Rock& oldRock, char wind)
{
	Rock newRock = oldRock;

	if (wind == '>')
	{
		if (newRock.CurrentOffset < newRock.MaxOffset)
		{
			ranges::for_each(newRock.Shape, [](uint8_t& s) { s >>= 1; });
			newRock.CurrentOffset++;
		}
	}
	else if (wind == '<')
	{
		if (newRock.CurrentOffset > 0)
		{
			ranges::for_each(newRock.Shape, [](uint8_t& s) { s <<= 1; });
			newRock.CurrentOffset--;
		}
	}
	else
	{
		assert(false);
	}

	return newRock;
}

static bool CollidesWithSettledRocks(const Rock& rock, int32_t rockBottom, const Puzzle& puzzle)
{
	for (size_t i = 0; i < rock.Shape.size(); i++)
	{
		if (puzzle.SettledRocks[rockBottom + i] & rock.Shape[i])
		{
			return true;
		}
	}

	return false;
}

static void DropRock(int32_t rockIndex, Puzzle* puzzle)
{
	Rock movingRock = Spawn(*puzzle, rockIndex);
	int32_t rockBottom = puzzle->MaxHeight + 3;

	while (true)
	{
		assert(rockBottom >= 0);

		char windThisFrame = puzzle->WindPattern[puzzle->WindIndex++];
		if (puzzle->WindIndex == puzzle->WindPattern.size())
			puzzle->WindIndex = 0;

		Rock rockAfterWind = MoveWithWind(movingRock, windThisFrame);
		if (CollidesWithSettledRocks(rockAfterWind, rockBottom, *puzzle))
		{
			// Rock doesn't move if we hit another rock
			rockAfterWind = movingRock;
		}

		if ((rockBottom == 0) || CollidesWithSettledRocks(rockAfterWind, rockBottom - 1, *puzzle))
		{
			// Rock finishes moving if we hit another rock or the floor
			for (size_t i = 0; i < rockAfterWind.Shape.size(); i++)
			{
				puzzle->SettledRocks[rockBottom + i] |= rockAfterWind.Shape[i];
			}

			while (puzzle->SettledRocks[puzzle->MaxHeight])
				puzzle->MaxHeight++;

			return;
		}

		movingRock = rockAfterWind;
		rockBottom--;
	}
}

void Puzzle17_A_2022()
{
	const size_t cavernDepth = 16 * 1024;

	Puzzle puzzle;
	CreateRockLibrary(&puzzle);
	puzzle.WindPattern = ReadWindPattern();
	puzzle.SettledRocks.resize(cavernDepth);

	for (int32_t rockIndex = 0; rockIndex < 2022; rockIndex++)
	{
		DropRock(rockIndex, &puzzle);
	}

	int32_t answer = puzzle.MaxHeight;

	PuzzleOutput::Submit(2022, 17, 1, answer);
}

void Puzzle17_B_2022()
{
	const size_t cavernDepth = 16 * 1024;

	Puzzle findLoopPuzzle;
	CreateRockLibrary(&findLoopPuzzle);
	findLoopPuzzle.WindPattern = ReadWindPattern();
	findLoopPuzzle.SettledRocks.resize(cavernDepth);

	vector<int32_t> tallRockLandsOnTop;
	tallRockLandsOnTop.reserve(findLoopPuzzle.SettledRocks.size());
	{
		for (int32_t rockIndex = 0; rockIndex < 5000; rockIndex++)
		{
			int32_t oldMax = findLoopPuzzle.MaxHeight;
			DropRock(rockIndex, &findLoopPuzzle);

			// Record the times we get the biggest possible increments
			if ((findLoopPuzzle.MaxHeight - oldMax) == 4)
			{
				tallRockLandsOnTop.push_back(rockIndex);
			}
		}
	}

	vector<int32_t> rockIndexDiffs;
	rockIndexDiffs.reserve(tallRockLandsOnTop.size());
	ranges::copy(tallRockLandsOnTop | views::slide(2) | views::transform([](const auto& s) { return s.back() - s.front(); }), back_inserter(rockIndexDiffs));
	ranges::reverse(rockIndexDiffs);

	// Look for a repeat length
	int32_t repeatLength = 0;
	for (int32_t i = 10; i < static_cast<int32_t>(rockIndexDiffs.size()) / 2; i++)
	{
		bool repeatFound = ranges::equal(
			rockIndexDiffs | views::take(i),
			rockIndexDiffs | views::drop(i) | views::take(i));
		if (repeatFound)
		{
			auto firstHalf = rockIndexDiffs | views::take(i);
			repeatLength = accumulate(firstHalf.begin(), firstHalf.end(), 0);
			break;
		}
	}
	assert(repeatLength > 0);

	// Resimulate to get the height increment per repeat and a starting height offset
	Puzzle simulatePuzzle;
	CreateRockLibrary(&simulatePuzzle);
	simulatePuzzle.WindPattern = findLoopPuzzle.WindPattern;
	simulatePuzzle.SettledRocks.resize(cavernDepth);

	// Repeat a few times to let it settle
	int64_t idealCycles = 1000000000000 - (repeatLength * 3);
	int64_t sectionRepeats = idealCycles / repeatLength;
	int64_t simulationCycles = 1000000000000 - (repeatLength * sectionRepeats);

	vector<int32_t> heights;
	for (int32_t rockIndex = 0; rockIndex < simulationCycles; rockIndex++)
	{
		DropRock(rockIndex, &simulatePuzzle);
		if ((rockIndex % repeatLength) == 0)
		{
			heights.push_back(simulatePuzzle.MaxHeight);
		}
	}

	auto heightDiffs = heights | views::slide(2) | views::transform([](const auto& s) { return s.back() - s.front(); });
	int64_t answer = simulatePuzzle.MaxHeight + (sectionRepeats * heightDiffs.back());

	PuzzleOutput::Submit(2022, 17, 2, answer);
}
