#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <iomanip>
#include <cstdint>
#include "visualizer_export.h"

using namespace std;

// 1. CUSTOM FIFO QUEUE (Used for Book Waitlists & Graph BFS)

template <typename T>
struct QNode {
    T data;
    QNode* next;
    QNode(const T& val) {
        data = val;
        next = nullptr;
    }
};

template <typename T>
class CustomQueue {
private:
    QNode<T>* frontPtr;
    QNode<T>* rearPtr;
    int count;
public:
    CustomQueue() {
        frontPtr = nullptr;
        rearPtr = nullptr;
        count = 0;
    }
    ~CustomQueue() {
        while (!isEmpty()) {
            dequeue();
        }
    }
    CustomQueue(const CustomQueue& other) {
        frontPtr = nullptr;
        rearPtr = nullptr;
        count = 0;
        QNode<T>* curr = other.frontPtr;
        while (curr != nullptr) {
            enqueue(curr->data);
            curr = curr->next;
        }
    }
    void enqueue(const T& val) {
        QNode<T>* newNode = new QNode<T>(val);
        if (rearPtr == nullptr) {
            frontPtr = newNode;
            rearPtr = newNode;
        } else {
            rearPtr->next = newNode;
            rearPtr = newNode;
        }
        count++;
    }
    T dequeue() {
        if (isEmpty()) return T();
        QNode<T>* temp = frontPtr;
        T val = temp->data;
        frontPtr = frontPtr->next;
        if (frontPtr == nullptr) {
            rearPtr = nullptr;
        }
        delete temp;
        count--;
        return val;
    }
    bool isEmpty() const {
        return frontPtr == nullptr;
    }
    int size() const {
        return count;
    }
    string toASCII() const {
        if (isEmpty()) return "[Empty]";
        string result = "FRONT -> ";
        QNode<T>* curr = frontPtr;
        while (curr != nullptr) {
            result += curr->data;
            if (curr->next != nullptr) result += " -> ";
            curr = curr->next;
        }
        result += " <- REAR";
        return result;
    }
};

// 2. BOOK STRUCT & HASH TABLE WITH CHAINING (O(1) Average Lookup)

struct Book {
    string id;
    string title;
    string author;
    string category;
    int year;
    bool available;
    string borrowedBy;
    CustomQueue<string> waitlist;
    Book() {
        year = 0;
        available = true;
    }
    Book(string bookId, string bookTitle, string bookAuthor, string bookCat, int pubYear) {
        id = bookId;
        title = bookTitle;
        author = bookAuthor;
        category = bookCat;
        year = pubYear;
        available = true;
        borrowedBy = "";
    }
};

struct HashNode {
    Book book;
    HashNode* next;
    HashNode(const Book& b) {
        book = b;
        next = nullptr;
    }
};

class BookHashTable {
private:
    static const int TABLE_SIZE = 10;
    HashNode* buckets[TABLE_SIZE];

    int hashFunction(const string& key) const {
        int sum = 0;
        for (char c : key) {
            sum = (sum * 31 + c) % TABLE_SIZE;
        }
        if (sum < 0) sum += TABLE_SIZE;
        return sum;
    }

public:
    BookHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            buckets[i] = nullptr;
        }
    }

    ~BookHashTable() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* curr = buckets[i];
            while (curr != nullptr) {
                HashNode* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }
    bool insert(const Book& b) {
        if (search(b.id) != nullptr) return false;
        int index = hashFunction(b.id);
        HashNode* newNode = new HashNode(b);
        newNode->next = buckets[index];
        buckets[index] = newNode;
        return true;
    }
    Book* search(const string& id) {
        int index = hashFunction(id);
        HashNode* curr = buckets[index];
        while (curr != nullptr) {
            if (curr->book.id == id) {
                return &(curr->book);
            }
            curr = curr->next;
        }
        return nullptr;
    }
    vector<Book> getAllBooks() const {
        vector<Book> list;
        for (int i = 0; i < TABLE_SIZE; i++) {
            HashNode* curr = buckets[i];
            while (curr != nullptr) {
                list.push_back(curr->book);
                curr = curr->next;
            }
        }
        return list;
    }

    int getTableSize() const { return TABLE_SIZE; }
    HashNode* getBucketHead(int idx) const { return buckets[idx]; }

    void visualizeASCII() const {
        cout << "\n================ HASH TABLE VISUALIZER (Chaining) ================\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << "Bucket [" << i << "]: ";
            HashNode* curr = buckets[i];
            if (curr == nullptr) {
                cout << "NULL\n";
                continue;
            }
            while (curr != nullptr) {
                cout << "[" << curr->book.id << " | " << curr->book.title
                     << (curr->book.available ? " (Avail)" : " (Out)") << "] -> ";
                curr = curr->next;
            }
            cout << "NULL\n";
        }
        cout << "==================================================================\n";
    }
};

