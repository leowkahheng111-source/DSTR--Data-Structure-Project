#ifndef FILEREADER_HPP
#define FILEREADER_HPP

#include <iostream>
#include <fstream>
#include <string>
#include "data.hpp"
using namespace std;

inline Resident* parseCSVLine(const string& line) {
    Resident* r = new (std::nothrow) Resident();
    if (!r) return nullptr;
    r->next = nullptr;
    string field;
    int col = 0;

    for (size_t i = 0; i <= line.size(); ++i) {
        if (i == line.size() || line[i] == ',') {
            try {
                switch (col) {
                    case 0: r->id       = field;        break;
                    case 1: r->age      = stoi(field);  break;
                    case 2: r->mode     = field;        break;
                    case 3: r->distance = stod(field);  break;
                    case 4: r->factor   = stod(field);  break;
                    case 5: r->days     = stoi(field);  break;
                }
            } catch (...) {}
            field.clear();
            col++;
        } else {
            field += line[i];
        }
    }
    return r;
}

inline Resident* readCSV(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return nullptr;
    }

    string line;
    bool skipHeader = true;
    Resident* head = nullptr;
    Resident* tail = nullptr;

    while (getline(file, line)) {
        if (skipHeader) { skipHeader = false; continue; }
        if (line.empty()) continue;
        Resident* node = parseCSVLine(line);
        if (!node) continue;
        if (!head) { head = tail = node; }
        else       { tail->next = node; tail = node; }
    }
    file.close();
    return head;
}

#endif