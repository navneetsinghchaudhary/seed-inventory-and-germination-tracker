#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
using namespace std;

class SeedLot {
    string seedType;
    int quantity;
    double germination;
    const double threshold;

public:
    SeedLot() : quantity(0), germination(0), threshold(80.0) {}

    void setDetails(string name, int qty, double result) {
        if (qty <= 0 || result < 0 || result > 100)
            throw invalid_argument("Invalid quantity or germination percentage.");

        seedType = name;
        quantity = qty;
        germination = result;
    }

    bool isAcceptable() const {
        return germination >= threshold;
    }

    void display() const {
        cout << seedType << "\t" << quantity << "\t"
             << germination << "%\t"
             << (isAcceptable() ? "Acceptable" : "Retest") << '\n';
    }

    void save(ofstream &file) const {
        file << seedType << " " << quantity << " " << germination << '\n';
    }

    void load(ifstream &file) {
        string name;
        int qty;
        double result;

        if (file >> name >> qty >> result)
            setDetails(name, qty, result);
    }
};

class Inventory {
    SeedLot lots[100];
    int count;

public:
    Inventory() : count(0) {}

    void addSeed() {
        if (count == 100)
            throw runtime_error("Inventory is full.");

        string name;
        int qty;
        double result;

        cout << "Seed type (one word): ";
        cin >> name;
        cout << "Quantity (kg): ";
        cin >> qty;
        cout << "Germination (%): ";
        cin >> result;

        lots[count].setDetails(name, qty, result);
        count++;
        cout << "Seed lot added.\n";
    }

    void report() const {
        if (count == 0) {
            cout << "No seed records found.\n";
            return;
        }

        cout << "\nSeed Type\tQuantity\tGermination\tStatus\n";
        for (int i = 0; i < count; i++)
            lots[i].display();
    }

    void saveToFile() const {
        ofstream file("seeds.txt");
        if (!file)
            throw runtime_error("Cannot open seeds.txt for saving.");

        for (int i = 0; i < count; i++)
            lots[i].save(file);

        cout << "Records saved to seeds.txt\n";
    }

    void loadFromFile() {
        ifstream file("seeds.txt");
        if (!file)
            return; // File is created when records are first saved.

        string name;
        int qty;
        double result;

        while (count < 100 && file >> name >> qty >> result) {
            try {
                lots[count].setDetails(name, qty, result);
                count++;
            } catch (const exception &) {
                cout << "Invalid record skipped from seeds.txt.\n";
            }
        }
    }
};

int main() {
    Inventory inventory;
    inventory.loadFromFile();

    int choice;
    do {
        cout << "\n--- Seed Inventory & Germination Tracker ---\n";
        cout << "1. Add seed lot\n2. Show inventory report\n3. Save and exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a number.\n";
            continue;
        }

        try {
            if (choice == 1)
                inventory.addSeed();
            else if (choice == 2)
                inventory.report();
            else if (choice == 3)
                inventory.saveToFile();
            else
                cout << "Invalid choice.\n";
        } catch (const exception &e) {
            cout << "Error: " << e.what() << '\n';
        }
    } while (choice != 3);

    return 0;
}
