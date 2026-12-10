#include "stdafx.h"

using namespace std;

static string dummy =
R"()";

namespace Puzzle09_2026_Types
{
}

using namespace Puzzle09_2026_Types;

static Vec2Int ToVec(const Point2& p)
{
	return { (int32_t)p.X, (int32_t)p.Y };
}

static int64_t CostToPrint(const ArrayMap2D& pcb)
{
	array<int64_t, 128> baseCost{};
	baseCost['|'] = 2;
	baseCost['-'] = 3;
	baseCost['F'] = 5;
	baseCost['7'] = 7;
	baseCost['L'] = 11;
	baseCost['J'] = 13;

	int64_t cost = 0;
	for (const auto& p : pcb.Grid())
	{
		int64_t positionFactor = p.first.X * 1000 + p.first.Y + 1;
		int64_t traceCost = baseCost[p.second] * positionFactor;
		cost += traceCost;
	}

	return cost;
}

static void PopulateDeterministicTraces(ArrayMap2D* pcbPtr)
{
	ArrayMap2D& pcb = (*pcbPtr);

	const uint32_t blockedUp = 1 << 0;
	const uint32_t blockedDown = 1 << 1;
	const uint32_t blockedLeft = 1 << 2;
	const uint32_t blockedRight = 1 << 3;

	vector<uint32_t> blockedBuffer(pcb.GetWidth() * pcb.GetHeight());
	ArrayWrapper2D<uint32_t> blocked(blockedBuffer.data(), (int32_t)pcb.GetWidth(), (int32_t)pcb.GetHeight());

	const uint32_t connectedUp = 1 << 0;
	const uint32_t connectedDown = 1 << 1;
	const uint32_t connectedLeft = 1 << 2;
	const uint32_t connectedRight = 1 << 3;

	vector<uint32_t> connectedBuffer(pcb.GetWidth() * pcb.GetHeight());
	ArrayWrapper2D<uint32_t> connected(connectedBuffer.data(), (int32_t)pcb.GetWidth(), (int32_t)pcb.GetHeight());

	map<uint32_t, char> blockedToTrace;
	blockedToTrace[blockedUp | blockedRight] = '7';
	blockedToTrace[blockedRight | blockedDown] = 'J';
	blockedToTrace[blockedDown | blockedLeft] = 'L';
	blockedToTrace[blockedLeft | blockedUp] = 'F';
	blockedToTrace[blockedUp | blockedDown] = '-';
	blockedToTrace[blockedLeft | blockedRight] = '|';

	map<uint32_t, char> connectedToTrace;
	connectedToTrace[connectedUp | connectedRight] = 'L';
	connectedToTrace[connectedRight | connectedDown] = 'F';
	connectedToTrace[connectedDown | connectedLeft] = '7';
	connectedToTrace[connectedLeft | connectedUp] = 'J';
	connectedToTrace[connectedUp | connectedDown] = '|';
	connectedToTrace[connectedLeft | connectedRight] = '-';

	for (int64_t i = 0; i < max(pcb.GetWidth(), pcb.GetHeight()); i++)
	{
		for (const auto& p : pcb.Grid())
		{
			{
				Point2 up = p.first + Point2::Up();
				switch (pcb(up))
				{
				case '#':
				case 'J':
				case 'L':
				case '-':
					blocked(ToVec(p.first)) |= blockedUp;
					break;
				case 'F':
				case '7':
				case '|':
					connected(ToVec(p.first)) |= connectedUp;
				}
			}

			{
				Point2 down = p.first + Point2::Down();
				switch (pcb(down))
				{
				case '#':
				case 'F':
				case '7':
				case '-':
					blocked(ToVec(p.first)) |= blockedDown;
					break;
				case 'J':
				case 'L':
				case '|':
					connected(ToVec(p.first)) |= connectedDown;
				}
			}

			{
				Point2 left = p.first + Point2::Left();
				switch (pcb(left))
				{
				case '#':
				case 'J':
				case '7':
				case '|':
					blocked(ToVec(p.first)) |= blockedLeft;
					break;
				case 'F':
				case 'L':
				case '-':
					connected(ToVec(p.first)) |= connectedLeft;
				}
			}

			{
				Point2 right = p.first + Point2::Right();
				switch (pcb(right))
				{
				case '#':
				case 'F':
				case 'L':
				case '|':
					blocked(ToVec(p.first)) |= blockedRight;
					break;
				case 'J':
				case '7':
				case '-':
					connected(ToVec(p.first)) |= connectedRight;
				}
			}
		}

		bool madeChanges = false;
		for (const auto& p : pcb.Grid())
		{
			if (p.second != '.')
				continue;

			uint32_t blockedState = blocked(ToVec(p.first));
			assert(popcount(blockedState) <= 2 || p.second == '#');
			if (blockedToTrace.contains(blockedState))
			{
				pcb(p.first) = blockedToTrace.at(blockedState);
				madeChanges = true;
			}

			uint32_t connectedState = connected(ToVec(p.first));
			assert(popcount(connectedState) <= 2 || p.second == '#');
			if (connectedToTrace.contains(connectedState))
			{
				pcb(p.first) = connectedToTrace.at(connectedState);
				madeChanges = true;
			}
		}

		if (!madeChanges)
		{
			break;
		}
	}
}

