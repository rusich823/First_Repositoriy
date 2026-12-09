#pragma once
template<typename ItemType>
uint32_t LinkedList<ItemType>::getListSize() const
{
    return size_;
}

template<typename ItemType>
void LinkedList<ItemType>::addToHead(const ItemType& data)
{
    ListNode* newNode = new ListNode(data);

    newNode->setLinkToNext(head_);

    if (head_)
    {
        head_->setLinkToPrev(newNode);
    }

    head_ = newNode;

    if (!tail_)
    {
        tail_ = newNode;
    }

    size_++;
}

template<typename ItemType>
LinkedList<ItemType>::~LinkedList() {

}

template<typename ItemType>
void LinkedList<ItemType>::output() const
{
    ListNode* currentNode = head_;

    while (currentNode != nullptr)
    {
        std::cout << currentNode->getData() << " ";
        currentNode = currentNode->getLinkToNext();
    }
}

template<typename ItemType>
LinkedList<ItemType>::iterator LinkedList<ItemType>::begin()
{
    return LinkedList<ItemType>::iterator(head_);
}

template<typename ItemType>
LinkedList<ItemType>::iterator LinkedList<ItemType>::end()
{
    return LinkedList<ItemType>::iterator();
}

template<typename ItemType>
LinkedList<ItemType>::const_iterator LinkedList<ItemType>::cbegin() const
{
    return LinkedList<ItemType>::const_iterator(head_);
}

template<typename ItemType>
LinkedList<ItemType>::const_iterator LinkedList<ItemType>::cend() const
{
    return LinkedList<ItemType>::const_iterator();
}

template<typename ItemType>
LinkedList<ItemType>::iterator LinkedList<ItemType>::find(const ItemType& element) /*const*/
{
    for (LinkedList<ItemType>::iterator it = begin(); it != end(); it++)
    {
        if (*it == element)
            return it;
    }

    return end();
}

template<typename ItemType>
LinkedList<ItemType>::ListNode::ListNode(const ItemType& data, ListNode* const next, ListNode* const prev) :
    data_(data), next_(next), prev_(prev)
{

}

/*template<typename ItemType>
ItemType& LinkedList<ItemType>::ListNode::getDataRef()
{
    return data_;
}*/

template<typename ItemType>
ItemType& LinkedList<ItemType>::ListNode::getData()
{
    return data_;
}

template<typename ItemType>
const ItemType& LinkedList<ItemType>::ListNode::getData() const
{
    return data_;
}

template<typename ItemType>
void LinkedList<ItemType>::ListNode::setData(const ItemType& data)
{
    data_ = data;
}

template<typename ItemType>
LinkedList<ItemType>::ListNode* LinkedList<ItemType>::ListNode::getLinkToNext() const
{
    return next_;
}

template<typename ItemType>
void LinkedList<ItemType>::ListNode::setLinkToNext(ListNode* const next)
{
    next_ = next;
}

template<typename ItemType>
LinkedList<ItemType>::ListNode* LinkedList<ItemType>::ListNode::getLinkToPrev() const
{
    return prev_;
}

template<typename ItemType>
void LinkedList<ItemType>::ListNode::setLinkToPrev(ListNode* const prev)
{
    prev_ = prev;
}

template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType>::TemplateIterator(LinkedList<ItemType>::ListNode* currentNode) : currentNode_(currentNode) {}

template<typename ItemType>
template<typename IteratorType>
bool LinkedList<ItemType>::TemplateIterator<IteratorType>::operator!=(TemplateIterator<IteratorType> other)
{
    return currentNode_ != other.currentNode_;
}

template<typename ItemType>
template<typename IteratorType>
bool LinkedList<ItemType>::TemplateIterator<IteratorType>::operator==(TemplateIterator<IteratorType> other)
{
    return currentNode_ == other.currentNode_;
}

template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType>& LinkedList<ItemType>::TemplateIterator<IteratorType>::operator++()
{
    currentNode_ = currentNode_->getLinkToNext();
    return *this;
}

template<typename ItemType>
template<typename IteratorType>
LinkedList<ItemType>::TemplateIterator<IteratorType> LinkedList<ItemType>::TemplateIterator<IteratorType>::operator++(int)
{
    TemplateIterator<IteratorType> copy(*this);
    currentNode_ = currentNode_->getLinkToNext();
    return copy;
}

template<typename ItemType>
template<typename IteratorType>
IteratorType& LinkedList<ItemType>::TemplateIterator<IteratorType>::operator*()
{
    return currentNode_->getData();
}