// ============================================================================
//  MEMBER 4 : Trie (prefix autocomplete) + Undo Stack
// ============================================================================

#pragma once
#include <vector>
#include <string>
#include <iostream>
#include "Contact.h"
using namespace std;

struct TrieNode {
    TrieNode* children[256];         // one pointer for each possible character
    vector < Contact* > contacts;       // contacts whose full name ends at this node

    TrieNode()
    {
        for ( int i = 0 ;  i  <  256 ; i++ )
        {
            children[i] = nullptr;
        }

    }

    // Deleting a node deletes its whole subtree ----> no memory leaks)

    ~TrieNode()
    {

        for ( int  i = 0 ;  i < 256 ; i++)
        {
            if ( children[i] != nullptr) delete children[i];

        }

    }
};

class Trie
{
private:

    TrieNode* root;


    // Returns nullptr if the path doesn't exist

    TrieNode* findNode ( const string& text ) const
    {
        string key = toLower (text );

        TrieNode* cur = root;

        for ( int i = 0; i <  key.size(); i++ )
        {

            unsigned char ch = key[i];

            if ( cur->children[ch] == nullptr )
            {
                return nullptr;
            }

            cur = cur->children[ch];
        }
        return cur;
    }

    // Collects every contact in the subtree of node

    void collect ( TrieNode* node,  vector < Contact* > & result) const
    {
        for ( int i = 0 ;  i <   node->contacts.size(); i++ )
        {

             result.push_back(node->contacts[i]);
        }

        for ( int i = 0; i < 256; i++ )

        {

            if  ( node->children[i] != nullptr )

            {
                collect(node->children[i], result);
            }
        }
    }

public:

    Trie() { root = new TrieNode(); }
    ~Trie() { delete root; }

    // Insert a contact by its name

    void insert ( Contact* c )
    {
        string key  =  toLower (c->name);
        TrieNode* cur = root;

        for (int i = 0; i <   key.size(); i++)
        {
            unsigned char ch  =  key[i];

            if ( cur->children[ch] == nullptr )

            {
                cur->children[ch] = new TrieNode();
            }

            cur = cur->children[ch];
        }
        cur->contacts.push_back(c);
    }

    // Remove a contact----> Call it BEFORE changing the name  or deleting

    void remove (Contact* c)
    {
        TrieNode* node = findNode (c->name);
        if (node == nullptr)
        {
            return;
        }

        for (int i = 0; i <  node->contacts.size(); i++)
        {
            if (node->contacts[i] == c)
            {
                node->contacts.erase(node->contacts.begin() + i);
                return;
            }
        }
    }

    // All contacts whose name starts with 'prefix'

    vector < Contact* > searchByPrefix ( const string& prefix ) const
    {
        vector< Contact* > result;

        TrieNode* node = findNode(prefix);

        if (node != nullptr)

        {
            collect(node, result);
        }


        return result;
    }



    void displayByPrefix ( const string& prefix ) const
    {
        vector< Contact* > result = searchByPrefix(prefix);

        if (result.empty())
        {
            cout << "[Not Found] No contact name starts with: " << prefix << endl;

            return;
        }


        cout << "--- Matches for '" << prefix << "' ---" << endl;


        for (int i = 0; i < (int)result.size(); i++)
        {
            cout << "Name: " << result[i]->name << " | Phone: " << result[i]->phone
                 << " | Email: " << result[i]->email << endl;
        }
    }
};
