#include "stdafx.h"

using namespace std;

static string dummy =
R"()";

namespace Puzzle03_2026_Types
{
}

using namespace Puzzle03_2026_Types;

static void Puzzle03_A(const string& filename)
{
	(void)filename;
	ifstream input(filename);
	//istringstream input(dummy);

	ArrayMap2D forest = ReadArrayMap(input);

	int64_t squares = 0;
	for (int64_t aY = 0; aY < forest.GetHeight(); aY++)
	{
		for (int64_t aX = 0; aX < forest.GetWidth(); aX++)
		{
			if (forest(aX, aY) == '#')
			{
				int64_t maxSquareSize = min(forest.GetHeight() - aY - 1, forest.GetWidth() - aX - 1);
				for (int64_t size = 1; size <= maxSquareSize; size++)
				{
					int64_t bX = aX + size;
					int64_t bY = aY + size;
					if ((forest(bX, aY) == '#') &&
						(forest(aX, bY) == '#') &&
						(forest(bX, bY) == '#'))
					{
						squares++;
					}
				}
			}
		}
	}


	int64_t answer = squares;
	printf("[2026] Puzzle03_A: %" PRId64 "\n", answer);
}

static void Puzzle03_B(const string& filename)
{
	(void)filename;
	ifstream input(filename);
	//istringstream input(dummy);

	ArrayMap2D forest = ReadArrayMap(input);

	int64_t squares = 0;
	for (const auto& p : forest.Grid())
	{
		if (p.first.X == forest.GetWidth() - 1)
			continue;
		if (p.first.Y == forest.GetHeight() - 1)
			continue;

		if (p.second != '#')
			continue;

		const Point2& a = p.first;
		for (const Point2& b : GridRange(a, forest.GetDimensions()))
		{
			if (b == a)
				continue;
			if (b.X == a.X)
				continue;

			if (forest(b) != '#')
				continue;

			Point2 u = b - a;
			Point2 v = Point2::RotateClockwise(u);

			Point2 c = a + v;
			Point2 d = c + u;

			if ((forest(c) == '#') && (forest(d) == '#'))
			{
				squares++;
			}
		}
	}

	int64_t answer = squares;
	printf("[2026] Puzzle03_B: %" PRId64 "\n", answer);
}

void Puzzle03_A_2026()
{
	Puzzle03_A(R"(.\AoCInput\2026\Puzzle03.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 3, 1, answer);
}

void Puzzle03_B_2026()
{
	Puzzle03_B(R"(.\AoCInput\2026\Puzzle03.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 3, 2, answer);
}
