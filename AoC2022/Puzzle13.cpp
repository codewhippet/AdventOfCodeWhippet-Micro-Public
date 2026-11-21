#include "stdafx.h"

using namespace std;

namespace Puzzle13_2022_Types
{
	struct Node
	{
		int32_t Value = -1;
		vector<const Node*> List;

		bool IsValue() const
		{
			return Value > 0;
		}
	};

	class NodePool
	{
	public:
		NodePool(size_t maxPoolSize)
			: Pool(maxPoolSize)
		{
		}

		Node* Allocate()
		{
			return &Pool[Used++];
		}

	private:
		vector<Node> Pool;
		size_t Used = 0;
	};

	struct CompareState
	{
		const Node* Left;
		const Node* Right;
		int32_t ChildIndex;
	};
}

using namespace Puzzle13_2022_Types;

static Node* ParseNode(const vector<char>& input, NodePool* nodes)
{
	const size_t expectedStackDepth = 8;

	vector<Node*> buildStack;
	buildStack.reserve(expectedStackDepth);

	const char* c = input.data();
	assert(*c == '[');
	Node* root = nodes->Allocate();
	buildStack.push_back(root);
	c++;
	
	while (*c)
	{
		switch (*c)
		{
		case '[':
			{
				Node* newList = nodes->Allocate();
				buildStack.back()->List.push_back(newList);
				buildStack.push_back(newList);
				c++;
			}
			break;

		case ']':
			{
				buildStack.pop_back();
				c++;
			}
			break;

		case ',':
			{
				c++;
			}
			break;

		default:
			{
				assert(isdigit(*c));

				int32_t value = 0;
				while (isdigit(*c))
				{
					value = (value * 10) + (*c - '0');
					c++;
				}

				Node* newValue = nodes->Allocate();
				newValue->Value = value;
				buildStack.back()->List.push_back(newValue);
			}
		}
	}

	assert(buildStack.empty());
	return root;
}

static int32_t Compare(const Node* left, const Node* right, NodePool* nodes)
{
	const size_t expectedStackDepth = 8;
	vector<CompareState> stack;
	stack.reserve(expectedStackDepth);

	stack.push_back({ left, right, 0 });
	while (stack.size() > 0)
	{
		CompareState& topOfStack = stack.back();

		// Both values: compare values
		if (topOfStack.Left->IsValue() && topOfStack.Right->IsValue())
		{
			if (topOfStack.Left->Value == topOfStack.Right->Value)
			{
				stack.pop_back();
				continue;
			}

			return topOfStack.Left->Value - topOfStack.Right->Value;
		}

		// Both lists: compare elements
		if (!topOfStack.Left->IsValue() && !topOfStack.Right->IsValue())
		{
			bool leftFinished = topOfStack.Left->List.size() <= topOfStack.ChildIndex;
			bool rightFinished = topOfStack.Right->List.size() <= topOfStack.ChildIndex;

			// Same number of elements
			if (leftFinished && rightFinished)
			{
				stack.pop_back();
				continue;
			}

			// Left ran out of elements first?
			if (leftFinished && !rightFinished)
				return -1;

			// Right ran out of elements first?
			if (rightFinished && !leftFinished)
				return 1;

			// Diff the elements
			int32_t childIndex = topOfStack.ChildIndex++;
			stack.push_back({ topOfStack.Left->List[childIndex], topOfStack.Right->List[childIndex], 0 });
			continue;
		}

		if (topOfStack.Left->IsValue())
		{
			Node* newLeft = nodes->Allocate();
			newLeft->List.push_back(topOfStack.Left);

			const Node* oldRight = topOfStack.Right;
			stack.back() = { newLeft, oldRight, 0 };
			continue;
		}

		assert(topOfStack.Right->IsValue());
		Node* newRight = nodes->Allocate();
		newRight->List.push_back(topOfStack.Right);

		const Node* oldLeft = topOfStack.Left;
		stack.back() = { oldLeft, newRight, 0 };
	}

	return 0;
}

void Puzzle13_A_2022()
{
	const size_t maxLineLength = 256;
	const size_t expectedMaxNodes = 200;

	int32_t answer = 0;

	vector<char> line(maxLineLength);

	int32_t pairIndex = 1;
	while (PuzzleInput::NextLine())
	{
		NodePool nodes(expectedMaxNodes);

		Parse::ReadNonEmptyLine(line.data(), line.size());
		Node* left = ParseNode(line, &nodes);

		Parse::ReadNonEmptyLine(line.data(), line.size());
		Node* right = ParseNode(line, &nodes);

		if (Compare(left, right, &nodes) < 0)
		{
			answer += pairIndex;
		}

		pairIndex++;
    }

	PuzzleOutput::Submit(2022, 13, 1, answer);
}

void Puzzle13_B_2022()
{
	const size_t maxLineLength = 256;
	const size_t constantNodeCount = 8;
	const size_t dynamicNodeCount = 128;

	NodePool constantNodes(constantNodeCount);

	Node* two = ParseNode({ '[', '[', '2', ']', ']', '\0' }, &constantNodes);
	Node* six = ParseNode({ '[', '[', '6', ']', ']', '\0' }, &constantNodes);

	vector<char> line(maxLineLength);

	int32_t lessThanTwo = 0;
	int32_t lessThanSix = 0;
	while (PuzzleInput::NextLine())
	{
		int32_t lineLength = Parse::ReadLine(line.data(), line.size());
		if (lineLength > 0)
		{
			NodePool dynamicNodes(dynamicNodeCount);

			Node* node = ParseNode(line, &dynamicNodes);

			if (Compare(node, two, &dynamicNodes) < 0)
				lessThanTwo++;

			if (Compare(node, six, &dynamicNodes) < 0)
				lessThanSix++;
		}
	}

	int32_t twoPos = lessThanTwo + 1;
	int32_t sixPos = lessThanSix + 2;

	int32_t answer = twoPos * sixPos;

	PuzzleOutput::Submit(2022, 13, 2, answer);
}
