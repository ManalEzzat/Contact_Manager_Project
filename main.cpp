#include <iostream>
#include <string>
#include "ContactManager.h"
using namespace std;

// File used for persistence between runs
const string DATA_FILE = "contacts.txt";

// Reads a full line (so names with spaces work). Returns false on EOF.
static bool readLine(const string &prompt, string &out)
{
    cout << prompt;
    return static_cast<bool>(getline(cin, out));
}

// Reads the menu choice safely: returns -1 for invalid input, -2 on EOF.
static int readChoice()
{
    string line;
    if (!readLine("Choice: ", line))
        return -2;

    if (line.empty())
        return -1;

    for (size_t i = 0; i < line.size(); i++)
    {
        if (line[i] < '0' || line[i] > '9')
            return -1;
    }

    if (line.size() > 3)
        return -1;

    return stoi(line);
}

static void showMenu()
{
    cout << "\n1. Add Contact\n"
         << "2. Search by Phone\n"
         << "3. Search by Name\n"
         << "4. Search by Name Prefix\n"
         << "5. Update Contact\n"
         << "6. Delete Contact\n"
         << "7. Display All (A-Z)\n"
         << "8. Recently Viewed Contacts\n"
         << "9. Undo\n"
         << "10. Exit\n";
}

int main()
{
    ContactManager manager;

    // Load saved contacts at startup (does nothing if the file doesn't exist yet)
    manager.loadFromFile(DATA_FILE);

    bool running = true;
    while (running)
    {
        showMenu();
        int choice = readChoice();

        string name, phone, email, prefix, newName, newPhone, newEmail;

        switch (choice)
        {
        case 1:
            if (!readLine("Enter Name: ", name) ||
                !readLine("Enter Phone: ", phone) ||
                !readLine("Enter Email: ", email))
            {
                running = false;
                break;
            }
            manager.addContact(name, phone, email);
            break;

        case 2:
            if (!readLine("Enter Phone: ", phone))
            {
                running = false;
                break;
            }
            manager.searchByPhone(phone);
            break;

        case 3:
            if (!readLine("Enter Name: ", name))
            {
                running = false;
                break;
            }
            manager.searchByName(name);
            break;

        case 4:
            if (!readLine("Enter Name Prefix: ", prefix))
            {
                running = false;
                break;
            }
            manager.searchByPrefix(prefix);
            break;

        case 5:
            if (!readLine("Enter Phone of contact to update: ", phone) ||
                !readLine("New Name (leave empty to keep): ", newName) ||
                !readLine("New Phone (leave empty to keep): ", newPhone) ||
                !readLine("New Email (leave empty to keep): ", newEmail))
            {
                running = false;
                break;
            }
            manager.updateContact(phone, newName, newPhone, newEmail);
            break;

        case 6:
            if (!readLine("Enter Phone to Delete: ", phone))
            {
                running = false;
                break;
            }
            manager.deleteContact(phone);
            break;

        case 7:
            manager.displayAll();
            break;

        case 8:
            manager.showRecent();
            break;

        case 9:
            manager.undo();
            break;

        case 10:
            running = false;
            break;

        default:
            cout << "[Error] Invalid choice. Please enter a number from 1 to 10.\n";
            break;
        }
    }

    // Save contacts before exiting
    manager.saveToFile(DATA_FILE);
    cout << "Contacts saved. Goodbye!\n";
    return 0;
}#include <iostream>
#include <string>
#include "ContactManager.h"
using namespace std;

// File used for persistence between runs
const string DATA_FILE = "contacts.txt";

// Reads a full line (so names with spaces work). Returns false on EOF.
static bool readLine(const string &prompt, string &out)
{
    cout << prompt;
    return static_cast<bool>(getline(cin, out));
}

// Reads the menu choice safely: returns -1 for invalid input, -2 on EOF.
static int readChoice()
{
    string line;
    if (!readLine("Choice: ", line))
        return -2;

    if (line.empty())
        return -1;

    for (size_t i = 0; i < line.size(); i++)
    {
        if (line[i] < '0' || line[i] > '9')
            return -1;
    }

    if (line.size() > 3)
        return -1;

    return stoi(line);
}

static void showMenu()
{
    cout << "\n1. Add Contact\n"
         << "2. Search by Phone\n"
         << "3. Search by Name\n"
         << "4. Search by Name Prefix\n"
         << "5. Update Contact\n"
         << "6. Delete Contact\n"
         << "7. Display All (A-Z)\n"
         << "8. Recently Viewed Contacts\n"
         << "9. Undo\n"
         << "10. Exit\n";
}

int main()
{
    ContactManager manager;

    // Load saved contacts at startup (does nothing if the file doesn't exist yet)
    manager.loadFromFile(DATA_FILE);

    bool running = true;
    while (running)
    {
        showMenu();
        int choice = readChoice();

        string name, phone, email, prefix, newName, newPhone, newEmail;

        switch (choice)
        {
        case 1:
            if (!readLine("Enter Name: ", name) ||
                !readLine("Enter Phone: ", phone) ||
                !readLine("Enter Email: ", email))
            {
                running = false;
                break;
            }
            manager.addContact(name, phone, email);
            break;

        case 2:
            if (!readLine("Enter Phone: ", phone))
            {
                running = false;
                break;
            }
            manager.searchByPhone(phone);
            break;

        case 3:
            if (!readLine("Enter Name: ", name))
            {
                running = false;
                break;
            }
            manager.searchByName(name);
            break;

        case 4:
            if (!readLine("Enter Name Prefix: ", prefix))
            {
                running = false;
                break;
            }
            manager.searchByPrefix(prefix);
            break;

        case 5:
            if (!readLine("Enter Phone of contact to update: ", phone) ||
                !readLine("New Name (leave empty to keep): ", newName) ||
                !readLine("New Phone (leave empty to keep): ", newPhone) ||
                !readLine("New Email (leave empty to keep): ", newEmail))
            {
                running = false;
                break;
            }
            manager.updateContact(phone, newName, newPhone, newEmail);
            break;

        case 6:
            if (!readLine("Enter Phone to Delete: ", phone))
            {
                running = false;
                break;
            }
            manager.deleteContact(phone);
            break;

        case 7:
            manager.displayAll();
            break;

        case 8:
            manager.showRecent();
            break;

        case 9:
            manager.undo();
            break;

        case 10:
            running = false;
            break;

        default:
            cout << "[Error] Invalid choice. Please enter a number from 1 to 10.\n";
            break;
        }
    }

    // Save contacts before exiting
    manager.saveToFile(DATA_FILE);
    cout << "Contacts saved. Goodbye!\n";
    return 0;
}
