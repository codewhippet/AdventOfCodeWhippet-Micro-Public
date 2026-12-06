#include "stdafx.h"

using namespace std;

static string dummy =
R"()";

namespace Puzzle06_2026_Types
{
	enum : size_t
	{
		MaxId = 2026,
	};

	struct Mat22
	{
		int16_t m00, m01;
		int16_t m10, m11;
	};

	Vec2Short operator*(const Vec2Short& v, const Mat22& m)
	{
		int16_t x = v.X * m.m00 + v.Y * m.m10;
		int16_t y = v.X * m.m01 + v.Y * m.m11;
		return { x, y };
	}
}

using namespace Puzzle06_2026_Types;

static void ParseEdges(vector<SmallVector<int16_t, 4>>* edges)
{
	edges->resize(MaxId + 1);

	while (PuzzleInput::NextLine())
	{
		int16_t from = Parse::GetInt16();
		Parse::DiscardExpected("-");
		while (PuzzleInput::PeekChar() != '\n')
		{
			int16_t to = Parse::GetInt16();
			(*edges)[from].PushBack(to);
			(*edges)[to].PushBack(from);
		}
	}
}

static void DistancesFrom(const vector<SmallVector<int16_t, 4>>& edges, int16_t from, vector<int16_t>* distances)
{
	distances->resize(MaxId + 1);

	vector<pair<int16_t, int16_t>> queue = { pair<int16_t, int16_t>{ from, int16_t{ 0 } } };
	queue.reserve(MaxId + 1);

	vector<int8_t> queued(MaxId + 1);
	queued[from] = 1;

	for (size_t i = 0; i < queue.size(); i++)
	{
		auto [currentId, currentSteps] = queue[i];
		(*distances)[currentId] = currentSteps;

		for (int16_t neighbour : edges.at(currentId))
		{
			if (queued[neighbour])
				continue;

			queue.push_back({ neighbour, static_cast<int16_t>(currentSteps + 1) });
			queued[neighbour] = 1;
		}
	}
}

static Vec2Short GridLocationFromDistances(int16_t a, int16_t b, int16_t edgeLength)
{
	Vec2Short ret;
	ret.Y = (a + b - edgeLength) / 2;
	ret.X = a - ret.Y;
	return ret;
}

static void RotatePoints(const vector<Vec2Short>& from, const Mat22& m, vector<Vec2Short>* to)
{
	assert(from.size() == to->size());
	for (size_t i = 0; i < from.size(); i++)
	{
		(*to)[i] = from[i] * m;
	}
}

static bool IsConsistent(const vector<Vec2Short>& from, const vector<Vec2Short>& to, Vec2Short* translation)
{
	Vec2Short offset = to[0] - from[0];
	for (size_t i = 1; i < from.size(); i++)
	{
		if ((to[i] - from[i]) != offset)
		{
			return false;
		}
	}

	*translation = offset;
	return true;
}

void Puzzle06_A_2026()
{
	const size_t maxEdges = 4;
	const size_t numCorners = 4;

	vector<SmallVector<int16_t, maxEdges>> edges;
	ParseEdges(&edges);

	vector<int16_t> corners;
	corners.reserve(numCorners);
	for (int16_t i = 0; i < static_cast<int16_t>(edges.size()); i++)
	{
		if (edges[i].size() == 2)
		{
			corners.push_back(i);
		}
	}

	int16_t firstCorner = corners[0];

	vector<int16_t> distancesFromFirstCorner;
	DistancesFrom(edges, firstCorner, &distancesFromFirstCorner);

	// find the nearest corner to our anchor corner
	int16_t secondCorner = -1;
	int16_t secondCornerDistance = numeric_limits<int16_t>::max();
	for (size_t i = 1; i < corners.size(); i++)
	{
		if (distancesFromFirstCorner[corners[i]] < secondCornerDistance)
		{
			secondCorner = corners[i];
			secondCornerDistance = distancesFromFirstCorner[corners[i]];
		}
	}

	vector<int16_t> distancesFromSecondCorner;
	DistancesFrom(edges, secondCorner, &distancesFromSecondCorner);
	assert(distancesFromSecondCorner.size() == distancesFromFirstCorner.size());

	// Assume grid is square!
	assert(
		(distancesFromFirstCorner[corners[1]] == distancesFromFirstCorner[corners[2]]) ||
		(distancesFromFirstCorner[corners[1]] == distancesFromFirstCorner[corners[3]]) ||
		(distancesFromFirstCorner[corners[2]] == distancesFromFirstCorner[corners[3]])
		);

	int16_t edgeLength = secondCornerDistance;

	int32_t answer = 0;
	for (int16_t id = 0; id < static_cast<int16_t>(distancesFromFirstCorner.size()); id++)
	{
		if ((distancesFromFirstCorner[id] == edgeLength) &&
			(distancesFromSecondCorner[id] == edgeLength))
		{
			answer = id;
			break;
		}
	}

	PuzzleOutput::Submit(2026, 6, 1, answer);
}

