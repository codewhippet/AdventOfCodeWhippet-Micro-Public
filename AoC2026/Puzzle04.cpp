#include "stdafx.h"

using namespace std;

namespace Puzzle04_2026_Types
{
}

using namespace Puzzle04_2026_Types;

static bool CanBeDoneInN(const string_view& known, int32_t repeatLen, vector<char>* repeatBuffer)
{
	assert(repeatLen <= repeatBuffer->size());
	memcpy(repeatBuffer->data(), known.data(), repeatLen);

	for (size_t i = repeatLen; i < known.size(); i++)
	{
		char newColour = known[i];
		if (newColour == '?')
			continue;

		size_t repeatIndex = i % repeatLen;
		char existingColour = (*repeatBuffer)[repeatIndex];
		if (existingColour == '?')
		{
			(*repeatBuffer)[repeatIndex] = newColour;
			continue;
		}

		if (newColour != existingColour)
			return false;
	}

	return true;
}

void Puzzle04_A_2026()
{
	const size_t maxLineLen = 16;
	vector<char> repeatBuffer(maxLineLen);

	int32_t answer = 0;

	array<char, 16> lineBuffer;
	while (PuzzleInput::NextLine())
	{
		int32_t lineLen = Parse::ReadNonEmptyLine(lineBuffer.data(), lineBuffer.size());
		string_view line(lineBuffer.data(), lineLen);

		int32_t oldAnswer = answer;
		for (int32_t i = 1; i <= lineLen; i++)
		{
			if (CanBeDoneInN(line, i, &repeatBuffer))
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
	const size_t maxReallyLongBarcodeLen = 20 * 1024;

	vector<char> reallyLongBarcode;
	reallyLongBarcode.reserve(maxReallyLongBarcodeLen);
	for (int c = PuzzleInput::GetChar(); c != EOF; c = PuzzleInput::GetChar())
	{
		if (c != '\n')
		{
			reallyLongBarcode.push_back(static_cast<char>(c));
		}
	}

	vector<char> repeatBuffer(reallyLongBarcode.size());

	int32_t answer = 0;

	string_view line(reallyLongBarcode.data(), reallyLongBarcode.size());
	for (int32_t i = 1; i <= static_cast<int32_t>(line.size()); i++)
	{
		if (CanBeDoneInN(line, i, &repeatBuffer))
		{
			answer = i;
			break;
		}
	}

	PuzzleOutput::Submit(2026, 4, 2, answer);
}
