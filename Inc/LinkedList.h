//================================================================================================
// Resource
//================================================================================================

#pragma once

namespace LinkedList
{
    template<class _ContainerType>
    struct ListEntry : public _ContainerType
    {
        ListEntry *pPrev;
        ListEntry *pNext;
        ListEntry() :
            pPrev(this),
            pNext(this) {}
    };

    template<class _ContainerType>
    void ListInsertAfter(ListEntry<_ContainerType> *pNew, ListEntry<_ContainerType> *pNode)
    {
        auto pNext = pNode->pNext;
        pNew->pPrev = pNode;
        pNew->pNext = pNext;
        pNode->pNext = pNew;
        pNext->pPrev = pNew;
    }

    template<class _ContainerType>
    void ListInsertBefore(ListEntry<_ContainerType> *pNew, ListEntry<_ContainerType> *pNode)
    {
        auto pPrev = pNode->pPrev;
        pNew->pNext = pNode;
        pNew->pPrev = pPrev;
        pNode->pPrev = pNew;
        pPrev->pNext = pNew;
    }

    template<class _ContainerType>
    void ListAppend(ListEntry<_ContainerType> *pNew, ListEntry<_ContainerType> &List)
    {
        ListInsertBefore(pNew, &List);
    }

    template<class _ContainerType>
    ListEntry<_ContainerType> *ListRemoveNode(ListEntry<_ContainerType> *pNode)
    {
        auto pNext = pNode->pNext;
        auto pPrev = pNode->pPrev;
        pNode->pPrev->pNext = pNext;
        pNode->pNext->pPrev = pPrev;
        pNode->pPrev = pNode;
        pNode->pNext = pNode;
        return pNext;
    }

    template<class _ContainerType>
    ListEntry<_ContainerType> *ListGetFirst(ListEntry<_ContainerType> &List)
    {
        return List.pNext;
    }

    template<class _ContainerType>
    ListEntry<_ContainerType> *ListGetLast(ListEntry<_ContainerType> &List)
    {
        return List.pPrev;
    }

    template<class _ContainerType>
    bool ListIsEnd(ListEntry<_ContainerType> *pNode, ListEntry<_ContainerType> &List)
    {
        return pNode == &List;
    }

    template<class _ContainerType>
    bool ListIsEmpty(ListEntry<_ContainerType> &List)
    {
        return List.pNext == &List;
    }
} // namespace LinkedList
