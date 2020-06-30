//================================================================================================
// Resource
//================================================================================================

#pragma once

namespace LinkedList
{
    template<class _Base>
    struct ListEntry : public _Base
    {
        ListEntry *pPrev;
        ListEntry *pNext;
        template<typename ...Args>
        ListEntry(Args... args) :
            _Base(args...),
            pPrev(this),
            pNext(this) {}

        void InsertAfter(ListEntry *pNode)
        {
            pNext = pNode->pNext;
            pNode->pNext = this;
            pNext->pPrev = this;
            pPrev = pNode;
        }

        void InsertBefore(ListEntry *pNode)
        {
            pPrev = pNode->pPrev;
            pNode->pPrev = this;
            pPrev->pNext = this;
            pNext = pNode;
        }

        ListEntry *Remove()
        {
            auto pNextOld = pNext;
            auto pPrevOld = pPrev;
            pPrevOld->pNext = pNextOld;
            pNextOld->pPrev = pPrevOld;
            pPrev = this;
            pNext = this;
            return pNextOld;
        }
    };

    template<class _Base>
    void ListAppend(ListEntry<_Base> *pNode, ListEntry<_Base> &List)
    {
        pNode->InsertBefore(&List);
    }

    template<class _Base>
    ListEntry<_Base> *ListGetFirst(ListEntry<_Base> &List)
    {
        return List.pNext;
    }

    template<class _Base>
    ListEntry<_Base> *ListGetLast(ListEntry<_Base> &List)
    {
        return List.pPrev;
    }

    template<class _Base>
    bool ListIsEnd(ListEntry<_Base> *pNode, ListEntry<_Base> &List)
    {
        return pNode == &List;
    }

    template<class _Base>
    bool ListIsEmpty(ListEntry<_Base> &List)
    {
        return List.pNext == &List;
    }
} // namespace LinkedList
