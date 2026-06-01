# Parking Lot System — Copy Constructor (C++ OOP)

Simulates a parking lot with vehicles and parking spots, focusing on correct implementation of the copy constructor and deep copy semantics in C++.

## Tech Stack

- **Language:** C++17
- **Concepts:** Copy constructor, deep copy vs shallow copy, Rule of Three, dynamic memory management

## Key Concepts

- `ParkingSpot`: represents a single space (occupied, vehicle reference)
- `ParkingLot`: array of `ParkingSpot` objects, manages parking/unparking
- `Vehicle`: owns data that must be deep-copied
- **Deep copy**: custom copy constructor ensures `ParkingLot(const ParkingLot&)` duplicates all heap-allocated data without aliasing
- Rule of Three: copy constructor, copy assignment operator, destructor implemented together

## Project Structure

```
cpp-oop-parking-lot-copy-constructor/
├── main.cpp
├── parking_lot.h / parking_lot.cpp
├── parking_spot.h / parking_spot.cpp
└── vehicle.h / vehicle.cpp
```

## How to Build & Run

```bash
g++ -std=c++17 -o parking_lot main.cpp parking_lot.cpp parking_spot.cpp vehicle.cpp
./parking_lot
```

## Why Copy Constructors Matter

Forgetting to implement a deep copy constructor leads to two objects sharing the same heap memory — modifying one silently corrupts the other. This project demonstrates the problem and its solution.

## Building

Requires a C++17-compatible compiler (GCC 9+ or Clang 10+).

```bash
# Compile
g++ -std=c++17 -O2 -Wall -o main main.cpp

# Or with CMake (if CMakeLists.txt is present)
cmake -B build && cmake --build build
```

No external libraries required — standard library only.
