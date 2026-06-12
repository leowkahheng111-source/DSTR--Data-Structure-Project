#ifndef COMPARISON_HPP
#define COMPARISON_HPP

#include <iostream>
#include <iomanip>
#include <chrono>
#include <string>
#include "data.hpp"
#include "linkedList.hpp"
#include "arrayImpl.hpp"
#include "memoryUtils.hpp"
using namespace std;


// ============================================================
// Safe copy helper — logs warning if allocation fails
// ============================================================
inline Resident* safeCopy(Resident* src, const string& label) {
    Resident* copy = copyWholeList(src);
    if (!copy && src) {
        cerr << "Warning: memory allocation failed copying " << label << "\n";
    }
    return copy;
}

// ============================================================
// SECTION 1: Sort Performance Comparison (used by runComparison)
// ============================================================

inline void compareSortSection(
    Resident* llA, Resident* llB, Resident* llC,
    const CircularArray& caA,
    const CircularArray& caB,
    const CircularArray& caC)
{
    auto t1 = chrono::high_resolution_clock::now();

    cout << "\n============================================================\n";
    cout << "  1. SORT PERFORMANCE COMPARISON\n";
    cout << "============================================================\n";

    cout << left
         << setw(18) << "Algorithm"
         << setw(14) << "Structure"
         << setw(14) << "City A (us)"
         << setw(14) << "City B (us)"
         << setw(14) << "City C (us)"
         << setw(12) << "Complexity" << "\n";
    cout << string(86, '-') << "\n";

    string criteria = "age";

    long long llInsA, llInsB, llInsC;
    {
        Resident* c1 = safeCopy(llA, "llA");
        auto s = chrono::high_resolution_clock::now();
        c1 = insertionSort(c1, criteria);
        llInsA = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c1) { Resident* t = c1; c1 = c1->next; delete t; }

        Resident* c2 = safeCopy(llB, "llB");
        s = chrono::high_resolution_clock::now();
        c2 = insertionSort(c2, criteria);
        llInsB = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c2) { Resident* t = c2; c2 = c2->next; delete t; }

        Resident* c3 = safeCopy(llC, "llC");
        s = chrono::high_resolution_clock::now();
        c3 = insertionSort(c3, criteria);
        llInsC = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c3) { Resident* t = c3; c3 = c3->next; delete t; }
    }
    cout << setw(18) << "Insertion Sort"
         << setw(14) << "Linked List"
         << setw(14) << llInsA
         << setw(14) << llInsB
         << setw(14) << llInsC
         << setw(12) << "O(n^2)" << "\n";

    long long llMrgA, llMrgB, llMrgC;
    {
        Resident* c1 = safeCopy(llA, "llA");
        auto s = chrono::high_resolution_clock::now();
        c1 = mergeSort(c1, criteria);
        llMrgA = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c1) { Resident* t = c1; c1 = c1->next; delete t; }

        Resident* c2 = safeCopy(llB, "llB");
        s = chrono::high_resolution_clock::now();
        c2 = mergeSort(c2, criteria);
        llMrgB = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c2) { Resident* t = c2; c2 = c2->next; delete t; }

        Resident* c3 = safeCopy(llC, "llC");
        s = chrono::high_resolution_clock::now();
        c3 = mergeSort(c3, criteria);
        llMrgC = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c3) { Resident* t = c3; c3 = c3->next; delete t; }
    }
    cout << setw(18) << "Merge Sort"
         << setw(14) << "Linked List"
         << setw(14) << llMrgA
         << setw(14) << llMrgB
         << setw(14) << llMrgC
         << setw(12) << "O(n log n)" << "\n";

    cout << string(86, '-') << "\n";

    long long arrInsA, arrInsB, arrInsC;
    long long arrMrgA, arrMrgB, arrMrgC;
    {
        Resident copyA[MAX_SIZE], copyB[MAX_SIZE], copyC[MAX_SIZE];
        caA.toFlat(copyA); caB.toFlat(copyB); caC.toFlat(copyC);
        auto s = chrono::high_resolution_clock::now();
        insertionSort(copyA, caA.count, criteria);
        arrInsA = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();

        caB.toFlat(copyB);
        s = chrono::high_resolution_clock::now();
        insertionSort(copyB, caB.count, criteria);
        arrInsB = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();

        caC.toFlat(copyC);
        s = chrono::high_resolution_clock::now();
        insertionSort(copyC, caC.count, criteria);
        arrInsC = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
    }
    cout << setw(18) << "Insertion Sort"
         << setw(14) << "Circ. Array"
         << setw(14) << arrInsA
         << setw(14) << arrInsB
         << setw(14) << arrInsC
         << setw(12) << "O(n^2)" << "\n";

    {
        Resident copyA[MAX_SIZE], copyB[MAX_SIZE], copyC[MAX_SIZE];
        caA.toFlat(copyA); caB.toFlat(copyB); caC.toFlat(copyC);
        auto s = chrono::high_resolution_clock::now();
        mergeSort(copyA, caA.count, criteria);
        arrMrgA = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();

        caB.toFlat(copyB);
        s = chrono::high_resolution_clock::now();
        mergeSort(copyB, caB.count, criteria);
        arrMrgB = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();

        caC.toFlat(copyC);
        s = chrono::high_resolution_clock::now();
        mergeSort(copyC, caC.count, criteria);
        arrMrgC = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
    }
    cout << setw(18) << "Merge Sort"
         << setw(14) << "Circ. Array"
         << setw(14) << arrMrgA
         << setw(14) << arrMrgB
         << setw(14) << arrMrgC
         << setw(12) << "O(n log n)" << "\n";

    auto t2 = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    printLinkedFooter(us, llA, llB, llC);
}


