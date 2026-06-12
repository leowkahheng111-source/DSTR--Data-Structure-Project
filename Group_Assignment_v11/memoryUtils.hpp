#ifndef MEMORYUTILS_HPP
#define MEMORYUTILS_HPP

#include <iostream>
#include <iomanip>
#include <string>
#include "data.hpp"
using namespace std;

inline size_t nodeMemory(Resident* r) {
    return sizeof(Resident) + r->id.capacity() + r->mode.capacity();
}

inline size_t elementMemory(const Resident& r) {
    return sizeof(Resident) + r.id.capacity() + r.mode.capacity();
}

inline size_t totalLinkedMemory(Resident* head) {
    size_t total = 0;
    while (head) {
        total += nodeMemory(head);
        head = head->next;
    }
    return total;
}

inline size_t totalArrayMemory(Resident arr[], int size) {
    size_t total = 0;
    for (int i = 0; i < size; i++)
        total += elementMemory(arr[i]);
    return total;
}

inline int listCount(Resident* head) {
    int c = 0;
    while (head) { c++; head = head->next; }
    return c;
}

inline void printLinkedFooter(long long microseconds, Resident* head,
                               Resident* head2 = nullptr,
                               Resident* head3 = nullptr) {
    int    count = listCount(head);
    size_t total = totalLinkedMemory(head);
    if (head2) { count += listCount(head2); total += totalLinkedMemory(head2); }
    if (head3) { count += listCount(head3); total += totalLinkedMemory(head3); }

    cout << "\n------------------------------------------------------------\n";
    cout << "  Timeline : " << microseconds << " microseconds\n";
    cout << "  Memory   : " << count << " records\n";
    cout << "             sizeof(Resident)  = " << sizeof(Resident) << " bytes\n";
    cout << "             + next ptr        = included in sizeof(Resident)\n";
    cout << "             + string heap     = ~"
         << (total - (size_t)count * sizeof(Resident)) << " bytes\n";
    cout << "             Total             = " << total << " bytes ("
         << fixed << setprecision(1) << (total / 1024.0) << " KB)\n";
    cout << "------------------------------------------------------------\n";
}

inline void printArrayFooter(long long microseconds, Resident arr[], int size,
                              Resident arr2[] = nullptr, int size2 = 0,
                              Resident arr3[] = nullptr, int size3 = 0) {
    size_t total = totalArrayMemory(arr, size);
    int    count = size;
    if (arr2 && size2 > 0) { total += totalArrayMemory(arr2, size2); count += size2; }
    if (arr3 && size3 > 0) { total += totalArrayMemory(arr3, size3); count += size3; }

    cout << "\n------------------------------------------------------------\n";
    cout << "  Timeline : " << microseconds << " microseconds\n";
    cout << "  Memory   : " << count << " records\n";
    cout << "             sizeof(Resident)  = " << sizeof(Resident) << " bytes\n";
    cout << "             (next ptr present in struct but not used for traversal)\n";
    cout << "             + string heap     = ~"
         << (total - (size_t)count * sizeof(Resident)) << " bytes\n";
    cout << "             Total             = " << total << " bytes ("
         << fixed << setprecision(1) << (total / 1024.0) << " KB)\n";
    cout << "------------------------------------------------------------\n";
}

#endif