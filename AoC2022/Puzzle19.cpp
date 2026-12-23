#include "stdafx.h"

using namespace std;

namespace Puzzle19_2022_Types
{
	enum ResourceType : int
	{
		Ore,
		Clay,
		Obsidian,
		Geode,

		COUNT
	};

	struct Blueprint
	{
		int32_t Id;
		array<array<int32_t, ResourceType::COUNT>, ResourceType::COUNT> RobotCost;
		array<int32_t, ResourceType::COUNT> MaxRobots;
	};

	struct State
	{
		int32_t TimeLeft;
		int32_t RobotsTried;

		array<int32_t, ResourceType::COUNT> Stock;
		array<int32_t, ResourceType::COUNT> Robots;
	};


}

using namespace Puzzle19_2022_Types;

static bool ReadNextBlueprint(Blueprint* bp)
{
	if (PuzzleInput::NextLine() == false)
		return false;

	bp->Id = Parse::GetInt32();
	bp->RobotCost[ResourceType::Ore][ResourceType::Ore] = Parse::GetInt32();
	bp->RobotCost[ResourceType::Clay][ResourceType::Ore] = Parse::GetInt32();
	bp->RobotCost[ResourceType::Obsidian][ResourceType::Ore] = Parse::GetInt32();
	bp->RobotCost[ResourceType::Obsidian][ResourceType::Clay] = Parse::GetInt32();
	bp->RobotCost[ResourceType::Geode][ResourceType::Ore] = Parse::GetInt32();
	bp->RobotCost[ResourceType::Geode][ResourceType::Obsidian] = Parse::GetInt32();
	Parse::DiscardExpected(" obsidian.");

	for (int32_t robotType = ResourceType::Ore; robotType < ResourceType::COUNT; robotType++)
	{
		for (int32_t resourceType = ResourceType::Ore; resourceType < ResourceType::COUNT; resourceType++)
		{
			bp->MaxRobots[resourceType] = max(bp->RobotCost[robotType][resourceType], bp->MaxRobots[resourceType]);
		}
	}

	bp->MaxRobots[ResourceType::Geode] = numeric_limits<int32_t>::max();

	return true;
}

static int32_t MaxPossibleInTimeRemaining(int32_t timeLeft)
{
	int32_t timeAfterBuild = timeLeft - 1;
	if (timeAfterBuild < 1)
		return 0;

	return (timeAfterBuild * (timeAfterBuild + 1)) / 2;
}

static int32_t MaxGeodesCollected(const Blueprint& blueprint, int32_t startingTime)
{
	vector<State> exec;
	exec.reserve(startingTime);

	{
		State startingState = {};
		startingState.TimeLeft = startingTime;
		startingState.Robots[ResourceType::Ore] = 1;
		exec.push_back(startingState);
	}

	MaxValue<int32_t> maxGeodesCollected;
	while (exec.size() > 0)
	{
		State& current = exec.back();

		// Have we already done the best we can?
		{
			int32_t currentGeodes = current.Stock[ResourceType::Geode];
			int32_t guaranteedHarvest = current.Robots[ResourceType::Geode] * current.TimeLeft;
			int32_t potentialHarvest = MaxPossibleInTimeRemaining(current.TimeLeft);

			if (maxGeodesCollected >= (currentGeodes + guaranteedHarvest + potentialHarvest))
			{
				exec.pop_back();
				continue;
			}
		}

		if (current.RobotsTried == ResourceType::COUNT)
		{
			// If we've tried building everything, try building nothing
			const int32_t geodesCollected = current.Stock[ResourceType::Geode] + (current.Robots[ResourceType::Geode] * current.TimeLeft);
			maxGeodesCollected.Update(geodesCollected);

			exec.pop_back();
		}
		else
		{
			const int32_t robotType = current.RobotsTried++;

			if (current.Robots[robotType] >= blueprint.MaxRobots[robotType])
			{
				// Don't build more robots than we can use
				continue;
			}

			int32_t timeToWaitForAllStock = 0;
			for (int32_t resourceType = ResourceType::Ore; resourceType < ResourceType::COUNT; resourceType++)
			{
				const int32_t stockNeeded = blueprint.RobotCost[robotType][resourceType];
				if (stockNeeded == 0)
					continue;

				if (current.Robots[resourceType] == 0)
				{
					timeToWaitForAllStock = 10000; // Unable to build this robot - find prettier way
					break;
				}

				const int32_t stockInHand = current.Stock[resourceType];
				const int32_t stockToWaitFor = max(0, stockNeeded - stockInHand);
				const int32_t timeToWaitForResource = (stockToWaitFor + current.Robots[resourceType] - 1) / current.Robots[resourceType];
				timeToWaitForAllStock = max(timeToWaitForAllStock, timeToWaitForResource);
			}

			const int32_t timeToWaitAndBuild = timeToWaitForAllStock + 1;
			const int32_t timeLeft = current.TimeLeft - timeToWaitAndBuild;
			if (timeLeft > 0) // Different base case needed?
			{
				State newState = current;
				newState.RobotsTried = 0;
				newState.TimeLeft = timeLeft;

				for (int32_t resourceType = ResourceType::Ore; resourceType < ResourceType::COUNT; resourceType++)
				{
					newState.Stock[resourceType] += (current.Robots[resourceType] * timeToWaitAndBuild) - blueprint.RobotCost[robotType][resourceType];
				}

				newState.Robots[robotType]++;

				exec.push_back(newState);
				continue;
			}
		}
	}

	return maxGeodesCollected;
}

void Puzzle19_A_2022()
{
	int32_t answer = 0;
	while (true)
	{
		Blueprint bp = {};
		if (ReadNextBlueprint(&bp) == false)
			break;

		int32_t maximumGeodes = MaxGeodesCollected(bp, 24);

		int32_t qualityLevel = bp.Id * maximumGeodes;
		answer += qualityLevel;
	}

	PuzzleOutput::Submit(2022, 19, 1, answer);
}

void Puzzle19_B_2022()
{
	const size_t maxBlueprintsToCheck = 3;

	int32_t answer = 1;
	for (size_t i = 0; i < maxBlueprintsToCheck; i++)
	{
		Blueprint bp = {};
		bool readBlueprint = ReadNextBlueprint(&bp);
		assert(readBlueprint);
		(void)readBlueprint;

		int32_t maximumGeodes = MaxGeodesCollected(bp, 32);
		answer *= maximumGeodes;
	}

	PuzzleOutput::Submit(2022, 19, 2, answer);
}
