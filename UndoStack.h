#pragma once
#include <stack>
#include <string>
#include "Contact.h"
using namespace std;


enum ActionType { ADD, REMOVE };

struct Action

{
    ActionType type;
    string name, phone, email;      // copy of the contact data
};

class UndoStack {
private:
    stack<Action> actions;

public:


    void recordAdd(const Contact& c)

    {
        Action a;

        a.type = ADD;
        a.name = c.name;
        a.phone = c.phone;
        a.email = c.email;
        actions.push(a);
    }

    // Call right BEFORE a contact is deleted from memory

    void recordDelete(const Contact& c)
    {
        Action a;


        a.type = REMOVE;
        a.name = c.name;
        a.phone = c.phone;
        a.email = c.email;

        actions.push(a);
    }

    bool isEmpty() const
    {

        return actions.empty();
    }

    // Returns and removes the last action
    // Check isEmpty first


    Action popLast()
    {
        Action a = actions.top();
        actions.pop();
        return a;
    }
};
