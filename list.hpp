#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>

namespace sjtu {
/**
 * a data container like std::list
 * allocate random memory addresses for data and they are doubly-linked in a list.
 */
template<typename T>
class list {
protected:
    struct node_base {
        node_base *prev;
        node_base *next;
        node_base() : prev(this), next(this) {}
    };

    struct node : node_base {
        T value;
        node() = delete;
        explicit node(const T &v) : node_base(), value(v) {}
    };

protected:
    /**
     * add data members for linked list as protected members
     */
    node_base sentinel;
    size_t length = 0;

    /**
     * insert node cur before node pos
     * return the inserted node cur
     */
    node *insert(node_base *pos, node *cur) {
        // splice cur before pos
        cur->next = pos;
        cur->prev = pos->prev;
        pos->prev->next = cur;
        pos->prev = cur;
        ++length;
        return cur;
    }
    /**
     * remove node pos from list (no need to delete the node)
     * return the removed node pos
     */
    node *erase(node_base *pos) {
        pos->prev->next = pos->next;
        pos->next->prev = pos->prev;
        --length;
        return static_cast<node *>(pos);
    }

public:
    class const_iterator;
    class iterator {
    private:
        /**
         * TODO add data members
         *   just add whatever you want.
         */
        node_base *cur;
        const node_base *owner; // sentinel address of owning list
        friend class const_iterator;
        friend class list<T>;
    public:
        iterator() : cur(nullptr), owner(nullptr) {}
        iterator(node_base *c, const node_base *o) : cur(c), owner(o) {}
        /**
         * iter++
         */
        iterator operator++(int) {
            iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        /**
         * ++iter
         */
        iterator & operator++() {
            if (owner == nullptr || cur == nullptr) throw invalid_iterator();
            // increment on end() is invalid
            if (cur == owner) throw invalid_iterator();
            cur = cur->next;
            return *this;
        }
        /**
         * iter--
         */
        iterator operator--(int) {
            iterator tmp = *this;
            --(*this);
            return tmp;
        }
        /**
         * --iter
         */
        iterator & operator--() {
            if (owner == nullptr || cur == nullptr) throw invalid_iterator();
            // if currently at begin(), decrement is invalid
            if (cur == owner) {
                // from end() to last element if not empty
                if (owner->prev == owner) throw invalid_iterator();
                cur = cur->prev;
                return *this;
            }
            if (cur->prev == owner) throw invalid_iterator();
            cur = cur->prev;
            return *this;
        }
        /**
         * TODO *it
         * remember to throw if iterator is invalid
         */
        T & operator *() const {
            if (owner == nullptr || cur == nullptr || cur == owner) throw invalid_iterator();
            return static_cast<node *>(cur)->value;
        }
        /**
         * TODO it->field
         * remember to throw if iterator is invalid
         */
        T * operator ->() const {
            if (owner == nullptr || cur == nullptr || cur == owner) throw invalid_iterator();
            return &(static_cast<node *>(cur)->value);
        }
        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator &rhs) const {
            return cur == rhs.cur && owner == rhs.owner;
        }
        bool operator==(const const_iterator &rhs) const { return cur == rhs.cur && owner == rhs.owner; }
        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
    };
    /**
     * TODO
     * has same function as iterator, just for a const object.
     * should be able to construct from an iterator.
     */
    class const_iterator {
    private:
        const node_base *cur;
        const node_base *owner;
        friend class list<T>;
    public:
        const_iterator() : cur(nullptr), owner(nullptr) {}
        const_iterator(const node_base *c, const node_base *o) : cur(c), owner(o) {}
        const_iterator(const iterator &it) : cur(it.cur), owner(it.owner) {}
        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        const_iterator & operator++() {
            if (owner == nullptr || cur == nullptr) throw invalid_iterator();
            if (cur == owner) throw invalid_iterator();
            cur = cur->next;
            return *this;
        }
        const_iterator operator--(int) {
            const_iterator tmp = *this;
            --(*this);
            return tmp;
        }
        const_iterator & operator--() {
            if (owner == nullptr || cur == nullptr) throw invalid_iterator();
            if (cur == owner) {
                if (owner->prev == owner) throw invalid_iterator();
                cur = cur->prev;
                return *this;
            }
            if (cur->prev == owner) throw invalid_iterator();
            cur = cur->prev;
            return *this;
        }
        const T & operator *() const {
            if (owner == nullptr || cur == nullptr || cur == owner) throw invalid_iterator();
            return static_cast<const node *>(cur)->value;
        }
        const T * operator ->() const {
            if (owner == nullptr || cur == nullptr || cur == owner) throw invalid_iterator();
            return &(static_cast<const node *>(cur)->value);
        }
        bool operator==(const const_iterator &rhs) const {
            return cur == rhs.cur && owner == rhs.owner;
        }
        bool operator==(const iterator &rhs) const {
            return cur == rhs.cur && owner == rhs.owner;
        }
        bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
    };
    
