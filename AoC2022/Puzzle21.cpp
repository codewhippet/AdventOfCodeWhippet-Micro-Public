#include "stdafx.h"

using namespace std;

namespace Puzzle21_2022_Types
{
	struct Polynomial
	{
		double C0 = 0.0;
		double C1 = 0.0;
	};

	struct Monkey
	{
		Polynomial Value;
		int32_t A = -1;
		int32_t B = -1;
		int32_t Unlocks = -1;
		char Operation = '\0';
		int8_t WaitingFor = 0;
	};

	Polynomial operator+(const Polynomial& a, const Polynomial& b)
	{
		Polynomial result = a;

		result.C0 = a.C0 + b.C0;
		result.C1 = a.C1 + b.C1;

		return result;
	}

	Polynomial operator-(const Polynomial& a, const Polynomial& b)
	{
		Polynomial result = a;

		result.C0 = a.C0 - b.C0;
		result.C1 = a.C1 - b.C1;

		return result;
	}

	Polynomial operator*(const Polynomial& a, const Polynomial& b)
	{
		Polynomial result;

		assert((a.C1 == 0.0) || (b.C1 == 0.0));

		result.C0 = a.C0 * b.C0;
		result.C1 = (a.C0 * b.C1) + (a.C1 * b.C0);

		return result;
	}

	Polynomial operator/(const Polynomial& a, const Polynomial& b)
	{
		Polynomial result;

		if (b.C0 != 0.0)
		{
			result.C0 += a.C0 / b.C0;
			result.C1 += a.C1 / b.C0;
		}

		if (b.C1 != 0.0)
		{
			result.C0 += a.C1 / b.C1;
		}

		return result;
	}
}

using namespace Puzzle21_2022_Types;

static int32_t NameToId(const char* name)
{
	int32_t id = 0;
	for (const char* c = name; *c; c++)
	{
		id = (id * 26) + (*c - 'a');
	}
	return id;
}

static int32_t ReadId()
{
	int32_t id = 0;
	while (isalpha(PuzzleInput::PeekChar()))
	{
		id = (id * 26) + (PuzzleInput::GetChar() - 'a');
	}
	return id;
}

static void ReadPuzzle(HashMap<int32_t, Monkey>* monkeys)
{
	while (PuzzleInput::NextLine())
	{
		int32_t monkeyName = ReadId();
		Parse::DiscardExpected(": ");

		Monkey& monkey = (*monkeys)[monkeyName];
		if (isdigit(PuzzleInput::PeekChar()))
		{
			monkey.Value.C0 = Parse::GetInt32();
		}
		else
		{
			monkey.A = ReadId();
			Parse::DiscardExpected(" ");
			monkey.Operation = static_cast<char>(PuzzleInput::GetChar());
			Parse::DiscardExpected(" ");
			monkey.B = ReadId();
			monkey.WaitingFor = 2;
			assert((*monkeys)[monkey.A].Unlocks == -1);
			assert((*monkeys)[monkey.B].Unlocks == -1);
			(*monkeys)[monkey.A].Unlocks = monkeyName;
			(*monkeys)[monkey.B].Unlocks = monkeyName;
		}
	}
}

static void EvaluateMonkeys(HashMap<int32_t, Monkey>* monkeyPtr)
{
	HashMap<int32_t, Monkey>& monkeys = *monkeyPtr;

	const size_t maxEvalQueue = 2 * 1024;
	vector<int32_t> queue;
	queue.reserve(maxEvalQueue);

	ranges::copy(monkeys
		| views::filter([](const auto& p)
			{
				return p.second.WaitingFor == 0;
			})
		| views::keys,
		back_inserter(queue));

	while (queue.size() > 0)
	{
		int32_t monkeyName = queue.back();
		Monkey& thisMonkey = monkeys.At(monkeyName);
		queue.pop_back();

		if (thisMonkey.Operation != '\0')
		{
			const Polynomial& aValue = monkeys.At(thisMonkey.A).Value;
			const Polynomial& bValue = monkeys.At(thisMonkey.B).Value;

			Polynomial result;
			switch (thisMonkey.Operation)
			{
			case '+':
				result = aValue + bValue;
				break;
			case '-':
				result = aValue - bValue;
				break;
			case '*':
				result = aValue * bValue;
				break;
			case '/':
				result = aValue / bValue;
				break;
			}

			monkeys[monkeyName].Value = result;
		}

		if (thisMonkey.Unlocks != -1)
		{
			int32_t unlock = thisMonkey.Unlocks;
			if (--monkeys.At(unlock).WaitingFor == 0)
			{
				queue.push_back(unlock);
			}
		}
	}
}

void Puzzle21_A_2022()
{
	const size_t monkeyMapSize = 4 * 1024;
	HashMap<int32_t, Monkey> monkeys(monkeyMapSize, -1);
	ReadPuzzle(&monkeys);

	EvaluateMonkeys(&monkeys);

	const Polynomial& rootValue = monkeys.At(NameToId("root")).Value;
	int64_t answer = (int64_t)rootValue.C0;

	PuzzleOutput::Submit(2022, 21, 1, answer);
}

void Puzzle21_B_2022()
{
	const size_t monkeyMapSize = 4 * 1024;
	HashMap<int32_t, Monkey> monkeys(monkeyMapSize, -1);
	ReadPuzzle(&monkeys);

	monkeys[NameToId("humn")].Value = Polynomial{ 0.0, 1.0 };

	EvaluateMonkeys(&monkeys);

	const Polynomial& aValue = monkeys.At(monkeys[NameToId("root")].A).Value;
	const Polynomial& bValue = monkeys.At(monkeys[NameToId("root")].B).Value;

	int64_t answer = (int64_t)((aValue.C0 - bValue.C0) / (bValue.C1 - aValue.C1));

	PuzzleOutput::Submit(2022, 21, 2, answer);
}
