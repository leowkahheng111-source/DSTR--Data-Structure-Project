# DSTR - Data Structure Project: Carbon Emission Analysis System

## 📋 Project Overview

This is a **Data Structure and Algorithms (DSTR)** group assignment project that implements a comprehensive **Carbon Emission Analysis System** for three cities' commuting patterns. The system analyzes transportation data and calculates carbon emissions based on different modes of transportation and demographic factors.

### 🎯 Project Goal
Compare and analyze the efficiency of different data structures (Linked Lists vs Circular Arrays) in handling and processing real-world commuting and emissions data across multiple cities.

---

## 📊 Project Features

### Core Functionality
- **Data Structures Implementation**:
  - ✅ Linked List implementation for sequential data storage
  - ✅ Circular Array implementation for circular buffer storage
  
- **Data Analysis**:
  - 📈 Carbon emission calculations based on transportation mode and distance
  - 👥 Age-group based analysis (6-17, 18-25, 26-45, 46-60, 61+)
  - 🚗 Transportation mode analysis (Car, Bus, Bicycle, Walking, School Bus, Carpool)
  - 📊 Comparative analysis between data structures
  
- **Advanced Features**:
  - 🔍 Search and filter operations
  - 📑 Sorting and performance analysis
  - 📋 Insights & recommendations based on data patterns
  - ⏱️ Performance comparison between Linked Lists and Circular Arrays

### 🏙️ Datasets
The project includes data from three cities:
- **City A** (`dataset1-cityA.csv`) - Contains commuting records
- **City B** (`dataset2-cityB.csv`) - Contains commuting records  
- **City C** (`dataset3-cityC.csv`) - Contains commuting records

Each dataset includes:
- Resident ID
- Age
- Transportation Mode
- Distance (in km)
- Emission Factor
- Days per week

---

## 📁 Project Structure

```
Group_Assignment_v11/
├── main.cpp                      # Main entry point and menu system
├── data.hpp                      # Data structure definitions (Resident struct)
├── linkedList.hpp                # Linked List implementation
├── arrayImpl.hpp                  # Circular Array implementation
├── fileReader.hpp                # CSV file reading utilities
├── comparison.hpp                # Comparison functions between data structures
├── emission.hpp                  # Emission calculation and analysis
├── memoryUtils.hpp               # Memory management utilities
├── dataset1-cityA.csv            # City A commuting data
├── dataset2-cityB.csv            # City B commuting data
├── dataset3-cityC.csv            # City C commuting data
└── main.exe                      # Compiled executable
```

---

## 🔧 Technical Details

### Data Structures
1. **Linked List**: Dynamic memory allocation, efficient insertions/deletions
2. **Circular Array**: Fixed size array with circular pointer logic, cache-friendly

### Core Data Type
```cpp
struct Resident {
    string id;           // Unique identifier
    int age;            // Age of resident
    string mode;        // Transportation mode
    double distance;    // Distance traveled (km)
    double factor;      // Emission factor
    int days;           // Days per week
    Resident* next;     // Pointer to next (for linked list)
};
```

### Transportation Modes (6 types)
- Car
- Bus
- Bicycle
- Walking
- School Bus
- Carpool

### Age Groups (5 categories)
- **6-17**: Children & Teenagers
- **18-25**: University Students / Young Adults
- **26-45**: Working Adults (Early Career)
- **46-60**: Working Adults (Late Career)
- **61+**: Senior Citizens / Retirees

---

## 🚀 How to Use

### Compilation
```bash
g++ -o main main.cpp
```

### Running the Program
```bash
./main
```
or
```bash
./main.exe
```

### Main Menu Options
1. **Linked List Program** - View and analyze data using linked lists
2. **Circular Array Program** - View and analyze data using circular arrays
3. **Linked List vs Circular Array Comparison** - Performance comparison
4. **Insights & Recommendations** - Data-driven insights and recommendations
5. **Sort Performance Analysis** - Compare sorting efficiency
6. **Exit** - Close the program

---

## 📈 Key Algorithms

### Sorting
- Bubble Sort
- Selection Sort
- Insertion Sort
- (Comparative analysis of performance)

### Search & Filter
- Linear search across datasets
- Filtering by age group
- Filtering by transportation mode
- Filtering by emission levels

### Analysis Functions
- Calculate total emissions by city
- Average emissions per age group
- Mode efficiency comparison
- Carbon footprint reduction recommendations

---

## 💡 Learning Outcomes

This project demonstrates:
- ✅ Implementation of fundamental data structures
- ✅ Memory management in C++
- ✅ Algorithm performance analysis
- ✅ Real-world data processing
- ✅ Comparative analysis of data structure trade-offs
- ✅ File I/O operations
- ✅ Object-oriented programming concepts

---

## 📝 Sample Data Format (CSV)

```
ID,Age,Mode,Distance,Factor,Days
RES001,25,Car,15.5,2.3,5
RES002,35,Bus,8.2,0.5,5
RES003,16,Walking,2.0,0.0,5
```

---

## 🔍 Performance Analysis

The project compares:
- **Time Complexity**: Insertion, deletion, search operations
- **Space Complexity**: Memory usage for linked lists vs arrays
- **Cache Performance**: Array locality vs pointer chasing
- **Sort Performance**: Different sorting algorithms on each structure

---

## 👥 Group Assignment

This is a collaborative group project for a Data Structures course. It applies theoretical concepts to a practical, real-world problem involving environmental data analysis.

### Key Deliverables
- Implementation of two data structures
- Analysis and comparison report
- Performance metrics and recommendations
- Interactive menu system for demonstration

---

## 📋 Requirements Met

- ✅ Multiple data structures implementation
- ✅ Real-world data processing
- ✅ Algorithm performance comparison
- ✅ Memory management
- ✅ File I/O operations
- ✅ User-friendly interface
- ✅ Comprehensive analysis capabilities

---

## 🛠️ Technologies Used

- **Language**: C++ (Standard Library)
- **Data Structures**: Linked Lists, Circular Arrays
- **File Format**: CSV
- **Input Method**: File-based data loading
- **Output**: Console-based reporting

---

## 📌 Notes

- The project uses dynamic memory allocation for linked lists
- Circular arrays have a fixed capacity
- All CSV files should be in the same directory as the executable
- Proper memory deallocation is implemented to prevent memory leaks

---

## 🎓 Educational Value

This project is ideal for learning:
- How different data structures perform in real scenarios
- Trade-offs between memory and performance
- Practical application of CS theory
- Importance of choosing the right data structure
- Environmental awareness through carbon emission analysis

---

**Version**: v11 (Latest Group Assignment)  
**Language**: C++ (100%)  
**Status**: ✅ Complete and Functional