// ============================================================
// SECTION 2: Search Performance Comparison (used by runComparison)
// ============================================================

inline void compareSearchSection(
    Resident* llA, Resident* llB, Resident* llC,
    const CircularArray& caA,
    const CircularArray& caB,
    const CircularArray& caC)
{
    auto t1 = chrono::high_resolution_clock::now();

    int targets[3] = {30, 20, 35};
    Resident* lls[3]  = {llA, llB, llC};

    cout << "\n============================================================\n";
    cout << "  2. SEARCH PERFORMANCE COMPARISON\n";
    cout << "============================================================\n";
    cout << left
         << setw(28) << "Algorithm"
         << setw(14) << "Structure"
         << setw(14) << "City A (us)"
         << setw(14) << "City B (us)"
         << setw(14) << "City C (us)"
         << setw(12) << "Complexity" << "\n";
    cout << string(96, '-') << "\n";

    long long llLin[3];
    for (int i = 0; i < 3; i++) {
        auto start = chrono::high_resolution_clock::now();
        Resident* curr = lls[i];
        while (curr) { if (curr->age == targets[i]) {} curr = curr->next; }
        llLin[i] = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - start).count();
    }
    cout << setw(28) << "Linear Search"
         << setw(14) << "Linked List"
         << setw(14) << llLin[0]
         << setw(14) << llLin[1]
         << setw(14) << llLin[2]
         << setw(12) << "O(n)" << "\n";

    long long arrLin[3];
    const CircularArray* cas[3] = {&caA, &caB, &caC};
    for (int i = 0; i < 3; i++) {
        auto start = chrono::high_resolution_clock::now();
        for (int j = 0; j < cas[i]->count; j++) if (cas[i]->at(j).age == targets[i]) {}
        arrLin[i] = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - start).count();
    }
    cout << setw(28) << "Linear Search"
         << setw(14) << "Circ. Array"
         << setw(14) << arrLin[0]
         << setw(14) << arrLin[1]
         << setw(14) << arrLin[2]
         << setw(12) << "O(n)" << "\n";

    long long arrBinTotal[3];
    for (int i = 0; i < 3; i++) {
        Resident sortedCopy[MAX_SIZE];
        cas[i]->toFlat(sortedCopy);
        auto sortStart = chrono::high_resolution_clock::now();
        mergeSort(sortedCopy, cas[i]->count, "age");
        auto sortEnd = chrono::high_resolution_clock::now();
        auto searchStart = chrono::high_resolution_clock::now();
        int lo = 0, hi = cas[i]->count - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (sortedCopy[mid].age == targets[i]) break;
            else if (sortedCopy[mid].age < targets[i]) lo = mid + 1;
            else hi = mid - 1;
        }
        auto searchEnd = chrono::high_resolution_clock::now();
        arrBinTotal[i] = chrono::duration_cast<chrono::microseconds>(
            (sortEnd - sortStart) + (searchEnd - searchStart)).count();
    }
    cout << setw(28) << "Sort + Binary Search"
         << setw(14) << "Circ. Array"
         << setw(14) << arrBinTotal[0]
         << setw(14) << arrBinTotal[1]
         << setw(14) << arrBinTotal[2]
         << setw(12) << "O(n log n)+O(log n)" << "\n";
    cout << setw(28) << "  (sort: O(n log n),"
         << setw(14) << ""
         << setw(14) << ""
         << setw(14) << ""
         << setw(14) << ""
         << setw(12) << "" << "\n";
    cout << setw(28) << "   search: O(log n))"
         << setw(14) << ""
         << setw(14) << ""
         << setw(14) << ""
         << setw(14) << ""
         << setw(12) << "" << "\n";

    auto t2 = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    printLinkedFooter(us, llA, llB, llC);
}


