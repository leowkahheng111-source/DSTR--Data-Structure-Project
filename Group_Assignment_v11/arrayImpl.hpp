#ifndef ARRAYIMPL_HPP
#define ARRAYIMPL_HPP

#include <iostream>
#include <iomanip>
#include <chrono>
#include <string>
#include <sstream>
#include "data.hpp"
#include "fileReader.hpp"
#include "memoryUtils.hpp"
using namespace std;

// ============================================================
// CIRCULAR ARRAY IMPLEMENTATION
// A circular array uses a fixed-size buffer with head and tail
// indices that wrap around using modulo arithmetic.
// When the buffer is full, inserting a new element overwrites
// the oldest element (head advances forward).
//
// Key properties:
//   - head  : index of the oldest element
//   - tail  : index where the next element will be written
//   - count : number of valid elements currently stored
//   - capacity : maximum number of elements (MAX_SIZE)
//
// Index arithmetic: next = (current + 1) % capacity
// ============================================================
const int MAX_SIZE = 500;

struct CircularArray {
    Resident data[MAX_SIZE]; // fixed-size buffer
    int head;                // index of oldest element
    int tail;                // index of next write position
    int count;               // number of valid elements
    int capacity;            // always MAX_SIZE

    CircularArray() : head(0), tail(0), count(0), capacity(MAX_SIZE) {}

    // ── Insert one element ────────────────────────────────────────
    // If full, overwrites the oldest element (head advances).
    void insert(const Resident& r) {
        data[tail] = r;
        data[tail].next = nullptr; // arrays don't use next pointer
        tail = (tail + 1) % capacity;
        if (count < capacity) {
            count++;
        } else {
            // Buffer full: oldest element overwritten, advance head
            head = (head + 1) % capacity;
        }
    }

    // ── Get element at logical index i (0 = oldest) ───────────────
    Resident& at(int i) {
        return data[(head + i) % capacity];
    }
    const Resident& at(int i) const {
        return data[(head + i) % capacity];
    }

    // ── Copy logical contents into a flat array ───────────────────
    // Used by sort/search functions that need contiguous access.
    void toFlat(Resident dest[]) const {
        for (int i = 0; i < count; i++)
            dest[i] = data[(head + i) % capacity];
    }

    // ── Reload from a flat sorted/modified array ──────────────────
    void fromFlat(Resident src[], int size) {
        head  = 0;
        tail  = size % capacity;
        count = size;
        for (int i = 0; i < size; i++)
            data[i] = src[i];
    }

    bool isFull()  const { return count == capacity; }
    bool isEmpty() const { return count == 0; }
};

// ============================================================
// Load CSV into circular array
// ============================================================
inline int loadToCircular(const string& filename, CircularArray& ca) {
    Resident* head = readCSV(filename);
    if (!head) return 0;

    Resident* curr = head;
    while (curr) {
        ca.insert(*curr);
        curr = curr->next;
    }

    // Free linked list memory
    curr = head;
    while (curr) {
        Resident* temp = curr;
        curr = curr->next;
        delete temp;
    }
    return ca.count;
}

// ============================================================
// Calculate emission for one element
// ============================================================
inline double calcEmission(const Resident& r) {
    return r.distance * r.factor * r.days;
}

// ============================================================
// Display circular array as a formatted table
// Traverses logically from head to tail using modulo indexing
// ============================================================
inline void displayArray(const CircularArray& ca, const string& cityName) {
    cout << "\n============================================================\n";
    cout << "  Dataset: " << cityName << "\n";
    cout << "  [Circular Array: head=" << ca.head
         << " tail=" << ca.tail
         << " count=" << ca.count << "]\n";
    cout << "============================================================\n";
    cout << left
         << setw(10) << "ID"
         << setw(6)  << "Age"
         << setw(14) << "Mode"
         << setw(12) << "Distance"
         << setw(10) << "Factor"
         << setw(16) << "Emission(kg CO2)"
         << setw(6)  << "Days" << "\n";
    cout << string(74, '-') << "\n";

    string output;
    output.reserve(ca.count * 100);
    char line[120];
    
    for (int i = 0; i < ca.count; i++) {
        const Resident& r = ca.at(i);
        int len = snprintf(line, sizeof(line), "%-10s%-6d%-14s%-12.2f%-10.2f%-16.2f%-6d\n",
                          r.id.c_str(), r.age, r.mode.c_str(), 
                          r.distance, r.factor, calcEmission(r), r.days);
        output.append(line, len);
    }
    
    if (!output.empty()) {
        cout << output;
    }
    cout << string(74, '-') << "\n";
    cout << "Total records: " << ca.count << "\n";
}

// ============================================================
// Insertion Sort on flat array — O(n^2)
// ============================================================
inline void insertionSort(Resident arr[], int size, const string& criteria) {
    for (int i = 1; i < size; i++) {
        Resident key = arr[i];
        int j = i - 1;

        double keyVal;
        if      (criteria == "age")      keyVal = key.age;
        else if (criteria == "distance") keyVal = key.distance;
        else                             keyVal = calcEmission(key);

        while (j >= 0) {
            double arrVal;
            if      (criteria == "age")      arrVal = arr[j].age;
            else if (criteria == "distance") arrVal = arr[j].distance;
            else                             arrVal = calcEmission(arr[j]);

            if (arrVal > keyVal) { arr[j + 1] = arr[j]; j--; }
            else break;
        }
        arr[j + 1] = key;
    }
}

