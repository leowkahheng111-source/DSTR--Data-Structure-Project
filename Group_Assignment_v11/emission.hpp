#ifndef EMISSION_HPP
#define EMISSION_HPP

#include <iostream>
#include <iomanip>
#include <string>
#include <chrono>
#include "data.hpp"
#include "memoryUtils.hpp"
using namespace std;

// ============================================================
// Calculate emission for one resident
// ============================================================

inline double calculateEmission(Resident* r) {
    if (!r) return 0.0;
    return r->distance * r->factor * r->days;
}

// ============================================================
// 1. Overall emission analysis for one city
// ============================================================

inline void emissionAnalysis(Resident* head, const string& cityName) {

    double total = 0;
    int count = 0;
    Resident* curr = head;

    while (curr) {
        total += calculateEmission(curr);
        count++;
        curr = curr->next;
    }

    double avg = (count > 0 ? total / count : 0);

    cout << "\n============================================================\n";
    cout << "  Overall Emission Analysis: " << cityName << "\n";
    cout << "============================================================\n";
    cout << fixed << setprecision(2);
    cout << left << setw(25) << "Total Residents"   << count << "\n";
    cout << left << setw(25) << "Total Emission"    << total << " kg CO2\n";
    cout << left << setw(25) << "Average Emission"  << avg   << " kg CO2/resident\n";
}

// ============================================================
// 2. Emission breakdown by transport mode
// ============================================================

inline void emissionByMode(Resident* head, const string& cityName) {

    double modeTotal[TOTAL_MODES] = {0};
    int    modeCount[TOTAL_MODES] = {0};

    Resident* curr = head;

    while (curr) {
        int idx = getModeIndex(curr->mode);
        if (idx != -1) {
            modeTotal[idx] += calculateEmission(curr);
            modeCount[idx]++;
        }
        curr = curr->next;
    }

    cout << "\n============================================================\n";
    cout << "  Emission by Transport Mode: " << cityName << "\n";
    cout << "============================================================\n";
    cout << left << setw(15) << "Mode"
         << setw(10) << "Count"
         << setw(22) << "Total Emission (kg CO2)"
         << setw(20) << "Avg per Resident" << "\n";
    cout << string(67, '-') << "\n";

    cout << fixed << setprecision(2);

    for (int i = 0; i < TOTAL_MODES; i++) {
        if (modeCount[i] == 0) continue;

        double avg = modeTotal[i] / modeCount[i];

        cout << left << setw(15) << MODES[i]
             << setw(10) << modeCount[i]
             << setw(22) << modeTotal[i]
             << setw(20) << avg << "\n";
    }
}

// ============================================================
// 3. Preferred transport mode per age group
// ============================================================

inline void preferredTransportByAgeGroup(Resident* head, const string& cityName) {

    int modeCounts[5][TOTAL_MODES] = {{0}};
    bool hasData[5] = {false};

    Resident* curr = head;

    while (curr) {

        int gIdx = getAgeGroupIndex(curr->age);
        int mIdx = getModeIndex(curr->mode);

        if (gIdx != -1 && mIdx != -1) {
            modeCounts[gIdx][mIdx]++;
            hasData[gIdx] = true;
        }

        curr = curr->next;
    }

    cout << "\n============================================================\n";
    cout << "  Preferred Transport by Age Group: " << cityName << "\n";
    cout << "============================================================\n";

    cout << left << setw(10) << "Age Group"
         << setw(36) << "Category"
         << setw(20) << "Preferred Transport" << "\n";

    cout << string(66, '-') << "\n";

    for (int g = 0; g < 5; g++) {

        string preferred = "-";

        if (hasData[g]) {

            int maxVal = -1;

            for (int m = 0; m < TOTAL_MODES; m++) {

                if (modeCounts[g][m] > maxVal) {

                    maxVal = modeCounts[g][m];
                    preferred = MODES[m];

                }
            }
        }

        cout << left
             << setw(10) << getAgeGroupLabel(g)
             << setw(36) << getAgeGroupCategory(g)
             << setw(20) << preferred << "\n";
    }
}

// ============================================================
// 4. Full age group analysis
// ============================================================

