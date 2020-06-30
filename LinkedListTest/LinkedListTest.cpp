#include "pch.h"
#include "CppUnitTest.h"
#include "LinkedList.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace LinkedList;

namespace LinkedListTest
{
	TEST_CLASS(LinkedListTest)
	{
	public:
		
		TEST_METHOD(BasicTest)
		{
			struct IntElement
			{
				int value;
			};

			ListEntry<IntElement> list;

			ListEntry<IntElement> elements[16];

			Assert::IsTrue(list.pNext == &list);
			Assert::IsTrue(list.pPrev == &list);

			for (int i = 0; i < _countof(elements); ++i)
			{
				elements[i].value = i;
			}

			Assert::IsTrue(ListIsEmpty(list));

			ListAppend(&elements[5], list);
			ListAppend(&elements[6], list);
			ListInsertAfter(&elements[1], &elements[5]);

			auto *node = ListGetFirst(list);
			Assert::IsTrue(node->value == 5);
			node = node->pNext;
			Assert::IsTrue(node->value == 1);
			node = node->pNext;
			Assert::IsTrue(node->value == 6);
			Assert::IsTrue(ListIsEnd(node->pNext, list));

			node = node->pPrev;
			Assert::IsTrue(node->value == 1);

			node = ListRemoveNode(node);
			Assert::IsTrue(node == &elements[6]);
			Assert::IsTrue(elements[1].pNext = &elements[1]);
			Assert::IsTrue(elements[1].pPrev = &elements[1]);
			Assert::IsTrue(elements[0].pNext = &elements[2]);
			Assert::IsTrue(elements[2].pPrev = &elements[0]);

			node = ListGetFirst(list);
			Assert::IsTrue(node->value == 5);
			node = node->pNext;
			Assert::IsTrue(node->value == 6);
			Assert::IsTrue(ListIsEnd(node->pNext, list));

			Assert::IsTrue(ListIsEnd(ListGetFirst(list)->pPrev, list));

			node = ListRemoveNode(&elements[5]);
			Assert::IsTrue(node == ListGetFirst(list));
			Assert::IsTrue(node == &elements[6]);

			node = ListRemoveNode(node);
			Assert::IsTrue(ListIsEnd(node, list));
			Assert::IsTrue(ListIsEmpty(list));
		}
	};
}
