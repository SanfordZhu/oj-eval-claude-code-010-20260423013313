#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>

namespace sjtu {

template<typename T>
class list {
protected:
    class node {
    public:
        node *prev;
        node *next;
        T *data;
        node() : prev(this), next(this), data(nullptr) {}
        explicit node(const T &value) : prev(nullptr), next(nullptr), data(nullptr) { data = new T(value); }
        ~node() { if (data) { delete data; data = nullptr; } }
    };

protected:
    node *head;
    size_t n;

    node *insert(node *pos, node *cur) {
        cur->next = pos;
        cur->prev = pos->prev;
        pos->prev->next = cur;
        pos->prev = cur;
        ++n;
        return cur;
    }

    node *erase(node *pos) {
        pos->prev->next = pos->next;
        pos->next->prev = pos->prev;
        --n;
        return pos;
    }

public:
    class const_iterator;
    class iterator {
        friend class list;
        friend class const_iterator;
    private:
        node *cur;
        list<const T> *dummy_const_owner; // never used, just to differentiate types
        list *owner;
    public:
        iterator() : cur(nullptr), dummy_const_owner(nullptr), owner(nullptr) {}
        iterator(list *o, node *c) : cur(c), dummy_const_owner(nullptr), owner(o) {}

        iterator operator++(int) {
            if (!owner || !cur) throw invalid_iterator();
            if (cur == owner->head) throw invalid_iterator();
            iterator tmp = *this;
            cur = cur->next;
            return tmp;
        }
        iterator & operator++() {
            if (!owner || !cur) throw invalid_iterator();
            if (cur == owner->head) throw invalid_iterator();
            cur = cur->next;
            return *this;
        }
        iterator operator--(int) {
            if (!owner || !cur) throw invalid_iterator();
            if (owner->empty()) throw invalid_iterator();
            iterator tmp = *this;
            if (cur == owner->head) cur = owner->head->prev;
            else cur = cur->prev;
            return tmp;
        }
        iterator & operator--() {
            if (!owner || !cur) throw invalid_iterator();
            if (owner->empty()) throw invalid_iterator();
            if (cur == owner->head) cur = owner->head->prev;
            else cur = cur->prev;
            return *this;
        }
        T & operator *() const {
            if (!owner || !cur || cur == owner->head || !cur->data) throw invalid_iterator();
            return *(cur->data);
        }
        T * operator ->() const {
            if (!owner || !cur || cur == owner->head || !cur->data) throw invalid_iterator();
            return cur->data;
        }
        bool operator==(const iterator &rhs) const { return cur == rhs.cur && owner == rhs.owner; }
        bool operator==(const const_iterator &rhs) const { return cur == rhs.cur && owner == rhs.owner; }
        bool operator!=(const iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
    };

    class const_iterator {
        friend class list;
    private:
        const node *cur;
        const list *owner;
    public:
        const_iterator() : cur(nullptr), owner(nullptr) {}
        const_iterator(const list *o, const node *c) : cur(c), owner(o) {}
        const_iterator(const iterator &it) : cur(it.cur), owner(it.owner) {}

        const_iterator operator++(int) {
            if (!owner || !cur) throw invalid_iterator();
            if (cur == owner->head) throw invalid_iterator();
            const_iterator tmp = *this;
            cur = cur->next;
            return tmp;
        }
        const_iterator & operator++() {
            if (!owner || !cur) throw invalid_iterator();
            if (cur == owner->head) throw invalid_iterator();
            cur = cur->next;
            return *this;
        }
        const_iterator operator--(int) {
            if (!owner || !cur) throw invalid_iterator();
            if (owner->empty()) throw invalid_iterator();
            const_iterator tmp = *this;
            if (cur == owner->head) cur = owner->head->prev;
            else cur = cur->prev;
            return tmp;
        }
        const_iterator & operator--() {
            if (!owner || !cur) throw invalid_iterator();
            if (owner->empty()) throw invalid_iterator();
            if (cur == owner->head) cur = owner->head->prev;
            else cur = cur->prev;
            return *this;
        }
        const T & operator *() const {
            if (!owner || !cur || cur == owner->head || !cur->data) throw invalid_iterator();
            return *(cur->data);
        }
        const T * operator ->() const {
            if (!owner || !cur || cur == owner->head || !cur->data) throw invalid_iterator();
            return cur->data;
        }
        bool operator==(const const_iterator &rhs) const { return cur == rhs.cur && owner == rhs.owner; }
        bool operator==(const iterator &rhs) const { return rhs == *this; }
        bool operator!=(const const_iterator &rhs) const { return !(*this == rhs); }
        bool operator!=(const iterator &rhs) const { return !(rhs == *this); }
    };