// ============================================================
// Merge Sort on flat array — O(n log n)
// ============================================================
inline void merge(Resident arr[], int left, int mid, int right, const string& criteria) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Resident* leftArr  = new (std::nothrow) Resident[n1];
    Resident* rightArr = new (std::nothrow) Resident[n2];
    if (!leftArr || !rightArr) { delete[] leftArr; delete[] rightArr; return; }

    for (int i = 0; i < n1; i++) leftArr[i]  = arr[left + i];
    for (int j = 0; j < n2; j++) rightArr[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        double lv, rv;
        if      (criteria == "age")      { lv = leftArr[i].age;      rv = rightArr[j].age; }
        else if (criteria == "distance") { lv = leftArr[i].distance; rv = rightArr[j].distance; }
        else                             { lv = calcEmission(leftArr[i]); rv = calcEmission(rightArr[j]); }

        if (lv <= rv) arr[k++] = leftArr[i++];
        else          arr[k++] = rightArr[j++];
    }
    while (i < n1) arr[k++] = leftArr[i++];
    while (j < n2) arr[k++] = rightArr[j++];

    delete[] leftArr;
    delete[] rightArr;
}

inline void mergeSortHelper(Resident arr[], int left, int right, const string& criteria) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortHelper(arr, left, mid, criteria);
        mergeSortHelper(arr, mid + 1, right, criteria);
        merge(arr, left, mid, right, criteria);
    }
}

inline void mergeSort(Resident arr[], int size, const string& criteria) {
    if (size > 1) mergeSortHelper(arr, 0, size - 1, criteria);
}

// ============================================================
// Sort a CircularArray: extract to flat, sort, reload
// ============================================================
inline void sortCircular(CircularArray& ca, const string& algo, const string& criteria) {
    Resident flat[MAX_SIZE];
    ca.toFlat(flat);
    if (algo == "insertion") insertionSort(flat, ca.count, criteria);
    else                     mergeSort(flat, ca.count, criteria);
    ca.fromFlat(flat, ca.count);
}

// ============================================================
// EMISSION ANALYSIS FUNCTIONS (operate on CircularArray)
// ============================================================

inline void emissionAnalysis(const CircularArray& ca, const string& cityName) {
    double total = 0;
    for (int i = 0; i < ca.count; i++) total += calcEmission(ca.at(i));
    double avg = (ca.count > 0 ? total / ca.count : 0);

    cout << "\n============================================================\n";
    cout << "  Overall Emission Analysis: " << cityName << "\n";
    cout << "============================================================\n";
    cout << fixed << setprecision(2);
    cout << left << setw(25) << "Total Residents"  << ca.count << "\n";
    cout << left << setw(25) << "Total Emission"   << total    << " kg CO2\n";
    cout << left << setw(25) << "Average Emission" << avg      << " kg CO2/resident\n";
}

inline void emissionByMode(const CircularArray& ca, const string& cityName) {
    double modeTotal[TOTAL_MODES] = {0};
    int    modeCount[TOTAL_MODES] = {0};

    for (int i = 0; i < ca.count; i++) {
        int idx = getModeIndex(ca.at(i).mode);
        if (idx != -1) { modeTotal[idx] += calcEmission(ca.at(i)); modeCount[idx]++; }
    }

    cout << "\n============================================================\n";
    cout << "  Emission by Transport Mode: " << cityName << "\n";
    cout << "============================================================\n";
    cout << left << setw(15) << "Mode" << setw(10) << "Count"
         << setw(22) << "Total Emission (kg CO2)" << setw(20) << "Avg per Resident" << "\n";
    cout << string(67, '-') << "\n";
    cout << fixed << setprecision(2);
    for (int i = 0; i < TOTAL_MODES; i++) {
        if (modeCount[i] == 0) continue;
        cout << left << setw(15) << MODES[i] << setw(10) << modeCount[i]
             << setw(22) << modeTotal[i] << setw(20) << modeTotal[i] / modeCount[i] << "\n";
    }
}

inline void preferredTransportByAgeGroup(const CircularArray& ca, const string& cityName) {
    int  modeCounts[5][TOTAL_MODES] = {{0}};
    bool hasData[5] = {false};

    for (int i = 0; i < ca.count; i++) {
        int gIdx = getAgeGroupIndex(ca.at(i).age);
        int mIdx = getModeIndex(ca.at(i).mode);
        if (gIdx != -1 && mIdx != -1) { modeCounts[gIdx][mIdx]++; hasData[gIdx] = true; }
    }

    cout << "\n============================================================\n";
    cout << "  Preferred Transport by Age Group: " << cityName << "\n";
    cout << "============================================================\n";
    cout << left << setw(10) << "Age Group" << setw(36) << "Category"
         << setw(20) << "Preferred Transport" << "\n";
    cout << string(66, '-') << "\n";

    for (int g = 0; g < 5; g++) {
        string preferred = "-";
        if (hasData[g]) {
            int maxVal = -1;
            for (int m = 0; m < TOTAL_MODES; m++)
                if (modeCounts[g][m] > maxVal) { maxVal = modeCounts[g][m]; preferred = MODES[m]; }
        }
        cout << left << setw(10) << getAgeGroupLabel(g)
             << setw(36) << getAgeGroupCategory(g)
             << setw(20) << preferred << "\n";
    }
}

