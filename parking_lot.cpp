#include "parking_lot.h"
#include <iostream>

ParkingLot::ParkingLot(const string& name, int capacity) {
    cout << "[Creation] Parking Lot " << name << endl;
    this->name = name; this->capacity = capacity;
    this->spots = new ParkingSpot*[capacity];
    for (int i = 0; i < capacity; i++) spots[i] = nullptr;
    num_of_spots = 0;
}

ParkingLot::ParkingLot(const ParkingLot& lot) {
    cout << "[CopyCreation] Parking Lot " << lot.name << endl;
    this->name = lot.name; this->capacity = lot.capacity;
    this->spots = new ParkingSpot*[capacity];
    for (int i = 0; i < capacity; i++) this->spots[i] = nullptr;
    num_of_spots = 0;
    for (int i = 0; i < capacity; i++)
        if (lot.spots[i] != nullptr) createSpot(lot.spots[i]->getSpotNumber(), lot.spots[i]->getVehicle());
}

ParkingLot::~ParkingLot() {
    cout << "[Destructor] Parking Lot " << name << endl;
    if (spots) { for (int i = 0; i < capacity; i++) delete spots[i]; delete[] spots; spots = nullptr; }
}

void ParkingLot::createSpot(const string& spotNumber, Vehicle* vehicle) {
    if (num_of_spots >= capacity) { cout << "Cannot create more spots. Parking lot is at capacity." << endl; return; }
    spots[num_of_spots++] = new ParkingSpot(spotNumber, vehicle);
}

bool ParkingLot::addVehicle(Vehicle* vehicle, const string& spotNumber) {
    if (vehicle == nullptr) { cout << "Invalid vehicle." << endl; return false; }
    for (int i = 0; i < num_of_spots; i++)
        if (spots[i] != nullptr && spots[i]->getVehicle() == vehicle) {
            cout << "Vehicle " << vehicle->getLicensePlate() << " is already parked in spot " << spots[i]->getSpotNumber() << "." << endl;
            return false;
        }
    for (int i = 0; i < num_of_spots; i++)
        if (spots[i] != nullptr && spots[i]->getSpotNumber() == spotNumber) {
            if (spots[i]->isOccupied()) { cout << "Spot " << spotNumber << " is already occupied." << endl; return false; }
            spots[i]->parkVehicle(vehicle); return true;
        }
    cout << "Spot " << spotNumber << " not found in " << name << endl;
    return false;
}

bool ParkingLot::removeVehicle(const string& spotNumber) {
    for (int i = 0; i < num_of_spots; i++)
        if (spots[i] != nullptr && spots[i]->getSpotNumber() == spotNumber) {
            if (!spots[i]->isOccupied()) { cout << "Spot " << spotNumber << " is already empty." << endl; return false; }
            spots[i]->removeVehicle(); return true;
        }
    cout << "Spot " << spotNumber << " not found in " << name << endl;
    return false;
}

string ParkingLot::getName() const { return name; }
void ParkingLot::setName(const string& lotName) { name = lotName; }

void ParkingLot::display() const {
    cout << "========================================" << endl;
    cout << "Parking Lot " << name << endl;
    for (int i = 0; i < num_of_spots; i++)
        if (spots[i] != nullptr) {
            cout << i << ". " << spots[i]->getSpotNumber();
            cout << (spots[i]->isOccupied() ? " - " + spots[i]->getVehicle()->getLicensePlate() : " - Empty") << endl;
        }
    cout << "========================================" << endl;
}