// ============================================================
// SECTION 3: Memory Usage Comparison (used by runComparison)
// ============================================================

inline void compareMemorySection(
    Resident* llA, Resident* llB, Resident* llC,
    const CircularArray& caA,
    const CircularArray& caB,
    const CircularArray& caC)
{
    auto t1 = chrono::high_resolution_clock::now();

    Resident* lls[3]  = {llA, llB, llC};
    const CircularArray* cas2[3] = {&caA, &caB, &caC};
    int sizes[3]      = {(int)caA.count, (int)caB.count, (int)caC.count};
    string names[3]   = {"City A", "City B", "City C"};

    cout << "\n============================================================\n";
    cout << "  3. MEMORY USAGE COMPARISON\n";
    cout << "============================================================\n";
    cout << "sizeof(Resident) = " << sizeof(Resident) << " bytes\n";
    cout << "sizeof(next ptr) = " << sizeof(Resident*) << " bytes\n\n";
    cout << left
         << setw(10) << "City"
         << setw(10) << "Records"
         << setw(22) << "Linked List (bytes)"
         << setw(22) << "Array (bytes)"
         << setw(24) << "LL Extra (next ptrs)" << "\n";
    cout << string(88, '-') << "\n";

    for (int i = 0; i < 3; i++) {
        size_t llMem  = totalLinkedMemory(lls[i]);
        Resident flat[MAX_SIZE]; cas2[i]->toFlat(flat);
        size_t arrMem = totalArrayMemory(flat, sizes[i]);
        // The next pointer is a field inside Resident, so sizeof(Resident) already
        // includes it. The true extra cost vs a plain array is exactly one pointer
        // per node — the array wastes that field but never follows it.
        size_t ptrOverhead = (size_t)sizes[i] * sizeof(Resident*);
        cout << setw(10) << names[i]
             << setw(10) << sizes[i]
             << setw(22) << llMem
             << setw(22) << arrMem
             << setw(24) << ptrOverhead << "\n";
    }
    cout << "\nObservation:\n";
    cout << "- Both structures use the same Resident struct, so the 'next'\n";
    cout << "  pointer field (" << sizeof(Resident*) << " bytes) exists in both and occupies real memory.\n";
    cout << "- In the linked list, 'next' is actively used for node traversal\n";
    cout << "  and is essential to the structure's operation.\n";
    cout << "- In the array, 'next' is set to null and never used for traversal,\n";
    cout << "  but it still consumes the same " << sizeof(Resident*) << " bytes per element — it is\n";
    cout << "  unnecessary memory overhead caused by the shared struct design.\n";
    cout << "- Net pointer overhead (both structures) = records x " << sizeof(Resident*)
         << " bytes.\n";
    cout << "- Arrays benefit from contiguous memory layout and better cache efficiency.\n";

    auto t2 = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    printLinkedFooter(us, llA, llB, llC);
}


