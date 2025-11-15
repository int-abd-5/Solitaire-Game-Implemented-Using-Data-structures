#pragma once

#include<iostream>
#include "list.h"
#include <stdexcept>
using namespace std;

template <typename t>
class stack {
private:
    list <t> l1;
    int size;
public:

    stack(int s = 500) {
        size = s;
    }

    bool push(t val) {
        if (l1.getsize() < size) {
            l1.addatend(val);
            return 1;
        }
        cout << "not added stack is full";
        return 0;
    }

    bool pop() {
        if (!l1.IsEmpty()) {
            l1.deletefromend();
            return 1;
        }
        cout << "stack is already empty";
        return 0;
    }

    t& Top() {
        if (!l1.IsEmpty()) {
            return l1.topval();
        }
        else {
            throw std::out_of_range("List is empty");
        }

    }
    int sizeis() {
        return l1.getsize();
    }
    bool isempty() { return l1.IsEmpty(); }
    bool isfull() {
        return l1.getsize() == size;
    }
    ~stack() {

    }
};