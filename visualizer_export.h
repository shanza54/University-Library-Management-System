#ifndef VISUALIZER_EXPORT_H
#define VISUALIZER_EXPORT_H

#include <fstream>
#include <sstream>
#include <string>

inline std::string escapeJSON(const std::string& s) {
    std::string out = "";
    for (unsigned char c : s) {
        if (c == '"') out += '\'';
        else if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r' || c == '\t') continue;
        else if (c >= 32 && c <= 126) out += static_cast<char>(c);
    }
    return out;
}

inline std::string readFileIfExists(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) return "";
    std::stringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

inline long getBinaryFileSize(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary | std::ios::ate);
    if (!in.is_open()) return 0;
    return static_cast<long>(in.tellg());
}

template <typename HashTableT, typename GraphT, typename HistoryT, typename HuffmanT>
void exportState(const HashTableT& catalog, const GraphT& graph,
                 const HistoryT& history, const HuffmanT& comp) {
    std::ofstream f("state.json");
    if (!f.is_open()) return;

    // 1. Hash Table & Waitlist Queues
    f << "{\n  \"hashTable\": [\n";
    int tSize = catalog.getTableSize();
    for (int i = 0; i < tSize; i++) {
        f << "    {\"bucket\": " << i << ", \"books\": [";
        auto* curr = catalog.getBucketHead(i);
        while (curr != nullptr) {
            f << "{\"id\": \"" << escapeJSON(curr->book.id) << "\", "
              << "\"title\": \"" << escapeJSON(curr->book.title) << "\", "
              << "\"avail\": " << (curr->book.available ? "true" : "false") << ", "
              << "\"borrowedBy\": \"" << escapeJSON(curr->book.borrowedBy) << "\", "
              << "\"waitlist\": \"" << escapeJSON(curr->book.waitlist.toASCII()) << "\"}";
            if (curr->next != nullptr) f << ", ";
            curr = curr->next;
        }
        f << "]}" << (i + 1 < tSize ? "," : "") << "\n";
    }
    f << "  ],\n";

    // 2. Borrowing History Linked List
    f << "  \"history\": [";
    auto* hCurr = history.getHead();
    while (hCurr != nullptr) {
        f << "\"" << escapeJSON(hCurr->logEntry) << "\"";
        if (hCurr->next != nullptr) f << ", ";
        hCurr = hCurr->next;
    }
    f << "],\n";

    // 3. Category Prerequisite Graph
    const auto& cats = graph.getCategories();
    const auto& adj = graph.getAdjList();
    f << "  \"graph\": {\"nodes\": [";
    for (size_t i = 0; i < cats.size(); i++) {
        f << "\"" << escapeJSON(cats[i]) << "\"" << (i + 1 < cats.size() ? ", " : "");
    }
    f << "], \"edges\": [";
    bool firstEdge = true;
    for (size_t u = 0; u < adj.size(); u++) {
        for (int v : adj[u]) {
            if (!firstEdge) f << ", ";
            f << "{\"from\": \"" << escapeJSON(cats[u]) << "\", \"to\": \"" << escapeJSON(cats[v]) << "\"}";
            firstEdge = false;
        }
    }
    f << "]},\n";

    // 4. Huffman Prefix Codes & File Sizes
    std::string rawText = readFileIfExists("raw_logs.txt");
    long binSize = getBinaryFileSize("compressed_logs.bin");

    f << "  \"huffman\": [";
    bool firstCode = true;
    for (const auto& p : comp.getCodes()) {
        if (!firstCode) f << ", ";
        std::string label = (p.first == '\n') ? "\\\\n" : (p.first == ' ' ? "SPACE" : std::string(1, p.first));
        if (p.first == '"') label = "'";
        f << "{\"char\": \"" << label << "\", \"code\": \"" << p.second << "\"}";
        firstCode = false;
    }
    f << "],\n";
    f << "  \"compressionStats\": {\n"
      << "    \"rawBytes\": " << rawText.size() << ",\n"
      << "    \"binBytes\": " << binSize << "\n"
      << "  }\n}\n";
}

#endif
