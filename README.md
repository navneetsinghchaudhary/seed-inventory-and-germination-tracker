# 🌱 Seed Inventory & Germination Tracker

![C++](https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Console](https://img.shields.io/badge/Platform-Console-4B8BBE?style=flat-square)
![Build](https://img.shields.io/badge/Build-g%2B%2B-F34B7D?style=flat-square)
![Threshold](https://img.shields.io/badge/Germination%20Threshold-80%25-E8A33D?style=flat-square)
![Status](https://img.shields.io/badge/Status-Active-2ECC71?style=flat-square)

A C++ console application that helps manage seed stock and check seed
quality. Add seed details, view the inventory, and save records so they
load again the next time the program runs.

---

## 📋 What the Program Does

1. Loads previously saved seed records from `seeds.txt`, if the file exists.
2. Shows a menu to add a seed, view the inventory, or save and exit.
3. Takes the seed name, quantity in kg, and germination percentage as input.
4. Checks the entered values before storing the record.
5. Checks seed quality against an **80% germination threshold**.
6. Saves all current records to `seeds.txt` when the user selects **Save and exit**.

> 💡 The project statement doesn't give a fixed threshold value — this
> version uses **80%** as the chosen example threshold.

### 🚦 Quality Check

| Germination | Status |
|:---:|:---:|
| **≥ 80%** | ![Acceptable](https://img.shields.io/badge/-Acceptable-2ECC71?style=flat-square) |
| **< 80%** | ![Retest](https://img.shields.io/badge/-Retest-E8A33D?style=flat-square) |

---

## 🔁 Program Flow

```mermaid
flowchart TD
    A([Start]) --> B{seeds.txt exists?}
    B -- Yes --> C[loadFromFile — validate & load records]
    B -- No --> D[Start with empty inventory]
    C --> E[[Show Menu]]
    D --> E
    E --> F{Choice}
    F -- 1 --> G[addSeed — validate input, store lot]
    F -- 2 --> H[report — display all lots & status]
    F -- 3 --> I[saveToFile — write seeds.txt]
    G --> E
    H --> E
    I --> J([Exit])

    style A fill:#2ECC71,color:#fff,stroke:none
    style J fill:#E74C3C,color:#fff,stroke:none
    style E fill:#4B8BBE,color:#fff,stroke:none
    style G fill:#DFF3E5,stroke:#2ECC71
    style H fill:#DDEBF7,stroke:#4B8BBE
    style I fill:#FCEFD9,stroke:#E8A33D
```

---

## 🏗️ Code Structure

```mermaid
classDiagram
    class SeedLot {
      -string seedType
      -float quantity
      -float germination
      -float threshold = 80
      +setDetails()
      +isAcceptable() bool
      +display()
      +save()
    }
    class Inventory {
      -SeedLot lots[100]
      -int count
      +addSeed()
      +report()
      +saveToFile()
      +loadFromFile()
    }
    Inventory "1" o-- "0..100" SeedLot : stores
```

### `SeedLot` Class
Represents one seed lot.

| Member | Description |
|---|---|
| `seedType` | Name of the seed |
| `quantity` | Amount of seed in kg |
| `germination` | Germination percentage |
| `threshold` | Fixed quality threshold of 80% |

| Function | Purpose |
|---|---|
| `setDetails()` | Checks the quantity and percentage, then stores the details |
| `isAcceptable()` | Checks whether germination is at least 80% |
| `display()` | Prints the details and status of one seed lot |
| `save()` | Writes one seed lot's details to the file |

### `Inventory` Class
Manages all seed lot records.

| Member | Description |
|---|---|
| `lots[100]` | Stores up to 100 `SeedLot` objects |
| `count` | Keeps track of how many records are currently stored |

| Function | Purpose |
|---|---|
| `addSeed()` | Takes input and adds a new seed lot to the next available position |
| `report()` | Displays all stored seed lots |
| `saveToFile()` | Writes all current records to `seeds.txt` |
| `loadFromFile()` | Reads saved records on startup and checks them before adding them |

### `main()` Function
Creates an `Inventory` object, loads old records, and repeatedly displays the
menu. Based on the user's choice, it calls `addSeed()`, `report()`, or
`saveToFile()`. The program exits after saving when option 3 is selected.

---

## ✅ Input Rules

- ☑️ Seed name must be entered as **one word** in this version.
- ☑️ Quantity must be **greater than zero**.
- ☑️ Germination must be **between 0 and 100**.
- ☑️ The inventory can hold a **maximum of 100** seed lots.
- ☑️ Invalid values show an error message instead of being stored.

---

## 🖥️ Example

**Input**
```text
Seed type: Wheat
Quantity (kg): 100
Germination (%): 90
```

**Report**
```text
Seed Type: Wheat
Quantity: 100 kg
Germination: 90%
Status: Acceptable
```

> If the germination percentage is `65`, the status will be `Retest`.

---

## 📂 Project Files

| File | Purpose |
|---|---|
| `main.cpp` | Contains the complete C++ program |
| `README.md` | Explains the project and its code |
| `seeds.txt` | Stores seed records when the user saves and exits (created automatically) |

---

## ▶️ How to Run

Using a C++ compiler:

```bash
g++ main.cpp -o seed_tracker
./seed_tracker
```

On Windows, run `seed_tracker.exe`, or compile and run `main.cpp` using
your C++ IDE.

---

## 🧭 Menu Options

| Option | Action |
|:---:|---|
| **1** | ➕ Add a new seed lot |
| **2** | 📊 Show the inventory report |
| **3** | 💾 Save all records and exit |