inline void ageGroupAnalysis(const CircularArray& ca, const string& cityName) {
    struct GroupData {
        double total = 0; int count = 0; int modeCounts[TOTAL_MODES] = {0};
    } groups[5];

    for (int i = 0; i < ca.count; i++) {
        int gIdx = getAgeGroupIndex(ca.at(i).age);
        int mIdx = getModeIndex(ca.at(i).mode);
        if (gIdx != -1) {
            groups[gIdx].total += calcEmission(ca.at(i));
            groups[gIdx].count++;
            if (mIdx != -1) groups[gIdx].modeCounts[mIdx]++;
        }
    }

    cout << "\n============================================================\n";
    cout << "  Emission by Age Group: " << cityName << "\n";
    cout << "============================================================\n";

    for (int g = 0; g < 5; g++) {
        cout << "\nAge Group: " << getAgeGroupLabel(g)
             << " (" << getAgeGroupCategory(g) << ")\n";
        cout << string(60, '-') << "\n";
        if (groups[g].count == 0) { cout << "  No residents in this age group.\n"; continue; }

        string preferred = "-"; int maxVal = -1;
        for (int m = 0; m < TOTAL_MODES; m++)
            if (groups[g].modeCounts[m] > maxVal) { maxVal = groups[g].modeCounts[m]; preferred = MODES[m]; }

        double avg = groups[g].total / groups[g].count;
        cout << left << setw(20) << "Mode" << setw(8) << "Count"
             << setw(24) << "Total Emission (kg CO2)" << setw(18) << "Avg per Resident" << "\n";
        cout << string(70, '-') << "\n";

        double modeTotals[TOTAL_MODES] = {0}; int modeCounts[TOTAL_MODES] = {0};
        for (int i = 0; i < ca.count; i++) {
            if (getAgeGroupIndex(ca.at(i).age) == g) {
                int mIdx = getModeIndex(ca.at(i).mode);
                if (mIdx != -1) { modeCounts[mIdx]++; modeTotals[mIdx] += calcEmission(ca.at(i)); }
            }
        }
        cout << fixed << setprecision(2);
        for (int m = 0; m < TOTAL_MODES; m++) {
            if (modeCounts[m] == 0) continue;
            cout << left << setw(20) << MODES[m] << setw(8) << modeCounts[m]
                 << setw(24) << modeTotals[m] << setw(18) << modeTotals[m] / modeCounts[m] << "\n";
        }
        cout << string(60, '-') << "\n";
        cout << "Total Emission for Age Group: " << groups[g].total << " kg CO2\n";
        cout << "Average Emission per Resident: " << avg << " kg CO2\n";
        cout << "Most Preferred Mode: " << preferred << "\n";
    }
}

inline void crossCityComparison(const CircularArray& caA,
                                 const CircularArray& caB,
                                 const CircularArray& caC) {
    struct CityStats {
        double total = 0; int count = 0;
        double modeTotal[TOTAL_MODES] = {0}; int modeCount[TOTAL_MODES] = {0};
    } stats[3];

    const CircularArray* cas[3] = {&caA, &caB, &caC};
    string cityNames[3] = {"City A (Metropolitan)", "City B (University Town)", "City C (Suburban/Rural)"};

    for (int c = 0; c < 3; c++) {
        for (int i = 0; i < cas[c]->count; i++) {
            double e = calcEmission(cas[c]->at(i));
            stats[c].total += e; stats[c].count++;
            int mIdx = getModeIndex(cas[c]->at(i).mode);
            if (mIdx != -1) { stats[c].modeTotal[mIdx] += e; stats[c].modeCount[mIdx]++; }
        }
    }

    cout << "\n============================================================\n";
    cout << "  Cross-City Emission Comparison\n";
    cout << "============================================================\n";
    cout << fixed << setprecision(2);
    cout << left << setw(28) << "City" << setw(12) << "Residents"
         << setw(22) << "Total Emission (kg CO2)" << setw(20) << "Avg per Resident" << "\n";
    cout << string(82, '-') << "\n";
    for (int c = 0; c < 3; c++) {
        double avg = (stats[c].count > 0 ? stats[c].total / stats[c].count : 0);
        cout << left << setw(28) << cityNames[c] << setw(12) << stats[c].count
             << setw(22) << stats[c].total << setw(20) << avg << "\n";
    }

    cout << "\n--- Emission by Mode (Cross-City) ---\n";
    cout << left << setw(15) << "Mode";
    for (int c = 0; c < 3; c++) cout << setw(22) << cityNames[c];
    cout << "\n" << string(81, '-') << "\n";
    for (int m = 0; m < TOTAL_MODES; m++) {
        bool anyData = false;
        for (int c = 0; c < 3; c++) if (stats[c].modeCount[m] > 0) anyData = true;
        if (!anyData) continue;
        cout << left << setw(15) << MODES[m];
        for (int c = 0; c < 3; c++) {
            if (stats[c].modeCount[m] > 0) cout << setw(22) << stats[c].modeTotal[m];
            else                            cout << setw(22) << "N/A";
        }
        cout << "\n";
    }
}

// ============================================================
// SEARCH FUNCTIONS (operate on CircularArray)
// ============================================================