static Point2 FindEndPointOf(const ArrayMap2D& pcb, Point2 location, Point2 direction)
{
	map<pair<char, Point2>, Point2> movement;

	movement[{ '|', Point2::Up() }] = Point2::Up();
	movement[{ '|', Point2::Down() }] = Point2::Down();

	movement[{ '-', Point2::Left() }] = Point2::Left();
	movement[{ '-', Point2::Right() }] = Point2::Right();

	movement[{ 'F', Point2::Up() }] = Point2::Right();
	movement[{ 'F', Point2::Left() }] = Point2::Down();

	movement[{ '7', Point2::Right() }] = Point2::Down();
	movement[{ '7', Point2::Up() }] = Point2::Left();

	movement[{ 'J', Point2::Down() }] = Point2::Left();
	movement[{ 'J', Point2::Right() }] = Point2::Up();

	movement[{ 'L', Point2::Down() }] = Point2::Right();
	movement[{ 'L', Point2::Left() }] = Point2::Up();

	while (pcb(location) != '.')
	{
		Point2 newDirection = movement.at({ pcb(location), direction });
		direction = newDirection;
		location = location + direction;
	}

	return location;
}

static void PopulateDeterministicTracesIncludingDoubles(ArrayMap2D* pcbPtr)
{
	ArrayMap2D& pcb = (*pcbPtr);

	const uint32_t blockedUp = 1 << 0;
	const uint32_t blockedDown = 1 << 1;
	const uint32_t blockedLeft = 1 << 2;
	const uint32_t blockedRight = 1 << 3;

	vector<uint32_t> blockedBuffer(pcb.GetWidth() * pcb.GetHeight());
	ArrayWrapper2D<uint32_t> blocked(blockedBuffer.data(), (int32_t)pcb.GetWidth(), (int32_t)pcb.GetHeight());

	const uint32_t connectedUp = 1 << 0;
	const uint32_t connectedDown = 1 << 1;
	const uint32_t connectedLeft = 1 << 2;
	const uint32_t connectedRight = 1 << 3;

	vector<uint32_t> connectedBuffer(pcb.GetWidth() * pcb.GetHeight());
	ArrayWrapper2D<uint32_t> connected(connectedBuffer.data(), (int32_t)pcb.GetWidth(), (int32_t)pcb.GetHeight());

	map<uint32_t, char> blockedToTrace;
	blockedToTrace[blockedUp | blockedRight] = '7';
	blockedToTrace[blockedRight | blockedDown] = 'J';
	blockedToTrace[blockedDown | blockedLeft] = 'L';
	blockedToTrace[blockedLeft | blockedUp] = 'F';
	blockedToTrace[blockedUp | blockedDown] = '-';
	blockedToTrace[blockedLeft | blockedRight] = '|';

	map<uint32_t, char> connectedToTrace;
	connectedToTrace[connectedUp | connectedRight] = 'L';
	connectedToTrace[connectedRight | connectedDown] = 'F';
	connectedToTrace[connectedDown | connectedLeft] = '7';
	connectedToTrace[connectedLeft | connectedUp] = 'J';
	connectedToTrace[connectedUp | connectedDown] = '|';
	connectedToTrace[connectedLeft | connectedRight] = '-';

	map<Point2, pair<uint32_t, uint32_t>> otherEndToBlocked;
	otherEndToBlocked[Point2::Up()] = { blockedUp, blockedDown };
	otherEndToBlocked[Point2::Down()] = { blockedDown, blockedUp };
	otherEndToBlocked[Point2::Left()] = { blockedLeft, blockedRight };
	otherEndToBlocked[Point2::Right()] = { blockedRight, blockedLeft };

	for (int64_t i = 0; i < 1000000; i++)
	{
		for (const auto& p : pcb.Grid())
		{
			{
				Point2 up = p.first + Point2::Up();
				switch (pcb(up))
				{
				case '#':
				case 'J':
				case 'L':
				case '-':
					blocked(ToVec(p.first)) |= blockedUp;
					break;
				case 'F':
				case '7':
				case '|':
					connected(ToVec(p.first)) |= connectedUp;
				}
			}

			{
				Point2 down = p.first + Point2::Down();
				switch (pcb(down))
				{
				case '#':
				case 'F':
				case '7':
				case '-':
					blocked(ToVec(p.first)) |= blockedDown;
					break;
				case 'J':
				case 'L':
				case '|':
					connected(ToVec(p.first)) |= connectedDown;
				}
			}

			{
				Point2 left = p.first + Point2::Left();
				switch (pcb(left))
				{
				case '#':
				case 'J':
				case '7':
				case '|':
					blocked(ToVec(p.first)) |= blockedLeft;
					break;
				case 'F':
				case 'L':
				case '-':
					connected(ToVec(p.first)) |= connectedLeft;
				}
			}

			{
				Point2 right = p.first + Point2::Right();
				switch (pcb(right))
				{
				case '#':
				case 'F':
				case 'L':
				case '|':
					blocked(ToVec(p.first)) |= blockedRight;
					break;
				case 'J':
				case '7':
				case '-':
					connected(ToVec(p.first)) |= connectedRight;
				}
			}
		}

		for (const auto& p : pcb.Grid())
		{
			if (connected(ToVec(p.first)) == connectedUp)
			{
				Point2 otherEnd = FindEndPointOf(pcb, p.first + Point2::Up(), Point2::Up());
				if (ManhattanDistance(p.first, otherEnd) == 1)
				{
					Point2 diff = otherEnd - p.first;
					pair<uint32_t, uint32_t> blockedFlags = otherEndToBlocked.at(diff);
					blocked(ToVec(p.first)) |= blockedFlags.first;
					blocked(ToVec(otherEnd)) |= blockedFlags.second;
				}
			}
			else if (connected(ToVec(p.first)) == connectedDown)
			{
				Point2 otherEnd = FindEndPointOf(pcb, p.first + Point2::Down(), Point2::Down());
				if (ManhattanDistance(p.first, otherEnd) == 1)
				{
					Point2 diff = otherEnd - p.first;
					pair<uint32_t, uint32_t> blockedFlags = otherEndToBlocked.at(diff);
					blocked(ToVec(p.first)) |= blockedFlags.first;
					blocked(ToVec(otherEnd)) |= blockedFlags.second;
				}
			}
			else if (connected(ToVec(p.first)) == connectedLeft)
			{
				Point2 otherEnd = FindEndPointOf(pcb, p.first + Point2::Left(), Point2::Left());
				if (ManhattanDistance(p.first, otherEnd) == 1)
				{
					Point2 diff = otherEnd - p.first;
					pair<uint32_t, uint32_t> blockedFlags = otherEndToBlocked.at(diff);
					blocked(ToVec(p.first)) |= blockedFlags.first;
					blocked(ToVec(otherEnd)) |= blockedFlags.second;
				}
			}
			else if (connected(ToVec(p.first)) == connectedRight)
			{
				Point2 otherEnd = FindEndPointOf(pcb, p.first + Point2::Right(), Point2::Right());
				if (ManhattanDistance(p.first, otherEnd) == 1)
				{
					Point2 diff = otherEnd - p.first;
					pair<uint32_t, uint32_t> blockedFlags = otherEndToBlocked.at(diff);
					blocked(ToVec(p.first)) |= blockedFlags.first;
					blocked(ToVec(otherEnd)) |= blockedFlags.second;
				}
			}
		}

		bool madeChanges = false;
		for (const auto& p : pcb.Grid())
		{
			if (p.second != '.')
				continue;

			uint32_t blockedState = blocked(ToVec(p.first));
			assert(popcount(blockedState) <= 2 || p.second == '#');
			if (blockedToTrace.contains(blockedState))
			{
				pcb(p.first) = blockedToTrace.at(blockedState);
				madeChanges = true;
			}

			uint32_t connectedState = connected(ToVec(p.first));
			assert(popcount(connectedState) <= 2 || p.second == '#');
			if (connectedToTrace.contains(connectedState))
			{
				pcb(p.first) = connectedToTrace.at(connectedState);
				madeChanges = true;
			}
		}

		if (!madeChanges)
		{
			break;
		}
	}
}

static void Puzzle09_A(const string& filename)
{
	(void)filename;
	ifstream input(filename);
	//istringstream input(dummy);

	ArrayMap2D pcb = ReadArrayMap(input, '#');

	PopulateDeterministicTraces(&pcb);

	int64_t answer = CostToPrint(pcb);
	printf("[2026] Puzzle09_A: %" PRId64 "\n", answer);
}

static void Puzzle09_B(const string& filename)
{
	(void)filename;
	ifstream input(filename);
	//istringstream input(dummy);

	ArrayMap2D pcb = ReadArrayMap(input, '#');

	PopulateDeterministicTracesIncludingDoubles(&pcb);

	//pcb.Print();

	int64_t answer = CostToPrint(pcb);
	printf("[2026] Puzzle09_B: %" PRId64 "\n", answer);
}

void Puzzle09_A_2026()
{
	Puzzle09_A(R"(.\AoCInput\2026\Puzzle09.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 9, 1, answer);
}

void Puzzle09_B_2026()
{
	Puzzle09_B(R"(.\AoCInput\2026\Puzzle09.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 9, 2, answer);
}
