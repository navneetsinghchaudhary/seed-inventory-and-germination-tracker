# Seed Inventory & Germination Tracker

## About the Project

Seed Inventory & Germination Tracker is a C++ console application that
helps manage seed stock and check seed quality. A user can add seed
details, view the inventory, and save records so they can be loaded the
next time the program runs.

## What the Program Does

1.  Loads previously saved seed records from `seeds.txt`, if the file
    exists.
2.  Shows a menu to add a seed, view the inventory, or save and exit.
3.  Takes the seed name, quantity in kg, and germination percentage as
    input.
4.  Checks the entered values before storing the record.
5.  Checks seed quality using an 80% germination threshold:
    -   **80% or above:** Acceptable
    -   **Below 80%:** Retest
6.  Saves all current records to `seeds.txt` when the user selects
    **Save and exit**.

*The project statement does not give a fixed threshold value. This
version uses 80% as the chosen example threshold.*

## Code Structure

### `SeedLot` Class

This class represents one seed lot. It stores: - `seedType` -- name of
the seed - `quantity` -- amount of seed in kg - `germination` --
germination percentage - `threshold` -- fixed quality threshold of 80%

Its functions: - `setDetails()` checks the quantity and percentage, then
stores the details. - `isAcceptable()` checks whether germination is at
least 80%. - `display()` prints the details and status of one seed
lot. - `save()` writes one seed lot's details to the file.

### `Inventory` Class

This class manages all seed lot records.

-   `lots[100]` stores up to 100 `SeedLot` objects.
-   `count` keeps track of how many records are currently stored.

Its functions: - `addSeed()` takes input and adds a new seed lot to the
next available position. - `report()` displays all stored seed lots. -
`saveToFile()` writes all current records to `seeds.txt`. -
`loadFromFile()` reads saved records when the program starts and checks
them before adding them to the inventory.

### `main()` Function

The program starts here. It creates an `Inventory` object, loads old
records, and repeatedly displays the menu. Based on the user's choice,
it calls `addSeed()`, `report()`, or `saveToFile()`. The program exits
after saving when option 3 is selected.

## Input Rules

-   Seed name must be entered as one word in this version.
-   Quantity must be greater than zero.
-   Germination must be between 0 and 100.
-   The inventory can hold a maximum of 100 seed lots.
-   Invalid values show an error message instead of being stored.

## Example

**Input**

``` text
Seed type: Wheat
Quantity (kg): 100
Germination (%): 90
```

**Report**

``` text
Seed Type: Wheat
Quantity: 100 kg
Germination: 90%
Status: Acceptable
```

If the germination percentage is `65`, the status will be `Retest`.

## Project Files

-   `main.cpp` -- contains the complete C++ program.
-   `README.md` -- explains the project and its code.
-   `seeds.txt` -- stores seed records when the user saves and exits.
    The program creates this file if it does not already exist.

## How to Run

Using a C++ compiler:

``` bash
g++ main.cpp -o seed_tracker
./seed_tracker
```

On Windows, run `seed_tracker.exe`, or compile and run `main.cpp` using
your C++ IDE.

## Menu Options

  Option   Action
  -------- ---------------------------
  1        Add a new seed lot
  2        Show the inventory report
  3        Save all records and exit
