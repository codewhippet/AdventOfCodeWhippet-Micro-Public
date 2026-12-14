#include "stdafx.h"

using namespace std;

namespace Puzzle09_2026_Types
{
	enum Direction : int32_t
	{
		Up = 0,
		Down = 1,
		Left = 2,
		Right = 3,

		Invalid = 1,
	};

	enum TileProperties : uint8_t
	{
		BlockedMask = 0b00001111,
		BlockedUp = 1 << 0,
		BlockedDown = 1 << 1,
		BlockedLeft = 1 << 2,
		BlockedRight = 1 << 3,

		ConnectedMask = 0b11110000,
		ConnectedUp = 1 << 4,
		ConnectedDown = 1 << 5,
		ConnectedLeft = 1 << 6,
		ConnectedRight = 1 << 7,
	};

	struct PipeFollowingInstructions
	{
		vector<array<Direction, 4>> Movement;
		array<Vec2Int, 4> Directions;
	};
}

using namespace Puzzle09_2026_Types;

static int64_t CostToPrint(const uArrayMap2D& pcb)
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

static void PopulateDeterministicTraces(uArrayMap2D* pcbPtr)
{
	uArrayMap2D& pcb = (*pcbPtr);

	vector<uint8_t> tilePropertiesBuffer(pcb.GetWidth() * pcb.GetHeight());
	ArrayWrapper2D<uint8_t> tileProperties(tilePropertiesBuffer.data(), (int32_t)pcb.GetWidth(), (int32_t)pcb.GetHeight());

	const uint8_t blockedMask = 0b00001111;
	const uint8_t blockedUp = 1 << 0;
	const uint8_t blockedDown = 1 << 1;
	const uint8_t blockedLeft = 1 << 2;
	const uint8_t blockedRight = 1 << 3;

	const uint8_t connectedMask = 0b11110000;
	const uint8_t connectedUp = 1 << 4;
	const uint8_t connectedDown = 1 << 5;
	const uint8_t connectedLeft = 1 << 6;
	const uint8_t connectedRight = 1 << 7;

	const size_t numPropertyCombinations = 256;
	vector<char> propertyToTrace(numPropertyCombinations);

	propertyToTrace[blockedUp | blockedRight] = '7';
	propertyToTrace[blockedRight | blockedDown] = 'J';
	propertyToTrace[blockedDown | blockedLeft] = 'L';
	propertyToTrace[blockedLeft | blockedUp] = 'F';
	propertyToTrace[blockedUp | blockedDown] = '-';
	propertyToTrace[blockedLeft | blockedRight] = '|';
	propertyToTrace[connectedUp | connectedRight] = 'L';
	propertyToTrace[connectedRight | connectedDown] = 'F';
	propertyToTrace[connectedDown | connectedLeft] = '7';
	propertyToTrace[connectedLeft | connectedUp] = 'J';
	propertyToTrace[connectedUp | connectedDown] = '|';
	propertyToTrace[connectedLeft | connectedRight] = '-';

	vector<Vec2Int> unknowns;
	unknowns.reserve(pcb.GetWidth() * pcb.GetHeight());
	for (const auto& p : pcb.Grid())
	{
		if (p.second == '.')
		{
			unknowns.push_back(p.first);
		}
	}

	while (true)
	{
		for (const Vec2Int& p : unknowns)
		{
			{
				switch (pcb(p + Vec2Int::Up()))
				{
				case '#':
				case 'J':
				case 'L':
				case '-':
					tileProperties(p) |= blockedUp;
					break;
				case 'F':
				case '7':
				case '|':
					tileProperties(p) |= connectedUp;
				}
			}

			{
				switch (pcb(p + Vec2Int::Down()))
				{
				case '#':
				case 'F':
				case '7':
				case '-':
					tileProperties(p) |= blockedDown;
					break;
				case 'J':
				case 'L':
				case '|':
					tileProperties(p) |= connectedDown;
				}
			}

			{
				switch (pcb(p + Vec2Int::Left()))
				{
				case '#':
				case 'J':
				case '7':
				case '|':
					tileProperties(p) |= blockedLeft;
					break;
				case 'F':
				case 'L':
				case '-':
					tileProperties(p) |= connectedLeft;
				}
			}

			{
				switch (pcb(p + Vec2Int::Right()))
				{
				case '#':
				case 'F':
				case 'L':
				case '|':
					tileProperties(p) |= blockedRight;
					break;
				case 'J':
				case '7':
				case '-':
					tileProperties(p) |= connectedRight;
				}
			}
		}

		bool madeChanges = false;
		for (size_t i = 0; i < unknowns.size(); i++)
		{
			const Vec2Int p = unknowns[i];

			assert(pcb(p) == '.');

			bool isNowKnown = false;

			uint8_t blockedState = tileProperties(p) & blockedMask;
			assert(popcount(blockedState) <= 2 || pcb(p) == '#');
			if (propertyToTrace[blockedState])
			{
				pcb(p) = propertyToTrace.at(blockedState);
				madeChanges = true;
				isNowKnown = true;
			}

			uint32_t connectedState = tileProperties(p) & connectedMask;
			assert(popcount(connectedState) <= 2 || pcb(p) == '#');
			if (propertyToTrace[connectedState])
			{
				pcb(p) = propertyToTrace.at(connectedState);
				madeChanges = true;
				isNowKnown = true;
			}

			if (isNowKnown)
			{
				swap(unknowns[i], unknowns.back());
				unknowns.pop_back();
			}
		}

		if (!madeChanges)
		{
			break;
		}
	}
}


