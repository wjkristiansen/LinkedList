#include "pch.h"
#include <gtest/gtest.h>
#include "LinkedList.h"

using namespace LinkedList;

namespace LinkedListTest
{
	class LinkedListTest : public ::testing::Test
	{
	protected:
		void SetUp() override {}
		void TearDown() override {}
	};
		
	TEST_F(LinkedListTest, BasicTest)
		{
			struct IntElement
			{
				DECLARE_LIST_ELEMENT(IntElement);

				IntElement(int v = 0) : value(v) {}
				int value;
			};

			IntElement elements[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
			CLinkedList<IntElement> list;

			EXPECT_TRUE(list.GetHead() == nullptr);
			EXPECT_TRUE(list.GetTail() == nullptr);
			EXPECT_TRUE(list.GetSize() == 0);
			EXPECT_TRUE(list.IsEmpty());

			list.PushHead(&elements[5]);
			list.PushTail(&elements[6]);
			list.InsertAfter(&elements[1], list.GetHead());
			EXPECT_TRUE(list.GetSize() == 3);
			EXPECT_FALSE(list.IsEmpty());

			IntElement *node = list.GetHead();
			EXPECT_TRUE(((IntElement *)node)->value == 5);
			node = node->pNext;
			EXPECT_TRUE(node->value == 1);
			node = node->pNext;
			EXPECT_TRUE(node->value == 6);
			EXPECT_TRUE(node->pNext == nullptr);
			EXPECT_TRUE(list.GetTail() == node);

			node = node->pPrev;
			EXPECT_TRUE(node->value == 1);

			node = list.Remove(&elements[1]);
			EXPECT_TRUE(node == &elements[6]);
			EXPECT_TRUE(elements[1].pNext == nullptr);
			EXPECT_TRUE(elements[1].pPrev == nullptr);
			EXPECT_TRUE(elements[5].pNext == &elements[6]);
			EXPECT_TRUE(elements[6].pPrev == &elements[5]);
			EXPECT_TRUE(list.GetSize() == 2);

			node = list.PopHead();
			EXPECT_TRUE(node->value == 5);
			EXPECT_TRUE(node == &elements[5]);
			EXPECT_TRUE(list.GetSize() == 1);

			EXPECT_TRUE(list.GetTail() == &elements[6]);
			node = list.Remove(list.GetTail());
			EXPECT_TRUE(node == nullptr);
			EXPECT_TRUE(list.GetSize() == 0);
			EXPECT_TRUE(list.IsEmpty());
		}
}
