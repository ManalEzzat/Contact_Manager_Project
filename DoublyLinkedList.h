// ============================================================================
//  MEMBER 1 :  Doubly Linked List
// ============================================================================
#pragma once
#include "Contact.h"
#include <iostream>
#include <string>
using namespace std;



class DoublyLinkedList {
private:
    Contact* head;
    Contact* tail;
    int count;
public:
    DoublyLinkedList(){
        head = nullptr;
        tail = nullptr;
        count = 0;
    }
    ~DoublyLinkedList(){
        Contact* cur = head;
        while (cur) {
            Contact* nxt = cur->next;        // save before deleting
            delete cur;
            cur = nxt;
        }
        head = tail = nullptr;
        count = 0;
    }
// No copying: a copy would double-delete the same nodes.
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;


    void insertSorted(Contact* c) {
        if (!c) return;
        c->prev = c->next = nullptr;
        const string key = toLower(c->name);

        // first node whose name is strictly greater than the new one
        Contact* cur = head;
        while (cur && toLower(cur->name) <= key)
            cur = cur->next;

        if (!head) {                            // empty list
            head = tail = c;
        } else if (!cur) {                      // goes at the end
            c->prev = tail;
            tail->next = c;
            tail = c;
        } else if (cur == head) {               // goes at the beginning
            c->next = head;
            head->prev = c;
            head = c;
        } else {                                // goes in the middle (before cur)
            c->prev = cur->prev;
            c->next = cur;
            cur->prev->next = c;
            cur->prev = c;
        }
        count++;
    } 

    // O(1): detach c from the list. Does NOT delete it; the caller does.
    void unlink(Contact* c) {
        if (!c) return;
        if (c->prev) c->prev->next = c->next;
        else         head = c->next;            // c was the head
        if (c->next) c->next->prev = c->prev;
        else         tail = c->prev;            // c was the tail
        c->prev = c->next = nullptr;
        count--;
    }
    
    void display() const {
        cout << "=== All Contacts (A-Z) ===\n";
        if (!head) {
            cout << "(no contacts)\n";
        } else {
            for (Contact* cur = head; cur; cur = cur->next)
                cout << cur->name << " | " << cur->phone << " | " << cur->email << "\n";
        }
        cout << "==========================\n";
    }

    bool empty() const { return count == 0; }
    int size() const { return count; }
    Contact* getHead() const { return head; } 
};



 
