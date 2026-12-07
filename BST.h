
#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "Contact.h"
using namespace std;

struct Node
{
    vector<Contact *> contacts;
    Node *left;
    Node *right;

    Node(Contact *c)
    {
        contacts.push_back(c);
        left = nullptr;
        right = nullptr;
    }
};

class BST
{
private:
    Node *root;

public:
    BST()
    {
        root = nullptr;
    }

private:
    Node *Comparison(Node *node, Contact *contact)
    {

        if (node == nullptr)
        {
            return new Node(contact);
        }

        if (toLower(contact->name) < toLower(node->contacts[0]->name))
        {
            node->left = Comparison(node->left, contact);
        }
        else if (toLower(contact->name) > toLower(node->contacts[0]->name))
        {
            node->right = Comparison(node->right, contact);
        }
        else
        {
            node->contacts.push_back(contact);
        }
        return node;
    }

    Node *GetByName(Node *node, string name)
    {
        if (node == nullptr)
        {
            return nullptr;
        }
        if (toLower(name) == toLower(node->contacts[0]->name))
        {
            return node;
        }
        if (toLower(name) < toLower(node->contacts[0]->name))
            return GetByName(node->left, name);

        return GetByName(node->right, name);
    }

    Node *DeleteHelper(Node *node, const string &name)
    {

        if (node == nullptr)
            return nullptr;

        string currentName = toLower(node->contacts[0]->name);
        string targetName = toLower(name);

        if (targetName < currentName)
        {
            node->left = DeleteHelper(node->left, name);
        }
        else if (targetName > currentName)
        {
            node->right = DeleteHelper(node->right, name);
        }
        else
        {
            // Case 1: No left child
            if (node->left == nullptr)
            {
                Node *temp = node->right;
                delete node;
                return temp;
            }
            // Case 2: No right child
            if (node->right == nullptr)
            {
                Node *temp = node->left;
                delete node;
                return temp;
            }
            // Case 3: Two children
            Node *successor = node->right;

            while (successor->left != nullptr)
            {
                successor = successor->left;
            }
            // Copy successor contacts into current node
            node->contacts = successor->contacts;

            // Delete successor node
            node->right = DeleteHelper(
                node->right,
                successor->contacts[0]->name);
        }
        return node;
    }

    void DisplayHelper(Node *node)
    {
        if (node == nullptr)
            return;

        DisplayHelper(node->left);

        for (Contact *contact : node->contacts)
        {

            cout << "Name: " << contact->name << endl;
            cout << "Phone: " << contact->phone << endl;
            cout << "Email: " << contact->email << endl;
        }
        DisplayHelper(node->right);
    }

    void ClearHelper(Node *node)
    {
        if (node == nullptr)
            return;

        ClearHelper(node->left);
        ClearHelper(node->right);
        delete node;
    }

public:
    bool Insert(Contact *contact)
    {
        if (contact == nullptr)
            return false;

        root = Comparison(root, contact);
        return true;
    }

    vector<Contact *> Search(string name)
    {
        Node *result = GetByName(root, name);

        if (result == nullptr)
            return {};

        return result->contacts;
    }

    // FIXED: the node is deleted BEFORE its vector becomes empty,
    // so DeleteHelper can still read node->contacts[0].
    void Remove(Contact *contact)
    {
        if (contact == nullptr)
            return;

        Node *node = GetByName(root, contact->name);

        if (node == nullptr)
            return;

        // Find the exact contact
        auto it = find(
            node->contacts.begin(),
            node->contacts.end(),
            contact);

        if (it == node->contacts.end())
            return;

        // Other contacts share this name: remove only this one
        if (node->contacts.size() > 1)
        {
            node->contacts.erase(it);
            return;
        }

        // Last contact in the node: delete the whole node
        // (contacts[0] is still valid inside DeleteHelper)
        root = DeleteHelper(root, contact->name);
    }

    void Display()
    {
        if (root == nullptr)
        {
            cout << "BST is empty!" << endl;
            return;
        }
        DisplayHelper(root);
    }

    void Clear()
    {
        ClearHelper(root);
        root = nullptr;
    }
    ~BST() { Clear(); }

    // Prevent shallow copying of the tree
    BST(const BST &) = delete;
    BST &operator=(const BST &) = delete;
};
