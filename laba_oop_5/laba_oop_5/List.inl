#pragma once


template<typename ItemType>
LinkedList<ItemType>::LinkedList(const ItemType* array, uint32_t size) {
	for (uint32_t i = 0; i < size; i++) {
		addToTail(array[i]);
	}
}

template<typename ItemType>
LinkedList<ItemType>::LinkedList(const  LinkedList& other) {
	ListNode* current = other.head_;
	while (current != nullptr) {
		addToTail(current->getData());
		current = current->getLinkToNext();
	}
}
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
void LinkedList<ItemType>::swap(LinkedList& other) {
	uint32_t cop = size_;
	size_ = other.size_;
	other.size_ = cop;
	ListNode* cop_h = head_;
	head_ = other.head_;
	other.head_ = cop_h;
	ListNode* cop_t = tail_;
	tail_ = other.tail_;
	other.tail_ = cop_t;
}

template<typename ItemType>
void LinkedList<ItemType>::addToTail(const ItemType& data) {
	ListNode* newNode = new ListNode(data);
	newNode->setLinkToPrev(tail_);

	if (tail_) {
		tail_->setLinkToNext(newNode);
	}
	tail_ = newNode;
	if (!head_) {
		head_ = newNode;
	}
	size_++;
}

template<typename ItemType>
void LinkedList<ItemType>::add_pos(const ItemType& data, uint32_t pos) {
	if (pos > size_) return;
	if (pos == 0) {		addToHead(data); return;}
	if (pos == size_) {addToTail(data); return;}
	ListNode* current = head_;
	for (uint32_t i = 0; i < pos; current = current->getLinkToNext(), i++);
	ListNode* prevNode = current->getLinkToPrev();
	ListNode* newNode = new ListNode(data);
	prevNode->setLinkToNext(newNode);
	newNode->setLinkToNext(current);
	newNode->setLinkToPrev(prevNode);
	current->setLinkToPrev(newNode);
	size_++;
}
// operators

template<typename ItemType>
LinkedList<ItemType>& LinkedList<ItemType>::operator=(const  LinkedList& other) {
	if (this == &other) return *this;
	LinkedList copy(other);
	swap(copy);
	return *this;
}

//
template<typename ItemType>
LinkedList<ItemType>::~LinkedList() {
	while (head_ != nullptr) {
		ListNode* next = head_->getLinkToNext();
		delete head_;
		head_ = next;
	}
	tail_ = nullptr;
	size_ = 0;
}

template<typename ItemType>
typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::find(const ItemType& data) const {
	ListNode* flsg = head_;
	for (; flsg != nullptr; flsg = flsg->getLinkToNext()) {
		if (flsg->getData() == data) return flsg;
	}
	return nullptr;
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
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::begin()
{
	return LinkedList<ItemType>::iterator(head_);
}

template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::end()
{
	return LinkedList<ItemType>::iterator();
}

template<typename ItemType>
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::cbegin() const
{
	return LinkedList<ItemType>::const_iterator(head_);
}

template<typename ItemType>
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::cend() const
{
	return LinkedList<ItemType>::const_iterator();
}

template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::find(const ItemType& element) /*const*/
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
typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::ListNode::getLinkToNext() const
{
	return next_;
}

template<typename ItemType>
void LinkedList<ItemType>::ListNode::setLinkToNext(ListNode* const next)
{
	next_ = next;
}

template<typename ItemType>
typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::ListNode::getLinkToPrev() const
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