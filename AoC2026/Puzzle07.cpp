#include "stdafx.h"

using namespace std;

namespace Puzzle07_2026_Types
{
	struct Term
	{
		float Weight;
		int32_t VariableName;
		Vec2Int Value;

		auto operator<=>(const Term&) const = default;
	};

	struct Equation
	{
		int32_t LHS;
		vector<Term> Terms;

		auto operator<=>(const Equation&) const = default;
	};

	struct SystemOfEquations
	{
		NameDictionary VariableNames{ 2 * 1024 };
		map<int32_t, set<Equation>> Equations;
		vector<Vec2Int> Values;
	};

	struct Vec2Double
	{
		double X = 0.0;
		double Y = 0.0;
	};

	struct Row
	{
		map<string, double> Coefficients;
		Vec2Double Value;
	};

	struct GaussianSystem
	{
		vector<string> Variables;
		vector<Row> Rows;
		map<string, Vec2Double> Values;
	};
}

using namespace Puzzle07_2026_Types;

static string ReadId()
{
	string id;
	while (isupper(PuzzleInput::PeekChar()))
	{
		id += static_cast<char>(PuzzleInput::GetChar());
	}
	return id;
}

static Point2 ReadVec()
{
	Point2 v;
	v.X = Parse::GetInt32();
	v.Y = Parse::GetInt32();
	return v;
}

static Vec2Int ReadVec____NEW()
{
	Vec2Int v;
	v.X = Parse::GetInt32();
	v.Y = Parse::GetInt32();
	return v;
}

static void FormEquationsFromBetweenRelationship(const string& mid, const string& a, const string& b, SystemOfEquations* p)
{
	int32_t idMid = p->VariableNames.IdFromName(mid.c_str());
	int32_t idA = p->VariableNames.IdFromName(a.c_str());
	int32_t idB = p->VariableNames.IdFromName(b.c_str());

	{
		Equation eq;
		eq.LHS = idMid;
		eq.Terms.push_back({ 0.5, idA });
		eq.Terms.push_back({ 0.5, idB });
		p->Equations[eq.LHS].insert(eq);
	}

	{
		Equation eq;
		eq.LHS = idA;
		eq.Terms.push_back({ 2.0, idMid });
		eq.Terms.push_back({ -1.0, idB });
		p->Equations[eq.LHS].insert(eq);
	}

	{
		Equation eq;
		eq.LHS = idB;
		eq.Terms.push_back({ 2.0, idMid });
		eq.Terms.push_back({ -1.0, idA });
		p->Equations[eq.LHS].insert(eq);
	}
}

static void FormEquationsFromFromRelationship(const string& from, const string& to, const Vec2Int& offset, SystemOfEquations* p)
{
	int32_t idFrom = p->VariableNames.IdFromName(from.c_str());
	int32_t idTo = p->VariableNames.IdFromName(to.c_str());

	{
		Equation eq;
		eq.LHS = idTo;
		eq.Terms.push_back({ 1.0, idFrom });
		eq.Terms.push_back({ 1.0, -1, offset });
		p->Equations[eq.LHS].insert(eq);
	}
	{
		Equation eq;
		eq.LHS = idFrom;
		eq.Terms.push_back({ 1.0, idTo });
		eq.Terms.push_back({ 1.0, -1, -offset });
		p->Equations[eq.LHS].insert(eq);
	}
}

void ParseSystemOfEquations(SystemOfEquations* p)
{
	const size_t maxVariables = 1024;
	p->Values.resize(maxVariables, Vec2Int{ -1, -1 });

	while (PuzzleInput::NextLine())
	{
		string id = ReadId();

		Parse::DiscardExpected(" is ");
		switch (PuzzleInput::PeekChar())
		{
		case 'a':
			{
				Parse::DiscardExpected("at ");
				Vec2Int coord = ReadVec____NEW();

				p->Values[p->VariableNames.IdFromName(id.c_str())] = coord;
			}
			break;

		case 'b':
			{
				Parse::DiscardExpected("between ");

				string idB = ReadId();
				Parse::DiscardExpected(" and ");
				string idC = ReadId();

				FormEquationsFromBetweenRelationship(id, idB, idC, p);
			}
			break;

		default:
			{
				Vec2Int offset = ReadVec____NEW();
				Parse::DiscardExpected(" from ");
				string otherId = ReadId();

				FormEquationsFromFromRelationship(otherId, id, offset, p);
			}
			break;
		}
	}
}

static bool HasValue(const Term& t, const SystemOfEquations& p)
{
	return (t.VariableName == -1 || (p.Values[t.VariableName].X != -1));
}

static Vec2Int GetValue(const Term& t, const SystemOfEquations& p)
{
	return (t.VariableName == -1 ? t.Value : p.Values[t.VariableName]);
}

void ParseGaussianSystem(GaussianSystem* sys)
{
	const size_t maxCoefficients = 1024;

	sys->Rows.reserve(maxCoefficients);

	while (PuzzleInput::NextLine())
	{
		string id = ReadId();

		Row row;
		row.Coefficients[id] = 1.0;

		Parse::DiscardExpected(" is ");
		switch (PuzzleInput::PeekChar())
		{
		case 'a':
			{
				Parse::DiscardExpected("at ");
				Point2 coord = ReadVec();

				row.Value.X = (double)coord.X;
				row.Value.Y = (double)coord.Y;
			}
			break;

		case 'b':
			{
				Parse::DiscardExpected("between ");

				string idB = ReadId();
				Parse::DiscardExpected(" and ");
				string idC = ReadId();
				
				row.Coefficients[idB] = -0.5;
				row.Coefficients[idC] = -0.5;
			}
			break;

		default:
			{
				Point2 offset = ReadVec();
				Parse::DiscardExpected(" from ");
				string otherId = ReadId();

				row.Coefficients[otherId] = -1.0;
				row.Value.X = (double)offset.X;
				row.Value.Y = (double)offset.Y;
			}
			break;
		}

		sys->Rows.push_back(row);
	}

	for (const Row& row : sys->Rows)
	{
		ranges::copy(row.Coefficients | views::keys, back_inserter(sys->Variables));
	}

	ranges::sort(sys->Variables);
	auto [begin, end] = ranges::unique(sys->Variables);
	sys->Variables.erase(begin, end);
}