inline void ageGroupAnalysis(Resident* head, const string& cityName) {

    struct GroupData {

        double total = 0;
        int count = 0;
        int modeCounts[TOTAL_MODES] = {0};

    } groups[5];

    Resident* curr = head;

    while (curr) {

        int gIdx = getAgeGroupIndex(curr->age);
        int mIdx = getModeIndex(curr->mode);

        if (gIdx != -1) {

            groups[gIdx].total += calculateEmission(curr);
            groups[gIdx].count++;

            if (mIdx != -1)
                groups[gIdx].modeCounts[mIdx]++;

        }

        curr = curr->next;
    }

    cout << "\n============================================================\n";
    cout << "  Emission by Age Group: " << cityName << "\n";
    cout << "============================================================\n";

    for (int g = 0; g < 5; g++) {

        cout << "\nAge Group: "
             << getAgeGroupLabel(g)
             << " (" << getAgeGroupCategory(g) << ")\n";

        cout << string(60, '-') << "\n";

        if (groups[g].count == 0) {

            cout << "  No residents in this age group for this city.\n";
            continue;

        }

        string preferred = "-";
        int maxVal = -1;

        for (int m = 0; m < TOTAL_MODES; m++) {

            if (groups[g].modeCounts[m] > maxVal) {

                maxVal = groups[g].modeCounts[m];
                preferred = MODES[m];

            }
        }

        double avg = groups[g].total / groups[g].count;

        cout << left
             << setw(20) << "Mode"
             << setw(8)  << "Count"
             << setw(24) << "Total Emission (kg CO2)"
             << setw(18) << "Avg per Resident" << "\n";

        cout << string(70, '-') << "\n";

        int modeCounts[TOTAL_MODES] = {0};
        double modeTotals[TOTAL_MODES] = {0};

        Resident* c2 = head;

        while (c2) {

            if (getAgeGroupIndex(c2->age) == g) {

                int mIdx = getModeIndex(c2->mode);

                if (mIdx != -1) {

                    modeCounts[mIdx]++;
                    modeTotals[mIdx] += calculateEmission(c2);

                }
            }

            c2 = c2->next;
        }

        cout << fixed << setprecision(2);

        for (int m = 0; m < TOTAL_MODES; m++) {

            if (modeCounts[m] == 0) continue;

            double mAvg = modeTotals[m] / modeCounts[m];

            cout << left
                 << setw(20) << MODES[m]
                 << setw(8)  << modeCounts[m]
                 << setw(24) << modeTotals[m]
                 << setw(18) << mAvg << "\n";
        }

        cout << string(60, '-') << "\n";
        cout << "Total Emission for Age Group: " << groups[g].total << " kg CO2\n";
        cout << "Average Emission per Resident: " << avg << " kg CO2\n";
        cout << "Most Preferred Mode: " << preferred << "\n";
    }
}

// ============================================================
// 5. Cross-city comparison
// ============================================================

inline void crossCityComparison(Resident* cityA,
                               Resident* cityB,
                               Resident* cityC) {

    struct CityStats {
        double total = 0;
        int count = 0;
        double modeTotal[TOTAL_MODES] = {0};
        int    modeCount[TOTAL_MODES] = {0};
    } stats[3];

    Resident* cities[3] = {cityA, cityB, cityC};

    string cityNames[3] = {
        "City A (Metropolitan)",
        "City B (University Town)",
        "City C (Suburban/Rural)"
    };

    for (int c = 0; c < 3; c++) {

        Resident* curr = cities[c];

        while (curr) {

            double e = calculateEmission(curr);

            stats[c].total += e;
            stats[c].count++;

            int mIdx = getModeIndex(curr->mode);

            if (mIdx != -1) {

                stats[c].modeTotal[mIdx] += e;
                stats[c].modeCount[mIdx]++;

            }

            curr = curr->next;
        }
    }

    cout << "\n============================================================\n";
    cout << "  Cross-City Emission Comparison\n";
    cout << "============================================================\n";

    cout << fixed << setprecision(2);

    cout << left
         << setw(28) << "City"
         << setw(12) << "Residents"
         << setw(22) << "Total Emission (kg CO2)"
         << setw(20) << "Avg per Resident"
         << "\n";

    cout << string(82, '-') << "\n";

    for (int c = 0; c < 3; c++) {

        double avg =
            (stats[c].count > 0
             ? stats[c].total / stats[c].count
             : 0);

        cout << left
             << setw(28) << cityNames[c]
             << setw(12) << stats[c].count
             << setw(22) << stats[c].total
             << setw(20) << avg
             << "\n";
    }

    cout << "\n--- Emission by Mode (Cross-City) ---\n";

    cout << left << setw(15) << "Mode";

    for (int c = 0; c < 3; c++)
        cout << setw(22) << cityNames[c];

    cout << "\n" << string(81, '-') << "\n";

    for (int m = 0; m < TOTAL_MODES; m++) {

        bool anyData = false;

        for (int c = 0; c < 3; c++)
            if (stats[c].modeCount[m] > 0)
                anyData = true;

        if (!anyData) continue;

        cout << left << setw(15) << MODES[m];

        for (int c = 0; c < 3; c++) {

            if (stats[c].modeCount[m] > 0)
                cout << setw(22)
                     << stats[c].modeTotal[m];
            else
                cout << setw(22) << "N/A";
        }

        cout << "\n";
    }
}


