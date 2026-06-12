#ifndef LINKEDLIST_HPP
#define LINKEDLIST_HPP

#include <iostream>
#include <iomanip>
#include <chrono>
#include <string>
#include <sstream>
#include "data.hpp"
#include "emission.hpp"
#include "memoryUtils.hpp"
using namespace std;

// ============================================================
// Display linked list as a table
// ============================================================
inline void displayList(Resident* head, const string& cityName) {
    cout << "\n============================================================\n";
    cout << "  Dataset: " << cityName << "\n";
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

    int count = 0;
    Resident* curr = head;
    
    string output;
    output.reserve(50000);
    char line[120];
    
    while (curr) {
        double emission = calculateEmission(curr);
        int len = snprintf(line, sizeof(line), "%-10s%-6d%-14s%-12.2f%-10.2f%-16.2f%-6d\n",
                          curr->id.c_str(), curr->age, curr->mode.c_str(), 
                          curr->distance, curr->factor, emission, curr->days);
        output.append(line, len);
        curr = curr->next;
        count++;
    }
    
    if (!output.empty()) {
        cout << output;
    }
    
    cout << string(74, '-') << "\n";
    cout << "Total records: " << count << "\n";
}

// ============================================================
// Insertion Sort (linked list) — O(n^2)
// ============================================================
inline Resident* insertionSort(Resident* head, const string& criteria) {
    Resident* sorted = nullptr;
    Resident* curr = head;

    while (curr) {
        Resident* next = curr->next;

        auto getValue = [&](Resident* r) -> double {
            if (criteria == "age")      return r->age;
            if (criteria == "distance") return r->distance;
            return calculateEmission(r);
        };

        if (!sorted || getValue(curr) <= getValue(sorted)) {
            curr->next = sorted;
            sorted = curr;
        } else {
            Resident* search = sorted;
            while (search->next && getValue(search->next) < getValue(curr))
                search = search->next;
            curr->next = search->next;
            search->next = curr;
        }
        curr = next;
    }
    return sorted;
}

// ============================================================
// Merge Sort helpers (linked list) — O(n log n)
// ============================================================
inline Resident* splitList(Resident* head) {
    if (!head || !head->next) return nullptr;
    Resident* slow = head;
    Resident* fast = head->next;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }
    Resident* second = slow->next;
    slow->next = nullptr;
    return second;
}

inline Resident* mergeList(Resident* a, Resident* b, const string& criteria) {
    if (!a) return b;
    if (!b) return a;

    bool condition;
    if (criteria == "age")           condition = (a->age < b->age);
    else if (criteria == "distance") condition = (a->distance < b->distance);
    else                             condition = (calculateEmission(a) < calculateEmission(b));

    Resident* result;
    if (condition) {
        result = a;
        result->next = mergeList(a->next, b, criteria);
    } else {
        result = b;
        result->next = mergeList(a, b->next, criteria);
    }
    return result;
}

inline Resident* mergeSort(Resident* head, const string& criteria) {
    if (!head || !head->next) return head;
    Resident* second = splitList(head);
    head   = mergeSort(head, criteria);
    second = mergeSort(second, criteria);
    return mergeList(head, second, criteria);
}

// ============================================================
// SEARCH FUNCTIONS
// ============================================================