    /**
     * TODO Constructs
     * Atleast two: default constructor, copy constructor
     */
    list() : sentinel(), length(0) {}
    list(const list &other) : sentinel(), length(0) {
        for (const_iterator it = other.cbegin(); it != other.cend(); ++it) {
            push_back(*it);
        }
    }
    /**
     * TODO Destructor
     */
    virtual ~list() { clear(); }
    /**
     * TODO Assignment operator
     */
    list &operator=(const list &other) {
        if (this == &other) return *this;
        clear();
        for (const_iterator it = other.cbegin(); it != other.cend(); ++it) {
            push_back(*it);
        }
        return *this;
    }
    /**
     * access the first / last element
     * throw container_is_empty when the container is empty.
     */
    const T & front() const {
        if (empty()) throw container_is_empty();
        return static_cast<const node *>(sentinel.next)->value;
    }
    const T & back() const {
        if (empty()) throw container_is_empty();
        return static_cast<const node *>(sentinel.prev)->value;
    }
    /**
     * returns an iterator to the beginning.
     */
    iterator begin() { return iterator(sentinel.next, &sentinel); }
    const_iterator cbegin() const { return const_iterator(sentinel.next, &sentinel); }
    /**
     * returns an iterator to the end.
     */
    iterator end() { return iterator(const_cast<node_base *>(&sentinel), &sentinel); }
    const_iterator cend() const { return const_iterator(&sentinel, &sentinel); }
    /**
     * checks whether the container is empty.
     */
    virtual bool empty() const { return length == 0; }
    /**
     * returns the number of elements
     */
    virtual size_t size() const { return length; }

