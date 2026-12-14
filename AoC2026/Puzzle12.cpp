#include "stdafx.h"

using namespace std;

namespace Puzzle12_2026_Types
{
	enum class Edge : int32_t
	{
		North,
		East,
		South,
		West,

		Invalid,
	};

	struct Workshop
	{
		map<char, shared_ptr<uArrayMap2D>> RecursiveRooms;
		map<char, shared_ptr<uArrayMap2D>> MundaneRooms;
	};
}

using namespace Puzzle12_2026_Types;

template <>
struct std::hash<pair<Edge, Vec2Int>>
{
	size_t operator()(const pair<Edge, Vec2Int>& p) const noexcept
	{
		uint32_t hash = 0x811c9dc5;

		hash ^= static_cast<int32_t>(p.first);
		hash *= 0x01000193;
		hash ^= p.second.X;
		hash *= 0x01000193;
		hash ^= p.second.Y;
		hash *= 0x01000193;

		return hash;
	}
};

static shared_ptr<uArrayMap2D> NewArrayMap(char* data, int32_t width, int32_t height, char emptyChar)
{
	shared_ptr<uArrayMap2D> ret(new uArrayMap2D(CreateArrayMap2DAllocator_Heap(), Vec2Int{ 0, 0 }, width, height, data, emptyChar));
	return ret;
}

static char* ReadRoomData(int32_t* width, int32_t* height)
{
	const size_t expectedMaxMazeSize = 19;

	int32_t dataWidth = 0;
	int32_t dataHeight = 0;

	char* roomData = static_cast<char*>(malloc(expectedMaxMazeSize * expectedMaxMazeSize));
	char* write = roomData;
	while (PuzzleInput::PeekChar() != '\n' && PuzzleInput::PeekChar() != EOF)
	{
		int32_t rowWidth = 0;
		for (char c : Parse::ReadUntilSeen('\n'))
		{
			*write++ = c;
			rowWidth++;
		}
		dataWidth = rowWidth;
		dataHeight++;
	}
	assert((write - roomData) <= (expectedMaxMazeSize * expectedMaxMazeSize));
	assert(dataWidth <= expectedMaxMazeSize);
	assert(dataHeight <= expectedMaxMazeSize);

	*width = dataWidth;
	*height = dataHeight;
	return roomData;
}

static Workshop ParseWorkshop()
{
	Workshop ret;

	while (PuzzleInput::NextLine())
	{
		Parse::DiscardExpected("Room \"");
		char roomId = static_cast<char>(PuzzleInput::GetChar());
		Parse::DiscardExpected("\":\n\n");

		int32_t recursiveWidth = 0;
		int32_t recursiveHeight = 0;
		char *recursiveData = ReadRoomData(&recursiveWidth, &recursiveHeight);
		shared_ptr<uArrayMap2D> recursiveRoom = NewArrayMap(recursiveData, recursiveWidth, recursiveHeight, '#');
		assert(recursiveWidth == recursiveHeight);

		PuzzleInput::NextLine();

		int32_t mundaneWidth = 0;
		int32_t mundaneHeight = 0;
		char *mundaneData = ReadRoomData(&mundaneWidth, &mundaneHeight);
		shared_ptr<uArrayMap2D> mundaneRoom = NewArrayMap(mundaneData, mundaneWidth, mundaneHeight, '#');
		assert(mundaneWidth == recursiveWidth);
		assert(mundaneHeight == recursiveHeight);

		ret.RecursiveRooms.insert({ roomId, recursiveRoom });
		ret.MundaneRooms.insert({ roomId, mundaneRoom });
	}

	return ret;
}

static Vec2Int EdgeEntry(const uArrayMap2D& room, Edge enterFrom)
{
	Vec2Int start;
	switch (enterFrom)
	{
	case Edge::North:
		start = { room.GetWidth() / 2, 0 };
		break;
	case Edge::East:
		start = { room.GetWidth() - 1, room.GetHeight() / 2 };
		break;
	case Edge::South:
		start = { room.GetWidth() / 2, room.GetHeight() - 1 };
		break;
	case Edge::West:
		start = { 0, room.GetHeight() / 2 };
		break;
	}
	return start;
}

