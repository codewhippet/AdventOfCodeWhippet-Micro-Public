#include "stdafx.h"

using namespace std;

namespace Puzzle20_2022_Types
{
	struct NewNode
	{
		int32_t Value = 0;

		int32_t Prev = -1;
		int32_t Next = -1;
	};
}

using namespace Puzzle20_2022_Types;

static vector<NewNode> ReadFile()
{
	const size_t expectedFileSize = 5000;
	vector<NewNode> file;
	file.reserve(expectedFileSize);

	while (PuzzleInput::NextLine())
	{
		int32_t nodeIndex = static_cast<int32_t>(file.size());

		NewNode node;
		node.Value = Parse::GetInt32();
		node.Prev = nodeIndex - 1;
		node.Next = nodeIndex + 1;

		file.push_back(node);
	}

	file.front().Prev = static_cast<int32_t>(file.size() - 1);
	file.back().Next = 0;

	return file;
}

static int32_t GetFileSum(vector<NewNode>* file)
{
	const int32_t zeroIndex = static_cast<int32_t>(distance(file->begin(), ranges::find_if(*file, [](const NewNode& n) { return n.Value == 0; })));
	int32_t ith = zeroIndex;

	int32_t sum = 0;
	for (int32_t i = 0; i < 3001; i++)
	{
		if ((i == 1000) || (i == 2000) || (i == 3000))
		{
			sum += (*file)[ith].Value;
		}

		ith = (*file)[ith].Next;
	}
	return sum;
}

static void Detach(int32_t nodeId, vector<NewNode>* nodes)
{
	NewNode* thisNode = &(*nodes)[nodeId];

	(*nodes)[thisNode->Prev].Next = thisNode->Next;
	(*nodes)[thisNode->Next].Prev = thisNode->Prev;

	thisNode->Prev = -1;
	thisNode->Next = -1;
}

static void InsertAfter(int32_t nodeId, vector<NewNode>* nodes, int32_t prevNode)
{
	NewNode* thisNode = &(*nodes)[nodeId];

	thisNode->Prev = prevNode;
	thisNode->Next = (*nodes)[prevNode].Next;

	(*nodes)[thisNode->Prev].Next = nodeId;
	(*nodes)[thisNode->Next].Prev = nodeId;
}

static void InsertBefore(int32_t nodeId, vector<NewNode>* nodes, int32_t nextNode)
{
	NewNode* thisNode = &(*nodes)[nodeId];

	thisNode->Prev = (*nodes)[nextNode].Prev;
	thisNode->Next = nextNode;

	(*nodes)[thisNode->Prev].Next = nodeId;
	(*nodes)[thisNode->Next].Prev = nodeId;
}

static void Mix(vector<NewNode> *file, int32_t scale)
{
	for (int32_t nodeIndex = 0; nodeIndex < static_cast<int32_t>(file->size()); nodeIndex++)
	{
		NewNode *current = &(*file)[nodeIndex];
		if (current->Value > 0)
		{
			int32_t insertBefore = current->Next;
			Detach(nodeIndex, file);

			int32_t rotateBy = (current->Value * scale) % (file->size() - 1);
			for (int32_t n = 0; n < rotateBy; n++)
			{
				insertBefore = (*file)[insertBefore].Next;
			}
			assert(insertBefore != nodeIndex);

			InsertBefore(nodeIndex, file, insertBefore);
		}
		else if (current->Value < 0)
		{
			int32_t insertAfter = current->Prev;
			Detach(nodeIndex, file);

			int32_t rotateBy = (-current->Value * scale) % (file->size() - 1);
			for (int32_t n = 0; n < rotateBy; n++)
			{
				insertAfter = (*file)[insertAfter].Prev;
			}
			assert(insertAfter != nodeIndex);

			InsertAfter(nodeIndex, file, insertAfter);
		}
	}
}

void Puzzle20_A_2022()
{
	vector<NewNode> file = ReadFile();

	Mix(&file, 1);
	int32_t answer = GetFileSum(&file);

	PuzzleOutput::Submit(2022, 20, 1, answer);
}

void Puzzle20_B_2022()
{
	vector<NewNode> file = ReadFile();

	const int64_t puzzleScale = 811589153ll;
	const int32_t mixScale = static_cast<int32_t>(puzzleScale % (file.size() - 1));

	for (size_t i = 0; i < 10; i++)
	{
		Mix(&file, mixScale);
	}
	int64_t answer = GetFileSum(&file) * puzzleScale;

	PuzzleOutput::Submit(2022, 20, 2, answer);
}
