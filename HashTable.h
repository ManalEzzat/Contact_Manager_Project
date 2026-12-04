#pragma once
#include <iostream>
#include <string>
#include "Contact.h"
using namespace std;

struct HashNode {
    string key;
    Contact* contact;
    HashNode* next;

    HashNode(string k, Contact* c) {
        key = k;
        contact = c;
        next = nullptr;
    }
};

class HashTable {
private:
    static const int TABLE_SIZE = 101;
    HashNode* table[TABLE_SIZE];

    int hashFunction(const string& phone) const {
        unsigned long hash = 0;
        for (size_t i=0; i<phone.length(); i++) {
            hash = (hash * 31 + phone[i]) % TABLE_SIZE;
        }
        return hash;
    }

public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            table[i] = nullptr;
        }
    }
    ~HashTable() {
        clear();
    }

    void clear() {
        for (int i=0; i<TABLE_SIZE; i++) {
            HashNode* current = table[i];
            while (current != nullptr) {
                HashNode* temp = current;
                current = current->next;
                delete temp;
            }
            table[i] = nullptr;
        }
    }

    bool insert(Contact* contact) {
        if (contact == nullptr) return false;
        if (search(contact->phone) != nullptr) return false;

        int index = hashFunction(contact->phone);
        HashNode* newNode = new HashNode(contact->phone, contact);
        newNode->next = table[index];
        table[index] = newNode;
        return true;
    }

    Contact* search(const string& phone) const {
        int index = hashFunction(phone);
        HashNode* current = table[index];

        while(current != nullptr){
            if(current->key == phone) return current->contact;
    
            current = current->next;
        }
        return nullptr;
    }

    bool remove(const string& phone) {
        int index = hashFunction(phone);
        HashNode* current = table[index];
        HashNode* prev = nullptr;

        while(current != nullptr){
            if(current->key == phone){
                if(prev == nullptr) table[index] = current->next;
                else prev->next = current->next;
            
                delete current;
                return true;
            }
            prev = current;
            current = current->next;
        }
        return false;
    }

    bool updatePhone(const string& oldPhone, Contact* contact) {
        if (contact == nullptr) return false;
        if (oldPhone != contact->phone && search(contact->phone) != nullptr) return false;
        
        remove(oldPhone);
        return insert(contact);
    }
};