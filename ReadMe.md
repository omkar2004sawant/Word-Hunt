# 🔍 Text File Search Engine (C++ Project)

A simple **Search Engine in C++** that indexes all `.txt` files from a given folder using a **Trie data structure**.  
It allows users to search for words and returns the files and line numbers where the word appears.

---

## 🚀 Features
- Indexes all `.txt` files in a given folder 📂
- Uses **Trie** for efficient word storage and searching
- Case-insensitive search (converts all words to lowercase)
- Ignores punctuation while indexing
- Displays file name and line number of each match
- Built for **Windows** using the **Win32 API** to fetch files

---

## 📂 Project Structure


---

## ⚙️ Technologies Used
- **C++17**
- **Win32 API** (for file handling on Windows)
- **STL (Standard Template Library)**
- **Trie Data Structure**

---

## 🖥️ How to Run
1. **Compile the program** (using MinGW or MSVC):
   ```bash
   g++ search_engine.cpp -o search_engine
