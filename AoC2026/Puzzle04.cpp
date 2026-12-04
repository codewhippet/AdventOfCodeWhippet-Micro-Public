#include "stdafx.h"

using namespace std;

namespace Puzzle04_2026_Types
{
}

using namespace Puzzle04_2026_Types;

static bool CanBeDoneInN(const string_view& known, int32_t repeatLen)
{
	for (size_t i = 0; i < repeatLen; i++)
	{
		char allColours = 0;

		const char* barcode = known.data() + i;
		const char* barcodeEnd = known.data() + known.size();
		while (barcode < barcodeEnd)
		{
			char newColour = *barcode;

			allColours |= newColour;
			if (allColours & (allColours - 1))
				return false;

			barcode += repeatLen;
		}
	}

	return true;
}

void Puzzle04_A_2026()
{
	array<char, 128> lut;
	lut['?'] = 0;
	lut['r'] = 1 << 0;
	lut['o'] = 1 << 1;
	lut['y'] = 1 << 2;
	lut['g'] = 1 << 3;
	lut['b'] = 1 << 4;
	lut['v'] = 1 << 5;

	int32_t answer = 0;

	array<char, 16> lineBuffer;
	while (PuzzleInput::NextLine())
	{
		int32_t lineLen = 0;
		for (char c : Parse::ReadUntilSeen('\n'))
		{
			lineBuffer[lineLen++] = lut[c];
		}

		string_view line(lineBuffer.data(), lineLen);

		int32_t oldAnswer = answer;
		for (int32_t i = 1; i <= lineLen; i++)
		{
			if (CanBeDoneInN(line, i))
			{
				answer += i;
				break;
			}
		}
		assert(answer != oldAnswer);
		(void)oldAnswer;
	}

	PuzzleOutput::Submit(2026, 4, 1, answer);
}

void Puzzle04_B_2026()
{
	array<char, 128> lut;
	lut['?'] = 0;
	lut['r'] = 1 << 0;
	lut['o'] = 1 << 1;
	lut['y'] = 1 << 2;
	lut['g'] = 1 << 3;
	lut['b'] = 1 << 4;
	lut['v'] = 1 << 5;

	const size_t maxReallyLongBarcodeLen = 20 * 1024;

	vector<char> reallyLongBarcode;
	reallyLongBarcode.reserve(maxReallyLongBarcodeLen);
	for (int c = PuzzleInput::GetChar(); c != EOF; c = PuzzleInput::GetChar())
	{
		if (c != '\n')
		{
			reallyLongBarcode.push_back(lut[c]);
		}
	}

	int32_t answer = 0;

	string_view line(reallyLongBarcode.data(), reallyLongBarcode.size());
	for (int32_t i = 1; i <= static_cast<int32_t>(reallyLongBarcode.size()); i++)
	{
		if (CanBeDoneInN(line, i))
		{
			answer = i;
			break;
		}
	}

	PuzzleOutput::Submit(2026, 4, 2, answer);
}