static Vec2Int EdgeExit(const uArrayMap2D& room, Edge enterFrom)
{
	Vec2Int start;
	switch (enterFrom)
	{
	case Edge::North:
		start = { room.GetWidth() / 2, -1 };
		break;
	case Edge::East:
		start = { room.GetWidth(), room.GetHeight() / 2 };
		break;
	case Edge::South:
		start = { room.GetWidth() / 2, room.GetHeight() };
		break;
	case Edge::West:
		start = { -1, room.GetHeight() / 2 };
		break;
	}
	return start;
}

static Vec2Int DirectionOfExit(Edge leavingFrom)
{
	Vec2Int direction;
	switch (leavingFrom)
	{
	case Edge::North:
		direction = Vec2Int::North();
		break;
	case Edge::East:
		direction = Vec2Int::East();
		break;
	case Edge::South:
		direction = Vec2Int::South();
		break;
	case Edge::West:
		direction = Vec2Int::West();
		break;
	}
	return direction;
}

static Edge OppositeEdge(Edge leavingFrom)
{
	Edge entry = Edge::North;
	switch (leavingFrom)
	{
	case Edge::North:
		entry = Edge::South;
		break;
	case Edge::East:
		entry = Edge::West;
		break;
	case Edge::South:
		entry = Edge::North;
		break;
	case Edge::West:
		entry = Edge::East;
		break;
	}
	return entry;
}

static vector<pair<Edge, int64_t>> ComputeMundaneRoomSteps(const Workshop& w, char roomId, Edge enterFrom)
{
	const size_t queueSize = 32;

	uArrayMap2D room(*w.MundaneRooms.at(roomId));
	room.Replace('.', 0);

	Vec2Int startingPoint = EdgeEntry(room, enterFrom);

	array<vector<Vec2Int>, 2> queues;
	queues[0].reserve(queueSize);
	queues[1].reserve(queueSize);

	queues[0].push_back(startingPoint);

	room(startingPoint) = 1; // Steps will be stored +1 so that it gives us the number of steps to exit the tile
	for (int32_t i = 0; i < numeric_limits<int32_t>::max(); i++)
	{
		const vector<Vec2Int>& currentQueue = queues[i & 1];
		if (currentQueue.empty())
			break;

		vector<Vec2Int>& nextQueue = queues[1 - (i & 1)];
		nextQueue.clear();

		int32_t steps = i + 1;
		for (const Vec2Int& current : currentQueue)
		{
			for (const Vec2Int& dir : Vec2Int::CardinalDirections())
			{
				Vec2Int neighbour = current + dir;
				if (room(neighbour) == 0)
				{
					assert((steps + 1) <= 127);
					room(neighbour) = static_cast<char>(steps + 1);
					nextQueue.push_back(neighbour);
				}
			}
		}
	}

	vector<pair<Edge, int64_t>> validExits;
	for (Edge e : { Edge::North, Edge::East, Edge::South, Edge::West })
	{
		if (e == enterFrom)
			continue;

		char distance = room(EdgeEntry(room, e));
		if (distance != 0)
		{
			validExits.push_back({ e, distance });
		}
	}
	return validExits;
}

static map<pair<char, Edge>, vector<pair<Edge, int64_t>>> ComputeMundaneWorkshopSteps(const Workshop& w)
{
	map<pair<char, Edge>, vector<pair<Edge, int64_t>>> ret;

	for (const auto& p : w.MundaneRooms)
	{
		for (Edge e : { Edge::North, Edge::East, Edge::South, Edge::West })
		{
			ret[{ p.first, e }] = ComputeMundaneRoomSteps(w, p.first, e);
		}
	}

	return ret;
}