inline void linearSearchByAge(const CircularArray& ca, int minAge, int maxAge) {
    cout << "\n============================================================\n";
    cout << "  LINEAR SEARCH (Age: " << minAge << "-" << maxAge << ")\n";
    cout << "  Time complexity: O(n) - checks every element\n";
    cout << "  Circular traversal: index = (head + i) % capacity\n";
    cout << "============================================================\n";
    cout << left << setw(10) << "ID" << setw(6) << "Age" << setw(14) << "Mode"
         << setw(12) << "Distance" << setw(16) << "Emission(kg CO2)" << "\n";
    cout << string(58, '-') << "\n";
    
    // Start timing ONLY the traversal
    auto start = chrono::high_resolution_clock::now();
    
    int found = 0;
    ostringstream oss;
    oss << fixed << setprecision(2);
    
    for (int i = 0; i < ca.count; i++) {
        const Resident& r = ca.at(i);
        if (r.age >= minAge && r.age <= maxAge) {
            oss << left << setw(10) << r.id
                << setw(6) << r.age
                << setw(14) << r.mode
                << setw(12) << r.distance
                << setw(16) << calcEmission(r) << "\n";
            found++;
        }
    }
    
    auto end = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(end - start).count();
    
    // Output results
    cout << oss.str();
    cout << string(58, '-') << "\n";
    cout << "Found " << found << " matches\n";
    cout << "Time complexity: O(n)\n";
    
    // Print footer with timing
    Resident flat[MAX_SIZE];
    ca.toFlat(flat);
    printArrayFooter(us, flat, ca.count);
}

inline void binarySearchByAge(const CircularArray& ca, int targetAge) {
    cout << "\n============================================================\n";
    cout << "  BINARY SEARCH (Age: " << targetAge << ")\n";
    cout << "  Time complexity: O(log n) after O(n log n) sort\n";
    cout << "============================================================\n";
    cout << left << setw(10) << "ID" << setw(6) << "Age" << setw(14) << "Mode"
         << setw(12) << "Distance" << setw(16) << "Emission(kg CO2)" << "\n";
    cout << string(58, '-') << "\n";
    
    // Start timing ONLY the search algorithm
    auto start = chrono::high_resolution_clock::now();
    
    // Extract to flat sorted copy first
    Resident flat[MAX_SIZE];
    ca.toFlat(flat);
    mergeSort(flat, ca.count, "age");

    int low = 0, high = ca.count - 1, firstIndex = -1, comparisons = 0;
    while (low <= high) {
        comparisons++;
        int mid = (low + high) / 2;
        if      (flat[mid].age == targetAge) { firstIndex = mid; break; }
        else if (flat[mid].age <  targetAge)   low  = mid + 1;
        else                                   high = mid - 1;
    }
    
    if (firstIndex == -1) {
        auto end = chrono::high_resolution_clock::now();
        long long us = chrono::duration_cast<chrono::microseconds>(end - start).count();
        cout << "\nNo residents found with age " << targetAge << "\n";
        cout << "Comparisons made: " << comparisons << "\n";
        printArrayFooter(us, flat, ca.count);
        return;
    }

    int startIdx = firstIndex, endIdx = firstIndex;
    while (startIdx > 0 && flat[startIdx - 1].age == targetAge) startIdx--;
    while (endIdx < ca.count - 1 && flat[endIdx + 1].age == targetAge) endIdx++;
    
    ostringstream oss;
    oss << fixed << setprecision(2);
    for (int i = startIdx; i <= endIdx; i++) {
        oss << left << setw(10) << flat[i].id
            << setw(6) << flat[i].age
            << setw(14) << flat[i].mode
            << setw(12) << flat[i].distance
            << setw(16) << calcEmission(flat[i]) << "\n";
    }
    
    auto end = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(end - start).count();
    
    // Output results
    cout << oss.str();
    cout << string(58, '-') << "\n";
    cout << "Found " << (endIdx - startIdx + 1) << " matches\n";
    cout << "Comparisons made: " << comparisons << "\n";
    
    // Print footer with timing
    printArrayFooter(us, flat, ca.count);
}

inline void linearSearchByMode(const CircularArray& ca, const string& target) {
    cout << "\n============================================================\n";
    cout << "  LINEAR SEARCH (Mode: " << target << ")\n";
    cout << "  Time complexity: O(n)\n";
    cout << "============================================================\n";
    cout << left << setw(10) << "ID" << setw(6) << "Age" << setw(14) << "Mode"
         << setw(12) << "Distance" << setw(16) << "Emission(kg CO2)" << "\n";
    cout << string(58, '-') << "\n";
    
    // Start timing ONLY the traversal
    auto start = chrono::high_resolution_clock::now();
    
    int found = 0;
    ostringstream oss;
    oss << fixed << setprecision(2);
    
    for (int i = 0; i < ca.count; i++) {
        const Resident& r = ca.at(i);
        if (r.mode == target) {
            oss << left << setw(10) << r.id
                << setw(6) << r.age
                << setw(14) << r.mode
                << setw(12) << r.distance
                << setw(16) << calcEmission(r) << "\n";
            found++;
        }
    }
    
    auto end = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(end - start).count();
    
    // Output results
    cout << oss.str();
    cout << string(58, '-') << "\n";
    cout << "Found " << found << " people using " << target << "\n";
    
    // Print footer with timing
    Resident flat[MAX_SIZE];
    ca.toFlat(flat);
    printArrayFooter(us, flat, ca.count);
}