    list() : head(new node()), n(0) {}
    list(const list &other) : head(new node()), n(0) {
        for (node *p = other.head->next; p != other.head; p = p->next) push_back(*(p->data));
    }
    virtual ~list() { clear(); delete head; }

    list &operator=(const list &other) {
        if (this == &other) return *this;
        clear();
        for (node *p = other.head->next; p != other.head; p = p->next) push_back(*(p->data));
        return *this;
    }

    const T & front() const {
        if (empty()) throw container_is_empty();
        return *(head->next->data);
    }
    const T & back() const {
        if (empty()) throw container_is_empty();
        return *(head->prev->data);
    }

    iterator begin() { return iterator(this, head->next); }
    const_iterator cbegin() const { return const_iterator(this, head->next); }
    iterator end() { return iterator(this, head); }
    const_iterator cend() const { return const_iterator(this, head); }

    virtual bool empty() const { return n == 0; }
    virtual size_t size() const { return n; }

    virtual void clear() {
        node *p = head->next;
        while (p != head) {
            node *q = p->next;
            erase(p);
            delete p;
            p = q;
        }
        head->next = head->prev = head;
        n = 0;
    }

    virtual iterator insert(iterator pos, const T &value) {
        if (pos.owner != this || !pos.cur) throw invalid_iterator();
        node *cur = new node(value);
        insert(pos.cur, cur);
        return iterator(this, cur);
    }

    virtual iterator erase(iterator pos) {
        if (empty()) throw container_is_empty();
        if (pos.owner != this || !pos.cur || pos.cur == head) throw invalid_iterator();
        node *next = pos.cur->next;
        node *removed = erase(pos.cur);
        delete removed;
        return iterator(this, next);
    }

    void push_back(const T &value) { node *cur = new node(value); insert(head, cur); }
    void pop_back() {
        if (empty()) throw container_is_empty();
        node *p = head->prev;
        erase(p);
        delete p;
    }
    void push_front(const T &value) { node *cur = new node(value); insert(head->next, cur); }
    void pop_front() {
        if (empty()) throw container_is_empty();
        node *p = head->next;
        erase(p);
        delete p;
    }

    void sort() {
        if (n <= 1) return;
        void *buf = operator new(sizeof(T) * n);
        T *arr = static_cast<T*>(buf);
        size_t i = 0;
        for (node *p = head->next; p != head; p = p->next) { new (arr + i) T(*(p->data)); ++i; }
        sjtu::sort<T>(arr, arr + n, std::function<bool(const T&, const T&)>([](const T &a, const T &b){ return a < b; }));
        i = 0;
        for (node *p = head->next; p != head; p = p->next) { *(p->data) = arr[i++]; }
        for (size_t k = 0; k < n; ++k) (arr + k)->~T();
        operator delete(buf);
    }

    void merge(list &other) {
        if (this == &other) return;
        node *i = head->next;
        node *j = other.head->next;
        while (j != other.head) {
            if (i == head) {
                node *nextj = j->next;
                other.erase(j);
                insert(head, j);
                j = nextj;
            } else if (*(j->data) < *(i->data)) {
                node *nextj = j->next;
                other.erase(j);
                insert(i, j);
                j = nextj;
            } else {
                i = i->next;
            }
        }
        other.head->next = other.head->prev = other.head;
        other.n = 0;
    }

    void reverse() {
        node *p = head;
        do {
            node *tmp = p->next;
            p->next = p->prev;
            p->prev = tmp;
            p = p->prev;
        } while (p != head);
    }

    void unique() {
        if (n <= 1) return;
        node *p = head->next;
        while (p != head) {
            node *q = p->next;
            while (q != head && *(p->data) == *(q->data)) {
                node *nextq = q->next;
                erase(q);
                delete q;
                q = nextq;
            }
            p = q;
        }
    }
};

}

#endif //SJTU_LIST_HPP
