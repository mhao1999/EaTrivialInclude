#ifndef DOUBLE_LINKED_LIST_H
#define DOUBLE_LINKED_LIST_H

#include <iostream>

namespace tex {

template <class T>
class Dnode {
public:
    T data;
    Dnode* next;
    Dnode* prev;
};

/**
 * edit formula on canvas,
 */
template <class T>
class Dlist {
private:
    Dnode<T>* head;
    Dnode<T>* tail;
    size_t sz;

public:
    Dlist() {
       head = nullptr;
       tail = nullptr;
       sz = 0;
    }

    ~Dlist() {
        Dnode<T>* curr = head;
        while (curr != 0) {
            Dnode<T>* nxt = curr->next;
            delete curr;
            curr = nxt;
        }
    }

    void copy_from(const Dlist& lst, int id) {
        sz = lst.sz;
        if (lst.head == nullptr) {
            head = nullptr;
        } else {
            Dnode<T>* newNode = new Dnode<T>();
            newNode->data = lst.head->data->deepClone();
            newNode->next = nullptr;
            newNode->prev = nullptr;
            newNode->data->setRowAtomId(id);
            head = newNode;

            Dnode<T>* passedItr = lst.head->next;
            Dnode<T>* callerItr = head;
            while(passedItr != nullptr) {
                callerItr->next = new Dnode<T>();
                callerItr->next->data = passedItr->data->deepClone();
                callerItr->next->next = nullptr;
                callerItr->next->prev = callerItr;
                callerItr->next->data->setRowAtomId(id);
                tail = callerItr;
                callerItr = callerItr->next;
                passedItr = passedItr->next;
            }
        }
    }

    void push_back(T v) {
        Dnode<T>* tmp = new Dnode<T>();
        tmp->data = v;
        tmp->next = nullptr;
        this->sz += 1;

        if (head == nullptr) {
            head = tmp;
            tail = tmp;
        }
        else
        {
            tail->next = tmp;
            tmp->prev = tail;
            tail = tail->next;
        }
    }

    /**
     * @brief next get next item
     * @param curr
     * @return
     */
    T next(T dest) {
        Dnode<T>* curr = head;
        while(curr != 0) {
            if (curr->data.get() == dest.get()) break;
            curr = curr->next;
        }

        if (curr == 0) return nullptr;

        if (curr->next != 0) {
            return curr->next->data;
        } else {
            return nullptr;
        }
    }

    /**
     * @brief prev return previous item
     * if dest == head, return nullptr
     * @param dest
     * @return
     */
    T prev(T dest) {
        Dnode<T>* curr = head;
        Dnode<T>* prev = head;

        // if head == nullptr then return nullptr
        if (curr == 0) return nullptr;

        // if dest == head then return nullptr
        if (dest.get() == prev->data.get()) return nullptr;
        curr = curr->next;

        while (curr != 0) {
            if (curr->data.get() == dest.get()) break;
            prev = curr;
            curr = curr->next;
        }

        if (curr == 0) return nullptr;

        return prev->data;
    }

    T del(T dest) {
        Dnode<T>* curr = head;
        while(curr != 0) {
            if (curr->data.get() == dest.get()) break;
            curr = curr->next;
        }

        if (curr == 0) return nullptr;

        T result = nullptr;

        if (curr->next == 0) {
            if (curr == head) {
                head = nullptr;
                tail = nullptr;
            } else {
                curr->prev->next = nullptr;
                result = curr->prev->data;
                tail = curr->prev;
            }
        } else {
            if (curr == head) {
                head = curr->next;
                curr->next->prev = nullptr;
                result = head->data;
            } else {
                curr->prev->next = curr->next;
                curr->next->prev = curr->prev;
                result = curr->next->data;
            }
        }
        delete curr;
        curr = nullptr;
        sz--;

        return result;
    }

    void insert_before(T dest, T t) {
        Dnode<T>* curr = head;
        while(curr != 0) {
            if (curr->data.get() == dest.get()) break;
            curr = curr->next;
        }

        if (curr == 0) return;

        Dnode<T>* tmp = new Dnode<T>();
        tmp->data = t;
        if (curr == head) {
            head = tmp;
        } else {
            curr->prev->next = tmp;
        }
        tmp->next = curr;
        tmp->prev = curr->prev;
        curr->prev = tmp;

        this->sz += 1;
    }

    void pop_back() {
        Dnode<T>* tmp = tail->prev;
        tmp->next = nullptr;
        delete tail;
        tail = tmp;

        this->sz -= 1;
    }

    Dnode<T>* header() {
        return head;
    }

    Dnode<T>* tailer() {
        return tail;
    }

    T front() const {
        return head->data;
    }

    T back() const {
        return tail->data;
    }

    bool empty() const {
        return this->sz == 0;
    }

    void append(const Dlist<T>& lst) {
        Dnode<T>* curr = lst.head;
        while(curr != nullptr) {
            this->push_back(curr->data);
            curr = curr->next;
        }
    }

    T operator[](size_t pos) {
        Dnode<T>* curr = head;
        for (size_t i = 0; i < pos; i++) {
            curr = curr->next;
        }

        return curr->data;
    }

    size_t size() const {
        return this->sz;
    }
};
}

#endif
