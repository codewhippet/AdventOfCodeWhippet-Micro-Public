#include "stdafx.h"

using namespace std;

namespace Puzzle18_2022_Types
{
	struct Volume
	{
		Volume(const Vec3Int& dimensions)
			: Dimensions(dimensions)
		{
			Data.resize(Dimensions.X * Dimensions.Y * Dimensions.Z);
		}

		const uint8_t &operator[](const Vec3Int &v) const
		{
			return Data[(Dimensions.X * Dimensions.Y * v.Z) + (Dimensions.X * v.Y) + (v.X)];
		}

		uint8_t &operator[](const Vec3Int &v)
		{
			return Data[(Dimensions.X * Dimensions.Y * v.Z) + (Dimensions.X * v.Y) + (v.X)];
		}

		Vec3Int Dimensions;
		vector<uint8_t> Data;
	};

	struct Cube : ICustomIterator<Vec3Int>
	{
		Vec3Int Begin;
		Vec3Int End;

		Cube(const Vec3Int &begin, const Vec3Int &end)
			: Begin(begin)
			, End(end)
		{
		}

		virtual NextValueResult Ctor(Vec3Int *v) override
		{
			*v = Begin;
			return CheckForEnd(v);
		}

		virtual NextValueResult Next(Vec3Int *v) override
		{
			assert((*v != Vec3Int{ Begin.X, Begin.Y, End.Z }));
			if (++v->X == End.X)
			{
				v->X = Begin.X;
				if (++v->Y == End.Y)
				{
					v->Y = Begin.Y;
					v->Z++;
				}
			}

			return CheckForEnd(v);
		}

		NextValueResult CheckForEnd(const Vec3Int *v) const
		{
			return *v == Vec3Int{ Begin.X, Begin.Y, End.Z } ? NextValueResult::NoMoreValues : NextValueResult::MoreValuesAvailable;
		}

		bool operator==(const Cube&) const = default;
	};
}

using namespace Puzzle18_2022_Types;

static Volume ReadVolume()
{
	// We pad the cube with an extra two layers around everything:
	// * Anything over 1 is required for flood fill to be guaranteed to work
	// * At least 2 are required for the exposed face calculation to work
	const Vec3Int padding{ 2, 2, 2 };
	const Vec3Int volumeSize{ 26, 26, 26 };

	Volume volume(volumeSize);

	while (PuzzleInput::NextLine())
	{
		Vec3Int v{ Parse::GetInt32(), Parse::GetInt32(), Parse::GetInt32() };
		volume[v + padding] = 1;
	}

	return volume;
}

static int32_t CountExposedFaces(const Volume& volume, int cubeType)
{
	int32_t emptyNeighbours = 0;
	for (const Vec3Int& v : CustomRange<Cube>(Vec3Int{ 1, 1, 1 }, volume.Dimensions - Vec3Int{ 1, 1, 1 }))
	{
		if (volume[v] == cubeType)
		{
			emptyNeighbours += static_cast<int32_t>(ranges::count_if(Vec3Int::CardinalDirections() | views::transform([&](const auto& dir) { return v + dir; }),
				[&](const auto& cube)
				{
					return volume[cube] != cubeType;
				}));
		}
	}
	return emptyNeighbours;
}

void Puzzle18_A_2022()
{
	Volume volume = ReadVolume();
	int32_t answer = CountExposedFaces(volume, 1);

	PuzzleOutput::Submit(2022, 18, 1, answer);
}

void Puzzle18_B_2022()
{
	Volume volume = ReadVolume();

	// Flood fill around the droplet
	const size_t queueSize = 512;
	array<vector<Vec3Int>, 2> queues;
	queues[0].reserve(queueSize);
	queues[1].reserve(queueSize);

	queues[0].push_back({});
	volume[{}] = 2;

	for (int32_t i = 0; i < numeric_limits<int32_t>::max(); i++)
	{
		const vector<Vec3Int>& currentQueue = queues[i & 1];
		vector<Vec3Int>& nextQueue = queues[1 - (i & 1)];
		if (currentQueue.empty())
			break;

		nextQueue.clear();
		for (const Vec3Int& cube : currentQueue)
		{
			for (const Vec3Int& dir : Vec3Int::CardinalDirections())
			{
				Vec3Int n = cube + dir;

				// Don't go outside the volume
				if ((n.X < 0) || (n.Y < 0) || (n.Z < 0) || (n.X >= volume.Dimensions.X) || (n.Y >= volume.Dimensions.Y) || (n.Z >= volume.Dimensions.Z))
					continue;

				// Don't overlap lava and ignore already visited
				if (volume[n] == 0)
				{
					nextQueue.push_back(n);
					volume[n] = 2;
				}
			}
		}
	}

	int32_t answer = CountExposedFaces(volume, 2);

	PuzzleOutput::Submit(2022, 18, 2, answer);
}
