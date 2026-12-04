#include <iostream>
#include "Contact.h"
#include "HashTable.h"
#include "RecentList.h"
using namespace std;

int main() {
    HashTable phoneTable;
    RecentList recentContacts;

    // Create sample contacts
    Contact* c1 = new Contact("Saleh ElSaleh", "0500-0101", "saleh@example.com");
    Contact* c2 = new Contact("Zeina Ismail", "0500-0102", "zeina@example.com");
    Contact* c3 = new Contact("Hend Ragab", "0500-0103", "hend@example.com");
    Contact* c4 = new Contact("Sham Anas", "0500-33455", "sham@example.com");
    Contact* c5 = new Contact("Ali Ibrahim", "0500-0105", "ali@example.com");
    Contact* c6 = new Contact("Omar Khaled", "0500-0106", "omar@example.com");
    Contact* dup = new Contact("Duplicate User", "0500-0101", "dup@example.com");

    // 1. Test insertion
    cout << "--- 1. Testing HashTable Insert ---\n";
    cout << "Insert Saleh: " << (phoneTable.insert(c1) ? "Success" : "Failed") << "\n";
    cout << "Insert Zeina: " << (phoneTable.insert(c2) ? "Success" : "Failed") << "\n";
    cout << "Insert Hend:  " << (phoneTable.insert(c3) ? "Success" : "Failed") << "\n";
    cout << "Insert Sham:  " << (phoneTable.insert(c4) ? "Success" : "Failed") << "\n";
    cout << "Insert Ali:   " << (phoneTable.insert(c5) ? "Success" : "Failed") << "\n";
    cout << "Insert Omar:  " << (phoneTable.insert(c6) ? "Success" : "Failed") << "\n";
    cout << "Insert Duplicate (0500-0101): "
         << (phoneTable.insert(dup) ? "Success" : "Blocked (Expected)") << "\n\n";

    // 2. Test exact phone search and RecentList capacity limit
    cout << "--- 2. Testing Search & RecentList (Max 5) ---\n";
    string phones[] = {"0500-0101", "0500-0102", "0500-0103", "0500-33455", "0500-0105", "0500-0106"};
    for (const string& p : phones) {
        Contact* found = phoneTable.search(p);
        if (found != nullptr) {
            recentContacts.addRecent(found); // Saleh (1st) gets evicted when Omar (6th) is added
        }
    }
    recentContacts.displayRecent();

    // 3. Test moving an already-viewed contact to the front
    cout << "\n--- 3. Re-viewing Hend (0500-0103) ---\n";
    Contact* hend = phoneTable.search("0500-0103");
    if (hend != nullptr) recentContacts.addRecent(hend);
    recentContacts.displayRecent();

    // 4. Test phone number update synchronization
    cout << "\n--- 4. Updating Zeina's Phone to 0500-9999 ---\n";
    string oldPhone = c2->phone;
    c2->phone = "0500-9999";
    phoneTable.updatePhone(oldPhone, c2);
    cout << "Old phone (0500-0102): " << (phoneTable.search("0500-0102") ? "Found" : "Not Found (Expected)") << "\n";
    Contact* updated = phoneTable.search("0500-9999");
    cout << "New phone (0500-9999): " << (updated ? "Found -> " + updated->name : "Not Found") << "\n";

    // 5. Test deletion synchronization across HashTable and RecentList
    cout << "\n--- 5. Deleting Hend (0500-0103) ---\n";
    phoneTable.remove("0500-0103");
    recentContacts.removeContact(c3);
    recentContacts.displayRecent();

    // Clean
    delete c1; delete c2; delete c3; delete c4; delete c5; delete c6; delete dup;
    return 0;
}