inline void linearSearchByDistance(const CircularArray& ca, double threshold = 15.0) {
    cout << "\n============================================================\n";
    cout << "  LINEAR SEARCH (Distance > " << threshold << " km)\n";
    cout << "  Time complexity: O(n)\n";
    cout << "============================================================\n";
    cout << left << setw(10) << "ID" << setw(6) << "Age" << setw(14) << "Mode"
         << setw(12) << "Distance" << setw(16) << "Emission(kg CO2)" << "\n";
    cout << string(58, '-') << "\n";
    
    // Start timing ONLY the traversal
    auto start = chrono::high_resolution_clock::now();
    
    int found = 0;
    ostringstream oss;
    oss << fixed << setprecision(2);
    
    for (int i = 0; i < ca.count; i++) {
        const Resident& r = ca.at(i);
        if (r.distance > threshold) {
            oss << left << setw(10) << r.id
                << setw(6) << r.age
                << setw(14) << r.mode
                << setw(12) << r.distance
                << setw(16) << calcEmission(r) << "\n";
            found++;
        }
    }
    
    auto end = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(end - start).count();
    
    // Output results
    cout << oss.str();
    cout << string(58, '-') << "\n";
    cout << "Found " << found << " people with commute > " << threshold << "km\n";
    
    // Print footer with timing
    Resident flat[MAX_SIZE];
    ca.toFlat(flat);
    printArrayFooter(us, flat, ca.count);
}

