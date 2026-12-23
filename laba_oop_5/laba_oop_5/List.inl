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
void LinkedList<ItemType>::revers() {
	for (uint32_t i = 0, j = size_ - 1; i < size_ / 2; i++, j--) {
		ItemType copy = (*this)[i];
		(*this)[i] = (*this)[j];
		(*this)[j] = copy;
	}
}


template<typename ItemType>
LinkedList<ItemType> LinkedList<ItemType>::getSublist(uint32_t pos1, uint32_t pos2) const {
	LinkedList<ItemType> res;
	if (pos1 >= size_ || pos2 >= size_ || pos1 > pos2) return res;
	for (uint32_t i = pos1 + 1; i < pos2; i++) {
		res.addToTail((*this)[i]);
	}
	return res;
}

template<typename ItemType>
LinkedList<ItemType> LinkedList<ItemType>::getSublist_zn(const ItemType pos1, const ItemType pos2) const {
	LinkedList<ItemType> res;
	if (is_Empty()) return res;

	ItemType min_val = pos1;
	ItemType max_val = pos2;
	if (pos1 > pos2) {
		min_val = pos2;
		max_val = pos1;
	}

	for (ListNode* current = head_; current != nullptr; current = current->getLinkToNext()) {
		if (current->getData() > min_val && current->getData() < max_val) {
			res.addToTail(current->getData());
		}
	}

	return res;
}
template<typename ItemType>
void LinkedList<ItemType>::remove_between() {
	if (size_ < 3) return;
	iterator min_it = find_min();
	iterator max_it = find_max();
	bool flsg = false;
	for (iterator current = min_it; current != end(); current++) {
		if (current == max_it) {
			flsg = true;
			break;
		}
	}
	if (flsg) {
		for (iterator current = ++min_it; current != max_it; current++) {
			*current = ItemType();
		}
	}
	else {
		for (iterator current = ++max_it; current != min_it; current++) {
			*current = ItemType();
		}
	}
}

template<typename ItemType>
bool LinkedList<ItemType>::is_sort() const {
	bool flsg_up = true;
	for (ListNode* current = head_; current->getLinkToNext() != nullptr; current = current->getLinkToNext()) {
		if (current->getData() > current->getLinkToNext()->getData()) {
			flsg_up = false;
			break;
		}
	}
	if (flsg_up) return true;

	bool flsg_down = true;
	for (ListNode* current = head_; current->getLinkToNext() != nullptr; current = current->getLinkToNext()) {
		if (current->getData() < current->getLinkToNext()->getData()) {
			flsg_down = false;
			break;
		}
	}
	return flsg_down;
}

