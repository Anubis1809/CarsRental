#include <iostream>
#include <fstream>
#include <vector>
#include "json.hpp"  // Include nlohmann/json header

using namespace std;
using json = nlohmann::json;

struct Car {
    string brand;
    string name;
    string model;
    string color;
    string plate_num;
    double rentperday;
    bool availability;
    int id;
};

// Function to load cars from JSON file
vector<Car> loadCarsFromFile(const string& filename) {
    vector<Car> cars;
    ifstream inFile(filename);
    if (!inFile) {
        cout << "No existing JSON file found. Starting with empty inventory." << endl;
        return cars;
    }
    json j;
    inFile >> j;
    inFile.close();

    // Convert JSON array to vector<Car> using index loop
    for (int i = 0; i < j.size(); i++) {
        Car car;
        car.brand = j[i].value("brand", "");
        car.name = j[i].value("name", "");
        car.model = j[i].value("model", "");
        car.color = j[i].value("color", "");
        car.plate_num = j[i].value("plate_num", "");
        car.rentperday = j[i].value("rentperday", 0.0);
        car.availability = j[i].value("availability", true);
        car.id = j[i].value("id", 0);
        cars.push_back(car);
    }
    return cars;
}

// Function to save cars to JSON file
void saveCarsToFile(const vector<Car>& cars, const string& filename) {
    json j = json::array();
    // Use index loop to iterate over cars
    for (int i = 0; i < cars.size(); i++) {
        json carJson = {
            {"brand", cars[i].brand},
            {"name", cars[i].name},
            {"model", cars[i].model},
            {"color", cars[i].color},
            {"plate_num", cars[i].plate_num},
            {"rentperday", cars[i].rentperday},
            {"availability", cars[i].availability},
            {"id", cars[i].id}
        };
        j.push_back(carJson);
    }

    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error saving to JSON file!" << endl;
        return;
    }
    outFile << j.dump(4);
    outFile.close();
}

// Function to display inventory
void displayInventory(const vector<Car>& cars, bool showAvailableOnly = false) {
    cout << "\n--- Car Inventory ---" << endl;
    // Use index loop to iterate over cars
    for (int i = 0; i < cars.size(); i++) {
        if (!showAvailableOnly || cars[i].availability) {
            cout << "ID: " << cars[i].id << " | " << cars[i].brand << " " << cars[i].name << " " << cars[i].model
                << " | Color: " << cars[i].color << " | Plate: " << cars[i].plate_num
                << " | Rent/Day: $" << cars[i].rentperday
                << " | Available: " << (cars[i].availability ? "Yes" : "No") << endl;
        }
    }
    if (showAvailableOnly && cars.empty()) {
        cout << "No available cars." << endl;
    }
}

// Function to process a new rental
void processRental(vector<Car>& cars) {
    int id;
    cout << "Enter car ID to rent: ";
    cin >> id;
    // Use index loop to find and update car
    for (int i = 0; i < cars.size(); i++) {
        if (cars[i].id == id) {
            if (cars[i].availability) {
                cars[i].availability = false;
                cout << "Rental processed for " << cars[i].brand << " " << cars[i].name << "." << endl;
                saveCarsToFile(cars, "cars.json");
                return;
            }
            else {
                cout << "Car is already rented." << endl;
                return;
            }
        }
    }
    cout << "Car ID not found." << endl;
}

// Function to return a rented car
void returnCar(vector<Car>& cars) {
    int id;
    cout << "Enter car ID to return: ";
    cin >> id;
    // Use index loop to find and update car
    for (int i = 0; i < cars.size(); i++) {
        if (cars[i].id == id) {
            if (!cars[i].availability) {
                cars[i].availability = true;
                cout << "Car returned: " << cars[i].brand << " " << cars[i].name << "." << endl;
                saveCarsToFile(cars, "cars.json");
                return;
            }
            else {
                cout << "Car is already available." << endl;
                return;
            }
        }
    }
    cout << "Car ID not found." << endl;
}

int main() {
    vector<Car> cars = loadCarsFromFile("cars.json");

    int choice;
    do {
        cout << "\n--- Car Rental Menu ---" << endl;
        cout << "1. View all cars" << endl;
        cout << "2. View available cars only" << endl;
        cout << "3. Process new rental" << endl;
        cout << "4. Return a car" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            displayInventory(cars, false);
            break;
        case 2:
            displayInventory(cars, true);
            break;
        case 3:
            processRental(cars);
            break;
        case 4:
            returnCar(cars);
            break;
        case 5:
            cout << "Exiting..." << endl;
            break;
        default:
            cout << "Invalid choice. Try again." << endl;
        }
    } while (choice != 5);

    return 0;
}