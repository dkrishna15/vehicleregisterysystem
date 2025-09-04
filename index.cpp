#include <iostream>
#include <vector>
#include <string>
using namespace std;


class Vehicle {
protected:
    int vehicleID;
    string manufacturer;
    string model;
    int year;
    static int totalVehicles;   

public:
    
    Vehicle(int id = 0, string manu = "", string mod = "", int y = 0)
        : vehicleID(id), manufacturer(manu), model(mod), year(y) {
        totalVehicles++;
    }

    
    virtual ~Vehicle() {
        totalVehicles--;
    }

    
    int getVehicleID() const { return vehicleID; }
    string getManufacturer() const { return manufacturer; }
    string getModel() const { return model; }
    int getYear() const { return year; }

    void setVehicleID(int id) { vehicleID = id; }
    void setManufacturer(string manu) { manufacturer = manu; }
    void setModel(string mod) { model = mod; }
    void setYear(int y) { year = y; }

    static int getTotalVehicles() { return totalVehicles; }

    virtual void display() const {
        cout << "ID: " << vehicleID
             << " | Manufacturer: " << manufacturer
             << " | Model: " << model
             << " | Year: " << year;
    }
};
int Vehicle::totalVehicles = 0;


class Car : public Vehicle {  
protected:
    string fuelType;
public:
    Car(int id, string manu, string mod, int y, string fuel)
        : Vehicle(id, manu, mod, y), fuelType(fuel) {}

    void display() const override {
        Vehicle::display();
        cout << " | Fuel: " << fuelType;
    }
};

class ElectricCar : public Car { 
protected:
    int batteryCapacity;
public:
    ElectricCar(int id, string manu, string mod, int y, string fuel, int battery)
        : Car(id, manu, mod, y, fuel), batteryCapacity(battery) {}

    void display() const override {
        Car::display();
        cout << " | Battery: " << batteryCapacity << " kWh";
    }
};

class Aircraft { 
protected:
    int flightRange;
public:
    Aircraft(int range = 0) : flightRange(range) {}

    void displayAircraft() const {
        cout << " | Flight Range: " << flightRange << " km";
    }
};

class FlyingCar : public Car, public Aircraft { 
public:
    FlyingCar(int id, string manu, string mod, int y, string fuel, int range)
        : Car(id, manu, mod, y, fuel), Aircraft(range) {}

    void display() const {
        Car::display();
        Aircraft::displayAircraft();
    }
};

class SportsCar : public ElectricCar { 
protected:
    int topSpeed;
public:
    SportsCar(int id, string manu, string mod, int y, string fuel, int battery, int speed)
        : ElectricCar(id, manu, mod, y, fuel, battery), topSpeed(speed) {}

    void display() const override {
        ElectricCar::display();
        cout << " | Top Speed: " << topSpeed << " km/h";
    }
};

class Sedan : public Car { 
public:
    Sedan(int id, string manu, string mod, int y, string fuel)
        : Car(id, manu, mod, y, fuel) {}
};

class SUV : public Car { 
public:
    SUV(int id, string manu, string mod, int y, string fuel)
        : Car(id, manu, mod, y, fuel) {}
};


class VehicleRegistry {
private:
    vector<Vehicle*> vehicles;
public:
    void addVehicle(Vehicle* v) {
        vehicles.push_back(v);
    }

    void displayAll() const {
        cout << "\n--- Vehicle Registry ---\n";
        for (auto v : vehicles) {
            v->display();
            cout << endl;
        }
        cout << "Total Vehicles: " << Vehicle::getTotalVehicles() << endl;
    }

    void searchByID(int id) const {
        for (auto v : vehicles) {
            if (v->getVehicleID() == id) {
                cout << "\n--- Vehicle Found ---\n";
                v->display();
                cout << endl;
                return;
            }
        }
        cout << "Vehicle with ID " << id << " not found.\n";
    }

    ~VehicleRegistry() {
        for (auto v : vehicles) {
            delete v;
        }
    }
};


int main() {
    VehicleRegistry registry;
    int choice;

    do {
        cout << "\n===== Vehicle Registry Menu =====\n";
        cout << "1. Add Car\n";
        cout << "2. Add Electric Car\n";
        cout << "3. Add Flying Car\n";
        cout << "4. Add Sports Car\n";
        cout << "5. Add Sedan\n";
        cout << "6. Add SUV\n";
        cout << "7. View All Vehicles\n";
        cout << "8. Search Vehicle by ID\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        int id, year, battery, range, speed;
        string manu, model, fuel;

        switch (choice) {
        case 1:
            cout << "Enter ID, Manufacturer, Model, Year, Fuel: ";
            cin >> id >> manu >> model >> year >> fuel;
            registry.addVehicle(new Car(id, manu, model, year, fuel));
            break;
        case 2:
            cout << "Enter ID, Manufacturer, Model, Year, Fuel, Battery(kWh): ";
            cin >> id >> manu >> model >> year >> fuel >> battery;
            registry.addVehicle(new ElectricCar(id, manu, model, year, fuel, battery));
            break;
        case 3:
            cout << "Enter ID, Manufacturer, Model, Year, Fuel, Flight Range(km): ";
            cin >> id >> manu >> model >> year >> fuel >> range;
            registry.addVehicle(new FlyingCar(id, manu, model, year, fuel, range));
            break;
        case 4:
            cout << "Enter ID, Manufacturer, Model, Year, Fuel, Battery(kWh), Speed(km/h): ";
            cin >> id >> manu >> model >> year >> fuel >> battery >> speed;
            registry.addVehicle(new SportsCar(id, manu, model, year, fuel, battery, speed));
            break;
        case 5:
            cout << "Enter ID, Manufacturer, Model, Year, Fuel: ";
            cin >> id >> manu >> model >> year >> fuel;
            registry.addVehicle(new Sedan(id, manu, model, year, fuel));
            break;
        case 6:
            cout << "Enter ID, Manufacturer, Model, Year, Fuel: ";
            cin >> id >> manu >> model >> year >> fuel;
            registry.addVehicle(new SUV(id, manu, model, year, fuel));
            break;
        case 7:
            registry.displayAll();
            break;
        case 8:
            cout << "Enter Vehicle ID: ";
            cin >> id;
            registry.searchByID(id);
            break;
        case 9:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 9);

    return 0;
}
