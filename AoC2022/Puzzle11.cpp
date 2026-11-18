#include "stdafx.h"

using namespace std;

namespace Puzzle11_2022_Types
{
	struct Monkey
	{
		deque<int32_t> Items;
		function<int64_t(int64_t)> Operation;
		int32_t Div = 0;
		int32_t ThrowOnTrue = -1;
		int32_t ThrowOnFalse = -1;

		int32_t InspectionCount = 0;
	};

	template <typename CLASS, auto MEMBER>
	struct GetMember
	{
		auto operator()(const shared_ptr<CLASS> &ptr) const
		{
			return (ptr.get())->*MEMBER;
		}
	};
}

using namespace Puzzle11_2022_Types;

static vector<shared_ptr<Monkey>> ReadMonkeys()
{
	vector<shared_ptr<Monkey>> monkeys;

	shared_ptr<Monkey> currentMonkey;
	while (PuzzleInput::NextLine())
	{
		Parse::DiscardExpected("Monkey ");
		currentMonkey = make_shared<Monkey>();
		monkeys.push_back(currentMonkey);
		PuzzleInput::DropLine();
		PuzzleInput::NextLine();

		Parse::DiscardExpected("  Starting items: ");
		while (PuzzleInput::PeekChar() != '\n')
		{
			currentMonkey->Items.push_back(Parse::GetInt32());
		}
		PuzzleInput::DropLine();
		PuzzleInput::NextLine();

        Parse::DiscardExpected("  Operation: new = old ");
        {
            array<char, 16> operation;
            Parse::ReadNonEmptyLine(operation.data(), operation.size());
            if (operation.data() == "* old"sv)
            {
                // Special case because we don't have a generalised eval mechanism and there aren't enough cases to write a full parser for arbitrary expressions
                currentMonkey->Operation = [](int64_t v) { return v * v; };
            }
            else
            {
				int opcode = operation[0];
				int32_t operand = Parse::GetInt32(operation.data());
                switch (opcode)
                {
                case '+':
                    currentMonkey->Operation = [operand](int64_t v) { return v + operand; };
                    break;
                case '*':
                    currentMonkey->Operation = [operand](int64_t v) { return v * operand; };
                    break;
                default:
                    assert(false);
                }
            }
        }
		PuzzleInput::NextLine();

		Parse::DiscardExpected("  Test:");
		currentMonkey->Div = Parse::GetInt32();
		PuzzleInput::NextLine();

		Parse::DiscardExpected("    If true:");
		currentMonkey->ThrowOnTrue = Parse::GetInt32();
		PuzzleInput::NextLine();

		Parse::DiscardExpected("    If false:");
		currentMonkey->ThrowOnFalse = Parse::GetInt32();
		PuzzleInput::NextLine();
	}

	return monkeys;
}

void Puzzle11_A_2022()
{
	const int32_t rounds = 20;

	vector<shared_ptr<Monkey>> monkeys = ReadMonkeys();

	for (int32_t i = 0; i < rounds; i++)
	{
		for (const shared_ptr<Monkey> &m : monkeys)
		{
			while (!m->Items.empty())
			{
				int32_t itemWorry = m->Items.front();
				m->Items.pop_front();

				itemWorry = static_cast<int32_t>(m->Operation(itemWorry)); // As monkey inspects item

				m->InspectionCount++;

				itemWorry /= 3; // After inspection is complete

				bool test = (itemWorry % m->Div) == 0;
				if (test)
				{
					monkeys[m->ThrowOnTrue]->Items.push_back(itemWorry);
				}
				else
				{
					monkeys[m->ThrowOnFalse]->Items.push_back(itemWorry);
				}
			}
		}
	}

	vector<int32_t> results;
	ranges::copy(monkeys | views::transform(GetMember<Monkey, &Monkey::InspectionCount>{}), back_inserter(results));
	ranges::make_heap(results);

	int32_t answer = results.front();
	ranges::pop_heap(results);
	answer *= results.front();

	PuzzleOutput::Submit(2022, 11, 1, answer);
}

void Puzzle11_B_2022()
{
	const int32_t rounds = 10000;

	vector<shared_ptr<Monkey>> monkeys = ReadMonkeys();

	int32_t reduction = ranges::fold_left(monkeys | views::transform(GetMember<Monkey, &Monkey::Div>{}), 1, multiplies{});

	for (int32_t i = 0; i < rounds; i++)
	{
		for (const shared_ptr<Monkey> &m : monkeys)
		{
			while (!m->Items.empty())
			{
				int64_t itemWorry64 = m->Items.front();
				m->Items.pop_front();

				itemWorry64 = m->Operation(itemWorry64); // As monkey inspects item

				m->InspectionCount++;

				int32_t itemWorry = static_cast<int32_t>(itemWorry64 % reduction); // After inspection is complete

				bool test = (itemWorry % m->Div) == 0;
				if (test)
				{
					monkeys[m->ThrowOnTrue]->Items.push_back(itemWorry);
				}
				else
				{
					monkeys[m->ThrowOnFalse]->Items.push_back(itemWorry);
				}
			}
		}
	}

	vector<int32_t> results;
	ranges::copy(monkeys | views::transform(GetMember<Monkey, &Monkey::InspectionCount>{}), back_inserter(results));
	ranges::make_heap(results);

	int64_t answer = results.front();
	ranges::pop_heap(results);
	answer *= results.front();

	PuzzleOutput::Submit(2022, 11, 2, answer);
}
