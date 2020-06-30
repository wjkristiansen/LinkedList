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
				DECLARE_LIST_ELEMENT(IntElement);

				IntElement(int v = 0) : value(v) {}
				int value;
			};

			IntElement elements[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
			CLinkedList<IntElement> list;

			Assert::IsTrue(list.GetHead() == nullptr);
			Assert::IsTrue(list.GetTail() == nullptr);
			Assert::IsTrue(list.GetSize() == 0);
			Assert::IsTrue(list.IsEmpty());

			list.PushHead(&elements[5]);
			list.PushTail(&elements[6]);
			list.InsertAfter(&elements[1], list.GetHead());
			Assert::IsTrue(list.GetSize() == 3);
			Assert::IsFalse(list.IsEmpty());

			IntElement *node = list.GetHead();
			Assert::IsTrue(((IntElement *)node)->value == 5);
			node = node->pNext;
			Assert::IsTrue(node->value == 1);
			node = node->pNext;
			Assert::IsTrue(node->value == 6);
			Assert::IsTrue(node->pNext == nullptr);
			Assert::IsTrue(list.GetTail() == node);

			node = node->pPrev;
			Assert::IsTrue(node->value == 1);

			node = list.Remove(&elements[1]);
			Assert::IsTrue(node == &elements[6]);
			Assert::IsTrue(elements[1].pNext == nullptr);
			Assert::IsTrue(elements[1].pPrev == nullptr);
			Assert::IsTrue(elements[5].pNext == &elements[6]);
			Assert::IsTrue(elements[6].pPrev == &elements[5]);
			Assert::IsTrue(list.GetSize() == 2);

			node = list.PopHead();
			Assert::IsTrue(node->value == 5);
			Assert::IsTrue(node == &elements[5]);
			Assert::IsTrue(list.GetSize() == 1);

			Assert::IsTrue(list.GetTail() == &elements[6]);
			node = list.Remove(list.GetTail());
			Assert::IsTrue(node == nullptr);
			Assert::IsTrue(list.GetSize() == 0);
			Assert::IsTrue(list.IsEmpty());
		}
	};
}
