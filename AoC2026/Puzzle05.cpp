#include "stdafx.h"

using namespace std;

namespace Puzzle05_2026_Types
{
	enum : int32_t
	{
		MaxDigits = 9999,
	};
}

using namespace Puzzle05_2026_Types;

static function<int16_t(int32_t)> Number(int32_t b)
{
	return [b](int32_t a)
		{
			int32_t c = 10 * a + b;
			if (c > MaxDigits)
				return static_cast<int16_t>(a);

			return static_cast<int16_t>(c);
		};
}

static function<int16_t(int32_t)> Multiply(int32_t b)
{
	return [b](int32_t a)
		{
			int32_t c = a * b;
			if (c > MaxDigits)
				return static_cast<int16_t>(a);

			return static_cast<int16_t>(c);
		};
}

static function<int16_t(int32_t)> Divide(int32_t b)
{
	return [b](int32_t a)
		{
			return static_cast<int16_t>(a / b);
		};
}

static function<int16_t(int32_t)> Replace(char from, char to)
{
	return [from, to](int32_t a)
		{
			char buffer[64];
			sprintf(buffer, "%" PRId32, a);
			for (size_t i = 0; i < 64; i++)
			{
				if (buffer[i] == from)
					buffer[i] = to;
			}
			int32_t b;
			sscanf(buffer, "%" SCNd32, &b);
			return static_cast<int16_t>(b);
		};
}

static function<int16_t(int32_t)> Octal()
{
	return [](int32_t a)
		{
			char buffer[64];
			sprintf(buffer, "%" PRIo32, a);

			int32_t b;
			sscanf(buffer, "%" SCNd32, &b);
			if (b > MaxDigits)
				return static_cast<int16_t>(a);

			return static_cast<int16_t>(b);
		};
}

static function<int16_t(int32_t)> Backspace()
{
	return [](int32_t a)
		{
			return static_cast<int16_t>(a / 10);
		};
}

static vector<function<int16_t(int32_t)>> ParseButtons()
{
	const size_t expectedNumButtons = 9;
	vector<function<int16_t(int32_t)>> buttons;
	buttons.reserve(expectedNumButtons);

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
				int32_t a = Parse::GetInt32();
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

static int32_t PressButtons(const vector<function<int16_t(int32_t)>>& buttons, int32_t limit)
{
	const size_t maxQueueSize = 3 * 1024;

	array<vector<int16_t>, 2> queues;
	queues[0].reserve(maxQueueSize);
	queues[1].reserve(maxQueueSize);

	vector<int8_t> queued(MaxDigits + 1);

	queues[0].push_back(0);
	queued[0] = 1;

	int32_t sumOfQueued = 0;
	for (int32_t steps = 0; steps < limit; steps++)
	{
		const vector<int16_t>& currentQueue = queues[steps & 1];
		if (currentQueue.empty())
			break;

		vector<int16_t>& nextQueue = queues[1 - (steps & 1)];
		nextQueue.clear();
		for (int16_t currentNumber : currentQueue)
		{
			for (const auto& button : buttons)
			{
				int16_t nextNumber = button(currentNumber);
				if (queued[nextNumber] == 0)
				{
					nextQueue.push_back(nextNumber);
					queued[nextNumber] = 1;
					sumOfQueued += nextNumber;
				}
			}
		}
	}

	return sumOfQueued;
}

void Puzzle05_A_2026()
{
	vector<function<int16_t(int32_t)>> buttons = ParseButtons();

	int32_t answer = PressButtons(buttons, 3);

	PuzzleOutput::Submit(2026, 5, 1, answer);
}

void Puzzle05_B_2026()
{
	vector<function<int16_t(int32_t)>> buttons = ParseButtons();

	int32_t answer = PressButtons(buttons, numeric_limits<int32_t>::max());

	PuzzleOutput::Submit(2026, 5, 2, answer);
}