template<typename ItemType>
LinkedList<ItemType> LinkedList<ItemType>::longest_monotonic() const {
	LinkedList<ItemType> res;
	if (is_Empty()) return res;
	if (size_ == 1) {
		res.addToTail(head_->getData());
		return res;
	}

	ListNode* best_start = head_;
	uint32_t max_len = 1;

	ListNode* cur_start = head_;
	uint32_t cur_len = 1;
	for (ListNode* current = head_; current->getLinkToNext() != nullptr; current = current->getLinkToNext()) {
		if (current->getData() <= current->getLinkToNext()->getData()) {
			cur_len++;
			if (cur_len > max_len) {
				max_len = cur_len;
				best_start = cur_start;
			}
		}
		else {
			cur_start = current->getLinkToNext();
			cur_len = 1;
		}
	}

	cur_start = head_;
	cur_len = 1;
	for (ListNode* current = head_; current->getLinkToNext() != nullptr; current = current->getLinkToNext()) {
		if (current->getData() >= current->getLinkToNext()->getData()) {
			cur_len++;
			if (cur_len > max_len) {
				max_len = cur_len;
				best_start = cur_start;
			}
		}
		else {
			cur_start = current->getLinkToNext();
			cur_len = 1;
		}
	}

	ListNode* current = best_start;
	for (uint32_t i = 0; i < max_len && current != nullptr; i++, current = current->getLinkToNext()) {
		res.addToTail(current->getData());
	}

	return res;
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
void LinkedList<ItemType>::remove_head() {
	if (head_ == nullptr) return;
	ListNode* current = head_;
	head_ = head_->getLinkToNext();
	if (head_ == nullptr) {
		tail_ = nullptr;
	}
	else head_->setLinkToPrev(nullptr);
	delete current;
	size_--;
}
template<typename ItemType>
void LinkedList<ItemType>::remove_tail() {
	if (tail_ == nullptr) return;
	ListNode* copy = tail_;
	tail_ = tail_->getLinkToPrev();
	if (tail_ == nullptr) {
		head_ = nullptr;
	}
	else tail_->setLinkToNext(nullptr);
	delete copy;
	size_--;
}

template<typename ItemType>
void LinkedList<ItemType> ::remove_pos(uint32_t ind) {
	if (ind >= size_) return;
	if (ind == 0) {
		remove_head(); return;
	}
	if (ind == size_ - 1) {
		remove_tail();
		return;
	}
	ListNode* current = head_;
	for (uint32_t i = 0; i < ind; current = current->getLinkToNext(), i++);
	ListNode* prev = current->getLinkToPrev();
	ListNode* next = current->getLinkToNext();
	prev->setLinkToNext(next);
	next->setLinkToPrev(prev);
	delete current;
	size_--;

}
template<typename ItemType>
void LinkedList<ItemType>::add_pos(const ItemType& data, uint32_t pos) {
	if (pos > size_) return;
	if (pos == 0) { addToHead(data); return; }
	if (pos == size_) { addToTail(data); return; }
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


template<typename ItemType>
void LinkedList<ItemType>::addAfterKey(const ItemType& data, const ItemType& key) {
	ListNode* current = find(key);
	if (current == nullptr) return;
	if (current == tail_) { addToTail(data); return; }
	ListNode* newNode = new ListNode(data);
	ListNode* prevNext = current->getLinkToNext();
	current->setLinkToNext(newNode);
	newNode->setLinkToPrev(current);
	newNode->setLinkToNext(prevNext);
	prevNext->setLinkToPrev(newNode);
	size_++;

}


template<typename ItemType>
void LinkedList<ItemType>::remove_key(const ItemType& data) {
	ListNode* current = find(data);
	if (current == nullptr) return;
	if (current == head_) { remove_head(); return; }
	if (current == tail_) { remove_tail(); return; }
	ListNode* prevNext = current->getLinkToNext();
	ListNode* prev = current->getLinkToPrev();
	prevNext->setLinkToPrev(prev);
	prev->setLinkToNext(prevNext);
	delete current;
	size_--;
}


template<typename ItemType>
bool LinkedList<ItemType>::is_Empty() const {
	if (size_ == 0 || head_ == nullptr) return true;
	return false;
}


template<typename ItemType>
void  LinkedList<ItemType>::clear() {
	if (this->is_Empty() == true) return;
	while (!(this->is_Empty())) {
		remove_head();
	}
}


template<typename ItemType>
void  LinkedList<ItemType>::sort() {
	if (is_Empty()) return;
	if (size_ < 2) return;
	for (ListNode* i = head_; i != nullptr; i = i->getLinkToNext()) {
		for (ListNode* j = i->getLinkToNext(); j != nullptr; j = j->getLinkToNext()) {
			if (j->getData() < i->getData()) {
				ItemType cop = i->getData();
				i->setData(j->getData());
				j->setData(cop);
			}
		}
	}
}




// operators
template<typename ItemType>
bool LinkedList<ItemType>::operator==(const LinkedList& other) const {
	if (size_ != other.size_) return false;
	ListNode* current = head_;
	ListNode* current1 = other.head_;
	for (uint32_t i = 0; i < size_; current = current->getLinkToNext(), i++, current1 = current1->getLinkToNext()) {
		if (current->getData() != current1->getData()) return false;
	}
	return true;
}

template<typename ItemType>
bool LinkedList<ItemType>::operator!=(const LinkedList& other) const {
	return !(*this == other);
}
template<typename ItemType>
LinkedList < ItemType> LinkedList<ItemType>::operator+(const LinkedList& other) const {
	LinkedList result(*this);
	result += other;
	return result;
}

template<typename ItemType>
LinkedList < ItemType>& LinkedList<ItemType>::operator+=(const LinkedList& other) {
	ListNode* current1 = other.head_;
	uint32_t count = other.size_;
	for (uint32_t i = 0; i < count; current1 = current1->getLinkToNext(), i++) {
		addToTail(current1->getData());
	}
	return *this;
}
template<typename ItemType>
ItemType& LinkedList<ItemType>::operator[](uint32_t index) {
	ListNode* current = head_;
	for (uint32_t i = 0; i < index; current = current->getLinkToNext(), i++);
	return current->getData();
}

template<typename ItemType>
const ItemType& LinkedList<ItemType>::operator[](uint32_t index) const {
	ListNode* current = head_;
	for (uint32_t i = 0; i < index; current = current->getLinkToNext(), i++);
	return current->getData();
}

template<typename ItemType>
LinkedList<ItemType>& LinkedList<ItemType>::operator=(const  LinkedList& other) {
	if (this == &other) return *this;
	LinkedList copy(other);
	swap(copy);
	return *this;
}



template <typename T>
std::ostream& operator<<(std::ostream& out, const LinkedList<T>& s) {
	typename LinkedList<T>::ListNode* current = s.head_;
	for (uint32_t i = 0; i < s.getListSize(); current = current->getLinkToNext(), i++) {
		out << current->getData() << " ";
	}
	return out;
}

template <typename T>
std::istream& operator>>(std::istream& inp, LinkedList<T>& s) {
	s.clear();
	uint32_t count = 0;
	inp >> count;
	for (uint32_t i = 0; i < count; i++) {
		T value = T();
		inp >> value;
		s.addToTail(value);
	}
	return inp;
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
typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::find_max() const {
	if (is_Empty() == true) return nullptr;
	ListNode* flsg = head_;
	ListNode* current = head_->getLinkToNext();
	for (uint32_t i = 1; i < size_; current = current->getLinkToNext(), i++) {
		if (flsg->getData() < current->getData()) {
			flsg = current;
		}
	}
	return flsg;
}

template<typename ItemType>
typename LinkedList<ItemType>::ListNode* LinkedList<ItemType>::find_min() const {
	if (is_Empty() == true) return nullptr;
	ListNode* flsg = head_;
	ListNode* current = head_->getLinkToNext();
	for (uint32_t i = 1; i < size_; current = current->getLinkToNext(), i++) {
		if (flsg->getData() > current->getData()) {
			flsg = current;
		}
	}
	return flsg;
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
	std::cout << std::endl;
}

template<typename ItemType>
void LinkedList<ItemType>::input() {
	std::cin >> size_;
	LinkedList<ItemType> copy;
	for (uint32_t i = 0; i < size_; i++) {
		ItemType zn;
		std::cin >> zn;
		copy.addToTail(zn);
	}
	std::cout << std::endl;
	swap(copy);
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
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::begin() const
{
	return cbegin();
}

template<typename ItemType>
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::end() const
{
	return cend();
}





template<typename ItemType>
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::cend() const
{
	return LinkedList<ItemType>::const_iterator();
}

template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::find_it(const ItemType& element) /*const*/
{
	for (LinkedList<ItemType>::iterator it = begin(); it != end(); it++)
	{
		if (*it == element)
			return it;
	}

	return end();
}


template<typename ItemType>
typename LinkedList<ItemType>::const_iterator LinkedList<ItemType>::find_it(const ItemType& element) const {
	for (LinkedList<ItemType>::const_iterator it = begin(); it != end(); it++)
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
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::del(iterator pos) {
	if (pos == end()) return end();
	if (pos.currentNode_ == head_) { remove_head(); return iterator(head_); }
	if (pos.currentNode_ == tail_) { remove_tail(); return end(); }

	ListNode* current = pos.currentNode_;
	ListNode* prevNode = current->getLinkToPrev();
	ListNode* next = current->getLinkToNext();
	next->setLinkToPrev(prevNode);
	prevNode->setLinkToNext(next);
	delete current;
	size_--;
	return iterator(next);
}

template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::del_k(iterator first, iterator last) {
	while (first != last) {
		first = del(first);
	}
	return last;
}



template<typename ItemType>
typename LinkedList<ItemType>::iterator LinkedList<ItemType>::insert(iterator pos, const ItemType& data) {
	if (pos == begin()) { addToHead(data); return iterator(head_); }
	if (pos == end()) { addToTail(data); return iterator(tail_); }
	ListNode* newNode = new ListNode(data);
	ListNode* current = pos.currentNode_;
	ListNode* prevNode = current->getLinkToPrev();
	newNode->setLinkToPrev(prevNode);
	prevNode->setLinkToNext(newNode);
	current->setLinkToPrev(newNode);
	newNode->setLinkToNext(current);
	size_++;
	return iterator(newNode);
}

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
bool LinkedList<ItemType>::TemplateIterator<IteratorType>::operator!=(TemplateIterator<IteratorType> other) const
{
	return currentNode_ != other.currentNode_;
}

template<typename ItemType>
template<typename IteratorType>
bool LinkedList<ItemType>::TemplateIterator<IteratorType>::operator==(TemplateIterator<IteratorType> other) const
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

template<typename ItemType>
template<typename IteratorType>
IteratorType& LinkedList<ItemType>::TemplateIterator<IteratorType>::operator*() const
{
	return currentNode_->getData();
}