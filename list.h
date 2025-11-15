#pragma once
#include <iostream>
#include <cstring>
#include <stdexcept>
using namespace std;



template <typename t>
class list {
private:
    struct node {
        t data;
        node* next;
        node* prev;
        node() : next(nullptr), prev(nullptr) {}
        node(t val, node* nextp = nullptr, node* prevp = nullptr) : data(val), next(nextp), prev(prevp) {}
    };

    class iterator {
    public:
        iterator(node* ptr = nullptr) { iptr = ptr; }
        iterator& operator ++() {
            if (iptr) { iptr = iptr->next; }
            return(*this);
        }

        iterator operator++(int) {
            node* tmp = iptr;
            if (iptr) {
                iptr = iptr->next;
            }
            return tmp;
        }

        iterator& operator --() {
            if (iptr) { iptr = iptr->prev; }
            return(*this);
        }

        iterator operator--(int) {
            node* tmp = iptr;
            if (iptr) {
                iptr = iptr->prev;
            }
            return tmp;
        }

        t& operator* () const {
            return iptr->data;
        }

        bool operator==(const iterator& obj) const {
            return (iptr == obj.iptr);
        }

        bool operator!=(const iterator& obj) const {
            return !(iptr == obj.iptr);
        }

        ~iterator() {
            iptr = nullptr;

        }
        friend class list;

    private:
        node* iptr;
    };

    node* head;
    node* tail;
    int size = 0;

    template <typename U>
    friend bool move_cards(list<U>& source, list<U>& destination, int num);

public:

    typedef iterator itr;
    itr begin() { return head->next; }
    itr end() { return tail; }


    list() {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
    }

    ~list() {
        node* tmp = head;
        while (tmp != nullptr) {
            node* next = tmp->next;
            delete tmp;
            tmp = next;
        }
    }

    void printforward() const {
        node* temp = head->next;
        while (temp != tail) {
            cout << temp->data << "\t";
            temp = temp->next;
        }
        cout << endl;
    }

    void printreverse() const {
        node* temp = tail->prev;
        while (temp != head) {
            cout << temp->data << "\t";
            temp = temp->prev;
        }
        cout << endl;
    }

    void addatend(t element) {
        node* temp = new node(element, tail, tail->prev);
        tail->prev->next = temp;
        tail->prev = temp;
        size++;
    }

    void insertstart(t  element) {
        node* temp = new node(element, head->next, head);
        head->next->prev = temp;
        head->next = temp;
        size++;
    }

    void deletefromstart() {
        if (head->next != tail) {
            node* temp = head->next;
            head->next = temp->next;
            temp->next->prev = head;
            delete temp;
            size--;
        }
    }

    t deletefromstartt() {
        if (head->next != tail) {
            node* temp = head->next;
            t val = temp->data;
            head->next = temp->next;
            temp->next->prev = head;
            delete temp;
            size--;
            return val;
        }
        return t();
    }

    void deletefromend() {
        if (tail->prev != head) {
            node* temp = tail->prev;
            tail->prev = temp->prev;
            temp->prev->next = tail;
            delete temp;
            size--;
        }
    }

    t deletefromendt() {
        if (tail->prev != head) {
            node* temp = tail->prev;
            t val = temp->data;
            tail->prev = temp->prev;
            temp->prev->next = tail;
            delete temp;
            size--;
            return val;
        }
        return t();
    }

    int getsize() const { return size; }

    node* ReturnMiddle() {
        node* slow = head->next;
        node* fast = head->next;
        while (fast != tail && fast->next != tail) {
            slow = slow->next;
            fast = fast->next->next;
        }
        return slow;
    }

    bool IsEmpty() { return (head->next == tail); }

    void InsertAfter(t val, t key) {
        node* tmp = head->next;
        while (tmp != tail) {
            if (tmp->data == val) {
                node* nodetoadd = new node(key, tmp->next, tmp);
                tmp->next->prev = nodetoadd;
                tmp->next = nodetoadd;
                size++;
                return;
            }
            tmp = tmp->next;
        }
        addatend(key);
    }

    void Insertbefore(t val, t key) {
        node* tmp = head->next;
        while (tmp != tail) {
            if (tmp->data == val) {
                node* nodetoadd = new node(key, tmp, tmp->prev);
                tmp->prev->next = nodetoadd;
                tmp->prev = nodetoadd;
                size++;
                return;
            }
            tmp = tmp->next;
        }
        insertstart(key);
    }

    t& topval() {
        if (tail->prev != head) {
            node* temp = tail->prev;
            return temp->data;
        }
        throw std::out_of_range("List is empty");
    }
    
    t getnfromtail(int n) {
        if (n <= 0) {
            throw std::invalid_argument("n must be greater than 0");
        }

        node* temp = tail->prev;
        for (int i = 1; i < n; ++i) {
            if (temp->prev == head) {
                throw std::out_of_range("List does not have enough elements");
            }
            temp = temp->prev;
        }
        return temp->data;
    }

    iterator erase(iterator pos) {
        if (pos == end()) {
            throw std::out_of_range("Cannot erase end iterator");
        }

        node* temp = pos.iptr;
        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;
        iterator nextPos(temp->next);
        delete temp;
        --size;
        return nextPos;
    }

};

template <typename t>
bool move_cards(list<t>& source, list<t>& destination, int num) {
    if (source.getsize() >= num) {
        typename list<t>::iterator it = source.end();
        for (int i = 0; i < num; ++i) {
            --it;
        }

        for (int i = 0; i < num; ++i) {
            t temp = *it;
            destination.addatend(temp);
            it = source.erase(it);
        }

        return true;
    }
    return false;
}
