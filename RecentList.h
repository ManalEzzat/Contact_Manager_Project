#pragma once
#include <iostream>
#include "Contact.h"
using namespace std;

struct RecentNode {
    Contact* contact;
    RecentNode* prev;
    RecentNode* next;

    RecentNode(Contact* c) {
        contact = c;
        prev = nullptr;
        next = nullptr;
    }
};

class RecentList {
private:
    static const int MAX_CAPACITY = 5;
    RecentNode* head;
    RecentNode* tail;
    int size;

    void detachNode(RecentNode* node) {
        if (node == nullptr) return;

        if (node->prev != nullptr) node->prev->next = node->next;
        else head = node->next;
        
        if (node->next != nullptr) node->next->prev = node->prev;
        else tail = node->prev;
        

        node->prev = nullptr;
        node->next = nullptr;
    }

    void pushFront(RecentNode* node) {
        node->prev = nullptr;
        node->next = head;

        if (head != nullptr) head->prev = node;
        head = node;
        if (tail == nullptr) tail = node;
    }

public:
    RecentList() {
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    ~RecentList() {
        clear();
    }

    void clear() {
        RecentNode* current = head;
        while (current != nullptr) {
            RecentNode* temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    void addRecent(Contact* contact) {
        if (contact == nullptr) return;
        RecentNode* current = head;
        while (current != nullptr) {
            if (current->contact == contact) {
                if (current != head) {
                    detachNode(current);
                    pushFront(current);
                }
                return;
            }
            current = current->next;
        }

        RecentNode* newNode = new RecentNode(contact);
        pushFront(newNode);
        size++;

        if (size > MAX_CAPACITY) {
            RecentNode* oldest = tail;
            detachNode(oldest);
            delete oldest;
            size--;
        }
    }

    void removeContact(Contact* contact) {
        if (contact == nullptr) return;

        RecentNode* current = head;
        while (current != nullptr) {
            if (current->contact == contact) {
                detachNode(current);
                delete current;
                size--;
                return;
            }
            current = current->next;
        }
    }

    void displayRecent() const {
        if (head == nullptr) {
            cout << "No recently viewed contacts.\n";
            return;
        }

        cout << "Recently Viewed Contacts (Last " << size << ") \n";
        RecentNode* current = head;
        int rank = 1;
        while (current != nullptr) {
            cout << rank++ << ". " << current->contact->name
                 << " | " << current->contact->phone
                 << " | " << current->contact->email << "\n";
            current = current->next;
        }
        cout << "==========================================\n";
    }
};