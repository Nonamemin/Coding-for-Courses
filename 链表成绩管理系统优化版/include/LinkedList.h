#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <cstddef>
#include <functional>
#include <iterator>
#include <type_traits>
#include <utility>
#include <stdexcept>
#include <initializer_list>

template <typename T>
class LinkedList {
private:
    struct Node {
        T      data;
        Node*  prev;
        Node*  next;

        Node(const T& v) : data(v), prev(nullptr), next(nullptr) {}
        explicit Node(T&& v) : data(std::move(v)), prev(nullptr), next(nullptr) {}
    };

public:

    template <bool IsConst>
    class IteratorBase {
        friend class LinkedList;
    public:
        typedef std::bidirectional_iterator_tag iterator_category;
        typedef std::ptrdiff_t                  difference_type;
        typedef typename std::conditional<IsConst, const T, T>::type value_type;
        typedef typename std::conditional<IsConst, const T*, T*>::type pointer;
        typedef typename std::conditional<IsConst, const T&, T&>::type reference;

        IteratorBase() : node_(nullptr) {}
        explicit IteratorBase(Node* n) : node_(n) {}

        template <bool OtherConst>
        IteratorBase(const IteratorBase<OtherConst>& other) : node_(other.node_) {}

        reference operator*() const { return node_->data; }
        pointer   operator->() const { return &node_->data; }

        IteratorBase& operator++() { node_ = node_->next; return *this; }
        IteratorBase& operator--() { node_ = node_->prev; return *this; }
        IteratorBase operator++(int) { IteratorBase t(*this); ++(*this); return t; }

        bool operator==(const IteratorBase& o) const { return node_ == o.node_; }
        bool operator!=(const IteratorBase& o) const { return node_ != o.node_; }

        Node* node_;
    };

    typedef IteratorBase<false> iterator;
    typedef IteratorBase<true>  const_iterator;

    LinkedList();
    LinkedList(std::initializer_list<T> init);
    LinkedList(const LinkedList& other);
    LinkedList(LinkedList&& other) noexcept;
    LinkedList& operator=(const LinkedList& other);
    LinkedList& operator=(LinkedList&& other) noexcept;
    ~LinkedList();

    bool        empty() const noexcept;
    std::size_t size()  const noexcept;

    T&       front();
    const T& front() const;
    T&       back();
    const T& back()  const;

    iterator       begin();
    iterator       end();
    const_iterator begin() const;
    const_iterator end()   const;

    void push_front(const T& v);
    void push_back(const T& v);
    void push_front(T&& v);
    void push_back(T&& v);
    void pop_front();
    void pop_back();
    iterator erase(iterator pos);
    void clear() noexcept;

    template <typename Pred>
    iterator find_if(Pred pred);
    template <typename Pred>
    const_iterator find_if(Pred pred) const;

    iterator find(const T& value);
    const_iterator find(const T& value) const;

    template <typename Fn>
    void for_each(Fn fn);

    template <typename Pred>
    std::size_t remove_if(Pred pred);

    template <typename Compare = std::less<T>>
    void sort(Compare comp = Compare());
    void swap(LinkedList& other) noexcept;

private:
    Node*       head_;
    Node*       tail_;
    std::size_t size_;

    void         unlink(Node* n) noexcept;
    template <typename Compare>
    static Node* merge(Node* a, Node* b, Compare& comp);
    template <typename Compare>
    static Node* mergeSort(Node* head, Compare& comp);
    static Node* splitHalf(Node* head);
    void         appendNode(Node* n) noexcept;
};

template <typename T>
LinkedList<T>::LinkedList()
    : head_(nullptr), tail_(nullptr), size_(0)
{
}

template <typename T>
LinkedList<T>::LinkedList(std::initializer_list<T> init)
    : head_(nullptr), tail_(nullptr), size_(0)
{
    for (const T& v : init) {
        push_back(v);
    }
}

template <typename T>
LinkedList<T>::LinkedList(const LinkedList& other)
    : head_(nullptr), tail_(nullptr), size_(0)
{
    for (const_iterator it = other.begin(); it != other.end(); ++it) {
        push_back(*it);
    }
}

