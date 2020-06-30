//================================================================================================
// Resource
//================================================================================================

#pragma once

template<class _ContainerType>
struct ListEntry
{
    _ContainerType *pPrev;
    _ContainerType *pNext;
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
    ListInsertAfter(pNew, List.pPrev);
}

template<class _ContainerType>
void ListRemoveNode(ListEntry<_ContainerType> *pNode)
{
    auto pNext = pNode->pNext;
    auto pPrev = pNode->pPrev;
    pNode->pPrev->pNext = pNext;
    pNode->pNext->pPrev = pPrev;
    pNode->pPrev = pNode;
    pNode->pNext = pNode;
}

template<class _ContainerType>
ListEntry<_ContainerType> *ListGetFirst(ListEntry<_ContainerType> &List)
{
    return pList.pNext;
}

template<class _ContainerType>
ListEntry<_ContainerType> *ListGetLast(ListEntry<_ContainerType> &List)
{
    return pList.pPrev;
}

template<class _ContainerType>
bool IsEnd(ListEntry<_ContainerType> *pNode, ListEntry<_ContainerType> &List)
{
    return pList->pNext == pList;
}