// ============================================================
// 6. Insights & Recommendations
// ============================================================

inline void insightsAndRecommendations(
    Resident* cityA,
    Resident* cityB,
    Resident* cityC) {

    auto t1 = chrono::high_resolution_clock::now();

    Resident* cities[3] = { cityA, cityB, cityC };

    string cityNames[3] = {
        "City A (Metropolitan)",
        "City B (University Town)",
        "City C (Suburban/Rural)"
    };

    double cityTotal[3]              = {0};
    double groupEmission[3][5]       = {{0}};
    int    groupCount[3][5]          = {{0}};
    int    modeCount[3][TOTAL_MODES] = {{0}};
    int    modeTotalByGroup[5][TOTAL_MODES] = {{0}}; // per age group across all cities
    int    carCount[3]               = {0};
    int    bicycleCount[3]           = {0};

    // ── Algorithm 1: Linear Search O(n) ──────────────────────────
    // Single pass through each linked list to accumulate emission
    // totals, age group breakdowns, and transport mode counts.
    for (int c = 0; c < 3; c++) {
        Resident* curr = cities[c];
        while (curr) {
            double e = calculateEmission(curr);
            cityTotal[c] += e;

            int gIdx = getAgeGroupIndex(curr->age);
            if (gIdx != -1) {
                groupEmission[c][gIdx] += e;
                groupCount[c][gIdx]++;
            }

            int mIdx = getModeIndex(curr->mode);
            if (mIdx != -1) {
                modeCount[c][mIdx]++;
                if (gIdx != -1) modeTotalByGroup[gIdx][mIdx]++;
            }

            if (curr->mode == "Car")     carCount[c]++;
            if (curr->mode == "Bicycle") bicycleCount[c]++;

            curr = curr->next;
        }
    }

    // ── Algorithm 2: Linear Search O(k) — find max per group ─────
    // Scan mode counts per age group to find the most preferred
    // transport mode for each age group (cross-city).
    string groupPreferredMode[5] = {"-"};
    for (int g = 0; g < 5; g++) {
        int maxMode = 0;
        for (int m = 1; m < TOTAL_MODES; m++) {
            if (modeTotalByGroup[g][m] > modeTotalByGroup[g][maxMode])
                maxMode = m;
        }
        if (modeTotalByGroup[g][maxMode] > 0)
            groupPreferredMode[g] = MODES[maxMode];
    }

    // Aggregate group emissions across all cities for ranking
    double totalGroupEmission[5] = {0};
    int    totalGroupCount[5]    = {0};
    for (int g = 0; g < 5; g++) {
        for (int c = 0; c < 3; c++) {
            totalGroupEmission[g] += groupEmission[c][g];
            totalGroupCount[g]    += groupCount[c][g];
        }
    }

    // ── Algorithm 3: Insertion Sort O(k²), k=5 ───────────────────
    // Sort the 5 age groups by total emission (descending) so the
    // output ranks groups from highest to lowest emitter.
    int sortedIdx[5] = {0, 1, 2, 3, 4};
    for (int i = 1; i < 5; i++) {
        int key = sortedIdx[i];
        int j   = i - 1;
        while (j >= 0 && totalGroupEmission[sortedIdx[j]] < totalGroupEmission[key]) {
            sortedIdx[j + 1] = sortedIdx[j];
            j--;
        }
        sortedIdx[j + 1] = key;
    }

    // ── City summary table ────────────────────────────────────────
    int    highestGroup[3]    = {0};
    double highestEmission[3] = {0};
    string preferredMode[3]   = {"-"};

    for (int c = 0; c < 3; c++) {
        for (int g = 0; g < 5; g++) {
            if (groupEmission[c][g] > highestEmission[c]) {
                highestEmission[c] = groupEmission[c][g];
                highestGroup[c]    = g;
            }
        }
        int maxMode = 0;
        for (int m = 1; m < TOTAL_MODES; m++) {
            if (modeCount[c][m] > modeCount[c][maxMode])
                maxMode = m;
        }
        if (modeCount[c][maxMode] > 0)
            preferredMode[c] = MODES[maxMode];
    }

    cout << "\n============================================================\n";
    cout << "  Insights & Recommendations [Linked List]\n";
    cout << "  Algorithms: Linear Search O(n) + Insertion Sort O(k^2)\n";
    cout << "============================================================\n";
    cout << fixed << setprecision(2);
    cout << left
         << setw(26) << "City"
         << setw(22) << "Total Emission"
         << setw(36) << "Highest Emitting Group"
         << setw(16) << "Preferred Mode"
         << setw(10) << "Car"
         << setw(10) << "Bicycle" << "\n";
    cout << string(120, '-') << "\n";

    for (int c = 0; c < 3; c++) {
        cout << left
             << setw(26) << cityNames[c]
             << setw(22) << cityTotal[c]
             << setw(36) << getAgeGroupCategory(highestGroup[c])
             << setw(16) << preferredMode[c]
             << setw(10) << carCount[c]
             << setw(10) << bicycleCount[c] << "\n";
    }

    // ── Age group ranking table (sorted by emission, descending) ──
    cout << "\n--- Age Group Emission Ranking (Insertion Sort, High to Low) ---\n";
    cout << "    Note: Insertion Sort chosen here to demonstrate structure-specific\n";
    cout << "    implementation on linked list data; not for performance comparison.\n";
    cout << left
         << setw(8)  << "Rank"
         << setw(10) << "Age"
         << setw(36) << "Category"
         << setw(20) << "Total Emission"
         << setw(12) << "Residents"
         << setw(20) << "Avg Emission"
         << setw(18) << "Preferred Mode" << "\n";
    cout << string(124, '-') << "\n";

    for (int i = 0; i < 5; i++) {
        int g = sortedIdx[i];
        if (totalGroupCount[g] == 0) continue;
        double avg = totalGroupEmission[g] / totalGroupCount[g];
        cout << left
             << setw(8)  << (i + 1)
             << setw(10) << getAgeGroupLabel(g)
             << setw(36) << getAgeGroupCategory(g)
             << setw(20) << totalGroupEmission[g]
             << setw(12) << totalGroupCount[g]
             << setw(20) << avg
             << setw(18) << groupPreferredMode[g] << "\n";
    }

    // ── Policy recommendations ────────────────────────────────────
    cout << "\n--- Policy Recommendations ---\n";
    cout << string(60, '-') << "\n";

    double maxEmission = cityTotal[0];
    double minEmission = cityTotal[0];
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
            cout << "  - High total emissions ("
                 << cityTotal[c] << " kg CO2). Urgent policy action needed.\n";
        else if (cityTotal[c] == minEmission)
            cout << "  - Low emissions ("
                 << cityTotal[c] << " kg CO2). Good progress, maintain current policies.\n";
        else
            cout << "  - Moderate emissions ("
                 << cityTotal[c] << " kg CO2). Continue monitoring and promoting green transport.\n";
    }
    cout << string(60, '-') << "\n";

    auto t2 = chrono::high_resolution_clock::now();
    long long us = chrono::duration_cast<chrono::microseconds>(t2 - t1).count();
    printLinkedFooter(us, cityA, cityB, cityC);
}

#endif