static PipeFollowingInstructions MakePipeFollowingInstructions()
{
	PipeFollowingInstructions ret;

	const size_t alphabetSize = 128;
	ret.Movement.resize(alphabetSize);

	ret.Movement['|'][Direction::Up] = Direction::Up;
	ret.Movement['|'][Direction::Down] = Direction::Down;

	ret.Movement['-'][Direction::Left] = Direction::Left;
	ret.Movement['-'][Direction::Right] = Direction::Right;

	ret.Movement['F'][Direction::Up] = Direction::Right;
	ret.Movement['F'][Direction::Left] = Direction::Down;

	ret.Movement['7'][Direction::Right] = Direction::Down;
	ret.Movement['7'][Direction::Up] = Direction::Left;

	ret.Movement['J'][Direction::Down] = Direction::Left;
	ret.Movement['J'][Direction::Right] = Direction::Up;

	ret.Movement['L'][Direction::Down] = Direction::Right;
	ret.Movement['L'][Direction::Left] = Direction::Up;

	ret.Directions[Direction::Up] = Vec2Int::Up();
	ret.Directions[Direction::Down] = Vec2Int::Down();
	ret.Directions[Direction::Left] = Vec2Int::Left();
	ret.Directions[Direction::Right] = Vec2Int::Right();

	return ret;
}

static Vec2Int FindEndPointOf(const uArrayMap2D& pcb, const PipeFollowingInstructions& inst, Vec2Int location, Direction direction)
{
	while (pcb(location) != '.')
	{
		Direction newDirection = inst.Movement[pcb(location)][direction];
		direction = newDirection;
		location = location + inst.Directions[direction];
	}

	return location;
}

static pair<uint8_t, uint8_t> OtherEndToBlocked(const Vec2Int& diff)
{
	if (diff == Vec2Int::Up()) return { TileProperties::BlockedUp, TileProperties::BlockedDown };
	if (diff==Vec2Int::Down()) return { TileProperties::BlockedDown, TileProperties::BlockedUp };
	if (diff==Vec2Int::Left()) return { TileProperties::BlockedLeft, TileProperties::BlockedRight };
	if (diff==Vec2Int::Right()) return { TileProperties::BlockedRight, TileProperties::BlockedLeft };
	assert(false);
	return {};
}

