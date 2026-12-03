#include "stdafx.h"

using namespace std;

namespace Puzzle03_2026_Types
{
}

using namespace Puzzle03_2026_Types;

void Puzzle03_A_2026()
{
	MemArenaConfig cfg;
	cfg.LargeBlockRegionSize = 20 * 1024;

	MemArena_Configure(cfg);
	{
		uArrayMap2D forest = ReaduArrayMap();

		const size_t expectedMaxPoints = 2000;
		vector<Vec2Int> trees;
		trees.reserve(expectedMaxPoints);

		ranges::copy(forest.Grid()
			| views::filter([](const auto& p) { return p.second == '#'; })
			| views::keys,
			back_inserter(trees));

		int32_t squares = 0;
		for (const auto& p : AllUnorderedPairs(trees.size()))
		{
			const Vec2Int& a = trees[p.first];
			const Vec2Int& b = trees[p.second];
			if (b.Y != a.Y)
				continue;

			Vec2Int u = b - a;
			Vec2Int v = Vec2Int::RotateClockwise(u);

			Vec2Int c = a + v;
			Vec2Int d = c + u;

			if ((forest(c) == '#') && (forest(d) == '#'))
			{
				squares++;
			}
		}

		int32_t answer = squares;
		PuzzleOutput::Submit(2026, 3, 1, answer);
	}
	MemArena_Reset();
}

void Puzzle03_B_2026()
{
	MemArenaConfig cfg;
	cfg.LargeBlockRegionSize = 20 * 1024;

	MemArena_Configure(cfg);
	{
		uArrayMap2D forest = ReaduArrayMap();

		const size_t expectedMaxPoints = 2000;
		vector<Vec2Int> trees;
		trees.reserve(expectedMaxPoints);

		ranges::copy(forest.Grid()
			| views::filter([](const auto& p) { return p.second == '#'; })
			| views::keys,
			back_inserter(trees));

		int32_t squares = 0;
		for (const auto& p : AllUnorderedPairs(trees.size()))
		{
			const Vec2Int& a = trees[p.first];
			const Vec2Int& b = trees[p.second];
			if (b.X <= a.X)
				continue;

			assert(b.Y >= a.Y);

			Vec2Int u = b - a;
			Vec2Int v = Vec2Int::RotateClockwise(u);

			Vec2Int c = a + v;
			Vec2Int d = c + u;

			if ((forest(c) == '#') && (forest(d) == '#'))
			{
				squares++;
			}
		}

		int32_t answer = squares;
		PuzzleOutput::Submit(2026, 3, 2, answer);
	}
	MemArena_Reset();
}
