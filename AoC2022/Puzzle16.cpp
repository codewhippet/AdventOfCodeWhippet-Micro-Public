#include "stdafx.h"

using namespace std;

namespace Puzzle16_2022_Types
{
	struct Puzzle
	{
		int32_t StartingValve;
		int32_t NumberOfUsefulValves = 0;
		vector<int32_t> ValveFlowRates;
		vector<vector<int32_t>> ValveToValveDistance;
	};

	struct SearchNode
	{
		int32_t CurrentValve;
		int32_t PressureReleased;
		int32_t MinutesRemaining;
		int32_t OpenValves;

		int32_t NextValve;
	};
}

using namespace Puzzle16_2022_Types;

static Puzzle ReadPuzzle()
{
	const size_t maxExpectedValves = 64;
	const size_t maxExpectedUsefulValves = 20;
	
	Puzzle puzzle;
	puzzle.ValveFlowRates.reserve(maxExpectedUsefulValves);
	puzzle.ValveToValveDistance.resize(maxExpectedUsefulValves, vector<int32_t>(maxExpectedUsefulValves, numeric_limits<int32_t>::max()));

	NameDictionary valveIds(128);

	vector<int32_t> usefulValveIndices;
	usefulValveIndices.reserve(maxExpectedUsefulValves);

	vector<vector<int32_t>> edges;
	edges.reserve(maxExpectedValves);

	vector<char> line(128);
	while (PuzzleInput::NextLine())
	{
		int32_t lineLength = Parse::ReadNonEmptyLine(line.data(), line.size());

		line[8] = '\0';
		string_view valveName{ &line[6], 2 };

		int32_t valveId = valveIds.IdFromName(valveName.data());
		int32_t valveFlow = Parse::GetInt32(&line[23]);
		
		assert((valveName != "AA"sv) || (valveFlow == 0));

		const char* neighbours = &line[48];
		while (isupper(*neighbours) == false)
			neighbours++;

		edges.resize(max<int32_t>((int32_t)edges.size(), valveId + 1));
		edges[valveId].reserve((lineLength - 49) / 3);
		for (const auto& r : string_view{ neighbours } | views::lazy_split(", "sv))
		{
			auto c = r | views::common;
			string neighbourId(c.begin(), c.end());
			edges[valveId].push_back(valveIds.IdFromName(neighbourId.c_str()));
		}

		const bool startingValve = (valveName == "AA"sv);
		if (startingValve || (valveFlow > 0))
		{
			if (startingValve)
			{
				puzzle.StartingValve = static_cast<int32_t>(usefulValveIndices.size());
			}

			puzzle.NumberOfUsefulValves++;

			usefulValveIndices.push_back(valveId);
			puzzle.ValveFlowRates.push_back(valveFlow);
		}
	}

	//
	// https://en.wikipedia.org/wiki/Floyd%E2%80%93Warshall_algorithm
	//

	vector<vector<int32_t>> distances{ edges.size() };
	ranges::for_each(distances,
		[&](auto& v)
		{
			v.resize(edges.size());
			ranges::fill(v, (int32_t)(numeric_limits<int32_t>::max() / 2));
		});

	for (int32_t i = 0; i < (int32_t)edges.size(); i++)
	{
		for (int32_t j : edges[i])
		{
			distances[i][j] = 1;
		}
	}
	for (int32_t i = 0; i < (int32_t)edges.size(); i++)
	{
		distances[i][i] = 0;
	}

	for (int32_t k = 0; k < (int32_t)edges.size(); k++)
	{
		for (int32_t i = 0; i < (int32_t)edges.size(); i++)
		{
			for (int32_t j = 0; j < (int32_t)edges.size(); j++)
			{
				int32_t& dist_ij = distances[i][j];
				const int32_t dist_ik = distances[i][k];
				const int32_t dist_kj = distances[k][j];

				if (dist_ij > (dist_ik + dist_kj))
				{
					dist_ij = dist_ik + dist_kj;
				}
			}
		}
	}

	for (size_t i = 0; i < usefulValveIndices.size(); i++)
	{
		for (size_t j = 0; j < usefulValveIndices.size(); j++)
		{
			const int32_t valveA = usefulValveIndices[i];
			const int32_t valveB = usefulValveIndices[j];
			puzzle.ValveToValveDistance[i][j] = distances[valveA][valveB];
			puzzle.ValveToValveDistance[j][i] = distances[valveB][valveA];
		}
	}

	return puzzle;
}

