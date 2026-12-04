#pragma once
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// ---------------------------------------------------------------------------
//  Shared helper (used by M1, M2, M4): lowercase copy of a string
// ---------------------------------------------------------------------------
static string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

// ---------------------------------------------------------------------------
//  Contact node
// ---------------------------------------------------------------------------
struct Contact {
    string name, phone, email;
    Contact* prev;
    Contact* next;

    Contact(const string& n, const string& p, const string& e)
        : name(n), phone(p), email(e), prev(nullptr), next(nullptr) {}
};
 
