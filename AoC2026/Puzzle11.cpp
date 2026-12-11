#include "stdafx.h"

using namespace std;

static string dummy =
R"()";

namespace Puzzle11_2026_Types
{
	enum Opcode : uint32_t
	{
		Add = 0 << 1,
		Sub = 1 << 1,

		IfLessThan = 0b10 << 2,
		IfGreaterThan = 0b11 << 2,
	};

	struct Instruction
	{
		uint32_t Op;
		int64_t Val;
		int64_t Comp;
	};

	struct InclusiveRange
	{
		int64_t Lower = -(1ll << 48);
		int64_t Upper = 1ll << 48;
		int64_t Weight = 1;

		auto operator<=>(const InclusiveRange&) const = default;
	};
}

using namespace Puzzle11_2026_Types;

static vector<Instruction> ParseProgram()
{
	vector<Instruction> prog;

	while (PuzzleInput::NextLine())
	{
		Instruction inst = {};

		if (PuzzleInput::PeekChar() == '#')
		{
			PuzzleInput::DropLine();
			continue;
		}

		Parse::DiscardExpected("acc = ");
		if (PuzzleInput::PeekChar() == 'a')
		{
			inst.Op = Opcode::Add;
		
			Parse::DiscardExpected("acc + ");
			inst.Val = Parse::GetInt64();
		}
		else
		{
			inst.Op = Opcode::Sub;

			inst.Val = Parse::GetInt64();
			Parse::DiscardExpected(" - acc");
		}

		if (PuzzleInput::PeekChar() == ' ')
		{
			Parse::DiscardExpected(" if acc ");
			int test = PuzzleInput::GetChar();
			inst.Op |= (test == '<') ? Opcode::IfLessThan : Opcode::IfGreaterThan;
			inst.Comp = Parse::GetInt64();
		}

		prog.push_back(inst);
	}

	return prog;
}

static int64_t Execute(const vector<Instruction>&prog, int64_t acc)
{
	for (const Instruction& inst : prog)
	{
		switch (inst.Op)
		{
		case Opcode::Add:
			acc = acc + inst.Val;
			break;

		case Opcode::Sub:
			acc = inst.Val - acc;
			break;

		case Opcode::Add | Opcode::IfLessThan:
			if (acc < inst.Comp)
				acc = acc + inst.Val;
			break;

		case Opcode::Sub | Opcode::IfLessThan:
			if (acc < inst.Comp)
				acc = inst.Val - acc;
			break;

		case Opcode::Add | Opcode::IfGreaterThan:
			if (acc > inst.Comp)
				acc = acc + inst.Val;
			break;

		case Opcode::Sub | Opcode::IfGreaterThan:
			if (acc > inst.Comp)
				acc = inst.Val - acc;
			break;

		default:
			assert(false);
			break;
		}
	}

	return acc;
}

static InclusiveRange RangeAdd(const InclusiveRange& range, int64_t val)
{
	InclusiveRange newRange = range;

	newRange.Lower = range.Lower + val;
	newRange.Upper = range.Upper + val;

	assert(newRange.Lower <= newRange.Upper);
	return newRange;
}

static InclusiveRange RangeSub(const InclusiveRange& range, int64_t val)
{
	InclusiveRange newRange = range;

	newRange.Lower = val - range.Upper;
	newRange.Upper = val - range.Lower;

	assert(newRange.Lower <= newRange.Upper);
	return newRange;
}

