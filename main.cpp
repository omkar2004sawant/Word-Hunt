#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <string>
#include <cctype>
#include <windows.h>

using namespace std;

// Structure to store file and line number for a word
struct FilePosition {
    string filename;
    int lineNumber;
};

// Trie Node
struct TrieNode {
    bool isEndOfWord;
    unordered_map<char, TrieNode*> children;
    vector<FilePosition> positions;
    
    TrieNode() {
        isEndOfWord = false;
    }
};

// Trie Class
class Trie {
private:
    TrieNode* root;

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(const string& word, const string& filename, int lineNumber) {
        TrieNode* curr = root;
        for (char ch : word) {
            if (!curr->children.count(ch))
                curr->children[ch] = new TrieNode();
            curr = curr->children[ch];
        }
        curr->isEndOfWord = true;
        curr->positions.push_back({filename, lineNumber});
    }

    vector<FilePosition> search(const string& word) {
        TrieNode* curr = root;
        for (char ch : word) {
            if (!curr->children.count(ch))
                return {};  // Word not found
            curr = curr->children[ch];
        }
        return curr->isEndOfWord ? curr->positions : vector<FilePosition>{};
    }
};

// Remove punctuation and convert to lowercase
string cleanWord(const string& word) {
    string cleaned;
    for (char ch : word) {
        if (isalpha(ch)) {
            cleaned += tolower(ch); // Convert to lowercase
        }
    }
    return cleaned;
}

// Get all .txt files from a folder using Windows API
vector<string> getTextFiles(const string& folderPath) {
    vector<string> files;
    string searchPath = folderPath + "\\*.txt";

    WIN32_FIND_DATAA fd;
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &fd);

    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                files.push_back(folderPath + "\\" + fd.cFileName);
            }
        } while (FindNextFileA(hFind, &fd));
        FindClose(hFind);
    } else {
        cerr << "Failed to open folder: " << folderPath << endl;
    }

    return files;
}

// Read all files and insert words into Trie
void indexFiles(const string& folderPath, Trie& trie) {
    vector<string> files = getTextFiles(folderPath);
    for (const auto& filepath : files) {
        ifstream file(filepath);
        if (!file.is_open()) {
            cerr << "Failed to open file: " << filepath << endl;
            continue;
        }

        string line;
        int lineNum = 0;
        while (getline(file, line)) {
            ++lineNum;
            stringstream ss(line);
            string word;
            while (ss >> word) {
                string cleaned = cleanWord(word);
                if (!cleaned.empty())
                    trie.insert(cleaned, filepath, lineNum);
            }
        }
    }
}

// Main CLI interaction
int main() {
    Trie trie;
    string folder;

    cout << "Enter folder path containing .txt files: ";
    getline(cin, folder);

    cout << "\nIndexing files...\n";
    indexFiles(folder, trie);
    cout << "Indexing complete!\n";

    string query;
    while (true) {
        cout << "\nEnter a word to search (or type 'exit' to quit): ";
        getline(cin, query);

        if (query == "exit") break;

        string cleaned = cleanWord(query);
        if (cleaned.empty()) {
            cout << "Please enter a valid word.\n";
            continue;
        }

        vector<FilePosition> results = trie.search(cleaned);
        if (results.empty()) {
            cout << "'" << query << "' not found in any file.\n";
        } else {
            cout << "'" << query << "' found at:\n";
            for (const auto& pos : results) {
                cout << " - " << pos.filename << " (line " << pos.lineNumber << ")\n";
            }
        }
    }

    cout << "Goodbye!\n";
    return 0;
}