static void PopulateDeterministicTracesIncludingDoubles(uArrayMap2D* pcbPtr)
{
	uArrayMap2D& pcb = (*pcbPtr);

	vector<uint8_t> tilePropertiesBuffer(pcb.GetWidth() * pcb.GetHeight());
	ArrayWrapper2D<uint8_t> tileProperties(tilePropertiesBuffer.data(), (int32_t)pcb.GetWidth(), (int32_t)pcb.GetHeight());

	const size_t numPropertyCombinations = 256;
	vector<char> propertyToTrace(numPropertyCombinations);

	propertyToTrace[TileProperties::BlockedUp | TileProperties::BlockedRight] = '7';
	propertyToTrace[TileProperties::BlockedRight | TileProperties::BlockedDown] = 'J';
	propertyToTrace[TileProperties::BlockedDown | TileProperties::BlockedLeft] = 'L';
	propertyToTrace[TileProperties::BlockedLeft | TileProperties::BlockedUp] = 'F';
	propertyToTrace[TileProperties::BlockedUp | TileProperties::BlockedDown] = '-';
	propertyToTrace[TileProperties::BlockedLeft | TileProperties::BlockedRight] = '|';
	propertyToTrace[TileProperties::ConnectedUp | TileProperties::ConnectedRight] = 'L';
	propertyToTrace[TileProperties::ConnectedRight | TileProperties::ConnectedDown] = 'F';
	propertyToTrace[TileProperties::ConnectedDown | TileProperties::ConnectedLeft] = '7';
	propertyToTrace[TileProperties::ConnectedLeft | TileProperties::ConnectedUp] = 'J';
	propertyToTrace[TileProperties::ConnectedUp | TileProperties::ConnectedDown] = '|';
	propertyToTrace[TileProperties::ConnectedLeft | TileProperties::ConnectedRight] = '-';

	PipeFollowingInstructions pipeMovement = MakePipeFollowingInstructions();

	vector<Vec2Int> unknowns;
	unknowns.reserve(pcb.GetWidth() * pcb.GetHeight());
	for (const auto& p : pcb.Grid())
	{
		if (p.second == '.')
		{
			unknowns.push_back(p.first);
		}
	}

	while (true)
	{
		for (const Vec2Int& p : unknowns)
		{
			{
				switch (pcb(p + Vec2Int::Up()))
				{
				case '#':
				case 'J':
				case 'L':
				case '-':
					tileProperties(p) |= TileProperties::BlockedUp;
					break;
				case 'F':
				case '7':
				case '|':
					tileProperties(p) |= TileProperties::ConnectedUp;
				}
			}

			{
				switch (pcb(p + Vec2Int::Down()))
				{
				case '#':
				case 'F':
				case '7':
				case '-':
					tileProperties(p) |= TileProperties::BlockedDown;
					break;
				case 'J':
				case 'L':
				case '|':
					tileProperties(p) |= TileProperties::ConnectedDown;
				}
			}

			{
				switch (pcb(p + Vec2Int::Left()))
				{
				case '#':
				case 'J':
				case '7':
				case '|':
					tileProperties(p) |= TileProperties::BlockedLeft;
					break;
				case 'F':
				case 'L':
				case '-':
					tileProperties(p) |= TileProperties::ConnectedLeft;
				}
			}

			{
				switch (pcb(p + Vec2Int::Right()))
				{
				case '#':
				case 'F':
				case 'L':
				case '|':
					tileProperties(p) |= TileProperties::BlockedRight;
					break;
				case 'J':
				case '7':
				case '-':
					tileProperties(p) |= TileProperties::ConnectedRight;
				}
			}
		}

		for (const Vec2Int& p : unknowns)
		{
			uint8_t connectedTileProperties = tileProperties(p) & TileProperties::ConnectedMask;
			if (connectedTileProperties == TileProperties::ConnectedUp)
			{
				Vec2Int otherEnd = FindEndPointOf(pcb, pipeMovement, p + Vec2Int::Up(), Direction::Up);
				assert(pcb(otherEnd) == '.');
				if (ManhattanDistance(p, otherEnd) == 1)
				{
					Vec2Int diff = otherEnd - p;
					pair<uint32_t, uint32_t> blockedFlags = OtherEndToBlocked(diff);
					tileProperties(p) |= blockedFlags.first;
					tileProperties(otherEnd) |= blockedFlags.second;
				}
			}
			else if (connectedTileProperties == TileProperties::ConnectedDown)
			{
				Vec2Int otherEnd = FindEndPointOf(pcb, pipeMovement, p + Vec2Int::Down(), Direction::Down);
				assert(pcb(otherEnd) == '.');
				if (ManhattanDistance(p, otherEnd) == 1)
				{
					Vec2Int diff = otherEnd - p;
					pair<uint32_t, uint32_t> blockedFlags = OtherEndToBlocked(diff);
					tileProperties(p) |= blockedFlags.first;
					tileProperties(otherEnd) |= blockedFlags.second;
				}
			}
			else if (connectedTileProperties == TileProperties::ConnectedLeft)
			{
				Vec2Int otherEnd = FindEndPointOf(pcb, pipeMovement, p + Vec2Int::Left(), Direction::Left);
				assert(pcb(otherEnd) == '.');
				if (ManhattanDistance(p, otherEnd) == 1)
				{
					Vec2Int diff = otherEnd - p;
					pair<uint32_t, uint32_t> blockedFlags = OtherEndToBlocked(diff);
					tileProperties(p) |= blockedFlags.first;
					tileProperties(otherEnd) |= blockedFlags.second;
				}
			}
			else if (connectedTileProperties == TileProperties::ConnectedRight)
			{
				Vec2Int otherEnd = FindEndPointOf(pcb, pipeMovement, p + Vec2Int::Right(), Direction::Right);
				assert(pcb(otherEnd) == '.');
				if (ManhattanDistance(p, otherEnd) == 1)
				{
					Vec2Int diff = otherEnd - p;
					pair<uint32_t, uint32_t> blockedFlags = OtherEndToBlocked(diff);
					tileProperties(p) |= blockedFlags.first;
					tileProperties(otherEnd) |= blockedFlags.second;
				}
			}
		}

		bool madeChanges = false;
		for (size_t i = 0; i < unknowns.size(); i++)
		{
			const Vec2Int p = unknowns[i];

			assert(pcb(p) == '.');

			bool isNowKnown = false;

			uint8_t blockedState = tileProperties(p) & TileProperties::BlockedMask;
			assert(popcount(blockedState) <= 2 || pcb(p) == '#');
			if (propertyToTrace[blockedState])
			{
				pcb(p) = propertyToTrace.at(blockedState);
				madeChanges = true;
				isNowKnown = true;
			}

			uint32_t connectedState = tileProperties(p) & TileProperties::ConnectedMask;
			assert(popcount(connectedState) <= 2 || pcb(p) == '#');
			if (propertyToTrace[connectedState])
			{
				pcb(p) = propertyToTrace.at(connectedState);
				madeChanges = true;
				isNowKnown = true;
			}

			if (isNowKnown)
			{
				swap(unknowns[i], unknowns.back());
				unknowns.pop_back();
			}
		}

		if (!madeChanges)
		{
			break;
		}
	}
}

void Puzzle09_A_2026()
{
	MemArenaConfig cfg;
	cfg.LargeBlockRegionSize = 20 * 1024;

	MemArena_Configure(cfg);
	{
		uArrayMap2D pcb = ReaduArrayMap('#');

		PopulateDeterministicTraces(&pcb);
		int64_t answer = CostToPrint(pcb);

		PuzzleOutput::Submit(2026, 9, 1, answer);
	}
	MemArena_Reset();
}

void Puzzle09_B_2026()
{
	MemArenaConfig cfg;
	cfg.LargeBlockRegionSize = 20 * 1024;

	MemArena_Configure(cfg);
	{
		uArrayMap2D pcb = ReaduArrayMap('#');

		PopulateDeterministicTracesIncludingDoubles(&pcb);
		int64_t answer = CostToPrint(pcb);

		PuzzleOutput::Submit(2026, 9, 2, answer);
	}
	MemArena_Reset();
}
