# 🔍 Inverted Search Engine

A command-line **Inverted Search Engine** written in **C** that builds an in-memory inverted index from multiple text files. Given a set of `.txt` files, it indexes every word, tracks which files each word appears in, and counts how many times it occurs in each file — enabling instant word lookups across all your documents.

> **Author:** P. Penchala Eswar  
---

## 📖 What is this Project?

An **Inverted Search** (also known as an **Inverted Index**) is a data structure that maps every unique word to the list of files (documents) where that word appears, along with how many times it occurs in each file. This is the same fundamental concept behind how search engines like Google index web pages.

### What does this program do?

1. You provide one or more `.txt` files as command-line arguments
2. The program validates each file (must be `.txt`, must exist, must not be empty, no duplicates)
3. It reads every word from all files and builds a **hash table-based inverted index**
4. You can then **search** for any word to instantly find which files contain it and how many times
5. You can **update** the index with new files at any time
6. You can **save** the entire index to a `.txt` output file

### Example

Given two files:

**file1.txt:** `hello world hello`  
**file2.txt:** `hello eswar`

The inverted index would look like:

| Word    | Files & Counts                                    |
|---------|---------------------------------------------------|
| `hello` | file1.txt (2 times), file2.txt (1 time)           |
| `world` | file1.txt (1 time)                                |
| `eswar` | file2.txt (1 time)                                |

Now searching for `hello` instantly tells you it appears in **2 files** — twice in `file1.txt` and once in `file2.txt`.

---

## 🧠 How It Works

### Data Structures

The project uses a **hash table with chaining** built from three linked-list node types:

```
Hash Table (27 buckets: a-z + special characters)
┌──────────────────────────────────────────────────────────┐
│ Index [0] (a) ──► [word: "apple"] ──► [word: "ant"] ──► NULL
│                      │                   │
│                      ▼                   ▼
│                  [file1.txt|3]       [file2.txt|1]
│                      │
│                      ▼
│                  [file2.txt|1]
│                      │
│                      ▼
│                    NULL
│
│ Index [1] (b) ──► [word: "ball"] ──► NULL
│                      │
│                      ▼
│                  [file1.txt|2]
│                      │
│                      ▼
│                    NULL
│
│  ...
│
│ Index [26] (special) ──► [word: "123abc"] ──► NULL
└──────────────────────────────────────────────────────────┘
```

**Three node types:**

| Node Type          | Struct Name  | Purpose                                                     |
|--------------------|-------------|--------------------------------------------------------------|
| **Hash Bucket**    | `hash_t`    | Array of 27 slots — each holds an index (0–26) and a pointer to a chain of word nodes |
| **Word Node**      | `main_list` | Stores a unique word, a file count (how many files it appears in), and a pointer to its sub-list of file entries |
| **File Entry Node**| `sub_list`  | Stores a file name and the word count (how many times the word appears in that file) |

Additionally, a **File List** (`Flist`) linked list stores all validated input file names.

### Hashing Strategy

The hash function is simple and character-based:
- Words starting with `a`/`A` → **Bucket 0**
- Words starting with `b`/`B` → **Bucket 1**
- ... and so on for all 26 letters
- Words starting with non-alphabetic characters (digits, symbols) → **Bucket 26**

Collisions (multiple words in the same bucket) are resolved by **chaining** — each bucket holds a linked list of word nodes.

### Program Flow

```
Command Line Args (file1.txt file2.txt ...)
         │
         ▼
┌─────────────────────┐
│   Validate Files    │  ← Must be .txt, must exist, must not be empty, no duplicates
│   (validation.c)    │
└────────┬────────────┘
         │
         ▼
┌─────────────────────┐
│  Build File List    │  ← Linked list of validated file names (function.c)
│   (function.c)      │
└────────┬────────────┘
         │
         ▼
┌─────────────────────────────────────────┐
│            Interactive Menu             │
│                                         │
│  1. Create Database  → create_database.c│
│  2. Display Database → display_database.c│
│  3. Search Database  → search_database.c│
│  4. Update Database  → update_database.c│
│  5. Save Database    → save_database.c  │
│  6. Exit                                │
└─────────────────────────────────────────┘
```