static vector<pair<Edge, int64_t>> ComputeRecursiveRoomSteps(const Workshop& w, char roomId, Edge enterFrom,
	const map<pair<char, Edge>, vector<pair<Edge, int64_t>>>& previousLayerSteps)
{
	const uArrayMap2D& room = *w.RecursiveRooms.at(roomId);

	const Vec2Int startTile = EdgeEntry(room, enterFrom);

	const size_t maxQueueSize = 64;
	vector<tuple<int64_t, Edge, Vec2Int>> queue;
	queue.reserve(maxQueueSize);
	queue.push_back({ 0, enterFrom, startTile });

	auto enqueue = [&](const tuple<int64_t, Edge, Vec2Int>& s)
		{
			queue.push_back(s);
			ranges::push_heap(queue);
			assert(queue.capacity() <= maxQueueSize);
		};

	auto dequeue = [&]()
		{
			tuple<int64_t, Edge, Vec2Int> s = queue[0];
			ranges::pop_heap(queue);
			queue.pop_back();
			return s;
		};

	const uint32_t maxStepValues = 1024;
	HashMap<pair<Edge, Vec2Int>, int64_t> steps(maxStepValues, pair<Edge, Vec2Int>{ Edge::Invalid, 0 });
	while (queue.size() > 0)
	{
		const tuple<int64_t, Edge, Vec2Int> current = dequeue();

		const pair<Edge, Vec2Int> currentKey{ get<1>(current), get<2>(current) };
		int64_t currentSteps = -get<0>(current);

		char currentTile = room(currentKey.second);
		if (currentTile == '#')
			continue;

		for (const pair<Edge, int64_t>& exit : previousLayerSteps.at({ currentTile, currentKey.first }))
		{
			Vec2Int neighbourPosition = currentKey.second + DirectionOfExit(exit.first);

			Edge neighbourEntry = OppositeEdge(exit.first);
			int64_t neighbourSteps = currentSteps + exit.second;
			const pair<Edge, Vec2Int> neighbourKey{ neighbourEntry, neighbourPosition };

			int64_t existingSteps = steps.FindOrDefault(neighbourKey, numeric_limits<int64_t>::max());
			if (neighbourSteps < existingSteps)
			{
				steps.Insert(neighbourKey, neighbourSteps);
				enqueue({ -neighbourSteps, neighbourEntry, neighbourPosition });
			}
		}
	}

	vector<pair<Edge, int64_t>> validExits;
	for (Edge e : { Edge::North, Edge::East, Edge::South, Edge::West })
	{
		if (e == enterFrom)
			continue;

		pair<Edge, Vec2Int> exitKey{ OppositeEdge(e), EdgeExit(room, e) };
		if (steps.Contains(exitKey))
		{
			validExits.push_back({ e, steps.At(exitKey) });
		}
	}
	return validExits;
}

static map<pair<char, Edge>, vector<pair<Edge, int64_t>>> ComputeRecursiveWorkshopSteps(const Workshop& w,
	const map<pair<char, Edge>, vector<pair<Edge, int64_t>>>& previousLayerSteps)
{
	map<pair<char, Edge>, vector<pair<Edge, int64_t>>> ret;
	for (const auto& p : w.RecursiveRooms)
	{
		for (Edge e : { Edge::North, Edge::East, Edge::South, Edge::West })
		{
			ret[{ p.first, e }] = ComputeRecursiveRoomSteps(w, p.first, e, previousLayerSteps);
		}
	}
	return ret;
}

void Puzzle12_A_2026()
{
	Workshop w = ParseWorkshop();
	map<pair<char, Edge>, vector<pair<Edge, int64_t>>> currentSteps = ComputeMundaneWorkshopSteps(w);

	for (size_t i = 0; i <= 8; i++)
	{
		map<pair<char, Edge>, vector<pair<Edge, int64_t>>> nextSteps = ComputeRecursiveWorkshopSteps(w, currentSteps);
		currentSteps = move(nextSteps);
	}

	int64_t answer = 0;
    for (const auto& exit : currentSteps.at({ 'T', Edge::East }))
    {
        if (exit.first == Edge::West)
        {
			answer = exit.second - 1;
        }
    }

	PuzzleOutput::Submit(2026, 12, 1, answer);
}

void Puzzle12_B_2026()
{
	return PuzzleOutput::Submit(2026, 12, 2, int64_t(-1));
}