// ============================================================
// SECTION 4: Summary Table (used by runComparison)
// ============================================================

inline void compareSummarySection()
{
    cout << "\n============================================================\n";
    cout << "  4. WHEN TO USE WHICH?\n";
    cout << "============================================================\n";
    cout << "Time Complexity Insight:\n";
    cout << "- Linked lists benefit from merge sort (pointer splitting).\n";
    cout << "- Arrays allow binary search due to direct indexing.\n";
    cout << "- Arrays are more cache-friendly.\n\n";
    cout << left
         << setw(22) << "Feature"
         << setw(35) << "Linked List"
         << setw(35) << "Array" << "\n";
    cout << string(78, '-') << "\n";
    cout << setw(22) << "Sort (best)"
         << setw(35) << "Merge Sort O(n log n)"
         << setw(35) << "Merge Sort O(n log n)" << "\n";
    cout << setw(22) << "Search"
         << setw(35) << "Linear O(n); no random access"
         << setw(35) << "Binary O(log n)" << "\n";
    cout << setw(22) << "Memory"
         << setw(35) << "Same bytes (ptr used)"
         << setw(35) << "Same bytes (ptr unused)" << "\n";
    cout << setw(22) << "Insert at head"
         << setw(35) << "O(1)"
         << setw(35) << "O(n)" << "\n";
    cout << setw(22) << "Random access"
         << setw(35) << "O(n)"
         << setw(35) << "O(1)" << "\n";
    cout << "\nMemory note:\n";
    cout << "- Both structures use the same Resident struct, so the 'next'\n";
    cout << "  pointer physically occupies the same bytes in both.\n";
    cout << "- Linked list logically requires it (traversal); array stores\n";
    cout << "  it unnecessarily (always null) due to the shared struct design.\n";
    cout << "- Arrays still benefit from contiguous layout and better cache use.\n";
}


// ============================================================
// Sort Performance Analysis - Main Menu Option 5
// Covers: Algorithm, Execution Time, Memory, Access Efficiency,
//         Swap Operations, Final Conclusion
// ============================================================