static void Normalise(const string& coefficient, Row* row)
{
	double scale = 1.0 / row->Coefficients.at(coefficient);
	assert(isnan(scale) == false);
	assert(isinf(scale) == false);

	ranges::for_each(row->Coefficients,
		[&](auto& p)
		{
			p.second *= scale;
		});

	row->Coefficients.at(coefficient) = 1.0;
	row->Value.X *= scale;
	row->Value.Y *= scale;
}

static void Subtract(const Row& pivotRow, const string& coefficient, Row* nonPivotRow)
{
	auto matchingCoefficientIt = nonPivotRow->Coefficients.find(coefficient);
	if (matchingCoefficientIt == nonPivotRow->Coefficients.end())
		return;

	double scale = nonPivotRow->Coefficients.at(coefficient);
	for (const auto& p : pivotRow.Coefficients)
	{
		nonPivotRow->Coefficients[p.first] -= scale * p.second;
	}
	nonPivotRow->Coefficients.erase(coefficient);

	erase_if(nonPivotRow->Coefficients,
		[](const auto& p)
		{
			return abs(p.second) < 0.0001;
		});

	nonPivotRow->Value.X -= scale * pivotRow.Value.X;
	nonPivotRow->Value.Y -= scale * pivotRow.Value.Y;
}

static Vec2Double Solve(GaussianSystem* sysPtr, const string& lookingFor)
{
	GaussianSystem& sys = *sysPtr;

	// Try to collapse variables into approximate row echelon form
	for (size_t pivotRowIndex = 0; pivotRowIndex < sys.Rows.size(); pivotRowIndex++)
	{
		Row& pivotRow = sys.Rows[pivotRowIndex];
		if (pivotRow.Coefficients.empty())
			continue;

		// Use the first non-zero coefficient
		const string& coefficient = pivotRow.Coefficients.begin()->first;
		Normalise(coefficient, &pivotRow);

		for (size_t rowIndex = 0; rowIndex < sys.Rows.size(); rowIndex++)
		{
			if (rowIndex == pivotRowIndex)
				continue;

			Subtract(pivotRow, coefficient, &sys.Rows[rowIndex]);
		}
	}

	// Direct solves from single term rows
	for (size_t rowIndex = 0; rowIndex < sys.Rows.size(); rowIndex++)
	{
		if (sys.Rows[rowIndex].Coefficients.size() == 1)
		{
			pair<string, double> coefficientValue = *sys.Rows[rowIndex].Coefficients.begin();
			Vec2Double v = sys.Rows[rowIndex].Value;
			assert(isnan(1.0 / coefficientValue.second) == false);
			assert(isinf(1.0 / coefficientValue.second) == false);
			v.X *= 1.0 / coefficientValue.second;
			v.Y *= 1.0 / coefficientValue.second;
			assert(isnan(v.X) == false);
			assert(isinf(v.X) == false);
			sys.Values[coefficientValue.first] = v;
		}
	}

	// Shouldn't need to do any further substitution for the puzzle inputs
	assert(sys.Values.contains(lookingFor));
	return sys.Values.at(lookingFor);
}

static void Puzzle07_A(const string& filename)
{
	(void)filename;
	//ifstream input(filename);
	//istringstream input(dummy);

	const string& lookingFor = "SHOVEL";

	SystemOfEquations p;
	ParseSystemOfEquations(&p);

	int32_t lookingForId = p.VariableNames.IdFromName(lookingFor.c_str());
	while (p.Values[lookingForId].X == -1)
	{
		for (const auto& lhs : p.Equations)
		{
			for (const Equation& eq : lhs.second)
			{
				if (ranges::all_of(eq.Terms, [&](const Term& t) { return HasValue(t, p); }))
				{
					double sumX = 0;
					double sumY = 0;

					for (const Term& t : eq.Terms)
					{
						Vec2Int v = GetValue(t, p);
						sumX += t.Weight * v.X;
						sumY += t.Weight * v.Y;
					}

					Vec2Int value = Vec2Int{ static_cast<int32_t>(round(sumX)), static_cast<int32_t>(round(sumY)) };
					p.Values[eq.LHS] = value;
				}
			}
		}
	}

	Vec2Int answer = p.Values.at(lookingForId);

	printf("[2026] Puzzle07_A: %d,%d\n", answer.X, answer.Y);
}


static void Puzzle07_B(const string& filename)
{
	(void)filename;
	//ifstream input(filename);
	//istringstream input(dummy);

	const string& lookingFor = "X";

	GaussianSystem sys;
	ParseGaussianSystem(&sys);
	Vec2Double answer = Solve(&sys, lookingFor);

	printf("[2026] Puzzle07_B: %lld,%lld\n", (int64_t)answer.X, (int64_t)answer.Y);
}

void Puzzle07_A_2026()
{
	Puzzle07_A(R"(z:\AoCInput\2026\Puzzle07.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 7, 1, answer);
}

void Puzzle07_B_2026()
{
	Puzzle07_B(R"(z:\AoCInput\2026\Puzzle07.txt)");

	int32_t answer = 0;
	PuzzleOutput::Submit(2026, 7, 2, answer);
}
