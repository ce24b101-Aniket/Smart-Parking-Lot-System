#include <bits/stdc++.h>
using namespace std;

// Class representing a Vehicle
class Vehicle {
public:
    string plateNumber;
    string type; // e.g., Car, Bike

    Vehicle(string p, string t) : plateNumber(p), type(t) {}
};

// Class representing a Parking Slot
class Slot {
public:
    int id;
    bool isOccupied;
    Vehicle* vehicle;

    Slot(int i) {
        id = i;
        isOccupied = false;
        vehicle = nullptr;
    }
};

// Class to Manage the Parking Lot
class ParkingLot {
private:
    vector<Slot> slots;
    int capacity;

public:
    ParkingLot(int cap) {
        capacity = cap;
        for (int i = 1; i <= capacity; i++) {
            slots.push_back(Slot(i));
        }
    }

    void parkVehicle(string plate, string type) {
        for (int i = 0; i < capacity; i++) {
            if (!slots[i].isOccupied) {
                slots[i].vehicle = new Vehicle(plate, type);
                slots[i].isOccupied = true;
                cout << "Vehicle " << plate << " parked at slot " << slots[i].id << endl;
                return;
            }
        }
        cout << "Sorry, Parking Lot is Full!" << endl;
    }

    void removeVehicle(string plate) {
        for (int i = 0; i < capacity; i++) {
            if (slots[i].isOccupied && slots[i].vehicle->plateNumber == plate) {
                delete slots[i].vehicle;
                slots[i].vehicle = nullptr;
                slots[i].isOccupied = false;
                cout << "Vehicle " << plate << " has left. Slot " << slots[i].id << " is now free." << endl;
                cout << "Parking Fee: Rs. 50" << endl; // Simplified flat fee
                return;
            }
        }
        cout << "Vehicle not found!" << endl;
    }

    void displayStatus() {
        cout << "\n--- Current Parking Status ---\n";
        for (int i = 0; i < capacity; i++) {
            cout << "Slot " << slots[i].id << ": " << (slots[i].isOccupied ? "Occupied (" + slots[i].vehicle->plateNumber + ")" : "Empty") << endl;
        }
    }
};

int main() {
    ParkingLot myLot(5); // Creating a parking lot with 5 slots

    myLot.parkVehicle("TN-01-AB-1234", "Car");
    myLot.parkVehicle("TN-07-XY-9999", "Bike");
    
    myLot.displayStatus();

    myLot.removeVehicle("TN-01-AB-1234");
    
    myLot.displayStatus();

    return 0;
}