### Step-by-Step Execution

1. **File Validation** (`validation.c`) — Each command-line argument is checked:
   - Must have a `.txt` extension
   - Must exist on disk (opened with `fopen`)
   - Must not be empty (checked with `fseek` + `ftell`)
   - Must not be a duplicate (checked against existing file list)

2. **Create Database** (`create_database.c`) — For each validated file:
   - Reads every word using `fscanf()`
   - Computes the hash bucket from the word's first character
   - If the word already exists in the bucket → checks if the current file already has an entry:
     - **Yes** → increments the `word_count`
     - **No** → creates a new `sub_list` node for the file and increments `file_count`
   - If the word is new → creates a new `main_list` node and a new `sub_list` node

3. **Display Database** (`display_database.c`) — Iterates through all 27 hash buckets, printing every word, its file count, and each file's word count.

4. **Search Database** (`search_database.c`) — Takes a word from the user, computes its bucket index, traverses the word chain in that bucket using `strcmp()`, and prints the matching word's file list and counts.

5. **Update Database** (`update_database.c`) — Accepts a new file name, validates it, appends it to the file list, and re-runs `create_database()` on only the new file to add its words into the existing index.

6. **Save Database** (`save_database.c`) — Writes the entire inverted index to a user-specified `.txt` file in a human-readable format.

---

## 📁 Project Structure

```
inverted_search/
├── main.c              # Entry point — initializes hash table, validates args, runs menu loop
├── main.h              # All struct definitions (hash_t, main_list, sub_list, Flist) & function prototypes
├── validation.c        # Validates command-line file args (.txt, exists, non-empty, no duplicates)
├── function.c          # Linked list utilities — insert_last() for file list, print_list()
├── create_database.c   # Core indexing logic — reads words from files, builds inverted index
├── display_database.c  # Prints the entire hash table contents to the terminal
├── search_database.c   # Searches for a word and displays which files contain it
├── update_database.c   # Adds a new file to the existing index at runtime
├── save_database.c     # Exports the inverted index to a .txt output file
└── README.md           # This documentation file
```

---

## 🛠️ Prerequisites

- **GCC** (GNU C Compiler) or any standard C compiler
- One or more **`.txt` text files** with content to index
- A terminal / command prompt:
  - **Linux / macOS** — Default terminal
  - **Windows** — Command Prompt, PowerShell, MinGW, WSL, or Git Bash

---

## 🚀 How to Run

### Step 1: Clone or Download the Project

```bash
git clone <repository-url>
cd inverted_search
```

### Step 2: Create Some Text Files to Index

Create a few `.txt` files in the project directory with some content:

```bash
echo "hello world hello eswar" > file1.txt
echo "hello data structures algorithm" > file2.txt
echo "world data eswar programming" > file3.txt
```

### Step 3: Compile the Project

Compile all source files together:

```bash
gcc -o inverted_search main.c validation.c function.c create_database.c display_database.c search_database.c update_database.c save_database.c -Wall
```

> **Note:** On Windows, the output file will be `inverted_search.exe`.

**What this command does:**
- `gcc` — Invokes the GNU C Compiler
- `-o inverted_search` — Names the output executable
- `main.c validation.c ...` — All source files to compile and link
- `-Wall` — Enables all compiler warnings

### Step 4: Run the Program

Pass your text files as command-line arguments:

**Linux / macOS:**
```bash
./inverted_search file1.txt file2.txt file3.txt
```

**Windows (Command Prompt / PowerShell):**
```bash
.\inverted_search.exe file1.txt file2.txt file3.txt
```

> **Important:** You must provide at least one `.txt` file as an argument. The files must exist in the current directory.

### Step 5: Use the Interactive Menu

After file validation, you'll see:

```
file1.txt file is successfully added in list
file2.txt file is successfully added in list
file3.txt file is successfully added in list
File names are valid

================= FILE NAMES IN THE LIST =================
file1.txt -> file2.txt -> file3.txt -> NULL
=========================================================

1. Create Database
2. Display Database
3. Search database
4. Update Database
5. Save Database
6. Exit
Please enter your option :
```

---

## 📋 Usage Examples

### ✅ 1. Creating the Database

```
Please enter your option : 1

=============================================
Database created successfully.
=============================================

Do you want to display the database? (y/n): y

===================== DATABASE CONTENT =====================

------------------------------------------------------------
Index [0]
------------------------------------------------------------

  Word        : algorithm            | File Count : 1
  --------------------------------------------------------
     -> File : file2.txt             | Word Count : 1

------------------------------------------------------------
Index [3]
------------------------------------------------------------

  Word        : data                 | File Count : 2
  --------------------------------------------------------
     -> File : file2.txt             | Word Count : 1
     -> File : file3.txt             | Word Count : 1

===================== END OF DATABASE ======================
```

> **Note:** Once created, the database cannot be recreated — use **Update** (option 4) to add new files.

### 🔍 2. Searching for a Word

```
Please enter your option : 3
Enter the word to search : hello

=====================================================
 WORD FOUND
=====================================================
Word        : hello
File Count  : 2
-----------------------------------------------------
   -> File Name : file1.txt             | Word Count : 2
   -> File Name : file2.txt             | Word Count : 1
=====================================================
```

This tells you `hello` appears in **2 files** — 2 times in `file1.txt` and 1 time in `file2.txt`.

### 🔄 3. Updating with a New File

```
Please enter your option : 4
Enter the file name to update the database : file4.txt

file4.txt file is successfully added in list
File names are valid

================= FILE NAMES IN THE LIST =================
file1.txt -> file2.txt -> file3.txt -> file4.txt -> NULL
=========================================================

=============================================
Database created successfully.
=============================================
```

### 💾 4. Saving the Database

```
Please enter your option : 5
Enter the file name to save the database : output.txt
Database successfully saved to output.txt
```

The saved file contains the full inverted index in a readable format.

---

## ✨ Key Features

| Feature                    | Description                                                                  |
|----------------------------|------------------------------------------------------------------------------|
| **Hash Table Indexing**    | 27-bucket hash table (a–z + special chars) with chaining for fast word lookups |
| **Word Frequency Tracking**| Counts how many times each word appears in each file                          |
| **Multi-File Support**     | Index any number of `.txt` files in a single run                              |
| **File Validation**        | Checks for `.txt` extension, file existence, non-empty content, and duplicates |
| **Duplicate Detection**    | Prevents the same file from being indexed twice                               |
| **Runtime Updates**        | Add new files to the index without rebuilding from scratch                     |
| **Export to File**         | Save the entire inverted index to a `.txt` file for later reference           |
| **Case-Aware Hashing**    | Both uppercase and lowercase first characters map to the same bucket          |
| **Menu-Driven Interface** | Simple numbered menu for all operations                                       |

---

## ⚠️ Limitations

- Word length is limited to **20 characters** (fixed-size buffer)
- File names are limited to **20 characters**
- No support for non-`.txt` file formats
- The hash function only considers the **first character** of each word
- No wildcard or partial matching — search requires the **exact word**
- The index is stored **in-memory only** (lost on exit unless saved via option 5)
- No stop-word filtering (common words like "the", "is", "a" are indexed)

---

## 🧩 Data Structures & Concepts Used

- **Hash Table** — Array of 27 buckets for O(1) average-case word lookup
- **Singly Linked Lists** — Used at three levels: file list, word chains (collision handling), and file-entry sub-lists
- **Dynamic Memory Allocation** — `malloc()` for all linked list nodes
- **File I/O** — `fopen`, `fscanf`, `fprintf`, `fseek`, `ftell` for reading input files and saving the index
- **String Operations** — `strcmp`, `strcpy`, `strstr` for word matching and validation

---

## 📜 License

This project was developed as part of a Data Structures & Algorithms module at **Emertxe Information Technologies**. Feel free to use and modify it for learning purposes.
