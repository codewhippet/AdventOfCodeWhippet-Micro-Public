#include "stdafx.h"

using namespace std;

namespace Puzzle05_2026_Types
{
	enum : int64_t
	{
		MaxDigits = 9999,
	};
}

using namespace Puzzle05_2026_Types;

static function<int64_t(int64_t)> Number(int64_t b)
{
	return [b](int64_t a)
		{
			int64_t c = 10 * a + b;
			if (c > MaxDigits)
				return a;

			return c;
		};
}

static function<int64_t(int64_t)> Multiply(int64_t b)
{
	return [b](int64_t a)
		{
			int64_t c = a * b;
			if (c > MaxDigits)
				return a;

			return c;
		};
}

static function<int64_t(int64_t)> Divide(int64_t b)
{
	return [b](int64_t a)
		{
			return a / b;
		};
}

static function<int64_t(int64_t)> Replace(char from, char to)
{
	return [from, to](int64_t a)
		{
			char buffer[64];
			sprintf(buffer, "%" PRId64, a);
			for (size_t i = 0; i < 64; i++)
			{
				if (buffer[i] == from)
					buffer[i] = to;
			}
			int64_t b;
			sscanf(buffer, "%" SCNd64, &b);
			return b;
		};
}

static function<int64_t(int64_t)> Octal()
{
	return [](int64_t a)
		{
			char buffer[64];
			sprintf(buffer, "%" PRIo64, a);

			int64_t b;
			sscanf(buffer, "%" SCNd64, &b);
			if (b > MaxDigits)
				return a;

			return b;
		};
}

static function<int64_t(int64_t)> Backspace()
{
	return [](int64_t a)
		{
			return a / 10;
		};
}

static vector<function<int64_t(int64_t)>> ParseButtons()
{
	vector<function<int64_t(int64_t)>> buttons;

	while (PuzzleInput::PeekChar() != '\n')
	{
		while (PuzzleInput::GetChar() != '[')
			;

		switch (PuzzleInput::PeekChar())
		{
		case '0':
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':
		case '9':
			{
				int64_t a = Parse::GetInt32();
				if (PuzzleInput::PeekChar() == '-')
				{
					Parse::DiscardExpected("->");
					buttons.push_back(Replace(static_cast<char>(a + '0'), static_cast<char>(Parse::GetInt32() + '0')));
				}
				else
				{
					buttons.push_back(Number(a));
				}
			}
			break;

		case '*':
			buttons.push_back(Multiply(Parse::GetInt32()));
			break;

		case '/':
			buttons.push_back(Divide(Parse::GetInt32()));
			break;

		case 'o':
			buttons.push_back(Octal());
			Parse::DiscardExpected("oct");
			break;

		case 'b':
			buttons.push_back(Backspace());
			Parse::DiscardExpected("bksp");
			break;
		}

		Parse::DiscardExpected("]");
	}

	return buttons;
}

static set<int64_t> PressButtons(const vector<function<int64_t(int64_t)>>& buttons, const set<int64_t>& in)
{
	set<int64_t> out = in;

	for (int64_t a : in)
	{
		for (const auto& button : buttons)
		{
			int64_t b = button(a);
			out.insert(b);
		}
	}

	return out;
}

void Puzzle05_A_2026()
{
	vector<function<int64_t(int64_t)>> buttons = ParseButtons();

	const size_t maxButtonPresses = 3;

	set<int64_t> numbers;
	numbers.insert(0);
	for (size_t i = 0; i < maxButtonPresses; i++)
	{
		numbers = PressButtons(buttons, numbers);
	}

	int64_t answer = accumulate(numbers.begin(), numbers.end(), 0ll);

	PuzzleOutput::Submit(2026, 5, 1, answer);
}

void Puzzle05_B_2026()
{
	vector<function<int64_t(int64_t)>> buttons = ParseButtons();

	set<int64_t> numbers;
	numbers.insert(0);

	while (true)
	{
		set<int64_t> newNumbers = PressButtons(buttons, numbers);
		if (newNumbers.size() == numbers.size())
			break;

		numbers = move(newNumbers);
	}

	int64_t answer = accumulate(numbers.begin(), numbers.end(), 0ll);

	PuzzleOutput::Submit(2026, 5, 2, answer);
}