static vector<InclusiveRange> SingleStep(const vector<Instruction>& prog, int64_t pc, const InclusiveRange& range)
{
	assert(range.Lower > -(1ll << 56));
	assert(range.Upper < (1ll << 56));
	assert(range.Lower <= range.Upper);

	vector<InclusiveRange> dstAccs;

	const Instruction& inst = prog[pc];
	switch (inst.Op)
	{
	case Opcode::Add:
		{
			InclusiveRange newRange = RangeAdd(range, inst.Val);
			dstAccs.push_back(newRange);
		}
		break;

	case Opcode::Sub:
		{
			InclusiveRange newRange = RangeSub(range, inst.Val);
			dstAccs.push_back(newRange);
		}
		break;

	case Opcode::Add | Opcode::IfLessThan:
		{
			if (range.Upper < inst.Comp)
			{
				InclusiveRange newRange = RangeAdd(range, inst.Val);
				dstAccs.push_back(newRange);
			}
			else if (range.Lower >= inst.Comp)
			{
				dstAccs.push_back(range);
			}
			else
			{
				InclusiveRange rangeBelow = range;
				rangeBelow.Upper = inst.Comp - 1;
				rangeBelow = RangeAdd(rangeBelow, inst.Val);
				dstAccs.push_back(rangeBelow);

				InclusiveRange rangeAbove = range;
				rangeAbove.Lower = inst.Comp;
				dstAccs.push_back(rangeAbove);
			}
		}
		break;

	case Opcode::Sub | Opcode::IfLessThan:
		{
			if (range.Upper < inst.Comp)
			{
				InclusiveRange newRange = RangeSub(range, inst.Val);
				dstAccs.push_back(newRange);
			}
			else if (range.Lower >= inst.Comp)
			{
				dstAccs.push_back(range);
			}
			else
			{
				InclusiveRange rangeBelow = range;
				rangeBelow.Upper = inst.Comp - 1;
				rangeBelow = RangeSub(rangeBelow, inst.Val);
				dstAccs.push_back(rangeBelow);

				InclusiveRange rangeAbove = range;
				rangeAbove.Lower = inst.Comp;
				dstAccs.push_back(rangeAbove);
			}
		}
		break;

	case Opcode::Add | Opcode::IfGreaterThan:
		{
			if (range.Upper <= inst.Comp)
			{
				dstAccs.push_back(range);
			}
			else if (range.Lower >= inst.Comp)
			{
				InclusiveRange newRange = RangeAdd(range, inst.Val);
				dstAccs.push_back(newRange);				
			}
			else
			{
				InclusiveRange rangeBelow = range;
				rangeBelow.Upper = inst.Comp;
				dstAccs.push_back(rangeBelow);

				InclusiveRange rangeAbove = range;
				rangeAbove.Lower = inst.Comp + 1;
				rangeAbove = RangeAdd(rangeAbove, inst.Val);
				dstAccs.push_back(rangeAbove);
			}
		}
		break;

	case Opcode::Sub | Opcode::IfGreaterThan:
		{
			if (range.Upper <= inst.Comp)
			{
				dstAccs.push_back(range);
			}
			else if (range.Lower > inst.Comp)
			{
				InclusiveRange newRange = RangeSub(range, inst.Val);
				dstAccs.push_back(newRange);
			}
			else
			{
				InclusiveRange rangeBelow = range;
				rangeBelow.Upper = inst.Comp;
				dstAccs.push_back(rangeBelow);

				InclusiveRange rangeAbove = range;
				rangeAbove.Lower = inst.Comp + 1;
				rangeAbove = RangeSub(rangeAbove, inst.Val);
				dstAccs.push_back(rangeAbove);
			}
		}
		break;

	default:
		assert(false);
		break;
	}

	return dstAccs;
}

//int64_t DEBUG_Coverage(const vector<InclusiveRange>& ranges)
//{
//	int64_t coverage = 0;
//	for (const InclusiveRange& range : ranges)
//	{
//		assert(range.Lower <= range.Upper);
//		coverage += range.Weight * (range.Upper - range.Lower + 1);
//	}
//	return coverage;
//}

