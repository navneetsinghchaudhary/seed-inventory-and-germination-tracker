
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
    // Default constructor
    SeedLot() : quantity(0), germination(0), threshold(80.0) {}

    // Set seed details
    void setDetails(string name, int qty, double result) {
        if (qty <= 0 || result < 0 || result > 100)
            throw invalid_argument("Invalid quantity or germination percentage.");

        seedType = name;
        quantity = qty;
        germination = result;
    }

    // Check germination quality
    bool isAcceptable() const {
        return germination >= threshold;
    }

    // Display seed details
    void display() const {
        cout << "Seed Type: " << seedType << endl;
        cout << "Quantity: " << quantity << " kg" << endl;
        cout << "Germination: " << germination << "%" << endl;
        cout << "Status: "
             << (isAcceptable() ? "Acceptable" : "Retest") << endl;
        cout << "----------------------" << endl;
    }

    // Save seed details
    void save(ofstream &file) const {
        file << seedType << " " << quantity << " "
             << germination << endl;
    }
};

class Inventory {
    SeedLot lots[100];
    int count;

public:
    // Default constructor
    Inventory() : count(0) {}

    // Add seed lot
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

        cout << "Seed lot added successfully!" << endl;
    }

    // Show inventory report
    void report() const {
        if (count == 0) {
            cout << "No seed records found." << endl;
            return;
        }

        cout << "\n--- Inventory Report ---\n";

        for (int i = 0; i < count; i++) {
            lots[i].display();
        }
    }

    // Save records to file
    void saveToFile() const {
        ofstream file("seeds.txt");

        if (!file)
            throw runtime_error("Cannot open file.");

        for (int i = 0; i < count; i++) {
            lots[i].save(file);
        }

        cout << "Records saved successfully!" << endl;
    }

    // Load records from file
    void loadFromFile() {
        ifstream file("seeds.txt");

        if (!file)
            return;

        string name;
        int qty;
        double result;

        while (count < 100 && file >> name >> qty >> result) {
            try {
                lots[count].setDetails(name, qty, result);
                count++;
            }
            catch (const exception &) {
                cout << "Invalid record skipped from file." << endl;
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
        cout << "1. Add seed lot" << endl;
        cout << "2. Show inventory report" << endl;
        cout << "3. Save and exit" << endl;
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a number." << endl;
            continue;
        }

        try {
            if (choice == 1) {
                inventory.addSeed();
            }
            else if (choice == 2) {
                inventory.report();
            }
            else if (choice == 3) {
                inventory.saveToFile();
            }
            else {
                cout << "Invalid choice." << endl;
            }
        }
        catch (const exception &e) {
            cout << "Error: " << e.what() << endl;
        }

    } while (choice != 3);

    return 0;
}