// ============================================================
// INSIGHTS & RECOMMENDATIONS (CircularArray version)
// ============================================================
inline void insightsAndRecommendations(const CircularArray& caA,
                                        const CircularArray& caB,
                                        const CircularArray& caC) {
    auto t1 = chrono::high_resolution_clock::now();

    const CircularArray* cas[3] = {&caA, &caB, &caC};
    string cityNames[3] = {
        "City A (Metropolitan)",
        "City B (University Town)",
        "City C (Suburban/Rural)"
    };

    double cityTotal[3]              = {0};
    double groupEmission[3][5]       = {{0}};
    int    groupCount[3][5]          = {{0}};
    int    modeCount[3][TOTAL_MODES] = {{0}};
    int    modeTotalByGroup[5][TOTAL_MODES] = {{0}};
    int    carCount[3]               = {0};
    int    bicycleCount[3]           = {0};

    // ── Algorithm 1: Linear Search O(n) ──────────────────────────
    for (int c = 0; c < 3; c++) {
        for (int i = 0; i < cas[c]->count; i++) {
            const Resident& r = cas[c]->at(i);
            double e = calcEmission(r);
            cityTotal[c] += e;
            int gIdx = getAgeGroupIndex(r.age);
            if (gIdx != -1) { groupEmission[c][gIdx] += e; groupCount[c][gIdx]++; }
            int mIdx = getModeIndex(r.mode);
            if (mIdx != -1) {
                modeCount[c][mIdx]++;
                if (gIdx != -1) modeTotalByGroup[gIdx][mIdx]++;
            }
            if (r.mode == "Car")     carCount[c]++;
            if (r.mode == "Bicycle") bicycleCount[c]++;
        }
    }

    // ── Algorithm 2: Linear Search O(k) — preferred mode per group
    string groupPreferredMode[5] = {"-"};
    for (int g = 0; g < 5; g++) {
        int maxMode = 0;
        for (int m = 1; m < TOTAL_MODES; m++)
            if (modeTotalByGroup[g][m] > modeTotalByGroup[g][maxMode]) maxMode = m;
        if (modeTotalByGroup[g][maxMode] > 0) groupPreferredMode[g] = MODES[maxMode];
    }

    double totalGroupEmission[5] = {0};
    int    totalGroupCount[5]    = {0};
    for (int g = 0; g < 5; g++)
        for (int c = 0; c < 3; c++) {
            totalGroupEmission[g] += groupEmission[c][g];
            totalGroupCount[g]    += groupCount[c][g];
        }

    // ── Algorithm 3: Merge Sort O(k log k), k=5 ──────────────────
    int sortedIdx[5] = {0, 1, 2, 3, 4};
    for (int width = 1; width < 5; width *= 2) {
        for (int lo = 0; lo < 5; lo += 2 * width) {
            int mid = lo + width; if (mid > 5) mid = 5;
            int hi  = lo + 2 * width; if (hi > 5) hi = 5;
            int tempBuf[5]; int i = lo, j = mid, k = lo;
            while (i < mid && j < hi) {
                if (totalGroupEmission[sortedIdx[i]] >= totalGroupEmission[sortedIdx[j]])
                    tempBuf[k++] = sortedIdx[i++];
                else
                    tempBuf[k++] = sortedIdx[j++];
            }
            while (i < mid) tempBuf[k++] = sortedIdx[i++];
            while (j < hi)  tempBuf[k++] = sortedIdx[j++];
            for (int x = lo; x < hi; x++) sortedIdx[x] = tempBuf[x];
        }
    }

    int    highestGroup[3]    = {0};
    double highestEmission[3] = {0};
    string preferredMode[3]   = {"-"};
    for (int c = 0; c < 3; c++) {
        for (int g = 0; g < 5; g++)
            if (groupEmission[c][g] > highestEmission[c]) {
                highestEmission[c] = groupEmission[c][g]; highestGroup[c] = g;
            }
        int maxMode = 0;
        for (int m = 1; m < TOTAL_MODES; m++)
            if (modeCount[c][m] > modeCount[c][maxMode]) maxMode = m;
        if (modeCount[c][maxMode] > 0) preferredMode[c] = MODES[maxMode];
    }

    cout << "\n============================================================\n";
    cout << "  Insights & Recommendations [Circular Array]\n";
    cout << "  Algorithms: Linear Search O(n) + Merge Sort O(k log k)\n";
    cout << "============================================================\n";
    cout << fixed << setprecision(2);
    cout << left << setw(26) << "City" << setw(22) << "Total Emission"
         << setw(36) << "Highest Emitting Group" << setw(16) << "Preferred Mode"
         << setw(10) << "Car" << setw(10) << "Bicycle" << "\n";
    cout << string(120, '-') << "\n";
    for (int c = 0; c < 3; c++) {
        cout << left << setw(26) << cityNames[c] << setw(22) << cityTotal[c]
             << setw(36) << getAgeGroupCategory(highestGroup[c])
             << setw(16) << preferredMode[c]
             << setw(10) << carCount[c] << setw(10) << bicycleCount[c] << "\n";
    }

    cout << "\n--- Age Group Emission Ranking (Merge Sort, High to Low) ---\n";
    cout << "    Note: Merge Sort chosen here to demonstrate structure-specific\n";
    cout << "    implementation on array data; not for performance comparison.\n";
    cout << left << setw(8) << "Rank" << setw(10) << "Age" << setw(36) << "Category"
         << setw(20) << "Total Emission" << setw(12) << "Residents"
         << setw(20) << "Avg Emission" << setw(18) << "Preferred Mode" << "\n";
    cout << string(124, '-') << "\n";
    for (int i = 0; i < 5; i++) {
        int g = sortedIdx[i];
        if (totalGroupCount[g] == 0) continue;
        double avg = totalGroupEmission[g] / totalGroupCount[g];
        cout << left << setw(8) << (i+1) << setw(10) << getAgeGroupLabel(g)
             << setw(36) << getAgeGroupCategory(g) << setw(20) << totalGroupEmission[g]
             << setw(12) << totalGroupCount[g] << setw(20) << avg
             << setw(18) << groupPreferredMode[g] << "\n";
    }

    cout << "\n--- Policy Recommendations ---\n";
    cout << string(60, '-') << "\n";
    double maxEmission = cityTotal[0], minEmission = cityTotal[0];
    for (int c = 1; c < 3; c++) {
        if (cityTotal[c] > maxEmission) maxEmission = cityTotal[c];
        if (cityTotal[c] < minEmission) minEmission = cityTotal[c];
    }
    for (int c = 0; c < 3; c++) {
        cout << "\n" << cityNames[c] << ":\n";
        if (carCount[c] > 0 && bicycleCount[c] == 0)
            cout << "  - No bicycle users detected. Invest in cycling infrastructure\n"
                 << "    and incentives to reduce car dependency.\n";
        else if (carCount[c] > bicycleCount[c] * 2)
            cout << "  - Car usage is significantly higher than bicycle usage.\n"
                 << "    Recommend promoting cycling lanes and bike-sharing programs.\n";
        else if (bicycleCount[c] >= carCount[c])
            cout << "  - Good bicycle adoption. Maintain and expand cycling infrastructure.\n";

        int g = highestGroup[c];
        if (g == 2 || g == 3)
            cout << "  - Working Adults are the highest emitting group.\n"
                 << "    Recommend carpool subsidies and public transport passes.\n";
        else if (g == 1)
            cout << "  - University Students are the highest emitting group.\n"
                 << "    Recommend student bus passes and campus cycling programs.\n";
        else if (g == 0)
            cout << "  - Children & Teenagers are the highest emitting group.\n"
                 << "    Recommend expanding school bus routes.\n";
        else if (g == 4)
            cout << "  - Senior Citizens are the highest emitting group.\n"
                 << "    Recommend subsidised public transport for seniors.\n";

        if (cityTotal[c] == maxEmission)
            cout << "  - High total emissions (" << cityTotal[c]
                 << " kg CO2). Urgent policy action needed.\n";
        else if (cityTotal[c] == minEmission)
            cout << "  - Low emissions (" << cityTotal[c]
                 << " kg CO2). Good progress, maintain current policies.\n";
        else
            cout << "  - Moderate emissions (" << cityTotal[c]
                 << " kg CO2). Continue monitoring and promoting green transport.\n";
    }
    cout << string(60, '-') << "\n";

    auto t2 = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();

    // Print footer using circular array memory info
    size_t totalMem = (size_t)(caA.count + caB.count + caC.count) * sizeof(Resident);
    cout << "\n------------------------------------------------------------\n";
    cout << "  Timeline : " << us << " microseconds\n";
    cout << "  Records  : " << (caA.count + caB.count + caC.count) << "\n";
    cout << "  Memory   : " << totalMem << " bytes ("
         << fixed << setprecision(1) << (totalMem / 1024.0) << " KB)\n";
    cout << "  Structure: Circular Array (head/tail wrap-around)\n";
    cout << "------------------------------------------------------------\n";
}

// ============================================================
// MAIN ARRAY MENU (uses CircularArray throughout)
// ============================================================