// 3. CUSTOM QUICKSORT (O(n log n)) & BINARY SEARCH BY TITLE / AUTHOR (O(log n))

int partitionBooks(vector<Book>& arr, int low, int high, int mode) {
    Book pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        bool shouldSwap = false;
        if (mode == 1) shouldSwap = (arr[j].title < pivot.title);
        else if (mode == 2) shouldSwap = (arr[j].author < pivot.author);
        else shouldSwap = (arr[j].year < pivot.year);

        if (shouldSwap) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}
void quickSortBooks(vector<Book>& arr, int low, int high, int mode) {
    if (low < high) {
        int pivotIndex = partitionBooks(arr, low, high, mode);
        quickSortBooks(arr, low, pivotIndex - 1, mode);
        quickSortBooks(arr, pivotIndex + 1, high, mode);
    }
}
int binarySearchByTitle(const vector<Book>& sortedArr, const string& targetTitle) {
    int left = 0;
    int right = (int)sortedArr.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (sortedArr[mid].title == targetTitle) return mid;
        if (sortedArr[mid].title < targetTitle) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}
int binarySearchByAuthor(const vector<Book>& sortedArr, const string& targetAuthor) {
    int left = 0;
    int right = (int)sortedArr.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (sortedArr[mid].author == targetAuthor) return mid;
        if (sortedArr[mid].author < targetAuthor) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// 4. BORROWING HISTORY SINGLY LINKED LIST (O(1) Head Insertion)

struct HistoryNode {
    string logEntry;
    HistoryNode* next;
    HistoryNode(const string& entry) {
        logEntry = entry;
        next = nullptr;
    }
};
class HistoryLinkedList {
private:
    HistoryNode* head;
public:
    HistoryLinkedList() {
        head = nullptr;
    }

    ~HistoryLinkedList() {
        while (head != nullptr) {
            HistoryNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
    void addLog(const string& entry) {
        HistoryNode* newNode = new HistoryNode(entry);
        newNode->next = head;
        head = newNode;
    }
    string serializeLogs() const {
        string allLogs = "";
        HistoryNode* curr = head;
        while (curr != nullptr) {
            allLogs += curr->logEntry + "\n";
            curr = curr->next;
        }
        return allLogs;
    }
    HistoryNode* getHead() const { return head; }

    void visualizeASCII() const {
        cout << "\n============= BORROWING HISTORY LINKED LIST (Latest First) =============\n";
        if (head == nullptr) {
            cout << "HEAD -> NULL (No transactions recorded)\n";
            return;
        }
        cout << "HEAD\n  |\n  v\n";
        HistoryNode* curr = head;
        while (curr != nullptr) {
            cout << "[ " << curr->logEntry << " ]\n  |\n  v\n";
            curr = curr->next;
        }
        cout << "NULL\n";
        cout << "========================================================================\n";
    }
};

// 5. CATEGORY PREREQUISITE GRAPH (Adjacency List + BFS & DFS)

class CategoryGraph {
private:
    vector<string> categories;
    vector<vector<int>> adjList;

    int getCategoryIndex(const string& name) const {
        for (int i = 0; i < (int)categories.size(); i++) {
            if (categories[i] == name) return i;
        }
        return -1;
    }
    void dfsHelper(int u, vector<bool>& visited, vector<string>& order) const {
        visited[u] = true;
        order.push_back(categories[u]);
        for (int v : adjList[u]) {
            if (!visited[v]) {
                dfsHelper(v, visited, order);
            }
        }
    }
public:
    void addCategory(const string& name) {
        if (getCategoryIndex(name) == -1) {
            categories.push_back(name);
            adjList.push_back({});
        }
    }
    void addPrerequisite(const string& prereq, const string& advanced) {
        addCategory(prereq);
        addCategory(advanced);
        int u = getCategoryIndex(prereq);
        int v = getCategoryIndex(advanced);
        adjList[u].push_back(v);
    }
    const vector<string>& getCategories() const { return categories; }
    const vector<vector<int>>& getAdjList() const { return adjList; }
    void visualizeGraph() const {
        cout << "\n============= CATEGORY PREREQUISITE GRAPH (Adjacency List) =============\n";
        for (int i = 0; i < (int)categories.size(); i++) {
            cout << "[" << categories[i] << "] ---> ";
            if (adjList[i].empty()) {
                cout << "END";
            } else {
                for (size_t j = 0; j < adjList[i].size(); j++) {
                    cout << categories[adjList[i][j]];
                    if (j + 1 < adjList[i].size()) cout << ", ";
                }
            }
            cout << "\n";
        }
        cout << "========================================================================\n";
    }
    void runBFS(const string& startCat) const {
        int start = getCategoryIndex(startCat);
        if (start == -1) {
            cout << "Category not found!\n";
            return;
        }
        vector<bool> visited(categories.size(), false);
        CustomQueue<int> q;
        visited[start] = true;
        q.enqueue(start);

        cout << "BFS Learning Path from [" << startCat << "]: ";
        while (!q.isEmpty()) {
            int u = q.dequeue();
            cout << categories[u];
            for (int v : adjList[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.enqueue(v);
                }
            }
            if (!q.isEmpty()) cout << " -> ";
        }
        cout << "\n";
    }
    void runDFS(const string& startCat) const {
        int start = getCategoryIndex(startCat);
        if (start == -1) {
            cout << "Category not found!\n";
            return;
        }
        vector<bool> visited(categories.size(), false);
        vector<string> order;
        dfsHelper(start, visited, order);

        cout << "DFS Depth Exploration from [" << startCat << "]: ";
        for (size_t i = 0; i < order.size(); i++) {
            cout << order[i] << (i + 1 < order.size() ? " -> " : "");
        }
        cout << "\n";
    }
};

// 6. HUFFMAN COMPRESSION (Min-Heap + Prefix Tree + Bit-Level Binary Packing)

struct HuffNode {
    char ch;
    int freq;
    HuffNode* left;
    HuffNode* right;

    HuffNode(char c, int f, HuffNode* l = nullptr, HuffNode* r = nullptr) {
        ch = c;
        freq = f;
        left = l;
        right = r;
    }
};

struct CompareHuff {
    bool operator()(HuffNode* a, HuffNode* b) {
        return a->freq > b->freq;
    }
};

class HuffmanCompressor {
private:
    unordered_map<char, string> huffCodes;
    HuffNode* root;

    void buildCodes(HuffNode* node, const string& code) {
        if (node == nullptr) return;
        if (node->left == nullptr && node->right == nullptr) {
            huffCodes[node->ch] = code.empty() ? "0" : code;
        }
        buildCodes(node->left, code + "0");
        buildCodes(node->right, code + "1");
    }
    void freeTree(HuffNode* node) {
        if (node == nullptr) return;
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }
    void printTreeASCII(HuffNode* node, string indent, bool isRight) const {
        if (node == nullptr) return;
        cout << indent << (isRight ? "├──(1) " : "└──(0) ");
        if (node->left == nullptr && node->right == nullptr) {
            string label = (node->ch == '\n') ? "\\n" : (node->ch == ' ' ? "SPACE" : string(1, node->ch));
            cout << "'" << label << "' (" << node->freq << ")\n";
        } else {
            cout << "[*:" << node->freq << "]\n";
        }
        printTreeASCII(node->right, indent + (isRight ? "│      " : "       "), true);
        printTreeASCII(node->left, indent + (isRight ? "│      " : "       "), false);
    }
public:
    HuffmanCompressor() {
        root = nullptr;
    }

    ~HuffmanCompressor() {
        freeTree(root);
    }

    const unordered_map<char, string>& getCodes() const { return huffCodes; }

    void compressAndSave(const string& rawText, const string& outFile) {
        if (rawText.empty()) {
            cout << "No logs available to compress.\n";
            return;
        }

        freeTree(root);
        root = nullptr;
        huffCodes.clear();
        unordered_map<char, int> freqMap;
        for (char c : rawText) {
            freqMap[c]++;
        }
        priority_queue<HuffNode*, vector<HuffNode*>, CompareHuff> minHeap;
        for (auto& pair : freqMap) {
            minHeap.push(new HuffNode(pair.first, pair.second));
        }
        while (minHeap.size() > 1) {
            HuffNode* left = minHeap.top(); minHeap.pop();
            HuffNode* right = minHeap.top(); minHeap.pop();
            HuffNode* parent = new HuffNode('\0', left->freq + right->freq, left, right);
            minHeap.push(parent);
        }

        root = minHeap.top();
        buildCodes(root, "");

        string encodedBits = "";
        for (char c : rawText) {
            encodedBits += huffCodes[c];
        }

        ofstream out(outFile, ios::binary);
        uint32_t totalBits = (uint32_t)encodedBits.size();
        out.write(reinterpret_cast<const char*>(&totalBits), sizeof(totalBits));

        uint8_t currentByte = 0;
        int bitCount = 0;
        size_t byteCount = sizeof(totalBits);

        for (char bit : encodedBits) {
            currentByte = (currentByte << 1) | (bit - '0');
            bitCount++;
            if (bitCount == 8) {
                out.write(reinterpret_cast<const char*>(&currentByte), 1);
                byteCount++;
                currentByte = 0;
                bitCount = 0;
            }
        }
        if (bitCount > 0) {
            currentByte <<= (8 - bitCount);
            out.write(reinterpret_cast<const char*>(&currentByte), 1);
            byteCount++;
        }
        out.close();
        ofstream rawOut("raw_logs.txt");
        rawOut << rawText;
        rawOut.close();
        cout << "\n================ HUFFMAN TREE & COMPRESSION REPORT ================\n";
        printTreeASCII(root, "", false);
        cout << "\n--- Prefix Code Table ---\n";
        for (auto& p : huffCodes) {
            string label = (p.first == '\n') ? "\\n" : (p.first == ' ' ? "SPACE" : string(1, p.first));
            cout << setw(6) << label << " -> " << p.second << "\n";
        }
        double ratio = (1.0 - (double)byteCount / rawText.size()) * 100.0;
        cout << "\nOriginal Raw Size   : " << rawText.size() << " bytes (raw_logs.txt)\n";
        cout << "Compressed Bin Size : " << byteCount << " bytes (" << outFile << ")\n";
        cout << fixed << setprecision(2);
        cout << "Space Saved         : " << (ratio > 0 ? ratio : 0.0) << "%\n";
        cout << "===================================================================\n";
    }
};

// 7. MAIN CONTROLLER & MENU

void seedSampleData(BookHashTable& catalog, CategoryGraph& graph, HistoryLinkedList& history) {
    catalog.insert(Book("B101", "Introduction to Algorithms", "Thomas Cormen", "Data Structures", 2022));
    catalog.insert(Book("B102", "Clean Code", "Robert Martin", "Software Engineering", 2008));
    catalog.insert(Book("B103", "Artificial Intelligence", "Stuart Russell", "AI", 2020));
    catalog.insert(Book("B104", "Computer Networking", "James Kurose", "Networks", 2021));
    catalog.insert(Book("B105", "Operating System Concepts", "Abraham Silberschatz", "Systems", 2018));
    catalog.insert(Book("B106", "Deep Learning", "Ian Goodfellow", "AI", 2016));
    catalog.insert(Book("B107", "C++ Primer", "Stanley Lippman", "Programming", 2012));
    catalog.insert(Book("B108", "Database System Concepts", "Henry Korth", "Databases", 2019));

    graph.addPrerequisite("Programming", "Data Structures");
    graph.addPrerequisite("Programming", "Systems");
    graph.addPrerequisite("Data Structures", "AI");
    graph.addPrerequisite("Data Structures", "Databases");
    graph.addPrerequisite("Systems", "Networks");
    graph.addPrerequisite("AI", "Deep Learning");

    history.addLog("INIT: Seeded 8 core Computer Science & AI books into ULMS.");
}
int main() {
    BookHashTable catalog;
    CategoryGraph categoryGraph;
    HistoryLinkedList history;
    HuffmanCompressor compressor;
    seedSampleData(catalog, categoryGraph, history);
    exportState(catalog, categoryGraph, history, compressor);

    int choice;
    while (true) {
        cout << "\n================ UNIVERSITY LIBRARY MANAGEMENT SYSTEM ================\n";
        cout << "1. Add New Book (Hash Table Insert)\n";
        cout << "2. Search Book by ID (O(1) Hash Lookup)\n";
        cout << "3. Search Book by Title or Author (QuickSort + O(log n) Binary Search)\n";
        cout << "4. Sort & Display Catalog (Custom QuickSort)\n";
        cout << "5. Borrow Book / Join Waitlist Queue (FIFO Queue + Linked List)\n";
        cout << "6. Return Book (Auto-Assign Next Student in Queue)\n";
        cout << "7. Visualize Hash Table & Active Waitlist Queues\n";
        cout << "8. View Borrowing History Linked List\n";
        cout << "9. Category Prerequisite Graph (Visualize + BFS / DFS)\n";
        cout << "10. Compress Borrowing Logs (Huffman Tree + Binary File)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        cin.ignore();
        if (choice == 0) {
            cout << "Exiting ULMS. Goodbye!\n";
            break;
        }
        switch (choice) {
            case 1: {
                string id, title, author, cat;
                int year;
                cout << "Enter Book ID (e.g., B109): "; getline(cin, id);
                cout << "Enter Title: "; getline(cin, title);
                cout << "Enter Author: "; getline(cin, author);
                cout << "Enter Category: "; getline(cin, cat);
                cout << "Enter Publication Year: "; cin >> year;
                if (catalog.insert(Book(id, title, author, cat, year))) {
                    categoryGraph.addCategory(cat);
                    history.addLog("ADD: Book [" + id + "] '" + title + "' added.");
                    cout << "Book added successfully!\n";
                } else {
                    cout << "Error: Book ID already exists!\n";
                }
                break;
            }
            case 2: {
                string id;
                cout << "Enter Book ID to search: "; getline(cin, id);
                Book* b = catalog.search(id);
                if (b != nullptr) {
                    cout << "\n[FOUND - O(1) Hash Lookup]\n"
                         << "ID: " << b->id << " | Title: " << b->title
                         << " | Author: " << b->author << " | Year: " << b->year
                         << " | Status: " << (b->available ? "Available" : "Borrowed by " + b->borrowedBy)
                         << "\nWaitlist: " << b->waitlist.toASCII() << "\n";
                } else {
                    cout << "Book not found.\n";
                }
                break;
            }
            case 3: {
                int searchType;
                cout << "Search by: 1. Title  2. Author : ";
                cin >> searchType;
                cin.ignore();
                vector<Book> books = catalog.getAllBooks();
                if (books.empty()) {
                    cout << "Catalog is empty.\n";
                    break;
                }
                if (searchType == 1) {
                    string title;
                    cout << "Enter exact Book Title: "; getline(cin, title);
                    quickSortBooks(books, 0, (int)books.size() - 1, 1);
                    int idx = binarySearchByTitle(books, title);
                    if (idx != -1) {
                        cout << "\n[FOUND BY TITLE - O(log n) Binary Search]\n"
                             << "ID: " << books[idx].id << " | Title: " << books[idx].title
                             << " | Author: " << books[idx].author
                             << " | Status: " << (books[idx].available ? "Available" : "Borrowed") << "\n";
                    } else {
                        cout << "Title not found in sorted catalog.\n";
                    }
                } else if (searchType == 2) {
                    string author;
                    cout << "Enter exact Author Name: "; getline(cin, author);
                    quickSortBooks(books, 0, (int)books.size() - 1, 2);
                    int idx = binarySearchByAuthor(books, author);
                    if (idx != -1) {
                        cout << "\n[FOUND BY AUTHOR - O(log n) Binary Search]\n"
                             << "ID: " << books[idx].id << " | Title: " << books[idx].title
                             << " | Author: " << books[idx].author
                             << " | Status: " << (books[idx].available ? "Available" : "Borrowed") << "\n";
                    } else {
                        cout << "Author not found in sorted catalog.\n";
                    }
                } else {
                    cout << "Invalid search option.\n";
                }
                break;
            }
            case 4: {
                int sortMode;
                cout << "Sort by: 1. Title  2. Author  3. Year : ";
                cin >> sortMode;
                vector<Book> books = catalog.getAllBooks();
                if (!books.empty()) quickSortBooks(books, 0, (int)books.size() - 1, sortMode);
                cout << "\n--- Sorted Book Catalog (QuickSort) ---\n";
                for (const auto& b : books) {
                    cout << left << setw(6) << b.id << " | " << setw(30) << b.title
                         << " | " << setw(20) << b.author << " | " << b.year
                         << " | " << (b.available ? "Available" : "Out") << "\n";
                }
                break;
            }
            case 5: {
                string id, student;
                cout << "Enter Book ID to borrow: "; getline(cin, id);
                Book* b = catalog.search(id);
                if (b == nullptr) {
                    cout << "Book ID not found.\n";
                    break;
                }
                cout << "Enter Student Name / Roll No: "; getline(cin, student);
                if (b->available) {
                    b->available = false;
                    b->borrowedBy = student;
                    history.addLog("BORROW: " + student + " borrowed [" + b->id + "] " + b->title);
                    cout << "Book issued to " << student << "!\n";
                } else {
                    b->waitlist.enqueue(student);
                    history.addLog("WAITLIST: " + student + " queued for [" + b->id + "] " + b->title);
                    cout << "Book currently out. " << student << " added to FIFO Waitlist!\n";
                    cout << "Updated Queue: " << b->waitlist.toASCII() << "\n";
                }
                break;
            }
            case 6: {
                string id;
                cout << "Enter Book ID to return: "; getline(cin, id);
                Book* b = catalog.search(id);
                if (b == nullptr || b->available) {
                    cout << "Invalid Book ID or book is already available.\n";
                    break;
                }
                string prevHolder = b->borrowedBy;
                if (!b->waitlist.isEmpty()) {
                    string nextStudent = b->waitlist.dequeue();
                    b->borrowedBy = nextStudent;
                    history.addLog("RETURN & REASSIGN: " + prevHolder + " returned [" + b->id + "]; auto-issued to " + nextStudent);
                    cout << "Book returned by " << prevHolder << " and automatically issued to next in queue: " << nextStudent << "!\n";
                } else {
                    b->available = true;
                    b->borrowedBy = "";
                    history.addLog("RETURN: " + prevHolder + " returned [" + b->id + "] " + b->title);
                    cout << "Book returned and now marked Available.\n";
                }
                break;
            }
            case 7: {
                catalog.visualizeASCII();
                vector<Book> books = catalog.getAllBooks();
                cout << "--- Active Waitlist Queues ---\n";
                for (const auto& b : books) {
                    if (!b.waitlist.isEmpty()) {
                        cout << b.id << " (" << b.title << "): " << b.waitlist.toASCII() << "\n";
                    }
                }
                break;
            }
            case 8: {
                history.visualizeASCII();
                break;
            }
            case 9: {
                categoryGraph.visualizeGraph();
                string startCat;
                cout << "Enter starting category for BFS/DFS (e.g., Programming): ";
                getline(cin, startCat);
                categoryGraph.runBFS(startCat);
                categoryGraph.runDFS(startCat);
                break;
            }
            case 10: {
                string rawLogs = history.serializeLogs();
                compressor.compressAndSave(rawLogs, "compressed_logs.bin");
                break;
            }
            default:
                cout << "Invalid option. Try again.\n";
        }
        exportState(catalog, categoryGraph, history, compressor);
    }
    return 0;
}
