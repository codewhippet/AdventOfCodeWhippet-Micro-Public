#include "stdafx.h"

using namespace std;

namespace Puzzle12_2022_Types
{
}

using namespace Puzzle12_2022_Types;

static bool CanClimb(char from, char to)
{
	return (to == 'E' ? from >= 'y' : (to - from) <= 1);
}

static bool CanDescend(char from, char to)
{
	return (to - from >= -1);
}

static int32_t ShortestPath(const uArrayMap2D& heights, const Vec2Int& startAt, char lookingFor, bool (*heightCheck)(char, char))
{
	const size_t maxQueueSize = 64;

	array<vector<Vec2Int>, 2> queues;
	queues[0].reserve(maxQueueSize);
	queues[1].reserve(maxQueueSize);
	queues[0].push_back(startAt);

	MaxValue<size_t> maxQ;

	uArrayMap2D queued(uArrayMap2DOptions::CloneAsNull, heights);
	queued(startAt) = 1;

	for (int32_t steps = 0; steps < numeric_limits<int32_t>::max(); steps++)
	{
		const vector<Vec2Int>& currentQueue = queues[steps & 1];
		if (currentQueue.empty())
			break;

		maxQ.Update(currentQueue.size());

		vector<Vec2Int>& nextQueue = queues[1 - (steps & 1)];
		nextQueue.clear();
		for (const Vec2Int& current : currentQueue)
		{
			char currentHeight = heights(current);
			if (currentHeight == lookingFor)
				return steps;

			for (const Vec2Int& dir : Vec2Int::CardinalDirections())
			{
				Vec2Int neighbour = current + dir;
				if (queued(neighbour))
					continue;

				char neighbourHeight = heights(neighbour);
				if ((*heightCheck)(currentHeight, neighbourHeight))
				{
					nextQueue.push_back(neighbour);
					queued(neighbour) = 1;
				}
			}
		}
	}

	return -1;
}

void Puzzle12_A_2022()
{
	MemArenaConfig cfg;
	cfg.LargeBlockRegionSize = 12 * 1024;

	MemArena_Configure(cfg);
	{
		uArrayMap2D heights = ReaduArrayMap();

		Vec2Int start, end;
		for (const auto& p : heights.Grid())
		{
			switch (p.second)
			{
			case 'S':
				start = p.first;
				break;
			case 'E':
				end = p.first;
				break;
			}
		}

		heights(start) = 'a';

		int32_t answer = ShortestPath(heights, start, 'E', &CanClimb);

		PuzzleOutput::Submit(2022, 12, 1, answer);
	}
	MemArena_Reset();
}

void Puzzle12_B_2022()
{
	MemArenaConfig cfg;
	cfg.LargeBlockRegionSize = 12 * 1024;

	MemArena_Configure(cfg);
	{
		uArrayMap2D heights = ReaduArrayMap();
		
		Vec2Int start, end;
		for (const auto& p : heights.Grid())
		{
			switch (p.second)
			{
			case 'S':
				start = p.first;
				break;
			case 'E':
				end = p.first;
				break;
			}
		}

		heights(start) = 'a';
		heights(end) = 'z';

		int32_t answer = ShortestPath(heights, end, 'a', &CanDescend);

		PuzzleOutput::Submit(2022, 12, 2, answer);
	}
	MemArena_Reset();
}
