#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "Contact.h"
#include "DoublyLinkedList.h"
#include "HashTable.h"
#include "BST.h"
#include "Trie.h"
#include "RecentList.h"
#include "UndoStack.h"
using namespace std;

class ContactManager
{
private:
    DoublyLinkedList list;
    HashTable table;
    BST bst;
    Trie trie;
    RecentList recent;
    UndoStack undoStack;

    void linkAll(Contact *c)
    {
        table.insert(c);
        bst.Insert(c);
        trie.insert(c);
        list.insertSorted(c);
    }

    void unlinkAll(Contact *c)
    {
        trie.remove(c);
        bst.Remove(c);
        list.unlink(c);
        table.remove(c->phone);
    }

    Contact *createContact(string name, string phone, string email)
    {
        Contact *c = new Contact(name, phone, email);
        linkAll(c);
        return c;
    }

    void removeContact(Contact *c)
    {
        recent.removeContact(c);
        unlinkAll(c);
        delete c;
    }

public:
    void addContact(string name, string phone, string email)
    {
        if (name == "" || phone == "")
        {
            cout << "[Error] Name and phone cannot be empty.\n";
            return;
        }
        if (table.search(phone) != nullptr)
        {
            cout << "[Error] Phone already exists.\n";
            return;
        }
        Contact *c = createContact(name, phone, email);
        undoStack.recordAdd(*c);
        cout << "[Success] Contact '" << name << "' added.\n";
    }

    void searchByPhone(string phone)
    {
        Contact *c = table.search(phone);
        if (c == nullptr)
        {
            cout << "[Not Found] No contact with phone: " << phone << "\n";
            return;
        }
        cout << "Found -> Name: " << c->name
             << " | Phone: " << c->phone
             << " | Email: " << c->email << "\n";
        recent.addRecent(c);
    }

    void searchByName(string name)
    {
        vector<Contact *> result = bst.Search(name); 
        if (result.empty())
        {
            cout << "[Not Found] No contact named '" << name << "'.\n";
            return;
        }
        cout << "--- Match for '" << name << "' ---\n";
        for (int i = 0; i < (int)result.size(); i++)
        {
            cout << "Name: " << result[i]->name
                 << " | Phone: " << result[i]->phone
                 << " | Email: " << result[i]->email << "\n";
            recent.addRecent(result[i]);
        }
    }

    void searchByPrefix(string prefix)
    {
        if (prefix == "")
        {
            cout << "[Error] Prefix cannot be empty.\n";
            return;
        }
        trie.displayByPrefix(prefix);
    }

    void updateContact(string phone, string newName, string newPhone, string newEmail)
    {
        Contact *c = table.search(phone);
        if (c == nullptr)
        {
            cout << "[Error] Contact not found.\n";
            return;
        }

        if (newName == "")
            newName = c->name;
        if (newPhone == "")
            newPhone = c->phone;
        if (newEmail == "")
            newEmail = c->email;

        if (newPhone != c->phone && table.search(newPhone) != nullptr)
        {
            cout << "[Error] Phone already exists.\n";
            return;
        }

        unlinkAll(c);
        c->name = newName;
        c->phone = newPhone;
        c->email = newEmail;
        linkAll(c);

        cout << "[Updated] Contact '" << c->name << "' updated.\n";
    }

    void deleteContact(string phone)
    {
        Contact *c = table.search(phone);
        if (c == nullptr)
        {
            cout << "[Error] Contact not found.\n";
            return;
        }
        string name = c->name;
        undoStack.recordDelete(*c);
        removeContact(c);
        cout << "[Deleted] Removed contact '" << name << "'.\n";
    }

    void displayAll()
    {
        list.display();
    }

    void showRecent()
    {
        recent.displayRecent();
    }

    void undo()
    {
        if (undoStack.isEmpty())
        {
            cout << "[Info] Nothing to undo.\n";
            return;
        }
        Action a = undoStack.popLast();
        if (a.type == ADD)
        {
            Contact *c = table.search(a.phone);
            if (c != nullptr)
                removeContact(c);
            cout << "[Undo] Add of '" << a.name << "' reverted.\n";
        }
        else
        {
            if (table.search(a.phone) == nullptr)
            {
                createContact(a.name, a.phone, a.email);
                cout << "[Undo] Deletion of '" << a.name << "' reverted.\n";
            }
            else
            {
                cout << "[Error] Cannot undo: phone already used.\n";
            }
        }
    }

    void saveToFile(string filename)
    {
        ofstream out(filename);
        for (Contact *c = list.getHead(); c != nullptr; c = c->next)
        {
            out << c->name << "\n";
            out << c->phone << "\n";
            out << c->email << "\n";
        }
    }

    void loadFromFile(string filename)
    {
        ifstream in(filename);
        string name, phone, email;
        while (getline(in, name) && getline(in, phone) && getline(in, email))
        {
            if (name != "" && phone != "" && table.search(phone) == nullptr)
                createContact(name, phone, email);
        }
    }
};
