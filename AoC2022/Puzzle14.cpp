#include "stdafx.h"

using namespace std;

namespace Puzzle14_2022_Types
{
}

using namespace Puzzle14_2022_Types;

static uArrayMap2D MakeStartingMap(int32_t spoutX, MaxValue<int32_t>* maxY)
{
	const int32_t mapHeight = 180;
	const int32_t mapWidth = (mapHeight * 2) + 1;
	const Vec2Int mapOffset{ spoutX - mapHeight, 0 };

	uArrayMap2D cave(CreateArrayMap2DAllocator_Heap(), mapOffset, mapWidth, mapHeight, '.');
	while (PuzzleInput::NextLine())
	{
		Vec2Int lastPoint{ Parse::GetInt32(), Parse::GetInt32() };
		maxY->Update(lastPoint.Y);

		while (PuzzleInput::PeekChar() != '\n')
		{
			Vec2Int nextPoint{ Parse::GetInt32(), Parse::GetInt32() };
			maxY->Update(nextPoint.Y);

			for (const Vec2Int& p : uLineInclusiveRange(lastPoint, nextPoint))
			{
				cave(p) = '#';
			}

			lastPoint = nextPoint;
		}
	}

	return cave;
}

static int32_t SandAtRestAfterAbyssReached(const Vec2Int& sandSpout, uArrayMap2D* cave)
{
	(*cave)(sandSpout) = '~';

	const size_t maxQueueSize = 8;

	array<vector<Vec2Int>, 2> queues;
	queues[0].reserve(maxQueueSize);
	queues[1].reserve(maxQueueSize);
	queues[0].push_back(sandSpout);

	int32_t restingSand = 0;
	for (int32_t i = 0; i < numeric_limits<int32_t>::max(); i++)
	{
		const vector<Vec2Int>& currentQueue = queues[i & 1];
		vector<Vec2Int>& nextQueue = queues[1 - (i & 1)];
		nextQueue.clear();

		for (const Vec2Int currentPos : currentQueue)
		{
			// Fall into the abyss
			if (currentPos.Y == cave->GetHeight())
			{
				return restingSand;
			}

			// Try to fall down
			Vec2Int down = currentPos + Vec2Int::Down();
			if ((*cave)(down) == '.')
			{
				(*cave)(down) = '~';
				nextQueue.push_back(down);
				continue;
			}

			// Try to fall left
			Vec2Int downLeft = down + Vec2Int::Left();
			if ((*cave)(downLeft) == '.')
			{
				(*cave)(downLeft) = '~';
				nextQueue.push_back(downLeft);
				continue;
			}

			// Try to fall right
			Vec2Int downRight = down + Vec2Int::Right();
			if ((*cave)(downRight) == '.')
			{
				(*cave)(downRight) = '~';
				nextQueue.push_back(downRight);
				continue;
			}

			// Come to rest
			(*cave)(currentPos) = 'o';
			restingSand++;

			// Try to wake any flowing streams above us
			Vec2Int up = currentPos + Vec2Int::Up();
			if ((*cave)(up) == '~')
				nextQueue.push_back(up);

			Vec2Int upLeft = up + Vec2Int::Left();
			if ((*cave)(upLeft) == '~')
				nextQueue.push_back(upLeft);

			Vec2Int upRight = up + Vec2Int::Right();
			if ((*cave)(upRight) == '~')
				nextQueue.push_back(upRight);
		}
	}

	return -1;
}

void Puzzle14_A_2022()
{
	const Vec2Int sandSpout{ 500, 0 };

	MaxValue<int32_t> maxY;
	uArrayMap2D cave = MakeStartingMap(sandSpout.X, &maxY);
	int32_t answer = SandAtRestAfterAbyssReached(sandSpout, &cave);

	PuzzleOutput::Submit(2022, 14, 1, answer);
}

void Puzzle14_B_2022()
{
	const Vec2Int sandSpout{ 500, 0 };

	MaxValue<int32_t> maxY;
	uArrayMap2D cave = MakeStartingMap(sandSpout.X, &maxY);
	cave(sandSpout) = 'o';

	const int32_t beginX = cave.GetOrigin().X + 1;
	const int32_t endX = beginX + cave.GetWidth() - 2;

	const int32_t floor = maxY.Get() + 2;
	const int32_t endY = floor - 1;

	int32_t answer = 1;
	for (int32_t y = 0; y < endY; y++)
	{
		const int32_t rowBelow = y + 1;
		for (int32_t x = beginX; x < endX; x++)
		{
			if (cave({ x, y }) == 'o')
			{
				for (int32_t offset : { -1, 0, 1 })
				{
					if (cave({ x + offset, rowBelow }) == '.')
					{
						cave({ x + offset, rowBelow }) = 'o';
						answer++;
					}
				}
			}
		}
	}

	PuzzleOutput::Submit(2022, 14, 2, answer);
}