static vector<InclusiveRange> MergeRanges(vector<InclusiveRange> srcRanges)
{
	assert(srcRanges.size() > 0);
	ranges::sort(srcRanges);

	vector<InclusiveRange> merged;
	merged.reserve(srcRanges.size());

	InclusiveRange active = srcRanges[0];
	for (size_t i = 1; i < srcRanges.size(); /*i++*/)
	{
		InclusiveRange next = srcRanges[i];

		assert(active.Lower <= active.Upper);
		assert(next.Lower <= next.Upper);

		if (next.Lower > active.Upper)
		{
			// next:          [----] -> [****]
			// active: [----]

			// We're done with the active range, move on to trying
			// to merge the next range

			merged.push_back(active);
			active = next;

			i++;
			continue;
		}

		if (active.Lower < next.Lower)
		{
			// next:      [-----]  ->     [-----]
			// active: [-----]         [-][**]

			// Slice off the front of the active range and re-try the merge with the
			// same next block.

			InclusiveRange rangeBefore = active;
			rangeBefore.Upper = next.Lower - 1;
			assert(rangeBefore.Lower <= rangeBefore.Upper);
			merged.push_back(rangeBefore);

			active.Lower = next.Lower;

			continue;
		}

		assert(active.Lower == next.Lower);

		if (active.Upper == next.Upper)
		{
			// next:   [-----] ->
			// active: [-----]    [*****]

			// Simple case, combine the weights and move onto the next block
			active.Weight += next.Weight;

			i++;
			continue;
		}

		if (next.Upper < active.Upper)
		{
			// next:   [--]     -> [--]
			// active: [-----]     [--][*]

			// Slice off the end of the active range to become our new active range,
			// and flush the combined starting range

			InclusiveRange startOfRange = next;
			startOfRange.Weight += active.Weight;
			assert(startOfRange.Lower <= startOfRange.Upper);
			merged.push_back(startOfRange);

			active.Lower = next.Upper + 1;
			assert(startOfRange.Lower <= startOfRange.Upper);

			i++;
			continue;
		}

		if (next.Upper > active.Upper)
		{
			// next:   [-------] -> [----][*]
			// active: [----]       [----]

			InclusiveRange endOfRange = next;
			endOfRange.Lower = active.Upper + 1;
			assert(endOfRange.Lower <= endOfRange.Upper);

			active.Weight += next.Weight;
			merged.push_back(active);

			active = endOfRange;

			i++;
			continue;
		}

		// Did we catch all cases?
		assert(false);
	}

	merged.push_back(active);

	//assert(DEBUG_Coverage(srcRanges) == DEBUG_Coverage(merged));

	return merged;
}

static void Puzzle11_A(const string& filename)
{
	(void)filename;
	//ifstream input(filename);
	istringstream input(dummy);

	vector<Instruction> prog = ParseProgram();

	int64_t answer = Execute(prog, 2026);

	printf("[2026] Puzzle11_A: %" PRId64 "\n", answer);
}

static void Puzzle11_B(const string& filename)
{
	(void)filename;
	//ifstream input(filename);
	istringstream input(dummy);

	vector<Instruction> prog = ParseProgram();

	vector<InclusiveRange> accs;
	accs.push_back({});

	for (int64_t pc = 0; pc < (int64_t)prog.size(); pc++)
	{
		vector<InclusiveRange> newAccs;
		newAccs.reserve(accs.size() + (accs.size() / 2));

		for (const InclusiveRange& range : accs)
		{
			vector<InclusiveRange> split = SingleStep(prog, pc, range);
			ranges::copy(split, back_inserter(newAccs));
		}

		vector<InclusiveRange> merged = MergeRanges(newAccs);
		accs = move(merged);
	}

	const int64_t lookingFor = 2026;

	int64_t answer = 0;
	for (const InclusiveRange& r : accs)
	{
		if ((lookingFor >= r.Lower) && (lookingFor <= r.Upper))
		{
			answer += r.Weight;
		}
	}

	printf("[2026] Puzzle11_B: %" PRId64 "\n", answer);
}

void Puzzle11_A_2026()
{
	Puzzle11_A(R"(z:\AoCInput\2026\Puzzle11.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 11, 1, answer);
}

void Puzzle11_B_2026()
{
	Puzzle11_B(R"(z:\AoCInput\2026\Puzzle11.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 11, 2, answer);
}
