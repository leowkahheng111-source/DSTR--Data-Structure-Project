#ifndef DATA_HPP
#define DATA_HPP

#include <string>
using namespace std;

struct Resident {
    string id;
    int age;
    string mode;
    double distance;
    double factor;
    int days;
    Resident* next;
};

inline int getAgeGroupIndex(int age) {
    if (age >= 6  && age <= 17) return 0;
    if (age >= 18 && age <= 25) return 1;
    if (age >= 26 && age <= 45) return 2;
    if (age >= 46 && age <= 60) return 3;
    if (age >= 61)              return 4;
    return -1;
}

inline string getAgeGroupLabel(int idx) {
    switch(idx) {
        case 0: return "6-17";
        case 1: return "18-25";
        case 2: return "26-45";
        case 3: return "46-60";
        case 4: return "61-100";
        default: return "Unknown";
    }
}

inline string getAgeGroupCategory(int idx) {
    switch(idx) {
        case 0: return "Children & Teenagers";
        case 1: return "University Students / Young Adults";
        case 2: return "Working Adults (Early Career)";
        case 3: return "Working Adults (Late Career)";
        case 4: return "Senior Citizens / Retirees";
        default: return "Unknown";
    }
}

const int TOTAL_MODES = 6;
const string MODES[TOTAL_MODES] = {
    "Car", "Bus", "Bicycle", "Walking", "School Bus", "Carpool"
};

inline int getModeIndex(const string& mode) {
    for (int i = 0; i < TOTAL_MODES; i++)
        if (MODES[i] == mode) return i;
    return -1;
}

#endif
