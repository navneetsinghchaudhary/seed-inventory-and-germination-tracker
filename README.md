# Seed Inventory & Germination Tracker (P176)

**Course:** Object Oriented Programming Lab  
**Domain:** Agriculture Management  
**Language:** C++ (Console Application)

## 1. Project Overview

This project manages seed stock. The user can add seed lots, enter their quantity and germination percentage, and check whether each lot is acceptable or needs retesting.

The program saves records in `seeds.txt` and loads them again when it starts.

## 2. Main Features

- Add seed type, quantity (kg), and germination percentage.
- Check seed quality using a germination threshold.
- Show lots as **Acceptable** or **Retest**.
- Save records to `seeds.txt`.
- Load previously saved records at startup.
- Reject invalid values using exception handling.

## 3. Classes Used

### `SeedLot` — stores one seed lot

**Data members:**
- `seedType` — name/type of seed.
- `quantity` — seed quantity in kg.
- `germination` — germination percentage.
- `threshold` — constant minimum germination percentage (80%).

**Member functions:**
- `setDetails()` — validates and stores seed details.
- `isAcceptable() const` — returns true if germination is at least the threshold.
- `display() const` — displays the seed details and status.
- `save()` — writes one seed lot to the file.

### `Inventory` — manages all seed lots

**Data members:**
- `lots[100]` — array that stores up to 100 `SeedLot` objects.
- `count` — number of seed lots currently stored.

**Member functions:**
- `addSeed()` — takes details from the user and adds a lot.
- `report() const` — displays all seed lots.
- `saveToFile() const` — saves all lots in `seeds.txt`.
- `loadFromFile()` — loads saved lots when the program starts.

## 4. How the Program Works

1. An `Inventory` object is created.
2. `loadFromFile()` checks for `seeds.txt` and loads old records if available.
3. The menu lets the user add a seed lot, view the report, or save and exit.
4. `setDetails()` checks the entered quantity and germination percentage.
5. `isAcceptable()` compares the germination percentage with the threshold.
6. The report displays **Acceptable** or **Retest** for each lot.
7. Selecting **Save and exit** writes all current records to `seeds.txt`.

## 5. Germination Logic

The code uses **80%** as its example threshold:

- Germination **80% or above** → Acceptable
- Germination **below 80%** → Retest

The original P176 problem statement does not specify an exact percentage. The value 80% is an implementation choice and can be changed if the teacher gives a different threshold.

## 6. OOP Concepts Used

| OOP concept | How it is used |
|---|---|
| Classes & Objects | `SeedLot` and `Inventory` are classes; objects store and manage data. |
| Constructors | `SeedLot()` initializes the lot and threshold; `Inventory()` initializes `count`. |
| Constant Member | `const double threshold` is fixed when a `SeedLot` object is created. |
| Const Member Functions | `isAcceptable()`, `display()`, `report()`, and `saveToFile()` do not modify object data. |
| Array of Objects | `SeedLot lots[100]` stores multiple seed-lot objects. |
| File Handling | `ifstream` reads records; `ofstream` writes records. |
| Exception Handling | `throw` reports invalid input; `try-catch` handles errors. |

## 7. Important Code Logic in Simple Words

- **Constructor:** Runs automatically when an object is created and initializes its starting values.
- **Constant member:** `threshold` cannot be changed after the object is constructed.
- **Const function:** The `const` after a function name means that function promises not to modify the object's data.
- **Array of objects:** `lots[100]` creates space for 100 seed-lot objects.
- **File writing:** `ofstream` writes seed details to `seeds.txt`.
- **File reading:** `ifstream` reads saved details when the program starts.
- **Exception handling:** Invalid quantity or germination values cause an exception; `catch` displays the error instead of abruptly stopping the menu.

## 8. Validation Rules

- Quantity must be greater than zero.
- Germination must be between 0 and 100.
- Maximum inventory capacity is 100 seed lots.
- Enter seed type as one word, such as `Wheat` or `Mustard`.

## 9. Sample Output

```text
--- Seed Inventory & Germination Tracker ---
1. Add seed lot
2. Show inventory report
3. Save and exit
Enter choice: 1
Seed type (one word): Wheat
Quantity (kg): 50
Germination (%): 92
Seed lot added.

Enter choice: 2

Seed Type   Quantity   Germination   Status
Wheat       50         92%           Acceptable
```

If germination is 65%, the status will be `Retest`.

## 10. Files Used

- `main.cpp` — contains the complete C++ program.
- `seeds.txt` — stores seed type, quantity, and germination percentage. It is created when records are saved.

## 11. How to Compile and Run

Using g++:

```bash
g++ main.cpp -o tracker
./tracker
```

On Windows:

```bash
g++ main.cpp -o tracker.exe
tracker.exe
```

## 12. Short Explanation for the Teacher

My project is a Seed Inventory and Germination Tracker. It has two classes: `SeedLot` stores the details of one seed lot, and `Inventory` manages multiple seed lots using an array of objects. A constant data member stores the germination threshold, and const member functions check seed quality and display reports. The program uses file handling to save and reload records from `seeds.txt`. Exception handling is used to reject invalid quantity and germination values.

## 13. Important Notes

- The implementation covers the P176 requirements: constant members, const functions, file handling, array of objects, and exception handling.
- The 80% germination threshold is an example because P176 does not give a fixed value.
- The program supports up to 100 lots and one-word seed names.
- New records are saved when the user selects **Save and exit**. If the program is closed without saving, newly added records may be lost.