inline void runArrayMenu(CircularArray& caA, CircularArray& caB, CircularArray& caC) {
    int choice;
    do {
        cout << "\n========================================\n";
        cout << "   Array Program [Circular Array]\n";
        cout << "========================================\n";
        cout << "  1. Display Dataset\n";
        cout << "  2. Sort Dataset (Insertion / Merge Sort)\n";
        cout << "  3. Emission Analysis\n";
        cout << "  4. Search Dataset\n";
        cout << "  0. Back to Main Menu\n";
        cout << "Choice: ";
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear(); cin.ignore(1000, '\n'); choice = -1; continue;
        }

        // ---- 1. Display ----
        if (choice == 1) {
            int cityChoice;
            cout << "\nSelect City:\n  1. City A\n  2. City B\n  3. City C\n  4. All Cities\n  0. Back\nChoice: ";
            if (!(cin >> cityChoice)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
            if (cityChoice == 0) continue;
            if (cityChoice < 1 || cityChoice > 4) { cout << "Invalid choice.\n"; continue; }
            auto t1 = chrono::high_resolution_clock::now();
            if (cityChoice == 1 || cityChoice == 4) displayArray(caA, "City A [Circular Array]");
            if (cityChoice == 2 || cityChoice == 4) displayArray(caB, "City B [Circular Array]");
            if (cityChoice == 3 || cityChoice == 4) displayArray(caC, "City C [Circular Array]");
            auto t2 = chrono::high_resolution_clock::now();
            long long us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            // Use array footer with flat sizes
            if (cityChoice == 4) {
                Resident fA[MAX_SIZE], fB[MAX_SIZE], fC[MAX_SIZE];
                caA.toFlat(fA); caB.toFlat(fB); caC.toFlat(fC);
                printArrayFooter(us, fA, caA.count, fB, caB.count, fC, caC.count);
            } else {
                Resident flat[MAX_SIZE];
                CircularArray* sel = (cityChoice == 1) ? &caA : (cityChoice == 2) ? &caB : &caC;
                sel->toFlat(flat);
                printArrayFooter(us, flat, sel->count);
            }
            cin.ignore(); cout << "\nPress Enter to continue..."; cin.get();

        // ---- 2. Sort ----
        } else if (choice == 2) {
            int sortChoice;
            cout << "\nSort Algorithm:\n  1. Insertion Sort (O(n^2))\n  2. Merge Sort (O(n log n))\n  0. Back\nChoice: ";
            if (!(cin >> sortChoice)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
            if (sortChoice == 0) continue;
            if (sortChoice < 1 || sortChoice > 2) { cout << "Invalid choice.\n"; continue; }

            int criteriaChoice;
            cout << "\nSort by:\n  1. Age\n  2. Daily Distance\n  3. Carbon Emission\n  0. Back\nChoice: ";
            if (!(cin >> criteriaChoice)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
            if (criteriaChoice == 0) continue;
            string criteria;
            if      (criteriaChoice == 1) criteria = "age";
            else if (criteriaChoice == 2) criteria = "distance";
            else if (criteriaChoice == 3) criteria = "emission";
            else { cout << "Invalid choice.\n"; continue; }

            int cityChoice;
            cout << "\nSelect City:\n  1. City A\n  2. City B\n  3. City C\n  4. All Cities\n  0. Back\nChoice: ";
            if (!(cin >> cityChoice)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
            if (cityChoice == 0) continue;
            if (cityChoice < 1 || cityChoice > 4) { cout << "Invalid choice.\n"; continue; }

            string algoName = (sortChoice == 1) ? "Insertion Sort" : "Merge Sort";
            string algoKey  = (sortChoice == 1) ? "insertion"      : "merge";

            long long totalUs = 0;
            auto doSort = [&](CircularArray& ca, const string& name) {
                auto start = chrono::high_resolution_clock::now();
                sortCircular(ca, algoKey, criteria);
                auto end = chrono::high_resolution_clock::now();
                long long us = chrono::duration_cast<chrono::microseconds>(end - start).count();
                totalUs += us;
                cout << "\n[" << algoName << "] " << name << " sorted by " << criteria << "\n";
                displayArray(ca, name + " (sorted by " + criteria + ")");
            };

            if (cityChoice == 1 || cityChoice == 4) doSort(caA, "City A [Circular Array]");
            if (cityChoice == 2 || cityChoice == 4) doSort(caB, "City B [Circular Array]");
            if (cityChoice == 3 || cityChoice == 4) doSort(caC, "City C [Circular Array]");

            Resident fA[MAX_SIZE], fB[MAX_SIZE], fC[MAX_SIZE];
            caA.toFlat(fA); caB.toFlat(fB); caC.toFlat(fC);
            if (cityChoice == 4)      printArrayFooter(totalUs, fA, caA.count, fB, caB.count, fC, caC.count);
            else if (cityChoice == 2) printArrayFooter(totalUs, fB, caB.count);
            else if (cityChoice == 3) printArrayFooter(totalUs, fC, caC.count);
            else                      printArrayFooter(totalUs, fA, caA.count);
            cin.ignore(); cout << "\nPress Enter to continue..."; cin.get();

        // ---- 3. Emission Analysis ----
        } else if (choice == 3) {
            int analysisChoice;
            cout << "\nAnalysis Type:\n  1. Overall Emission\n  2. Emission by Transport Mode\n"
                 << "  3. Preferred Transport by Age Group\n  4. Emission by Age Group (Detailed)\n"
                 << "  5. Cross-City Comparison\n  0. Back\nChoice: ";
            if (!(cin >> analysisChoice)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
            if (analysisChoice == 0) continue;
            if (analysisChoice < 1 || analysisChoice > 5) { cout << "Invalid choice.\n"; continue; }

            if (analysisChoice == 5) {
                auto t1 = chrono::high_resolution_clock::now();
                crossCityComparison(caA, caB, caC);
                auto t2 = chrono::high_resolution_clock::now();
                long long us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                Resident fA[MAX_SIZE]; caA.toFlat(fA);
                printArrayFooter(us, fA, caA.count);
                cin.ignore(); cout << "\nPress Enter to continue..."; cin.get();
                continue;
            }

            int cityChoice;
            cout << "\nSelect City:\n  1. City A\n  2. City B\n  3. City C\n  4. All Cities\n  0. Back\nChoice: ";
            if (!(cin >> cityChoice)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
            if (cityChoice == 0) continue;
            if (cityChoice < 1 || cityChoice > 4) { cout << "Invalid choice.\n"; continue; }

            auto runAnalysis = [&](const CircularArray& ca, const string& name) {
                switch (analysisChoice) {
                    case 1: emissionAnalysis(ca, name);              break;
                    case 2: emissionByMode(ca, name);                break;
                    case 3: preferredTransportByAgeGroup(ca, name);  break;
                    case 4: ageGroupAnalysis(ca, name);              break;
                    default: cout << "Invalid choice.\n";
                }
            };

            auto t1 = chrono::high_resolution_clock::now();
            if (cityChoice == 1 || cityChoice == 4) runAnalysis(caA, "City A [Circular Array]");
            if (cityChoice == 2 || cityChoice == 4) runAnalysis(caB, "City B [Circular Array]");
            if (cityChoice == 3 || cityChoice == 4) runAnalysis(caC, "City C [Circular Array]");
            auto t2 = chrono::high_resolution_clock::now();
            long long us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            Resident fA[MAX_SIZE], fB[MAX_SIZE], fC[MAX_SIZE];
            caA.toFlat(fA); caB.toFlat(fB); caC.toFlat(fC);
            if (cityChoice == 4)      printArrayFooter(us, fA, caA.count, fB, caB.count, fC, caC.count);
            else if (cityChoice == 2) printArrayFooter(us, fB, caB.count);
            else if (cityChoice == 3) printArrayFooter(us, fC, caC.count);
            else                      printArrayFooter(us, fA, caA.count);
            cin.ignore(); cout << "\nPress Enter to continue..."; cin.get();

        // ---- 4. Search ----
        } else if (choice == 4) {
            int searchType, searchMethod = 1;
            cout << "\n--- SEARCH MENU ---\n  1. Search by age range\n  2. Search by transport mode\n"
                 << "  3. Search by distance (>15km)\n  0. Back\nChoice: ";
            if (!(cin >> searchType)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
            if (searchType == 0) continue;
            if (searchType < 1 || searchType > 3) { cout << "Invalid choice.\n"; continue; }

            if (searchType == 1) {
                cout << "\nSearch method:\n  1. Linear search (O(n))\n  2. Binary search (O(log n))\n  0. Back\nChoice: ";
                if (!(cin >> searchMethod)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
                if (searchMethod == 0) continue;
                if (searchMethod < 1 || searchMethod > 2) { cout << "Invalid choice.\n"; continue; }
            }

            int cityChoice;
            cout << "\nSelect City:\n  1. City A\n  2. City B\n  3. City C\n  0. Back\nChoice: ";
            if (!(cin >> cityChoice)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
            if (cityChoice == 0) continue;

            CircularArray* sel = nullptr; string cityName;
            switch (cityChoice) {
                case 1: sel = &caA; cityName = "City A"; break;
                case 2: sel = &caB; cityName = "City B"; break;
                case 3: sel = &caC; cityName = "City C"; break;
                default: cout << "Invalid choice.\n"; continue;
            }

            cout << "\n--- Searching in " << cityName << " ---\n";

            if (searchType == 1) {
                if (searchMethod == 2) {
                    int targetAge;
                    cout << "Enter age to find: ";
                    if (!(cin >> targetAge)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
                    if (targetAge < 0 || targetAge > 100) { cout << "Age must be between 0 and 100.\n"; continue; }
                    binarySearchByAge(*sel, targetAge);
                } else {
                    int minAge, maxAge;
                    cout << "Enter minimum age: ";
                    if (!(cin >> minAge)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
                    cout << "Enter maximum age: ";
                    if (!(cin >> maxAge)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
                    if (minAge < 0 || maxAge < 0 || minAge > 100 || maxAge > 100) { cout << "Age must be between 0 and 100.\n"; continue; }
                    if (minAge > maxAge) { cout << "Minimum age cannot be greater than maximum age.\n"; continue; }
                    linearSearchByAge(*sel, minAge, maxAge);
                }
            } else if (searchType == 2) {
                string targetMode;
                cout << "Enter transport mode: ";
                cin.ignore(1000, '\n'); getline(cin, targetMode);
                if (targetMode.empty()) { cout << "Transport mode cannot be empty.\n"; continue; }
                linearSearchByMode(*sel, targetMode);
            } else if (searchType == 3) {
                linearSearchByDistance(*sel);
            }

            cin.ignore(); cout << "\nPress Enter to continue..."; cin.get();

        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

#endif
