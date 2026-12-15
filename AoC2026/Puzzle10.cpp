#include "stdafx.h"

using namespace std;

static string dummy = R"()";

namespace Puzzle10_2026_Types
{
	struct Region
	{
		uArrayMap2D Maze;
		vector<Vec2Int> StartingPositions;
		vector<Vec2Int> EndingPositions;
	};

	struct UncompressedState
	{
		array<Vec2Int, 12> Positions;
		auto operator<=>(const UncompressedState&) const = default;
	};

	struct CompressedState
	{
		array<Vec2Byte, 12> Positions;
		auto operator<=>(const CompressedState&) const = default;
	};

	struct CompressedSearchNode
	{
		int16_t Priority;
		CompressedState State;
		auto operator<=>(const CompressedSearchNode&) const = default;
	};

	struct MultiRegion
	{
		uArrayMap2D Maze;
		UncompressedState StartingPositions{};
		UncompressedState EndingPositions{};
		size_t NumRobots;
	};

	struct SearchQueue
	{
		SearchQueue(void* memory, size_t numItems)
			: PriorityQueue(static_cast<CompressedSearchNode*>(memory), numItems)
			, Size(0)
		{
		}

		void Enqueue(const CompressedSearchNode& s)
		{
			assert(Size < PriorityQueue.size());
			PriorityQueue[Size++] = s;
			ranges::push_heap(&PriorityQueue[0], &PriorityQueue[Size]);
		}

		CompressedSearchNode Dequeue()
		{
			assert(Size != 0);
			CompressedSearchNode s = PriorityQueue[0];
			ranges::pop_heap(&PriorityQueue[0], &PriorityQueue[Size]);
			Size--;
			return s;
		}

		bool Empty() const
		{
			return Size == 0;
		}

		span<CompressedSearchNode> PriorityQueue;
		size_t Size;
	};

	struct PsramConfiguration
	{
		uint32_t GScoreSize;
		void* QueueStart;
		size_t QueueSize;
	};
}

using namespace Puzzle10_2026_Types;

template <>
struct std::hash<CompressedState>
{
	size_t operator()(const CompressedState& s) const noexcept
	{
		uint32_t hash = 0x811c9dc5;

		for (size_t i = 0; i < s.Positions.size(); i++)
		{
			hash ^= s.Positions[i].X;
			hash *= 0x01000193;
			hash ^= s.Positions[i].Y;
			hash *= 0x01000193;
		}

		return hash;
	}
};

static char* ReadMazeData(int32_t* width, int32_t* height)
{
	const size_t largestDimension = 100;

	int32_t dataWidth = 0;
	int32_t dataHeight = 0;

	char* roomData = static_cast<char*>(malloc(largestDimension * largestDimension));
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
	assert((write - roomData) <= (largestDimension * largestDimension));
	assert(dataWidth <= largestDimension);
	assert(dataHeight <= largestDimension);

	*width = dataWidth;
	*height = dataHeight;
	return roomData;
}

static Region ParseRegion()
{
	Region r;

	int32_t mazeWidth = 0;
	int32_t mazeHeight = 0;
	char* mazeData = ReadMazeData(&mazeWidth, &mazeHeight);
	r.Maze = uArrayMap2D(CreateArrayMap2DAllocator_Heap(), Vec2Int{ 0, 0 }, mazeWidth, mazeHeight, mazeData, '#');
	assert((PuzzleInput::PeekChar() == '\n') || (PuzzleInput::PeekChar() == EOF));

	for (const auto& p : r.Maze.Grid())
	{
		switch (p.second)
		{
		case '@':
			r.StartingPositions.push_back(p.first);
			break;
		case 'S':
			r.EndingPositions.push_back(p.first);
			break;
		}
	}

	return r;
}

static int32_t SolveRobot(const Region& r, Vec2Int start, Vec2Int stop)
{
	struct SearchNode
	{
		int32_t Steps;
		Vec2Int Position;
	};

	vector<SearchNode> queue;
	queue.push_back({ 0, start });

	set<Vec2Int> queued;
	queued.insert(start);

	for (size_t i = 0; i < queue.size(); i++)
	{
		SearchNode current = queue[i];
		if (current.Position == stop)
			return current.Steps;

		for (const Vec2Int& dir : Vec2Int::CardinalDirections())
		{
			Vec2Int neighbour = current.Position + dir;
			if (r.Maze(neighbour) == '#')
				continue;

			if (queued.insert(neighbour).second)
			{
				queue.push_back({ current.Steps + 1, neighbour });
			}
		}
	}

	assert(false);
	return -1;
}

