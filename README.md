# Contact Manager Application 📇

A C++ Contact Management System built using multiple Data Structures to efficiently store, search, organize, and manage contacts.

## 📌 Project Overview

The Contact Manager application allows users to manage personal contacts through a console-based interface.

Each contact contains:
- Name
- Phone Number
- Email Address

The project uses a hybrid data structure design to provide efficient searching, insertion, deletion, and alphabetical display.

## 🛠️ Technologies Used

- C++
- Object-Oriented Programming (OOP)
- Standard Template Library (STL)
- File Handling (`fstream`)

## 🧠 Data Structures Used

| Data Structure | Purpose |
|---|---|
| Hash Table (`unordered_map`) | Fast search by phone number |
| Binary Search Tree (BST) | Search contacts by name |
| Doubly Linked List | Display contacts alphabetically (A–Z) |
| Trie | Search contacts using name prefixes |
| Stack | Undo recent Add and Delete operations |
| Doubly Linked List | Track the 5 recently viewed contacts |

## ✨ Features

### Core Features
- Add new contacts.
- Search contacts by phone number.
- Search contacts by exact name.
- Update contact information.
- Delete existing contacts.
- Display all contacts in alphabetical order.
- Prevent duplicate phone numbers.

### Bonus Features
- **Undo Stack:** Revert recent Add and Delete operations.
- **Recently Viewed:** Keep track of the last 5 accessed contacts.
- **Trie Prefix Search:** Find contacts by entering the beginning of their names.

### File Persistence
- Save contacts to a text file.
- Load previously saved contacts when the application starts.
- Maintain contact data between program executions.

## 🏗️ Project Architecture

The application follows a modular design where each data structure is responsible for a specific operation.

The Contact Manager coordinates all data structures and ensures they remain synchronized when contacts are added, updated, or deleted.

Each contact is stored once in memory, while the different data structures maintain pointers to the same contact object.

## 🚀 How to Run

1. Clone or download the project.
2. Open the project folder in Visual Studio Code or any C++ IDE.
3. Compile the source code using a C++ compiler.
4. Run the generated executable.

Example using GCC (adjust source filenames if needed):

```bash
g++ main.cpp -o ContactManager
```

Run on Windows:

```bash
ContactManager.exe
```

## 📋 Application Menu

```text
1. Add Contact
2. Search by Phone
3. Search by Name Prefix
4. Search by Name
5. Update Contact
6. Delete Contact
7. Display All (A-Z)
8. Undo Last Action
9. Recently Viewed
0. Exit
```

## 💾 Data Storage

Contacts are stored in `contacts.txt` using the following format:

```text
Name|Phone|Email
```

The application automatically loads saved contacts at startup and saves the current contacts when exiting.

## 📊 Complexity Analysis

| Operation | Average Time Complexity |
|---|---|
| Hash Table Search | O(1) |
| Hash Table Insert | O(1) |
| Hash Table Delete | O(1) |
| BST Search | O(log N) |
| Doubly Linked List Display | O(N) |
| Recently Viewed | O(1) operations (depending on implementation) |
| Undo Stack Push/Pop | O(1) |

*Note: BST complexity assumes a reasonably balanced tree. A regular unbalanced BST can have O(N) worst-case operations.*



## 🎯 Project Goal

The main goal of this project is to demonstrate the practical application of multiple data structures in one integrated C++ application, focusing on efficient data management, modular programming, and memory management.

---

**Course:** Data Structures  
**Language:** C++
