# Vehicle Rental Management System

A console-based Vehicle Rental Management System built with Qt 6 Core and C++, developed for COS2614 (Advanced Object-Oriented Programming).

## Overview

This is a menu-driven application for managing a fleet of rental vehicles. A user can add vehicles, search by ID, display all or only available vehicles, rent a vehicle, and return a vehicle. Vehicle data persists between runs using file storage, so the fleet state is never lost when the program closes.

The project was built to demonstrate the four core Object-Oriented Programming principles in a practical multi-file C++ application:

- **Encapsulation** — private data members with controlled access via getters/setters
- **Inheritance** — `Car` and `Motorcycle` both derive from a shared `Vehicle` base class
- **Polymorphism** — shared interface methods behave differently depending on vehicle type
- **Abstraction** — `Vehicle` is an abstract class exposing only what other parts of the program need

## Features

- Add a new Car or Motorcycle to the fleet
- Search for a vehicle by ID
- Display all vehicles, or filter to only available ones
- Rent a vehicle (blocked if already rented)
- Return a vehicle (blocked if it wasn't rented)
- Input validation on all numeric and ID fields
- Duplicate and empty vehicle ID prevention
- Persistent storage using `QFile` and `QTextStream`, saved to `vehicles.txt`

## Tech Stack

- C++17
- Qt 6 Core
- CMake (build system)

## Class Structure

`Vehicle` is the abstract base class, holding shared data (ID, brand, model, price per day, rental status) plus a pure virtual `typeName()` function that forces derived classes to identify themselves.

- **`Car`** adds `numberOfDoors` and `numberOfSeats`
- **`Motorcycle`** adds `engineCapacityCC`

`Console` handles all menu display, user input, validation, and file I/O, keeping the interaction logic separate from the class design.

## File Format

Vehicle records are stored in a pipe-separated text format:

```
Car|ID|Brand|Model|Price|IsRented|Doors|Seats
Motorcycle|ID|Brand|Model|Price|IsRented|EngineCC
```

Example:
```
Car|C001|Toyota|Corolla|450|0|4|5
Car|C002|BMW|320i|950|1|4|5
Motorcycle|M001|Yamaha|R3|350|0|321
```
`0` means available, `1` means currently rented.

## Screenshots

**Adding a vehicle**
![Adding a car](screenshots/adding-car.png)
![Adding a motorcycle](screenshots/adding-motorcycle.png)

**Duplicate ID prevention**
![Duplicate vehicle ID rejected](screenshots/duplicate-vehicle-id.png)

**Displaying vehicles**
![Display all and available vehicles](screenshots/display-all-vehicles.png)

**Searching by ID**
![Search vehicle by ID](screenshots/search-vehicle-by-id.png)

**Renting and returning**
![Renting a vehicle](screenshots/rent-vehicle.png)
![Returning a vehicle](screenshots/return-vehicle.png)

## How to Build and Run

This is a Qt Core console application (no GUI), built with CMake.

**Using Qt Creator:**
1. Open Qt Creator
2. File → Open File or Project
3. Select `CMakeLists.txt`
4. Configure using a Qt 6 kit, then build and run
5. In Run settings, enable "Run in terminal" since the program requires keyboard input

**Using CMake directly** (with Qt 6 installed):
```bash
mkdir build && cd build
cmake ..
cmake --build .
./Assignment_1_24965138
```

> Note: `vehicles.txt` is created automatically the first time data is saved. When run from Qt Creator, it's typically created inside the build folder rather than the project root.

## What I Learned

This project was my first time structuring a C++ program across multiple files with a clear separation between class design (`Vehicle`/`Car`/`Motorcycle`) and application logic (`Console`). Making `Vehicle` abstract forced me to think carefully about what belongs in a shared base class versus what's specific to a subclass, and working with `QFile`/`QTextStream` gave me hands-on experience with persistent state in a way a purely in-memory program doesn't require.
