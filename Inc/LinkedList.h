//================================================================================================
// Resource
//================================================================================================

#pragma once

#define DECLARE_LIST_ELEMENT(Type) \
    Type *pPrev = nullptr; \
    Type *pNext = nullptr; \

namespace LinkedList
{
    template<class _ElementType>
    class CLinkedList
    {
        _ElementType *m_pHead = nullptr;
        _ElementType *m_pTail = nullptr;
        size_t m_Size = 0;

    public:
        _ElementType *GetHead() const { return m_pHead; }
        _ElementType *GetTail() const { return m_pTail; }

        bool IsEmpty() const { return m_pHead == nullptr; }

        size_t GetSize() const { return m_Size; }

        _ElementType *InsertBefore(_ElementType *pNew, _ElementType *pNode)
        {
            if (pNode)
            {
                pNew->pPrev = pNode->pPrev;
                pNode->pPrev = pNew;
            }
            else
            {
                pNew->pPrev = nullptr;

                // Assume empty list
                assert(m_pTail == nullptr);
                m_pTail = pNew; // m_pHead is set later
            }

            if (pNew->pPrev)
            {
                pNew->pPrev->pNext = pNew;
            }
            else
            {
                // Assume head insertion
                assert(m_pHead == pNode);
                m_pHead = pNew;
            }

            pNew->pNext = pNode;

            ++m_Size;

            return pNew;
        }

        _ElementType *InsertAfter(_ElementType *pNew, _ElementType *pNode)
        {
            if (pNode)
            {
                pNew->pNext = pNode->pNext;
                pNode->pNext = pNew;
            }
            else
            {
                pNew->pNext = nullptr;

                // Assume empty list
                assert(m_pHead == nullptr);
                m_pHead = pNew; // m_pTail is set later
            }
            if (pNew->pNext)
            {
                pNew->pNext->pPrev = pNew;
            }
            else
            {
                // Assume tail insertion
                assert(m_pTail == pNode);
                m_pTail = pNew;
            }

            pNew->pPrev = pNode;

            ++m_Size;
            
            return pNew;
        }

        _ElementType *Remove(_ElementType *pNode)
        {
            if (pNode->pNext)
            {
                pNode->pNext->pPrev = pNode->pPrev;
            }
            else
            {
                assert(m_pTail == pNode);
                m_pTail = pNode->pPrev;
            }

            if (pNode->pPrev)
            {
                pNode->pPrev->pNext = pNode->pNext;
            }
            else
            {
                assert(m_pHead == pNode);
                m_pHead = pNode->pNext;
            }

            _ElementType *pNextNode = pNode->pNext;
            
            pNode->pNext = nullptr;
            pNode->pPrev = nullptr;

            --m_Size;

            return pNextNode;
        }
        
        _ElementType *PushHead(_ElementType *pNew)
        {
            return InsertBefore(pNew, m_pHead);
        }

        _ElementType *PushTail(_ElementType *pNew)
        {
            return InsertAfter(pNew, m_pTail);
        }

        _ElementType *PopHead()
        {
            _ElementType *pNode = m_pHead;
            if (pNode)
            {
                Remove(pNode);
            }
            return pNode;
        }

        _ElementType *PopTail()
        {
            _ElementType *pNode = m_pTail;
            if (pNode)
            {
                Remove(pNode);
            }
            return pNode;
        }
    };

} // namespace LinkedList
