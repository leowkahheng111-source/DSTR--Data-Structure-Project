#include <iostream>
#include <string>
#include "fileReader.hpp"
#include "linkedList.hpp"
#include "arrayImpl.hpp"
#include "comparison.hpp"
#include "emission.hpp"
using namespace std;

void freeLinkedList(Resident* head) {
    while (head) {
        Resident* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    ios_base::sync_with_stdio(false);

    cout << "\n============================================================\n";
    cout << "   CARBON EMISSION ANALYSIS SYSTEM\n";
    cout << "   Three Cities Commuting Pattern Analysis\n";
    cout << "============================================================\n";
    cout << "\nLoading datasets...\n";

    Resident* cityA = readCSV("dataset1-cityA.csv");
    Resident* cityB = readCSV("dataset2-cityB.csv");
    Resident* cityC = readCSV("dataset3-cityC.csv");

    if (!cityA || !cityB || !cityC) {
        cerr << "Failed to load one or more datasets. Check file paths.\n";
        freeLinkedList(cityA);
        freeLinkedList(cityB);
        freeLinkedList(cityC);
        return 1;
    }

    CircularArray caA, caB, caC;
    loadToCircular("dataset1-cityA.csv", caA);
    loadToCircular("dataset2-cityB.csv", caB);
    loadToCircular("dataset3-cityC.csv", caC);

    if (caA.count == 0 || caB.count == 0 || caC.count == 0) {
        cerr << "Failed to load one or more array datasets. Check file paths.\n";
        freeLinkedList(cityA);
        freeLinkedList(cityB);
        freeLinkedList(cityC);
        return 1;
    }

    cout << "Datasets loaded successfully!\n";
    cout << "  City A: " << caA.count << " records\n";
    cout << "  City B: " << caB.count << " records\n";
    cout << "  City C: " << caC.count << " records\n";

    int choice = -1;
    do {
        cout << "\n========================================\n";
        cout << "   Main Menu\n";
        cout << "========================================\n";
        cout << "  1. Linked List Program\n";
        cout << "  2. Circular Array Program\n";
        cout << "  3. Linked List vs Circular Array Comparison\n";
        cout << "  4. Insights & Recommendations\n";
        cout << "  5. Sort Performance Analysis\n";
        cout << "  0. Exit\n";
        cout << "Choice: ";
        
        if (!(cin >> choice)) {
            cout << "Invalid choice.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
            continue;
        } 

        if (choice == 1) {
            runLinkedMenu(cityA, cityB, cityC);
        } else if (choice == 2) {
            runArrayMenu(caA, caB, caC);
        } else if (choice == 3) {
            runComparison(cityA, cityB, cityC, caA, caB, caC);
            cin.ignore(); 
            cout << "\nPress Enter to continue..."; 
            cin.get();
        } else if (choice == 4) {
            insightsAndRecommendations(cityA, cityB, cityC);
            insightsAndRecommendations(caA, caB, caC);
            cin.ignore(); 
            cout << "\nPress Enter to continue..."; 
            cin.get();
        } else if (choice == 5) {
            runSortPerformance(cityA, cityB, cityC, caA, caB, caC);
            cin.ignore(); 
            cout << "\nPress Enter to continue..."; 
            cin.get();
        } else if (choice < 0 || choice > 5) {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    freeLinkedList(cityA);
    freeLinkedList(cityB);
    freeLinkedList(cityC);

    cout << "\n========================================\n";
    cout << "   Thank you for using the system!\n";
    cout << "========================================\n";
    return 0;
}