static int32_t SolveIndividualRobots(const Region& r)
{
	assert(r.StartingPositions.size() == r.EndingPositions.size());

	int32_t regionInstructions = 0;
	for (size_t i = 0; i < r.StartingPositions.size(); i++)
	{
		int32_t robotInstructions = SolveRobot(r, r.StartingPositions[i], r.EndingPositions[i]);
		regionInstructions += robotInstructions;
	}
	return regionInstructions;
}

static void ParseMultiRegion(const string& input, MultiRegion* region)
{
	PuzzleInput::FromString(input.c_str());

	char* mazeMemory = (char*)malloc(128 * 128);
	region->Maze = ReaduArrayMap_PresizedHeap(mazeMemory, 128 * 128, '#');

	size_t startIndex = 0;
	size_t endIndex = 0;
	for (const auto& p : region->Maze.Grid())
	{
		switch (p.second)
		{
		case '@':
			region->StartingPositions.Positions[startIndex++] = p.first;
			break;
		case 'S':
			region->EndingPositions.Positions[endIndex++] = p.first;
			break;
		}
	}

	assert(startIndex == endIndex);
	region->NumRobots = startIndex;
}

static void CompressState(const UncompressedState& src, CompressedState* dst)
{
	for (size_t i = 0; i < src.Positions.size(); i++)
	{
		dst->Positions[i] = { (int8_t)src.Positions[i].X, (int8_t)src.Positions[i].Y };
	}
}

static void UncompressState(const CompressedState& src, UncompressedState* dst)
{
	for (size_t i = 0; i < src.Positions.size(); i++)
	{
		dst->Positions[i] = { src.Positions[i].X, src.Positions[i].Y };
	}
}

static void GetNeighbours(const UncompressedState& current, const MultiRegion& region, vector<UncompressedState>* neighbours)
{
	neighbours->clear();

	for (const Vec2Int& dir : Vec2Int::CardinalDirections())
	{
		UncompressedState neighbour;
		neighbour.Positions = current.Positions;
		for (size_t i = 0; i < region.NumRobots; i++)
		{
			Vec2Int nextRobotPos = neighbour.Positions[i] + dir;
			if (region.Maze(nextRobotPos) != '#')
			{
				neighbour.Positions[i] = nextRobotPos;
			}
		}

		if (neighbour != current)
		{
			neighbours->push_back(neighbour);
		}
	}
}

static void BuildHeuristicData(const MultiRegion& region, vector<int16_t>* buffer, ArrayWrapper2D<int16_t>* distances)
{
	buffer->resize(region.Maze.GetWidth() * region.Maze.GetHeight());
	ranges::fill(*buffer, int16_t(-1));
	*distances = ArrayWrapper2D<int16_t>(buffer->data(), region.Maze.GetWidth(), region.Maze.GetHeight()); // Terrible, improve

	for (size_t robotIndex = 0; robotIndex < region.NumRobots; robotIndex++)
	{
		vector<pair<Vec2Int, int16_t>> queue;
		queue.push_back({ region.EndingPositions.Positions[robotIndex], int16_t(0) });
		(*distances)(region.EndingPositions.Positions[robotIndex]) = 0;

		for (size_t i = 0; i < queue.size(); i++)
		{
			pair<Vec2Int, int16_t> current = queue[i];
			for (const Vec2Int& dir : Vec2Int::CardinalDirections())
			{
				Vec2Int neighbourPos = current.first + dir;
				if ((region.Maze(neighbourPos) != '#') && ((*distances)(neighbourPos) == -1))
				{
					(*distances)(neighbourPos) = current.second + 1;
					queue.push_back({ neighbourPos, static_cast<int16_t>(current.second + 1) });
				}
			}
		}
	}
}

static int16_t Heuristic(const UncompressedState& from, const MultiRegion& region, const ArrayWrapper2D<int16_t>& distances)
{
	MaxValue<int16_t> distanceMax;
	for (size_t i = 0; i < region.NumRobots; i++)
	{
		int16_t dist = distances(from.Positions[i]);
		assert(dist >= 0);
		distanceMax.Update(dist);
	}

	return distanceMax;
}