// Linear search by age range
inline void searchByAgeGroup(Resident* head, int minAge, int maxAge) {
    if (!head) {
        cout << "No data to search\n";
        return;
    }
    
    cout << "\n============================================================\n";
    cout << "  Searching for age " << minAge << "-" << maxAge << "\n";
    cout << "  (Linear search - O(n) because linked list)\n";
    cout << "============================================================\n";
    cout << left << setw(10) << "ID"
         << setw(6) << "Age"
         << setw(14) << "Mode"
         << setw(12) << "Distance"
         << setw(16) << "Emission" << "\n";
    cout << string(58, '-') << "\n";
    
    // Start timing ONLY the traversal
    auto start = chrono::high_resolution_clock::now();
    
    int found = 0;
    int nodesChecked = 0;
    ostringstream oss;
    oss << fixed << setprecision(2);
    
    Resident* current = head;
    while (current != nullptr) {
        nodesChecked++;
        if (current->age >= minAge && current->age <= maxAge) {
            oss << left << setw(10) << current->id
                << setw(6) << current->age
                << setw(14) << current->mode
                << setw(12) << current->distance
                << setw(16) << calculateEmission(current) << "\n";
            found++;
        }
        current = current->next;
    }
    
    auto end = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(end - start).count();
    
    // Output results
    cout << oss.str();
    cout << string(58, '-') << "\n";
    cout << "Found " << found << " matches\n";
    cout << "Checked " << nodesChecked << " nodes\n";
    cout << "Time complexity: O(n)\n";
    
    // Print footer with timing
    printLinkedFooter(us, head);
}

// Linear search by transport mode
inline void searchByMode(Resident* head, const string& target) {
    if (!head) {
        cout << "No data to search\n";
        return;
    }
    
    cout << "\n============================================================\n";
    cout << "  Searching for mode: " << target << "\n";
    cout << "  (Linear search - O(n) because linked list)\n";
    cout << "============================================================\n";
    cout << left << setw(10) << "ID"
         << setw(6) << "Age"
         << setw(14) << "Mode"
         << setw(12) << "Distance"
         << setw(16) << "Emission" << "\n";
    cout << string(58, '-') << "\n";
    
    // Start timing ONLY the traversal
    auto start = chrono::high_resolution_clock::now();
    
    int found = 0;
    ostringstream oss;
    oss << fixed << setprecision(2);
    
    Resident* current = head;
    while (current != nullptr) {
        if (current->mode == target) {
            oss << left << setw(10) << current->id
                << setw(6) << current->age
                << setw(14) << current->mode
                << setw(12) << current->distance
                << setw(16) << calculateEmission(current) << "\n";
            found++;
        }
        current = current->next;
    }
    
    auto end = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(end - start).count();
    
    // Output results
    cout << oss.str();
    cout << string(58, '-') << "\n";
    cout << "Found " << found << " residents using " << target << "\n";
    cout << "Time complexity: O(n)\n";
    
    // Print footer with timing
    printLinkedFooter(us, head);
}

// Linear search by distance threshold
inline void searchByDistance(Resident* head, double threshold = 15.0) {
    if (!head) {
        cout << "No data to search\n";
        return;
    }
    
    cout << "\n============================================================\n";
    cout << "  Searching for distance > " << threshold << " km\n";
    cout << "  (Linear search - O(n) because linked list)\n";
    cout << "============================================================\n";
    cout << left << setw(10) << "ID"
         << setw(6) << "Age"
         << setw(14) << "Mode"
         << setw(12) << "Distance"
         << setw(16) << "Emission" << "\n";
    cout << string(58, '-') << "\n";
    
    // Start timing ONLY the traversal
    auto start = chrono::high_resolution_clock::now();
    
    int found = 0;
    ostringstream oss;
    oss << fixed << setprecision(2);
    
    Resident* current = head;
    while (current != nullptr) {
        if (current->distance > threshold) {
            oss << left << setw(10) << current->id
                << setw(6) << current->age
                << setw(14) << current->mode
                << setw(12) << current->distance
                << setw(16) << calculateEmission(current) << "\n";
            found++;
        }
        current = current->next;
    }
    
    auto end = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(end - start).count();
    
    // Output results
    cout << oss.str();
    cout << string(58, '-') << "\n";
    cout << "Found " << found << " residents with commute > " << threshold << "km\n";
    cout << "Time complexity: O(n)\n";
    
    // Print footer with timing
    printLinkedFooter(us, head);
}

// ============================================================
// HELPER FUNCTIONS
// ============================================================

