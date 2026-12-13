#include "stdafx.h"

using namespace std;

static string dummy =
R"()";

namespace Puzzle12_2026_Types
{
	enum class Edge : int32_t
	{
		North,
		East,
		South,
		West,
	};

	struct Workshop
	{
		map<char, shared_ptr<ArrayMap2D>> RecursiveRooms;
		map<char, shared_ptr<ArrayMap2D>> MundaneRooms;
	};
}

using namespace Puzzle12_2026_Types;

static shared_ptr<ArrayMap2D> NewArrayMap(std::istream& input, char emptyChar = '.')
{
	std::vector<std::string> lines = ReadAllLines(input);
	shared_ptr<ArrayMap2D> ret(new ArrayMap2D(Point2{ 0, 0 }, (int64_t)lines[0].size(), (int64_t)lines.size(), emptyChar));

	for (int64_t y = 0; y < (int64_t)lines.size(); y++)
	{
		for (int64_t x = 0; x < (int64_t)lines[y].size(); x++)
		{
			(*ret)({ x, y }) = lines[y][x];
		}
	}

	return ret;
}

static Workshop ParseWorkshop(const vector<string>& lines)
{
	Workshop ret;

	size_t lineIndex = 0;
	while (true)
	{
		if (lineIndex >= lines.size())
			break;

		assert(lines[lineIndex].starts_with("Room"));

		char roomId = lines[lineIndex][6];
		lineIndex += 2;

		string recursiveSource;
		while (lines[lineIndex].size() > 0)
		{
			recursiveSource += lines[lineIndex++];
			recursiveSource += '\n';
		}

		lineIndex++;
		assert(lines[lineIndex].starts_with("#"));

		string mundaneSource;
		while (lines[lineIndex].size() > 0)
		{
			mundaneSource += lines[lineIndex++];
			mundaneSource += '\n';
		}

		lineIndex += 2;

		istringstream recursiveInput(recursiveSource);
		shared_ptr<ArrayMap2D> recursiveRoom = NewArrayMap(recursiveInput, '#');

		istringstream mundaneInput(mundaneSource);
		shared_ptr<ArrayMap2D> mundaneRoom = NewArrayMap(mundaneInput, '#');

		ret.RecursiveRooms.insert({ roomId, recursiveRoom });
		ret.MundaneRooms.insert({ roomId, mundaneRoom });
	}

	return ret;
}

static Point2 EdgeEntry(const ArrayMap2D& room, Edge enterFrom)
{
	Point2 start;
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

static Point2 EdgeExit(const ArrayMap2D& room, Edge enterFrom)
{
	Point2 start;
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

static Point2 DirectionOfExit(Edge leavingFrom)
{
	Point2 direction;
	switch (leavingFrom)
	{
	case Edge::North:
		direction = Point2::North();
		break;
	case Edge::East:
		direction = Point2::East();
		break;
	case Edge::South:
		direction = Point2::South();
		break;
	case Edge::West:
		direction = Point2::West();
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
	ArrayMap2D room(*w.MundaneRooms.at(roomId));
	room.Replace('.', 0);

	Point2 startingPoint = EdgeEntry(room, enterFrom);

	vector<pair<Point2, int64_t>> queue;
	queue.push_back({ startingPoint, 0 });

	room(startingPoint) = 1; // Steps will be stored +1
	for (size_t i = 0; i < queue.size(); i++)
	{
		pair<Point2, int64_t> current = queue[i];
		for (const Point2& dir : Point2::CardinalDirections())
		{
			Point2 neighbour = current.first + dir;
			if (room(neighbour) == 0)
			{
				assert((current.second + 1) <= 127);
				room(neighbour) = static_cast<char>(current.second + 1);
				queue.push_back({ neighbour, current.second + 1 });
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
			validExits.push_back({ e, distance + 1 }); // Distance needs to be the number of steps to exit the tile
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
	const ArrayMap2D& room = *w.RecursiveRooms.at(roomId);

	const Point2 startTile = EdgeEntry(room, enterFrom);

	vector<tuple<int64_t, Edge, Point2>> queue;
	queue.push_back({ 0, enterFrom, startTile });

	auto enqueue = [&](const tuple<int64_t, Edge, Point2>& s)
		{
			queue.push_back(s);
			ranges::push_heap(queue);
		};

	auto dequeue = [&]()
		{
			tuple<int64_t, Edge, Point2> s = queue[0];
			ranges::pop_heap(queue);
			queue.pop_back();
			return s;
		};

	map<pair<Edge, Point2>, int64_t> steps;
	while (queue.size() > 0)
	{
		const tuple<int64_t, Edge, Point2> current = dequeue();

		const pair<Edge, Point2> currentKey{ get<1>(current), get<2>(current) };
		int64_t currentSteps = -get<0>(current);
		if (steps.contains(currentKey) && steps.at(currentKey) <= currentSteps)
			continue;

		steps[currentKey] = currentSteps;

		char currentTile = room(currentKey.second);
		if (currentTile == '#')
			continue;

		for (const pair<Edge, int64_t>& exit : previousLayerSteps.at({ currentTile, currentKey.first }))
		{
			Point2 neighbourPosition = currentKey.second + DirectionOfExit(exit.first);

			Edge neighbourEntry = OppositeEdge(exit.first);
			int64_t neighbourSteps = currentSteps + exit.second;
			const pair<Edge, Point2> neighbourKey{ neighbourEntry, neighbourPosition };
			if ((steps.contains(neighbourKey) == false) || (steps.at(neighbourKey) > neighbourSteps))
			{
				enqueue({ -neighbourSteps, neighbourEntry, neighbourPosition });
			}
		}
	}

	vector<pair<Edge, int64_t>> validExits;
	for (Edge e : { Edge::North, Edge::East, Edge::South, Edge::West })
	{
		if (e == enterFrom)
			continue;

		pair<Edge, Point2> exitKey{ OppositeEdge(e), EdgeExit(room, e) };
		if (steps.contains(exitKey))
		{
			validExits.push_back({ e, steps.at(exitKey) });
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

static void Puzzle12_A(const string& filename)
{
	(void)filename;
	ifstream input(filename);
	//istringstream input(dummy);

	vector<string> lines = ReadAllLines(input);
	lines.push_back({});

	Workshop w = ParseWorkshop(lines);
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
	
	printf("[2026] Puzzle12_A: %" PRId64 "\n", answer);
}

void Puzzle12_A_2026()
{
	Puzzle12_A(R"(.\AoCInput\2026\Puzzle12.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 12, 1, answer);
}

void Puzzle12_B_2026()
{
	return PuzzleOutput::Submit(2026, 12, 2, int64_t(-1));
}