template <typename T>
LinkedList<T>::LinkedList(LinkedList&& other) noexcept
    : head_(other.head_), tail_(other.tail_), size_(other.size_)
{
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList& other)
{
    if (this != &other) {
        LinkedList tmp(other);
        swap(tmp);
    }
    return *this;
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator=(LinkedList&& other) noexcept
{
    if (this != &other) {
        clear();
        head_ = other.head_;
        tail_ = other.tail_;
        size_ = other.size_;
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}

template <typename T>
LinkedList<T>::~LinkedList()
{
    clear();
}

template <typename T>
bool LinkedList<T>::empty() const noexcept
{
    return size_ == 0;
}

template <typename T>
std::size_t LinkedList<T>::size() const noexcept
{
    return size_;
}

template <typename T>
T& LinkedList<T>::front()
{
    if (head_ == nullptr) {
        throw std::out_of_range("LinkedList::front on empty list");
    }
    return head_->data;
}

template <typename T>
const T& LinkedList<T>::front() const
{
    if (head_ == nullptr) {
        throw std::out_of_range("LinkedList::front on empty list");
    }
    return head_->data;
}

template <typename T>
T& LinkedList<T>::back()
{
    if (tail_ == nullptr) {
        throw std::out_of_range("LinkedList::back on empty list");
    }
    return tail_->data;
}

template <typename T>
const T& LinkedList<T>::back() const
{
    if (tail_ == nullptr) {
        throw std::out_of_range("LinkedList::back on empty list");
    }
    return tail_->data;
}

template <typename T>
typename LinkedList<T>::iterator LinkedList<T>::begin()
{
    return iterator(head_);
}

template <typename T>
typename LinkedList<T>::iterator LinkedList<T>::end()
{
    return iterator(nullptr);
}

template <typename T>
typename LinkedList<T>::const_iterator LinkedList<T>::begin() const
{
    return const_iterator(head_);
}

template <typename T>
typename LinkedList<T>::const_iterator LinkedList<T>::end() const
{
    return const_iterator(nullptr);
}

template <typename T>
void LinkedList<T>::appendNode(Node* n) noexcept
{
    n->prev = tail_;
    n->next = nullptr;
    if (tail_ != nullptr) {
        tail_->next = n;
    } else {
        head_ = n;
    }
    tail_ = n;
    ++size_;
}

template <typename T>
void LinkedList<T>::push_front(const T& v)
{
    Node* n = new Node(v);
    n->next = head_;
    if (head_ != nullptr) {
        head_->prev = n;
    } else {
        tail_ = n;
    }
    head_ = n;
    ++size_;
}

template <typename T>
void LinkedList<T>::push_back(const T& v)
{
    appendNode(new Node(v));
}

template <typename T>
void LinkedList<T>::push_front(T&& v)
{
    Node* n = new Node(std::move(v));
    n->next = head_;
    if (head_ != nullptr) {
        head_->prev = n;
    } else {
        tail_ = n;
    }
    head_ = n;
    ++size_;
}

template <typename T>
void LinkedList<T>::push_back(T&& v)
{
    appendNode(new Node(std::move(v)));
}

template <typename T>
void LinkedList<T>::pop_front()
{
    if (head_ == nullptr) {
        throw std::out_of_range("LinkedList::pop_front on empty list");
    }
    unlink(head_);
}

template <typename T>
void LinkedList<T>::pop_back()
{
    if (tail_ == nullptr) {
        throw std::out_of_range("LinkedList::pop_back on empty list");
    }
    unlink(tail_);
}

template <typename T>
void LinkedList<T>::unlink(Node* n) noexcept
{
    if (n->prev != nullptr) {
        n->prev->next = n->next;
    } else {
        head_ = n->next;
    }
    if (n->next != nullptr) {
        n->next->prev = n->prev;
    } else {
        tail_ = n->prev;
    }
    delete n;
    --size_;
}

template <typename T>
typename LinkedList<T>::iterator LinkedList<T>::erase(iterator pos)
{
    Node* n = pos.node_;
    if (n == nullptr) {
        return end();
    }
    Node* nextNode = n->next;
    unlink(n);
    return iterator(nextNode);
}

template <typename T>
void LinkedList<T>::clear() noexcept
{
    Node* cur = head_;
    while (cur != nullptr) {
        Node* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

template <typename T>
template <typename Pred>
typename LinkedList<T>::iterator LinkedList<T>::find_if(Pred pred)
{
    for (iterator it = begin(); it != end(); ++it) {
        if (pred(*it)) {
            return it;
        }
    }
    return end();
}

template <typename T>
template <typename Pred>
typename LinkedList<T>::const_iterator LinkedList<T>::find_if(Pred pred) const
{
    for (const_iterator it = begin(); it != end(); ++it) {
        if (pred(*it)) {
            return it;
        }
    }
    return end();
}

template <typename T>
typename LinkedList<T>::iterator LinkedList<T>::find(const T& value)
{
    iterator it = begin();
    while (it != end()) {
        if (*it == value) {
            return it;
        }
        ++it;
    }
    return end();
}

template <typename T>
typename LinkedList<T>::const_iterator LinkedList<T>::find(const T& value) const
{
    const_iterator it = begin();
    while (it != end()) {
        if (*it == value) {
            return it;
        }
        ++it;
    }
    return end();
}

template <typename T>
template <typename Fn>
void LinkedList<T>::for_each(Fn fn)
{
    for (iterator it = begin(); it != end(); ++it) {
        fn(*it);
    }
}

template <typename T>
template <typename Pred>
std::size_t LinkedList<T>::remove_if(Pred pred)
{
    std::size_t removed = 0;
    iterator it = begin();
    while (it != end()) {
        if (pred(*it)) {
            it = erase(it);
            ++removed;
        } else {
            ++it;
        }
    }
    return removed;
}

template <typename T>
template <typename Compare>
typename LinkedList<T>::Node* LinkedList<T>::merge(Node* a, Node* b, Compare& comp)
{
    if (a == nullptr) {
        if (b != nullptr) b->prev = nullptr;
        return b;
    }
    if (b == nullptr) {
        a->prev = nullptr;
        return a;
    }

    Node* result = nullptr;
    if (comp(b->data, a->data)) {
        result = b;
        result->next = merge(a, b->next, comp);
        if (result->next != nullptr) {
            result->next->prev = result;
        }
    } else {
        result = a;
        result->next = merge(a->next, b, comp);
        if (result->next != nullptr) {
            result->next->prev = result;
        }
    }
    result->prev = nullptr;
    return result;
}

template <typename T>
typename LinkedList<T>::Node* LinkedList<T>::splitHalf(Node* head)
{
    Node* slow = head;
    Node* fast = head->next;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

template <typename T>
template <typename Compare>
typename LinkedList<T>::Node* LinkedList<T>::mergeSort(Node* head, Compare& comp)
{
    if (head == nullptr || head->next == nullptr) {
        if (head != nullptr) head->prev = nullptr;
        return head;
    }

    Node* mid = splitHalf(head);
    Node* right = mid->next;
    mid->next = nullptr;
    if (right != nullptr) {
        right->prev = nullptr;
    }

    Node* leftSorted  = mergeSort(head, comp);
    Node* rightSorted = mergeSort(right, comp);
    return merge(leftSorted, rightSorted, comp);
}

template <typename T>
template <typename Compare>
void LinkedList<T>::sort(Compare comp)
{
    if (size_ < 2) {
        return;
    }
    head_ = mergeSort(head_, comp);

    Node* prev = nullptr;
    Node* cur = head_;
    while (cur != nullptr) {
        cur->prev = prev;
        prev = cur;
        cur = cur->next;
    }
    tail_ = prev;
}

template <typename T>
void LinkedList<T>::swap(LinkedList& other) noexcept
{
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(size_, other.size_);
}

#endif
