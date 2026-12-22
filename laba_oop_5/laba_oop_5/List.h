#pragma once
#include <iostream> 
#include <stdint.h>

template<typename ItemType>
class LinkedList
{
public:

    class ListNode;

    template<typename IteratorType>
    class TemplateIterator;

    using iterator = TemplateIterator<ItemType>;
    using const_iterator = TemplateIterator<const ItemType>;

    LinkedList() = default;
    LinkedList(const ItemType* array, uint32_t size);
    LinkedList(const  LinkedList& other);
    ~LinkedList();


    LinkedList<ItemType>& operator=(const  LinkedList& other);
    ItemType& operator[](uint32_t index);
    const ItemType& operator[](uint32_t index) const;
    bool operator==(const LinkedList& other) const;
    bool operator!=(const LinkedList& other) const;
    LinkedList& operator+=(const LinkedList& other);
    LinkedList operator+(const LinkedList& other) const;

    uint32_t getListSize() const;

    void addToHead(const ItemType& data);
    void addToTail(const ItemType& data);
    void remove_head();
    void remove_tail();
    void remove_pos(uint32_t ind);
    void output() const;
    void input();
    void swap(LinkedList& other);
    void add_pos(const ItemType& data, uint32_t pos);
    void addAfterKey(const ItemType& data, const ItemType& key);
    void remove_key(const ItemType& data);
    void clear();
    void sort();
    void revers();
    void remove_between();

    LinkedList<ItemType> getSublist(uint32_t pos1, uint32_t pos2) const;
    LinkedList<ItemType> getSublist_zn(const ItemType pos1,const  ItemType pos2) const;
    LinkedList<ItemType> longest_monotonic() const;

    ListNode* find(const ItemType& data) const;
    ListNode* find_max() const;
    ListNode* find_min() const;

    template <typename T>
    friend std::ostream& operator<<(std::ostream& out, const LinkedList<T>& s);
    template <typename T>
    friend std::istream& operator>>(std::istream& inp, LinkedList<T>& s);


    bool is_Empty() const;
    bool is_sort() const;

    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end() const;
    const_iterator cbegin() const;
    const_iterator cend() const;

    iterator del_k(iterator first, iterator last);
    iterator del(iterator pos);
    iterator insert(iterator pos, const ItemType& data);
    iterator find_it(const ItemType& element) /*comst*/;    
    const_iterator find_it(const ItemType& element) const;
private:

    ListNode* head_ = nullptr, * tail_ = nullptr;
    uint32_t size_ = 0;
};

template<typename ItemType>
class LinkedList<ItemType>::ListNode
{
public:

    ListNode() = default;
    ListNode(const ItemType& data, ListNode* const next = nullptr, ListNode* const prev = nullptr);
    ~ListNode() = default;

    ItemType& getData();
    const ItemType& getData() const;
    void setData(const ItemType& data);

    ListNode* getLinkToNext() const;
    void setLinkToNext(ListNode* const next);

    ListNode* getLinkToPrev() const;
    void setLinkToPrev(ListNode* const prev);


private:

    ItemType data_ = ItemType();
    ListNode* next_ = nullptr, * prev_ = nullptr;
};

template<typename ItemType>
template<typename IteratorType>
class LinkedList<ItemType>::TemplateIterator
{
public:
    friend class LinkedList<ItemType>;

    TemplateIterator() = default;
    TemplateIterator(ListNode* currentNode);
    TemplateIterator(const TemplateIterator& other) = default;

    bool operator!=(TemplateIterator other) const;
    bool operator==(TemplateIterator other) const;
    TemplateIterator& operator++();
    TemplateIterator operator++(int);
    IteratorType& operator*();
    IteratorType& operator*() const;

private:

    ListNode* currentNode_ = nullptr;
};

#include "List.inl"