inline void runSortPerformance(
    Resident* llA, Resident* llB, Resident* llC,
    const CircularArray& caA,
    const CircularArray& caB,
    const CircularArray& caC)
{
    auto overallStart = chrono::high_resolution_clock::now();

    cout << "\n============================================================\n";
    cout << "   SORT PERFORMANCE ANALYSIS\n";
    cout << "   Linked List vs Array | Insertion Sort vs Merge Sort\n";
    cout << "============================================================\n";

    string criteria = "age";

    // ── Collect all timings up front ─────────────────────────────
    long long llInsA, llInsB, llInsC;
    long long llMrgA, llMrgB, llMrgC;
    long long arrInsA, arrInsB, arrInsC;
    long long arrMrgA, arrMrgB, arrMrgC;

    // Linked List – Insertion Sort
    {
        Resident* c = safeCopy(llA, "llA");
        auto s = chrono::high_resolution_clock::now();
        c = insertionSort(c, criteria);
        llInsA = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c) { Resident* t = c; c = c->next; delete t; }

        c = safeCopy(llB, "llB");
        s = chrono::high_resolution_clock::now();
        c = insertionSort(c, criteria);
        llInsB = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c) { Resident* t = c; c = c->next; delete t; }

        c = safeCopy(llC, "llC");
        s = chrono::high_resolution_clock::now();
        c = insertionSort(c, criteria);
        llInsC = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c) { Resident* t = c; c = c->next; delete t; }
    }

    // Linked List – Merge Sort
    {
        Resident* c = safeCopy(llA, "llA");
        auto s = chrono::high_resolution_clock::now();
        c = mergeSort(c, criteria);
        llMrgA = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c) { Resident* t = c; c = c->next; delete t; }

        c = safeCopy(llB, "llB");
        s = chrono::high_resolution_clock::now();
        c = mergeSort(c, criteria);
        llMrgB = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c) { Resident* t = c; c = c->next; delete t; }

        c = safeCopy(llC, "llC");
        s = chrono::high_resolution_clock::now();
        c = mergeSort(c, criteria);
        llMrgC = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
        while (c) { Resident* t = c; c = c->next; delete t; }
    }

    // Circular Array – Insertion Sort
    {
        Resident cp[MAX_SIZE];
        caA.toFlat(cp);
        auto s = chrono::high_resolution_clock::now();
        insertionSort(cp, caA.count, criteria);
        arrInsA = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();

        caB.toFlat(cp);
        s = chrono::high_resolution_clock::now();
        insertionSort(cp, caB.count, criteria);
        arrInsB = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();

        caC.toFlat(cp);
        s = chrono::high_resolution_clock::now();
        insertionSort(cp, caC.count, criteria);
        arrInsC = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
    }

    // Circular Array – Merge Sort
    {
        Resident cp[MAX_SIZE];
        caA.toFlat(cp);
        auto s = chrono::high_resolution_clock::now();
        mergeSort(cp, caA.count, criteria);
        arrMrgA = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();

        caB.toFlat(cp);
        s = chrono::high_resolution_clock::now();
        mergeSort(cp, caB.count, criteria);
        arrMrgB = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();

        caC.toFlat(cp);
        s = chrono::high_resolution_clock::now();
        mergeSort(cp, caC.count, criteria);
        arrMrgC = chrono::duration_cast<chrono::microseconds>(chrono::high_resolution_clock::now() - s).count();
    }

    long long llInsAvg  = (llInsA  + llInsB  + llInsC)  / 3;
    long long llMrgAvg  = (llMrgA  + llMrgB  + llMrgC)  / 3;
    long long arrInsAvg = (arrInsA + arrInsB + arrInsC) / 3;
    long long arrMrgAvg = (arrMrgA + arrMrgB + arrMrgC) / 3;

    size_t llMemA  = totalLinkedMemory(llA);
    size_t llMemB  = totalLinkedMemory(llB);
    size_t llMemC  = totalLinkedMemory(llC);
    Resident flatA[MAX_SIZE], flatB[MAX_SIZE], flatC[MAX_SIZE];
    caA.toFlat(flatA); caB.toFlat(flatB); caC.toFlat(flatC);
    size_t arrMemA = totalArrayMemory(flatA, caA.count);
    size_t arrMemB = totalArrayMemory(flatB, caB.count);
    size_t arrMemC = totalArrayMemory(flatC, caC.count);

    // ── SECTION 1: Algorithm Used ────────────────────────────────
    cout << "\n============================================================\n";
    cout << "  1. ALGORITHM USED (same for both structures)\n";
    cout << "============================================================\n";
    cout << left << setw(22) << "Property"
         << setw(26) << "Insertion Sort"
         << setw(26) << "Merge Sort" << "\n";
    cout << string(74, '-') << "\n";
    cout << setw(22) << "Strategy"
         << setw(26) << "Incremental insertion"
         << setw(26) << "Divide and conquer" << "\n";
    cout << setw(22) << "Time complexity"
         << setw(26) << "O(n^2)"
         << setw(26) << "O(n log n)" << "\n";
    cout << setw(22) << "Space complexity"
         << setw(26) << "O(1) in-place"
         << setw(26) << "O(n) auxiliary" << "\n";
    cout << setw(22) << "Stable sort"
         << setw(26) << "Yes"
         << setw(26) << "Yes" << "\n";
    cout << setw(22) << "Best case"
         << setw(26) << "O(n) nearly sorted"
         << setw(26) << "O(n log n) always" << "\n";
    cout << setw(22) << "Worst case"
         << setw(26) << "O(n^2) reverse order"
         << setw(26) << "O(n log n) always" << "\n";
    cout << setw(22) << "Applied to"
         << setw(26) << "Linked List & Array"
         << setw(26) << "Linked List & Array" << "\n";

    // ── SECTION 2: Execution Time ────────────────────────────────
    cout << "\n============================================================\n";
    cout << "  2. EXECUTION TIME COMPARISON (microseconds, sorted by age)\n";
    cout << "============================================================\n";
    cout << left << setw(20) << "Algorithm"
         << setw(16) << "Structure"
         << setw(14) << "City A (us)"
         << setw(14) << "City B (us)"
         << setw(14) << "City C (us)"
         << setw(14) << "Avg (us)" << "\n";
    cout << string(92, '-') << "\n";
    cout << setw(20) << "Insertion Sort"
         << setw(16) << "Linked List"
         << setw(14) << llInsA
         << setw(14) << llInsB
         << setw(14) << llInsC
         << setw(14) << llInsAvg << "\n";
    cout << setw(20) << "Insertion Sort"
         << setw(16) << "Circ. Array"
         << setw(14) << arrInsA
         << setw(14) << arrInsB
         << setw(14) << arrInsC
         << setw(14) << arrInsAvg << "\n";
    cout << string(92, '-') << "\n";
    cout << setw(20) << "Merge Sort"
         << setw(16) << "Linked List"
         << setw(14) << llMrgA
         << setw(14) << llMrgB
         << setw(14) << llMrgC
         << setw(14) << llMrgAvg << "\n";
    cout << setw(20) << "Merge Sort"
         << setw(16) << "Circ. Array"
         << setw(14) << arrMrgA
         << setw(14) << arrMrgB
         << setw(14) << arrMrgC
         << setw(14) << arrMrgAvg << "\n";

    // ── SECTION 3: Memory Usage ──────────────────────────────────
    // sizeof(Resident) already includes the 'next' field for both structures,
    // so totalLinkedMemory == totalArrayMemory for the base struct.
    // The true linked list overhead is the active pointer cost: N * sizeof(Resident*).
    size_t ptrOverheadA = (size_t)caA.count * sizeof(Resident*);
    size_t ptrOverheadB = (size_t)caB.count * sizeof(Resident*);
    size_t ptrOverheadC = (size_t)caC.count * sizeof(Resident*);
    size_t llTotalA = llMemA + ptrOverheadA;
    size_t llTotalB = llMemB + ptrOverheadB;
    size_t llTotalC = llMemC + ptrOverheadC;

    cout << "\n============================================================\n";
    cout << "  3. MEMORY USAGE COMPARISON\n";
    cout << "============================================================\n";
    cout << fixed << setprecision(2);
    cout << "  sizeof(Resident) = " << sizeof(Resident) << " bytes  |  "
         << "sizeof(next ptr) = " << sizeof(Resident*) << " bytes\n\n";
    cout << left << setw(16) << "Structure"
         << setw(16) << "City A (KB)"
         << setw(16) << "City B (KB)"
         << setw(16) << "City C (KB)"
         << setw(22) << "Per-node overhead"
         << setw(18) << "Sort extra mem" << "\n";
    cout << string(104, '-') << "\n";
    cout << setw(16) << "Linked List"
         << setw(16) << (llTotalA / 1024.0)
         << setw(16) << (llTotalB / 1024.0)
         << setw(16) << (llTotalC / 1024.0)
         << setw(22) << "+" + to_string(sizeof(Resident*)) + " bytes/node (active)"
         << setw(18) << "O(log n) stack" << "\n";
    cout << setw(16) << "Array"
         << setw(16) << (arrMemA / 1024.0)
         << setw(16) << (arrMemB / 1024.0)
         << setw(16) << (arrMemC / 1024.0)
         << setw(22) << "None (next unused)"
         << setw(18) << "O(n) temp array" << "\n";
    cout << string(104, '-') << "\n";
    cout << setw(16) << "LL extra (KB)"
         << setw(16) << (ptrOverheadA / 1024.0)
         << setw(16) << (ptrOverheadB / 1024.0)
         << setw(16) << (ptrOverheadC / 1024.0)
         << setw(22) << "= records x " + to_string(sizeof(Resident*)) + " bytes"
         << "\n";
    cout << "\n  Notes:\n";
    cout << "  - Both structures use the same Resident struct, so base sizes match.\n";
    cout << "  - Linked list actively uses the 'next' pointer for traversal;\n";
    cout << "    this adds " << sizeof(Resident*) << " bytes of real overhead per node.\n";
    cout << "  - The array implementation uses the same Resident structure for consistency,\n";
    cout << "    so the next pointer still occupies memory,\n";
    cout << "    but it is not required for array traversal and does not contribute to algorithm behavior.\n";
    cout << "  - Insertion Sort: O(1) extra space for both structures.\n";
    cout << "  - Merge Sort: linked list uses O(log n) stack (recursion);\n";
    cout << "    array allocates O(n) temporary arrays during merge.\n";

    // ── SECTION 4: Access Efficiency ────────────────────────────
    cout << "\n============================================================\n";
    cout << "  4. ACCESS EFFICIENCY EXPLANATION\n";
    cout << "============================================================\n";
    cout << left << setw(26) << "Operation"
         << setw(34) << "Linked List"
         << setw(34) << "Array" << "\n";
    cout << string(94, '-') << "\n";
    cout << setw(26) << "Element access"
         << setw(34) << "O(n) - traverse from head"
         << setw(34) << "O(1) - direct index" << "\n";
    cout << setw(26) << "Cache behaviour"
         << setw(34) << "Poor - scattered in heap"
         << setw(34) << "Excellent - contiguous" << "\n";
    cout << setw(26) << "CPU prefetching"
         << setw(34) << "No - pointer chasing"
         << setw(34) << "Yes - sequential layout" << "\n";
    cout << setw(26) << "Find middle (merge)"
         << setw(34) << "O(n) - slow/fast ptr walk"
         << setw(34) << "O(1) - mid = (left+right)/2" << "\n";
    cout << setw(26) << "Insertion Sort scan"
         << setw(34) << "O(n) pointer hops/step"
         << setw(34) << "O(n) index steps/step" << "\n";
    cout << "\n  Impact on sorting:\n";
    cout << "  - Array O(1) access and cache locality make each\n";
    cout << "    comparison cheaper even though complexity is the same\n";
    cout << "  - Linked list pointer chasing causes frequent cache misses\n";
    cout << "  - Merge Sort split is O(n) for linked list vs O(1) for array\n";
    cout << "    (linked list must walk to the midpoint; array computes it directly)\n";

    // ── SECTION 5: Swap Operations ───────────────────────────────
    cout << "\n============================================================\n";
    cout << "  5. SWAP OPERATION COMPARISON\n";
    cout << "============================================================\n";
    cout << left << setw(26) << "Aspect"
         << setw(34) << "Linked List"
         << setw(34) << "Array" << "\n";
    cout << string(94, '-') << "\n";
    cout << setw(26) << "Insertion Sort swap"
         << setw(34) << "Pointer redirect (no copy)"
         << setw(34) << "Shift struct data" << "\n";
    cout << setw(26) << "Merge Sort swap"
         << setw(34) << "Pointer redirect (no copy)"
         << setw(34) << "Copy to temp + copy back" << "\n";
    cout << setw(26) << "Data moved per op"
         << setw(34) << "0 bytes (pointer only)"
         << setw(34) << to_string(sizeof(Resident)) + " bytes/element" << "\n";
    cout << setw(26) << "Pointer ops per swap"
         << setw(34) << "3-4 pointer writes"
         << setw(34) << "0 (index arithmetic)" << "\n";
    cout << setw(26) << "Memory allocation"
         << setw(34) << "None during sort"
         << setw(34) << "Temp array in merge sort" << "\n";
    cout << "\n  Insertion Sort detail:\n";
    cout << "  - Linked list: rewires prev->next and curr->next pointers\n";
    cout << "  - Array: shifts elements right one slot, copies key struct\n";
    cout << "  Merge Sort detail:\n";
    cout << "  - Linked list: merges by relinking 'next' pointers only\n";
    cout << "  - Array: copies elements into a temp buffer then writes back\n";

    // ── SECTION 6: Final Conclusion ──────────────────────────────
    cout << "\n============================================================\n";
    cout << "  6. FINAL CONCLUSION\n";
    cout << "============================================================\n";

    string insBetter = (arrInsAvg <= llInsAvg) ? "Array" : "Linked List";
    string mrgBetter = (arrMrgAvg <= llMrgAvg) ? "Array" : "Linked List";

    cout << left << setw(22) << "Algorithm"
         << setw(20) << "LL Avg (us)"
         << setw(20) << "Array Avg (us)"
         << setw(16) << "Winner" << "\n";
    cout << string(78, '-') << "\n";
    cout << setw(22) << "Insertion Sort"
         << setw(20) << llInsAvg
         << setw(20) << arrInsAvg
         << setw(16) << insBetter << "\n";
    cout << setw(22) << "Merge Sort"
         << setw(20) << llMrgAvg
         << setw(20) << arrMrgAvg
         << setw(16) << mrgBetter << "\n";

    cout << "\n  Why " << insBetter << " wins Insertion Sort:\n";
    if (insBetter == "Array") {
        cout << "  - Cache-friendly sequential access reduces memory latency\n";
        cout << "  - CPU prefetching works well on contiguous elements\n";
        cout << "  - Index arithmetic is cheaper than pointer dereferencing\n";
    } else {
        cout << "  - Pointer redirection avoids copying large structs\n";
        cout << "  - No element shifting needed when inserting into position\n";
        cout << "  - Less data movement offsets pointer overhead\n";
    }

    cout << "\n  Why " << mrgBetter << " wins Merge Sort:\n";
    if (mrgBetter == "Array") {
        cout << "  - O(1) midpoint calculation vs O(n) traversal for linked list\n";
        cout << "  - Cache locality during merge phase speeds up copying\n";
        cout << "  - CPU prefetching benefits sequential temp-array writes\n";
    } else {
        cout << "  - Zero data copying: merge only rewires 'next' pointers\n";
        cout << "  - No auxiliary array allocation needed\n";
        cout << "  - Lower memory pressure leads to fewer cache evictions\n";
    }

    cout << "\n  Overall recommendation for this dataset (~"
         << caA.count << " records):\n";
    if (arrMrgAvg <= llMrgAvg) {
        cout << "  >> Use ARRAY + MERGE SORT for best sorting performance\n";
        cout << "     Reason: O(n log n) complexity + cache locality\n";
    } else {
        cout << "  >> Use LINKED LIST + MERGE SORT for best sorting performance\n";
        cout << "     Reason: O(n log n) complexity + zero-copy pointer merging\n";
    }
    cout << "  >> Avoid Insertion Sort on large datasets (O(n^2) is too slow)\n";
    cout << "============================================================\n";

    auto overallEnd = chrono::high_resolution_clock::now();
    long long totalUs = chrono::duration_cast<chrono::microseconds>(
                            overallEnd - overallStart).count();
    printLinkedFooter(totalUs, llA, llB, llC);
}


// ============================================================
// Main Comparison Runner (option 3 in main menu)
// ============================================================

inline void runComparison(
    Resident* llA, Resident* llB, Resident* llC,
    const CircularArray& caA,
    const CircularArray& caB,
    const CircularArray& caC)
{
    cout << "\n============================================================\n";
    cout << "   LINKED LIST vs ARRAY - FULL COMPARISON\n";
    cout << "============================================================\n";

    auto start = chrono::high_resolution_clock::now();

    compareSortSection(llA, llB, llC, caA, caB, caC);
    compareSearchSection(llA, llB, llC, caA, caB, caC);
    compareMemorySection(llA, llB, llC, caA, caB, caC);
    compareSummarySection();

    auto end = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(end - start).count();
    printLinkedFooter(us, llA, llB, llC);
}

#endif
