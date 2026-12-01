#include "stdafx.h"

using namespace std;

namespace Puzzle01_2026_Types
{
}

using namespace Puzzle01_2026_Types;

void Puzzle01_A_2026()
{
	const size_t idRange = 1000;
	vector<pair<int32_t, int32_t>> ids(idRange);

	while (PuzzleInput::NextLine())
	{
		int32_t id = Parse::GetInt32();
		ids[id].first++;
		ids[id].second = id;
	}

	const size_t largestN = 3;
	vector<pair<int32_t, int32_t>> largest;
	largest.reserve(largestN + 1);
	for (const auto& p : ids)
	{
		if (p.first == 0)
			continue;

		largest.push_back(p);
		ranges::push_heap(largest, greater{});

		if (largest.size() > largestN)
		{
			ranges::pop_heap(largest, greater{});
			largest.pop_back();
		}
	}

	auto largestIds = largest | views::values;
	int32_t answer = accumulate(largestIds.begin(), largestIds.end(), 1, multiplies{});

	PuzzleOutput::Submit(2026, 1, 1, answer);
}

void Puzzle01_B_2026()
{
	const size_t idRange = 1000;
	vector<pair<int32_t, int32_t>> ids(idRange);

	while (PuzzleInput::NextLine())
	{
		int32_t id = Parse::GetInt32();
		ids[id].first++;
		ids[id].second = id;
	}

	const size_t smallestN = 3;
	vector<pair<int32_t, int32_t>> smallest;
	smallest.reserve(smallestN + 1);
	for (const auto& p : ids)
	{
		if (p.first == 0)
			continue;

		smallest.push_back(p);
		ranges::push_heap(smallest);

		if (smallest.size() > smallestN)
		{
			ranges::pop_heap(smallest);
			smallest.pop_back();
		}
	}

	auto smallestIds = smallest | views::values;
	int32_t answer = accumulate(smallestIds.begin(), smallestIds.end(), 1, multiplies{});

	PuzzleOutput::Submit(2026, 1, 2, answer);
}
