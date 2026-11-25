#include "stdafx.h"

using namespace std;

namespace Puzzle15_2022_Types
{
	struct Sensor
	{
		Vec2Int Position;
		Vec2Int NearestBeacon;
		int32_t Range;
	};

	struct Range
	{
		int32_t Begin;
		int32_t End;

		auto operator<=>(const Range&) const = default;
	};
}

using namespace Puzzle15_2022_Types;

static vector<Sensor> CreateSensors()
{
	const size_t expectedNumSensors = 32;
	vector<Sensor> sensors;
	sensors.reserve(expectedNumSensors);

	while (PuzzleInput::NextLine())
	{
		Sensor s;
		s.Position = Vec2Int{ Parse::GetInt32(), Parse::GetInt32() };
		s.NearestBeacon = Vec2Int{ Parse::GetInt32(), Parse::GetInt32() };
		s.Range = ManhattanDistance(s.Position, s.NearestBeacon);

		sensors.push_back(s);
	}

	return sensors;
}

static bool SensorRangeAtRow(const Sensor& sensor, int32_t row, Range* range)
{
	if (abs(sensor.Position.Y - row) > sensor.Range)
	{
		return false;
	}

	*range = {};
	range->Begin = (sensor.Position.X - sensor.Range) + abs(sensor.Position.Y - row);
	range->End = (sensor.Position.X + sensor.Range) - abs(sensor.Position.Y - row) + 1;

	return range->Begin < range->End;
}

static vector<Range> MergeRanges(vector<Range> sourceRanges)
{
	vector<Range> destRanges;
	destRanges.reserve(sourceRanges.size());

	ranges::sort(sourceRanges);

	Range currentRange = sourceRanges[0];
	for (size_t i = 1; i < sourceRanges.size(); i++)
	{
		const Range& nextRange = sourceRanges[i];
		if (nextRange.Begin > currentRange.End)
		{
			destRanges.push_back(currentRange);
			currentRange = nextRange;
		}
		else
		{
			currentRange.End = max(currentRange.End, nextRange.End);
		}
	}
	destRanges.push_back(currentRange);

	return destRanges;
}

void Puzzle15_A_2022()
{
	const int32_t testLine = 2000000;

	vector<Sensor> sensors = CreateSensors();

	vector<Range> ranges;
	ranges.reserve(sensors.size());
	for (const Sensor& sensor : sensors)
	{
		Range range;
		if (SensorRangeAtRow(sensor, testLine, &range))
		{
			ranges.push_back(range);
		}
	}

	vector<Range> mergedRanges = MergeRanges(ranges);

	int32_t answer = 0;
	for (const Range& range : mergedRanges)
	{
		answer += range.End - range.Begin;
	}

	PuzzleOutput::Submit(2022, 15, 1, answer);
}

void Puzzle15_B_2022()
{
	vector<Sensor> sensors = CreateSensors();

	vector<int32_t> xDps;
	vector<int32_t> yDps;
	for (const auto& sensor : sensors)
	{
		Vec2Int farPlane = sensor.Position + Vec2Int{ 1, 0 } * sensor.Range;
		Vec2Int nearPlane = sensor.Position - Vec2Int{ 1, 0 } * sensor.Range;

		xDps.push_back(farPlane.X + farPlane.Y);
		xDps.push_back(nearPlane.X + nearPlane.Y);

		yDps.push_back(farPlane.X - farPlane.Y);
		yDps.push_back(nearPlane.X - nearPlane.Y);
	}

	ranges::sort(xDps);
	ranges::sort(yDps);

	Vec2Int beaconDps;

	vector<int32_t> xDiffs;
	vector<int32_t> yDiffs;
	for (size_t i = 1; i < xDps.size(); i++)
	{
		if ((xDps[i] - xDps[i - 1]) == 2)
			beaconDps.X = xDps[i] + 1;
		if ((yDps[i] - yDps[i - 1]) == 2)
			beaconDps.Y = yDps[i] + 1;
	}

	Vec2Int beaconLocation;
	beaconLocation.Y = (beaconDps.X - beaconDps.Y) / 2;
	beaconLocation.X = beaconDps.X - beaconLocation.Y;

	int64_t answer = 4000000;
	answer *= beaconLocation.X;
	answer += beaconLocation.Y;

	PuzzleOutput::Submit(2022, 15, 2, answer);
}