    /**
     * clears the contents
     */
    virtual void clear() {
        node_base *p = sentinel.next;
        while (p != &sentinel) {
            node_base *nxt = p->next;
            delete static_cast<node *>(p);
            p = nxt;
        }
        sentinel.next = sentinel.prev = &sentinel;
        length = 0;
    }
    /**
     * insert value before pos (pos may be the end() iterator)
     * return an iterator pointing to the inserted value
     * throw if the iterator is invalid
     */
    virtual iterator insert(iterator pos, const T &value) {
        if (pos.owner != &sentinel) throw invalid_iterator();
        node *n = new node(value);
        insert(pos.cur, n);
        return iterator(n, &sentinel);
    }
    /**
     * remove the element at pos (the end() iterator is invalid)
     * returns an iterator pointing to the following element, if pos pointing to the last element, end() will be returned.
     * throw if the container is empty, the iterator is invalid
     */
    virtual iterator erase(iterator pos) {
        if (empty()) throw container_is_empty();
        if (pos.owner != &sentinel || pos.cur == nullptr || pos.cur == &sentinel) throw invalid_iterator();
        node_base *nxt = pos.cur->next;
        node *removed = erase(pos.cur);
        delete removed;
        return iterator(nxt, &sentinel);
    }
    /**
     * adds an element to the end
     */
    void push_back(const T &value) { insert(end(), value); }
    /**
     * removes the last element
     * throw when the container is empty.
     */
    void pop_back() {
        if (empty()) throw container_is_empty();
        iterator it = end();
        --it;
        erase(it);
    }
    /**
     * inserts an element to the beginning.
     */
    void push_front(const T &value) { insert(begin(), value); }
    /**
     * removes the first element.
     * throw when the container is empty.
     */
    void pop_front() {
        if (empty()) throw container_is_empty();
        erase(begin());
    }
    /**
     * sort the values in ascending order with operator< of T
     */
    void sort() {
        if (length <= 1) return;
        // collect node pointers
        node **arr = new node *[length];
        size_t idx = 0;
        for (node_base *p = sentinel.next; p != &sentinel; p = p->next) {
            arr[idx++] = static_cast<node *>(p);
        }
        auto cmp = [](node *a, node *b) { return a->value < b->value; };
        sjtu::sort<node *>(arr, arr + length, cmp);
        // relink according to sorted order
        sentinel.next = arr[0];
        arr[0]->prev = &sentinel;
        for (size_t i = 1; i < length; ++i) {
            arr[i - 1]->next = arr[i];
            arr[i]->prev = arr[i - 1];
        }
        arr[length - 1]->next = &sentinel;
        sentinel.prev = arr[length - 1];
        delete [] arr;
    }
    /**
     * merge two sorted lists into one (both in ascending order)
     * compare with operator< of T
     * container other becomes empty after the operation
     * for equivalent elements in the two lists, the elements from *this shall always precede the elements from other
     * the order of equivalent elements of *this and other does not change.
     * no elements are copied or moved
     */
    void merge(list &other) {
        if (this == &other || other.empty()) return;
        node_base *a = sentinel.next;
        node_base *b = other.sentinel.next;
        while (a != &sentinel && b != &other.sentinel) {
            node *na = static_cast<node *>(a);
            node *nb = static_cast<node *>(b);
            if (nb->value < na->value) {
                // detach nb from other
                node_base *nextb = b->next;
                b->prev->next = b->next;
                b->next->prev = b->prev;
                // insert b before a in this
                b->next = a;
                b->prev = a->prev;
                a->prev->next = b;
                a->prev = b;
                // sizes
                ++length;
                --other.length;
                // advance b
                b = nextb;
            } else {
                a = a->next;
            }
        }
        if (b != &other.sentinel) {
            // splice the remaining [b, other.sentinel) before sentinel (i.e., at end)
            node_base *last_this = sentinel.prev;
            node_base *last_other = other.sentinel.prev;
            last_this->next = b;
            b->prev = last_this;
            last_other->next = &sentinel;
            sentinel.prev = last_other;
            // close other to empty
            other.sentinel.next = &other.sentinel;
            other.sentinel.prev = &other.sentinel;
            // update sizes
            // count how many moved: we can compute by walking, but cheaper: add other's length
            length += other.length;
            other.length = 0;
        }
    }
    /**
     * reverse the order of the elements
     * no elements are copied or moved
     */
    void reverse() {
        // swap prev and next for all nodes in circular list
        node_base *p = &sentinel;
        do {
            node_base *tmp = p->next;
            p->next = p->prev;
            p->prev = tmp;
            p = tmp; // move to original next (which is now in prev)
        } while (p != &sentinel);
    }
    /**
     * remove all consecutive duplicate elements from the container
     * only the first element in each group of equal elements is left
     * use operator== of T to compare the elements.
     */
    void unique() {
        if (length <= 1) return;
        node_base *p = sentinel.next;
        while (p != &sentinel) {
            node_base *q = p->next;
            while (q != &sentinel && static_cast<node *>(q)->value == static_cast<node *>(p)->value) {
                node_base *nxt = q->next;
                q->prev->next = q->next;
                q->next->prev = q->prev;
                delete static_cast<node *>(q);
                --length;
                q = nxt;
            }
            p = q;
        }
    }
};

}

#endif //SJTU_LIST_HPP