static int32_t ShortestPath(const MultiRegion& region, const PsramConfiguration& psram)
{
	CompressedState compressedStart;
	CompressState(region.StartingPositions, &compressedStart);

	vector<int16_t> heuristicBuffer;
	ArrayWrapper2D<int16_t> heuristicDistances(heuristicBuffer.data(), 0, 0);
	BuildHeuristicData(region, &heuristicBuffer, &heuristicDistances);

	SearchQueue priorityQueue(psram.QueueStart, psram.QueueSize);
	priorityQueue.Enqueue({ 0, compressedStart });

	HashMapPsram<CompressedState, int16_t> gScore(psram.GScoreSize, {}); // No robots start off at 0,0
	gScore.Set(compressedStart, 0);

	const size_t maxNeighbours = 4;
	vector<UncompressedState> neighbours;
	neighbours.reserve(maxNeighbours);

	UncompressedState uncompressedState;
	while (priorityQueue.Empty() == false)
	{
		CompressedSearchNode current = priorityQueue.Dequeue();
		UncompressState(current.State, &uncompressedState);
		if (uncompressedState == region.EndingPositions)
		{
			//printf("\tBiggest queue [%zu]\n", biggestQueue.Get());
			printf("\tgScore size [%u]\n", gScore.Size());

			int32_t score = gScore.At(current.State);
			return score;
		}

		GetNeighbours(uncompressedState, region, &neighbours);
		assert(neighbours.capacity() == maxNeighbours);

		for (const UncompressedState& neighbour : neighbours)
		{
			CompressedState compressedNeighbour;
			CompressState(neighbour, &compressedNeighbour);

			int16_t tentativeGScore = gScore.At(current.State) + 1;

			int16_t existingGScore = gScore.FindOrDefault(compressedNeighbour, numeric_limits<int16_t>::max());
			if (existingGScore > tentativeGScore)
			{
				gScore.Set(compressedNeighbour, tentativeGScore);
				int16_t priority = tentativeGScore + Heuristic(neighbour, region, heuristicDistances);
				priorityQueue.Enqueue({ -priority, compressedNeighbour });
			}
		}
	}

	return -1;
}

static void Puzzle10_B(const string& filename)
{
	(void)filename;
	ifstream input(filename);
	//istringstream input(dummy);

	const size_t psramNeeded = 8 * 1024 * 1024;
	if (Hardware::PsramSize() < psramNeeded)
	{
		PuzzleOutput::Unsupported(2026, 10, 2);
		return;
	}

	uint8_t* psramBegin = static_cast<uint8_t*>(Hardware::PsramBase());
	uint8_t* psramEnd = psramBegin + Hardware::PsramSize();
	(void)psramEnd;

	PsramConfiguration psram;
	psram.GScoreSize = 256 * 1024;
	psram.QueueSize = 60 * 1000;

	const size_t gScoreMemorySize = psram.GScoreSize * sizeof(HashMapPsram<CompressedState, int16_t>::value_type);
	uint8_t* gScoreEnd = psramBegin + gScoreMemorySize;

	const size_t queueMemorySize = psram.QueueSize * sizeof(CompressedSearchNode);
	uint8_t* queueEnd = gScoreEnd + queueMemorySize;
	assert(queueEnd <= psramEnd);
	(void)queueEnd;

	psram.QueueStart = gScoreEnd;

	vector<string> lines = ReadAllLines(input);
	lines.push_back({});

	int64_t answer = 1;

	string regionSource;
	for (size_t i = 0; i < lines.size(); i++)
	{
		if (lines[i].empty())
		{
			MultiRegion region;
			ParseMultiRegion(regionSource, &region);
			int64_t instructions = ShortestPath(region, psram);
			printf("Region for [%zu] robots solved in [%lld] steps\n", region.NumRobots, instructions);
			answer *= instructions;
			regionSource.clear();
		}
		else
		{
			regionSource += lines[i];
			regionSource += '\n';
		}
	}

	printf("[2026] Puzzle10_B: %" PRId64 "\n", answer);
}

void Puzzle10_A_2026()
{
	int64_t answer = 1;
	while (PuzzleInput::NextLine())
	{
		Region region = ParseRegion();
		int32_t instructions = SolveIndividualRobots(region);
		answer *= instructions;
	}

	PuzzleOutput::Submit(2026, 10, 1, answer);
}

void Puzzle10_B_2026()
{
	Puzzle10_B(R"(.\AoCInput\2026\Puzzle10.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 10, 2, answer);
}