void Puzzle06_B_2026()
{
	const size_t maxEdges = 4;
	const size_t numCorners = 4;

	vector<SmallVector<int16_t, maxEdges>> edges;
	ParseEdges(&edges);

	vector<int16_t> corners;
	corners.reserve(numCorners);
	for (int16_t i = 0; i < static_cast<int16_t>(edges.size()); i++)
	{
		if (edges[i].size() == 2)
		{
			corners.push_back(i);
		}
	}

	int16_t firstCorner = corners[0];

	vector<int16_t> distancesFromFirstCorner;
	DistancesFrom(edges, firstCorner, &distancesFromFirstCorner);

	// find the nearest corner to our anchor corner
	int16_t secondCorner = -1;
	int16_t secondCornerDistance = numeric_limits<int16_t>::max();
	for (size_t i = 1; i < corners.size(); i++)
	{
		if (distancesFromFirstCorner[corners[i]] < secondCornerDistance)
		{
			secondCorner = corners[i];
			secondCornerDistance = distancesFromFirstCorner[corners[i]];
		}
	}

	vector<int16_t> distancesFromSecondCorner;
	DistancesFrom(edges, secondCorner, &distancesFromSecondCorner);
	assert(distancesFromSecondCorner.size() == distancesFromFirstCorner.size());

	// Assume grid is square!
	assert(
		(distancesFromFirstCorner[corners[1]] == distancesFromFirstCorner[corners[2]]) ||
		(distancesFromFirstCorner[corners[1]] == distancesFromFirstCorner[corners[3]]) ||
		(distancesFromFirstCorner[corners[2]] == distancesFromFirstCorner[corners[3]])
		);

	int16_t edgeLength = secondCornerDistance;

	assert((GridLocationFromDistances(0, edgeLength, edgeLength) == Vec2Short{ 0, 0 }));
	assert((GridLocationFromDistances(distancesFromFirstCorner[secondCorner], distancesFromSecondCorner[secondCorner], edgeLength) == Vec2Short{ edgeLength, 0 }));

	const vector<Vec2Short> referenceLightsRightSpace =
	{
		Vec2Short{ 47, 30 },
		Vec2Short{ 29, 59 },
		Vec2Short{ 56, 35 },
	};

	const vector<Vec2Short> referenceLightsWrongSpace =
	{
		GridLocationFromDistances(distancesFromFirstCorner[1], distancesFromSecondCorner[1], edgeLength),
		GridLocationFromDistances(distancesFromFirstCorner[2], distancesFromSecondCorner[2], edgeLength),
		GridLocationFromDistances(distancesFromFirstCorner[3], distancesFromSecondCorner[3], edgeLength),
	};

	const vector<Mat22> transforms =
	{
		Mat22{  1, 0, 0,  1 },
		Mat22{  1, 0, 0, -1 },
		Mat22{ -1, 0, 0,  1 },
		Mat22{ -1, 0, 0, -1 },

		Mat22{ 0,  1,  1, 0 },
		Mat22{ 0,  1, -1, 0 },
		Mat22{ 0, -1,  1, 0 },
		Mat22{ 0, -1, -1, 0 },
	};

	Vec2Short answerLocation;

	vector<Vec2Short> candidateLights(referenceLightsRightSpace.size());
	for (const Mat22& m : transforms)
	{
		RotatePoints(referenceLightsWrongSpace, m, &candidateLights);

		Vec2Short offset;
		if (IsConsistent(referenceLightsRightSpace, candidateLights, &offset))
		{
			answerLocation = GridLocationFromDistances(distancesFromFirstCorner[2026],
				distancesFromSecondCorner[2026],
				edgeLength);
			answerLocation = answerLocation * m;
			answerLocation = answerLocation - offset;
			break;
		}
	}

	char answerBuffer[32];
	sprintf(answerBuffer, "%d,%d", answerLocation.X, answerLocation.Y);

	PuzzleOutput::Submit(2026, 6, 2, answerBuffer);
}
