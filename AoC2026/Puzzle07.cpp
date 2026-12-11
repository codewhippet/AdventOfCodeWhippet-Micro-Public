#include "stdafx.h"
#include <math.h>

#if PICO_ON_DEVICE
void __debugbreak()
{
}
#endif

using namespace std;

static string dummy =
R"()";

namespace Puzzle07_2026_Types
{
	struct Term
	{
		double Weight;
		string VariableName;
		Point2 Value;

		auto operator<=>(const Term&) const = default;
	};

	struct Equation
	{
		string LHS;
		vector<Term> Terms;

		auto operator<=>(const Equation&) const = default;
	};

	struct Puzzle
	{
		map<string, set<Equation>> Equations;
		map<string, Point2> Values;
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

	struct System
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

static void FormEquationsFromBetweenRelationship(const string& mid, const string& a, const string& b, Puzzle* p)
{
	{
		Equation eq;
		eq.LHS = mid;
		eq.Terms.push_back({ 0.5, a });
		eq.Terms.push_back({ 0.5, b });
		p->Equations[eq.LHS].insert(eq);
	}

	{
		Equation eq;
		eq.LHS = a;
		eq.Terms.push_back({ 2.0, mid });
		eq.Terms.push_back({ -1.0, b });
		p->Equations[eq.LHS].insert(eq);
	}

	{
		Equation eq;
		eq.LHS = b;
		eq.Terms.push_back({ 2.0, mid });
		eq.Terms.push_back({ -1.0, a });
		p->Equations[eq.LHS].insert(eq);
	}
}

static void FormEquationsFromFromRelationship(const string& from, const string& to, const Point2& offset, Puzzle* p)
{
	{
		Equation eq;
		eq.LHS = to;
		eq.Terms.push_back({ 1.0, from });
		eq.Terms.push_back({ 1.0, "", offset });
		p->Equations[eq.LHS].insert(eq);
	}
	{
		Equation eq;
		eq.LHS = from;
		eq.Terms.push_back({ 1.0, to });
		eq.Terms.push_back({ 1.0, "", offset });
		p->Equations[eq.LHS].insert(eq);
	}
}

void ParsePuzzle(Puzzle* p)
{
	while (PuzzleInput::NextLine())
	{
		string id = ReadId();

		Parse::DiscardExpected(" is ");
		switch (PuzzleInput::PeekChar())
		{
		case 'a':
			{
				Parse::DiscardExpected("at ");
				Point2 coord = ReadVec();

				p->Values[id] = coord;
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
				Point2 offset = ReadVec();
				Parse::DiscardExpected(" from ");
				string otherId = ReadId();

				FormEquationsFromFromRelationship(otherId, id, offset, p);
			}
			break;
		}
	}
}

static bool HasValue(const Term& t, const Puzzle& p)
{
	return (t.VariableName.empty() || p.Values.contains(t.VariableName));
}

static Point2 GetValue(const Term& t, const Puzzle& p)
{
	return (t.VariableName.empty() ? t.Value : p.Values.at(t.VariableName));
}

void ParseSystem(System* sys)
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

static void Substitute(const string& coefficient, const Vec2Double& value, Row* row)
{
	auto matchingCoefficientIt = row->Coefficients.find(coefficient);
	if (matchingCoefficientIt == row->Coefficients.end())
		return;

	double scale = row->Coefficients.at(coefficient);
	row->Value.X -= scale * value.X;
	row->Value.Y -= scale * value.Y;

	row->Coefficients.erase(coefficient);
}

static size_t FindBestPivotRow(const System& sys, const string& coefficient)
{
	for (size_t i = 0; i < sys.Rows.size(); i++)
	{
		if (sys.Rows[i].Coefficients.contains(coefficient))
		{
			double currentRowValue = sys.Rows[i].Coefficients.at(coefficient);
			if (abs(currentRowValue > 0.1))
				return i;
		}
	}

	return numeric_limits<size_t>::max();
}

static Vec2Double Solve(const System& originalSystem, const string& lookingFor)
{
	int64_t attempt = 0;

	map<string, Vec2Double> allValuesFound;
	while (true)
	{
		// We sometimes get stuck in a dead end, so start again
		if ((attempt++ % 10) == 0)
			allValuesFound.clear();

		// Copy the original system
		System s = originalSystem;

		// Plug in the values we already know
		for (const auto& p : allValuesFound)
		{
			for (size_t rowIndex = 0; rowIndex < s.Rows.size(); rowIndex++)
			{
				Substitute(p.first, p.second, &s.Rows[rowIndex]);
			}
		}

		// Get rid of now empty rows
		{
			auto emptyRows = ranges::partition(s.Rows,
				[](const Row& r)
				{
					return r.Coefficients.size() > 0;
				});
			s.Rows.erase(emptyRows.begin(), emptyRows.end());
		}

		// Re-grab the coefficients
		{
			s.Variables.clear();
			for (const Row& row : s.Rows)
			{
				ranges::copy(row.Coefficients | views::keys, back_inserter(s.Variables));
			}
			ranges::sort(s.Variables);
			auto [begin, end] = ranges::unique(s.Variables);
			s.Variables.erase(begin, end);
		}

		// Randomise the solving order
		for (size_t i = 0; i < s.Variables.size(); i++)
		{
			size_t j = rand() % s.Variables.size();
			swap(s.Variables[i], s.Variables[j]);
		}

		while (true)
		{
			size_t canBeSolvedBefore = ranges::count_if(s.Rows,
				[](const Row& r)
				{
					return r.Coefficients.size() == 1;
				});

			// Try to collapse variables into approximate row echelon form
			for (const string& coefficient : s.Variables)
			{
				size_t pivotRowIndex = FindBestPivotRow(s, coefficient);
				if (pivotRowIndex == numeric_limits<size_t>::max())
				{
					continue;
				}

				Row& pivotRow = s.Rows[pivotRowIndex];
				Normalise(coefficient, &pivotRow);

				for (size_t rowIndex = 0; rowIndex < s.Rows.size(); rowIndex++)
				{
					if (rowIndex == pivotRowIndex)
						continue;

					Subtract(pivotRow, coefficient, &s.Rows[rowIndex]);
				}
			}

			// Have we been able to find any new values to solve?
			size_t canBeSolvedAfter = ranges::count_if(s.Rows,
				[](const Row& r)
				{
					return r.Coefficients.size() == 1;
				});

			if (canBeSolvedAfter == canBeSolvedBefore)
			{
				ranges::copy(s.Values, inserter(allValuesFound, allValuesFound.begin()));
				break;
			}

			while (true)
			{
				// Direct solves from single term rows
				vector<string> newValues;
				for (size_t rowIndex = 0; rowIndex < s.Rows.size(); rowIndex++)
				{
					if (s.Rows[rowIndex].Coefficients.size() == 1)
					{
						pair<string, double> coefficientValue = *s.Rows[rowIndex].Coefficients.begin();
						Vec2Double v = s.Rows[rowIndex].Value;
						assert(isnan(1.0 / coefficientValue.second) == false);
						assert(isinf(1.0 / coefficientValue.second) == false);
						v.X *= 1.0 / coefficientValue.second;
						v.Y *= 1.0 / coefficientValue.second;
						assert(isnan(v.X) == false);
						assert(isinf(v.X) == false);
						s.Values[coefficientValue.first] = v;

						newValues.push_back(coefficientValue.first);
					}
				}

				if (newValues.size() == 0)
					break;

				// Eliminate those rows
				auto toErase = ranges::partition(s.Rows,
					[](const Row& r)
					{
						return r.Coefficients.size() != 1;
					});
				s.Rows.erase(toErase.begin(), toErase.end());

				// Substitute in all newly known values
				for (const string& knownVariable : newValues)
				{
					for (size_t rowIndex = 0; rowIndex < s.Rows.size(); rowIndex++)
					{
						Substitute(knownVariable, s.Values.at(knownVariable), &s.Rows[rowIndex]);
					}
				}
			}

			if (s.Values.contains(lookingFor))
			{
				return s.Values.at(lookingFor);
			}
		}
	}
}

static void Puzzle07_A(const string& filename)
{
	(void)filename;
	ifstream input(filename);
	//istringstream input(dummy);

	const string& lookingFor = "SHOVEL";

	Puzzle p;
	ParsePuzzle(&p);

	while (p.Values.contains(lookingFor) == false)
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
						Point2 v = GetValue(t, p);
						sumX += t.Weight * v.X;
						sumY += t.Weight * v.Y;
					}

					Point2 value = Point2{ static_cast<int64_t>(round(sumX)), static_cast<int64_t>(round(sumY)) };
					p.Values.insert({ eq.LHS, value });
				}
			}
		}
	}

	Point2 answer = p.Values.at(lookingFor);

	printf("[2026] Puzzle07_A: %lld,%lld\n", answer.X, answer.Y);
}


static void Puzzle07_B(const string& filename)
{
	(void)filename;
	//ifstream input(filename);
	//istringstream input(dummy);

	const string& lookingFor = "X";

	System sys;
	ParseSystem(&sys);
	Vec2Double answer = Solve(sys, lookingFor);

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