static int32_t FindMaximumPressure(const Puzzle& puzzle, int32_t minutesRemaining)
{
	vector<SearchNode> stack;
	stack.reserve(puzzle.NumberOfUsefulValves);

	{
		SearchNode startingState{};
		startingState.CurrentValve = puzzle.StartingValve;
		startingState.MinutesRemaining = minutesRemaining;
		startingState.OpenValves = 1 << puzzle.StartingValve;
		startingState.PressureReleased = 0;
		startingState.NextValve = 0;

		stack.push_back(startingState);
	}

	MaxValue<int32_t> maxPressure;
	while (stack.size() > 0)
	{
		SearchNode& topOfStack = stack.back();
		maxPressure.Update(topOfStack.PressureReleased);

		if (topOfStack.NextValve == puzzle.NumberOfUsefulValves)
		{
			stack.pop_back();
			continue;
		}

		// Go through the unopened valves
		while (topOfStack.NextValve < puzzle.NumberOfUsefulValves)
		{
			int32_t nextValveId = topOfStack.NextValve++;
			int32_t nextValve = 1ll << nextValveId;
			if (topOfStack.OpenValves & nextValve)
			{
				continue;
			}

			int32_t travelAndOpeningTime = puzzle.ValveToValveDistance[topOfStack.CurrentValve][nextValveId] + 1;
			if (topOfStack.MinutesRemaining > travelAndOpeningTime)
			{
				int32_t timeAfterTravelAndOpening = topOfStack.MinutesRemaining - travelAndOpeningTime;

				int32_t openingWillReleasePressureOf = timeAfterTravelAndOpening * puzzle.ValveFlowRates[nextValveId];

				SearchNode nextState;
				nextState.OpenValves = topOfStack.OpenValves | nextValve;
				nextState.PressureReleased = topOfStack.PressureReleased + openingWillReleasePressureOf;
				nextState.MinutesRemaining = timeAfterTravelAndOpening;
				nextState.CurrentValve = nextValveId;
				nextState.NextValve = 0;

				stack.push_back(nextState);

				break;
			}
		}
	}

	return maxPressure;
}

static void FindMaximumPressureCombinations(const Puzzle& puzzle, int32_t minutesRemaining, HashMap<int32_t, int32_t>* pressureCombinations)
{
	vector<SearchNode> stack;
	stack.reserve(puzzle.NumberOfUsefulValves);

	{
		SearchNode startingState{};
		startingState.CurrentValve = puzzle.StartingValve;
		startingState.MinutesRemaining = minutesRemaining;
		startingState.OpenValves = 1 << puzzle.StartingValve;
		startingState.PressureReleased = 0;
		startingState.NextValve = 0;

		stack.push_back(startingState);
	}

	while (stack.size() > 0)
	{
		SearchNode& topOfStack = stack.back();

		// Have we found a new best combination?
		int32_t existingMaximum = pressureCombinations->FindOrDefault(topOfStack.OpenValves, 0);
		if (topOfStack.PressureReleased > existingMaximum)
		{
			pressureCombinations->Set(topOfStack.OpenValves, topOfStack.PressureReleased);
		}

		if (topOfStack.NextValve == puzzle.NumberOfUsefulValves)
		{
			stack.pop_back();
			continue;
		}

		// Go through the unopened valves
		while (topOfStack.NextValve < puzzle.NumberOfUsefulValves)
		{
			int32_t nextValveId = topOfStack.NextValve++;
			int32_t nextValve = 1ll << nextValveId;
			if (topOfStack.OpenValves & nextValve)
			{
				continue;
			}

			int32_t travelAndOpeningTime = puzzle.ValveToValveDistance[topOfStack.CurrentValve][nextValveId] + 1;
			if (topOfStack.MinutesRemaining > travelAndOpeningTime)
			{
				int32_t timeAfterTravelAndOpening = topOfStack.MinutesRemaining - travelAndOpeningTime;

				int32_t openingWillReleasePressureOf = timeAfterTravelAndOpening * puzzle.ValveFlowRates[nextValveId];

				SearchNode nextState;
				nextState.OpenValves = topOfStack.OpenValves | nextValve;
				nextState.PressureReleased = topOfStack.PressureReleased + openingWillReleasePressureOf;
				nextState.MinutesRemaining = timeAfterTravelAndOpening;
				nextState.CurrentValve = nextValveId;
				nextState.NextValve = 0;

				stack.push_back(nextState);

				break;
			}
		}
	}
}

void Puzzle16_A_2022()
{
	Puzzle puzzle = ReadPuzzle();

	int32_t answer = FindMaximumPressure(puzzle, 30);

	PuzzleOutput::Submit(2022, 16, 1, answer);
}

void Puzzle16_B_2022()
{
	Puzzle puzzle = ReadPuzzle();

	HashMap<int32_t, int32_t> pressureCombinationMap(8 * 1024, 0);
	FindMaximumPressureCombinations(puzzle, 26, &pressureCombinationMap);

	vector<pair<int32_t, int32_t>> pressureCombinations;
	pressureCombinations.reserve(pressureCombinationMap.Size());
	ranges::copy(pressureCombinationMap, back_inserter(pressureCombinations));

	const int32_t startingValve = 1 << puzzle.StartingValve;

	int32_t answer = 0;
	for (int32_t me = 0; me < (int32_t)pressureCombinations.size(); me++)
	{
		int32_t myContribution = pressureCombinations[me].second;
		for (int32_t elephant = me + 1; elephant < (int32_t)pressureCombinations.size(); elephant++)
		{
			// Don't bother checking for distinct combination if it's not an improvement
			int32_t elephantContribution = pressureCombinations[elephant].second;
			if (myContribution + elephantContribution < answer)
				continue;

			// For all combinations where we're not touching the same valves
			// (starting valve is 'open' in all cases)
			int32_t checkDistinct = pressureCombinations[me].first & pressureCombinations[elephant].first & ~startingValve;
			if (checkDistinct == 0)
			{
				answer = myContribution + elephantContribution;
			}
		}
	}

	PuzzleOutput::Submit(2022, 16, 2, answer);
}