// Create a deep copy of the entire linked list
inline Resident* copyWholeList(Resident* head) {
    if (head == nullptr) return nullptr;

    Resident* newHead = new (std::nothrow) Resident();
    if (!newHead) return nullptr;
    *newHead = *head;
    newHead->next = nullptr;

    Resident* oldCurrent = head->next;
    Resident* newCurrent = newHead;

    while (oldCurrent != nullptr) {
        Resident* newNode = new (std::nothrow) Resident();
        if (!newNode) {
            // Allocation failed — free what we built so far
            while (newHead) { Resident* t = newHead; newHead = newHead->next; delete t; }
            return nullptr;
        }
        *newNode = *oldCurrent;
        newNode->next = nullptr;
        newCurrent->next = newNode;
        newCurrent = newNode;
        oldCurrent = oldCurrent->next;
    }

    return newHead;
}

// Get the length of a linked list
inline int getListLength(Resident* head) {
    int len = 0;
    while (head != nullptr) {
        len++;
        head = head->next;
    }
    return len;
}


// ============================================================
// MAIN MENU FUNCTION
// ============================================================

inline void runLinkedMenu(Resident*& cityA, Resident*& cityB, Resident*& cityC) {
    int choice;
    do {
        cout << "\n========================================\n";
        cout << "   Linked List Program\n";
        cout << "========================================\n";
        cout << "  1. Display Dataset\n";
        cout << "  2. Sort Dataset\n";
        cout << "  3. Emission Analysis\n";
        cout << "  4. Search Dataset\n";
        cout << "  0. Back to Main Menu\n";
        cout << "Choice: ";
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
            continue;
        }

        // ---- 1. Display ----
        if (choice == 1) {
            int cityChoice;
            cout << "\nSelect City:\n";
            cout << "  1. City A\n  2. City B\n  3. City C\n  4. All Cities\n";
            cout << "  0. Back\n";
            cout << "Choice: ";
            if (!(cin >> cityChoice)) {
                cout << "Invalid input.\n";
                cin.clear(); cin.ignore(1000, '\n');
                continue;
            }
            if (cityChoice == 0) continue;
            if (cityChoice < 1 || cityChoice > 4) { cout << "Invalid choice.\n"; continue; }
            auto t1 = chrono::high_resolution_clock::now();
            if (cityChoice == 1 || cityChoice == 4) displayList(cityA, "City A [Linked List]");
            if (cityChoice == 2 || cityChoice == 4) displayList(cityB, "City B [Linked List]");
            if (cityChoice == 3 || cityChoice == 4) displayList(cityC, "City C [Linked List]");
            auto t2 = chrono::high_resolution_clock::now();
            long long us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            if (cityChoice == 4)      printLinkedFooter(us, cityA, cityB, cityC);
            else if (cityChoice == 2) printLinkedFooter(us, cityB);
            else if (cityChoice == 3) printLinkedFooter(us, cityC);
            else                      printLinkedFooter(us, cityA);
            cin.ignore(); cout << "\nPress Enter to continue..."; cin.get();

        // ---- 2. Sort ----
        } else if (choice == 2) {
            int sortChoice;
            cout << "\nSort Algorithm:\n";
            cout << "  1. Insertion Sort (O(n²))\n";
            cout << "  2. Merge Sort (O(n log n))\n";
            cout << "  0. Back\n";
            cout << "Choice: ";
            if (!(cin >> sortChoice)) {
                cout << "Invalid input.\n";
                cin.clear(); cin.ignore(1000, '\n');
                continue;
            }
            if (sortChoice == 0) continue;
            if (sortChoice < 1 || sortChoice > 2) { cout << "Invalid choice.\n"; continue; }

            int criteriaChoice;
            cout << "\nSort by:\n";
            cout << "  1. Age\n  2. Daily Distance\n  3. Carbon Emission\n";
            cout << "  0. Back\n";
            cout << "Choice: ";
            if (!(cin >> criteriaChoice)) {
                cout << "Invalid input.\n";
                cin.clear(); cin.ignore(1000, '\n');
                continue;
            }
            if (criteriaChoice == 0) continue;
            string criteria;
            if      (criteriaChoice == 1) criteria = "age";
            else if (criteriaChoice == 2) criteria = "distance";
            else if (criteriaChoice == 3) criteria = "emission";
            else { cout << "Invalid choice.\n"; continue; }

            int cityChoice;
            cout << "\nSelect City:\n";
            cout << "  1. City A\n  2. City B\n  3. City C\n  4. All Cities\n";
            cout << "  0. Back\n";
            cout << "Choice: ";
            if (!(cin >> cityChoice)) {
                cout << "Invalid input.\n";
                cin.clear(); cin.ignore(1000, '\n');
                continue;
            }
            if (cityChoice == 0) continue;
            if (cityChoice < 1 || cityChoice > 4) { cout << "Invalid choice.\n"; continue; }

            long long totalUs = 0;
            auto doSort = [&](Resident*& city, const string& name) {
                auto start = chrono::high_resolution_clock::now();
                city = (sortChoice == 1)
                    ? insertionSort(city, criteria)
                    : mergeSort(city, criteria);
                auto end = chrono::high_resolution_clock::now();
                long long us = chrono::duration_cast<chrono::microseconds>(end - start).count();
                totalUs += us;
                string algoName = (sortChoice == 1) ? "Insertion Sort" : "Merge Sort";
                cout << "\n[" << algoName << "] " << name
                     << " sorted by " << criteria << "\n";
                displayList(city, name + " (sorted by " + criteria + ")");
            };

            if (cityChoice == 1 || cityChoice == 4) doSort(cityA, "City A [Linked List]");
            if (cityChoice == 2 || cityChoice == 4) doSort(cityB, "City B [Linked List]");
            if (cityChoice == 3 || cityChoice == 4) doSort(cityC, "City C [Linked List]");
            if (cityChoice == 4)      printLinkedFooter(totalUs, cityA, cityB, cityC);
            else if (cityChoice == 2) printLinkedFooter(totalUs, cityB);
            else if (cityChoice == 3) printLinkedFooter(totalUs, cityC);
            else                      printLinkedFooter(totalUs, cityA);
            cin.ignore(); cout << "\nPress Enter to continue..."; cin.get();

        // ---- 3. Emission Analysis ----
        } else if (choice == 3) {
            int analysisChoice;
            cout << "\nAnalysis Type:\n";
            cout << "  1. Overall Emission\n";
            cout << "  2. Emission by Transport Mode\n";
            cout << "  3. Preferred Transport by Age Group\n";
            cout << "  4. Emission by Age Group (Detailed)\n";
            cout << "  5. Cross-City Comparison\n";
            cout << "  0. Back\n";
            cout << "Choice: ";
            if (!(cin >> analysisChoice)) {
                cout << "Invalid input.\n";
                cin.clear(); cin.ignore(1000, '\n');
                continue;
            }
            if (analysisChoice == 0) continue;
            if (analysisChoice < 1 || analysisChoice > 5) { cout << "Invalid choice.\n"; continue; }

            if (analysisChoice == 5) {
                auto t1 = chrono::high_resolution_clock::now();
                crossCityComparison(cityA, cityB, cityC);
                auto t2 = chrono::high_resolution_clock::now();
                long long us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
                printLinkedFooter(us, cityA, cityB, cityC);
                cin.ignore(); cout << "\nPress Enter to continue..."; cin.get();
                continue;
            }

            int cityChoice;
            cout << "\nSelect City:\n";
            cout << "  1. City A\n  2. City B\n  3. City C\n  4. All Cities\n";
            cout << "  0. Back\n";
            cout << "Choice: ";
            if (!(cin >> cityChoice)) {
                cout << "Invalid input.\n";
                cin.clear(); cin.ignore(1000, '\n');
                continue;
            }
            if (cityChoice == 0) continue;
            if (cityChoice < 1 || cityChoice > 4) { cout << "Invalid choice.\n"; continue; }

            auto runAnalysis = [&](Resident* city, const string& name) {
                switch (analysisChoice) {
                    case 1: emissionAnalysis(city, name);              break;
                    case 2: emissionByMode(city, name);                break;
                    case 3: preferredTransportByAgeGroup(city, name);  break;
                    case 4: ageGroupAnalysis(city, name);              break;
                    default: cout << "Invalid choice.\n";
                }
            };

            auto t1 = chrono::high_resolution_clock::now();
            if (cityChoice == 1 || cityChoice == 4) runAnalysis(cityA, "City A [Linked List]");
            if (cityChoice == 2 || cityChoice == 4) runAnalysis(cityB, "City B [Linked List]");
            if (cityChoice == 3 || cityChoice == 4) runAnalysis(cityC, "City C [Linked List]");
            auto t2 = chrono::high_resolution_clock::now();
            long long us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
            if (cityChoice == 4)      printLinkedFooter(us, cityA, cityB, cityC);
            else if (cityChoice == 2) printLinkedFooter(us, cityB);
            else if (cityChoice == 3) printLinkedFooter(us, cityC);
            else                      printLinkedFooter(us, cityA);
            cin.ignore(); cout << "\nPress Enter to continue..."; cin.get();

        // ---- 4. Search ----
        } else if (choice == 4) {
            int searchType;
            cout << "\n--- SEARCH MENU ---\n";
            cout << "  1. Search by age range\n";
            cout << "  2. Search by transport mode\n";
            cout << "  3. Search by distance (>15km)\n";
            cout << "  0. Back\n";
            cout << "Choice: ";
            if (!(cin >> searchType)) {
                cout << "Invalid input.\n";
                cin.clear(); cin.ignore(1000, '\n');
                continue;
            }
            if (searchType == 0) continue;
            if (searchType < 1 || searchType > 3) { cout << "Invalid choice.\n"; continue; }

            int cityChoice;
            cout << "\nSelect City:\n";
            cout << "  1. City A\n  2. City B\n  3. City C\n";
            cout << "  0. Back\n";
            cout << "Choice: ";
            if (!(cin >> cityChoice)) {
                cout << "Invalid input.\n";
                cin.clear(); cin.ignore(1000, '\n');
                continue;
            }
            if (cityChoice == 0) continue;

            Resident* selected = nullptr;
            string cityName;
            switch (cityChoice) {
                case 1: selected = cityA; cityName = "City A"; break;
                case 2: selected = cityB; cityName = "City B"; break;
                case 3: selected = cityC; cityName = "City C"; break;
                default: cout << "Invalid choice.\n"; continue;
            }
            if (!selected) { cout << "No data available for selected city.\n"; continue; }

            if (searchType == 1) {
                int minA, maxA;
                cout << "Enter minimum age: ";
                if (!(cin >> minA)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
                cout << "Enter maximum age: ";
                if (!(cin >> maxA)) { cout << "Invalid input.\n"; cin.clear(); cin.ignore(1000, '\n'); continue; }
                if (minA < 0 || maxA < 0 || minA > 100 || maxA > 100) { cout << "Age must be between 0 and 100.\n"; continue; }
                if (minA > maxA) { cout << "Minimum age cannot be greater than maximum age.\n"; continue; }
                searchByAgeGroup(selected, minA, maxA);
            } else if (searchType == 2) {
                string mode;
                cout << "Enter transport mode (Car/Bus/Bicycle/Walking/School Bus/Carpool): ";
                cin.ignore(1000, '\n'); getline(cin, mode);
                if (mode.empty()) { cout << "Transport mode cannot be empty.\n"; continue; }
                searchByMode(selected, mode);
            } else if (searchType == 3) {
                searchByDistance(selected);
            }
            
            cin.ignore();
            cout << "\nPress Enter to continue..."; cin.get();

        // ---- 5. Performance Analysis removed - now in Main Menu ----

        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

#endif