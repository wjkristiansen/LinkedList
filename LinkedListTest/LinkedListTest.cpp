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
				IntElement(int v = 0) : value(v) {}
				int value;
			};

			ListEntry<IntElement> list;

			ListEntry<IntElement> elements[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };

			Assert::IsTrue(list.pNext == &list);
			Assert::IsTrue(list.pPrev == &list);

			Assert::IsTrue(ListIsEmpty(list));

			ListAppend(&elements[5], list);
			ListAppend(&elements[6], list);
			elements[1].InsertAfter(&elements[5]);

			auto *node = ListGetFirst(list);
			Assert::IsTrue(((IntElement *)node)->value == 5);
			node = node->pNext;
			Assert::IsTrue(node->value == 1);
			node = node->pNext;
			Assert::IsTrue(node->value == 6);
			Assert::IsTrue(ListIsEnd(node->pNext, list));

			node = node->pPrev;
			Assert::IsTrue(node->value == 1);

			node = node->Remove();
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

			node = elements[5].Remove();
			Assert::IsTrue(node == ListGetFirst(list));
			Assert::IsTrue(node == &elements[6]);

			node = node->Remove();
			Assert::IsTrue(ListIsEnd(node, list));
			Assert::IsTrue(ListIsEmpty(list));
		}
	};
}
