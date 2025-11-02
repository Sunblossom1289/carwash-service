#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <iomanip>
#include <algorithm>

using namespace std;

class Vehicle;
class Customer;
class ServicePackage;
class Appointment;
class Employee;

enum class WashType { BASIC, STANDARD, PREMIUM, DELUXE };
enum class VehicleType { CAR, SUV, TRUCK, VAN };
enum class PaymentStatus { PENDING, PAID, REFUNDED };
enum class AppointmentStatus { SCHEDULED, IN_PROGRESS, COMPLETED, CANCELLED };

string washTypeToString(WashType type) {
    switch(type) {
        case WashType::BASIC: return "Basic";
        case WashType::STANDARD: return "Standard";
        case WashType::PREMIUM: return "Premium";
        case WashType::DELUXE: return "Deluxe";
        default: return "Unknown";
    }
}

string vehicleTypeToString(VehicleType type) {
    switch(type) {
        case VehicleType::CAR: return "Car";
        case VehicleType::SUV: return "SUV";
        case VehicleType::TRUCK: return "Truck";
        case VehicleType::VAN: return "Van";
        default: return "Unknown";
    }
}

class Vehicle {
private:
    string gaadiNum; 
    string company; 
    string modelName; 
    int banaaneKaSaal; 
    VehicleType gaadiType; 
    string rang; 

public:
    Vehicle(const string& plate, const string& make, 
            const string& model, int year, VehicleType type, const string& color)
        : gaadiNum(plate), company(make), modelName(model), banaaneKaSaal(year), gaadiType(type), rang(color) {}

    string getLicensePlate() const { return gaadiNum; }
    string getMake() const { return company; }
    string getModel() const { return modelName; }
    int getYear() const { return banaaneKaSaal; }
    VehicleType getType() const { return gaadiType; }
    string getColor() const { return rang; }

    void displayInfo() const {
        cout << banaaneKaSaal << " " << company << " " << modelName << " (" << rang << ") - " 
             << gaadiNum << " [" << vehicleTypeToString(gaadiType) << "]\n";
    }
};

class ServicePackage {
private:
    WashType washKaType;
    string descr; 
    double basePrice;
    int min; 

public:
    ServicePackage(WashType type, const string& desc, double price, int minutes)
        : washKaType(type), descr(desc), basePrice(price), min(minutes) {}

    WashType getWashType() const { return washKaType; }
    string getDescription() const { return descr; }
    double getBasePrice() const { return basePrice; }
    int getEstimatedMinutes() const { return min; }

    double calculatePrice(VehicleType vehicleType) const {
        double multiplier = 1.0;
        switch(vehicleType) {
            case VehicleType::SUV: multiplier = 1.2; break;
            case VehicleType::TRUCK: multiplier = 1.5; break;
            case VehicleType::VAN: multiplier = 1.3; break;
            default: multiplier = 1.0;
        }
        return basePrice * multiplier;
    }

    void displayInfo() const {
        cout << washTypeToString(washKaType) << " Wash: " << descr
             << " (" << min << " minutes)\n";
    }
};

class Customer {
private:
    string customerId;
    string cusname; 
    string phoneNo;
    string emailId; 
    vector<Vehicle*> gaadiyaan; 

public:
    Customer(const string& id, const string& name, 
             const string& phone, const string& email)
        : customerId(id), cusname(name), phoneNo(phone), emailId(email) {}

    string getCustomerId() const { return customerId; }
    string getName() const { return cusname; }
    string getPhone() const { return phoneNo; }
    string getEmail() const { return emailId; }

    void addVehicle(Vehicle* vehicle) {
        gaadiyaan.push_back(vehicle);
    }

    void displayInfo() const {
        cout << "Customer: " << cusname << " (ID: " << customerId << ")\n";
        cout << "Contact: " << phoneNo << " | " << emailId << "\n";
        cout << "Registered Vehicles:\n";
        for(const auto& vehicle : gaadiyaan) {
            cout << "  - ";
            vehicle->displayInfo();
        }
    }

    vector<Vehicle*> getVehicles() const {
        return gaadiyaan;
    }
};

class Employee {
private:
    string employeeId;
    string empname; 
    string kaam; 
    bool isFree; 

public:
    Employee(const string& id, const string& name, const string& specialization)
        : employeeId(id), empname(name), kaam(specialization), isFree(true) {}

    string getEmployeeId() const { return employeeId; }
    string getName() const { return empname; }
    string getSpecialization() const { return kaam; }
    bool isAvailable() const { return isFree; }

    void setAvailable(bool status) { isFree = status; }

    void displayInfo() const {
        cout << "Employee: " << empname<< " (ID: " << employeeId << ")\n";
        cout << "Specialization: " << kaam << " | Status: " 
             << (isFree ? "Available" : "Busy") << "\n";
    }
};

class Appointment {
private:
    string appointmentId;
    Customer* customerInfo; 
    Vehicle* vehicleInfo; 
    ServicePackage* serviceInfo; 
    Employee* kaamKarneWala; 
    string bookingTime; 
    AppointmentStatus bookingStatus; 
    PaymentStatus paymentKaStatus; 
    double kulDaam; 

public:
    Appointment(const string& id, Customer* cust, 
                Vehicle* veh, ServicePackage* serv,
                const string& dt)
        : appointmentId(id), customerInfo(cust), vehicleInfo(veh), serviceInfo(serv),
          bookingTime(dt), bookingStatus(AppointmentStatus::SCHEDULED), 
          paymentKaStatus(PaymentStatus::PENDING), kulDaam(0.0), kaamKarneWala(nullptr) {
        kulDaam = serviceInfo->calculatePrice(vehicleInfo->getType());
    }

    string getAppointmentId() const { return appointmentId; }
    Customer* getCustomer() const { return customerInfo; }
    Vehicle* getVehicle() const { return vehicleInfo; }
    ServicePackage* getService() const { return serviceInfo; }
    string getDateTime() const { return bookingTime; }
    AppointmentStatus getStatus() const { return bookingStatus; }
    PaymentStatus getPaymentStatus() const { return paymentKaStatus; }
    double getFinalPrice() const { return kulDaam; }
    Employee* getAssignedEmployee() const { return kaamKarneWala; }

    void assignEmployee(Employee* employee) {
        kaamKarneWala = employee;
    }

    void updateStatus(AppointmentStatus newStatus) {
        bookingStatus = newStatus;
    }

    void updatePaymentStatus(PaymentStatus newStatus) {
        paymentKaStatus = newStatus;
    }

    void displayInfo() const {
        cout << "Appointment ID: " << appointmentId << "\n";
        cout << "Date/Time: " << bookingTime << "\n";
        cout << "Status: ";
        switch(bookingStatus) {
            case AppointmentStatus::SCHEDULED: cout << "Scheduled"; break;
            case AppointmentStatus::IN_PROGRESS: cout << "In Progress"; break;
            case AppointmentStatus::COMPLETED: cout << "Completed"; break;
            case AppointmentStatus::CANCELLED: cout << "Cancelled"; break;
        }
        cout << "\nPayment: ";
        switch(paymentKaStatus) {
            case PaymentStatus::PENDING: cout << "Pending"; break;
            case PaymentStatus::PAID: cout << "Paid"; break;
            case PaymentStatus::REFUNDED: cout << "Refunded"; break;
        }
        cout << "\nPrice: $" << fixed << setprecision(2) << kulDaam << "\n";
        
        if(customerInfo) {
            cout << "Customer: " << customerInfo->getName() << "\n";
        }
        if(vehicleInfo) {
            cout << "Vehicle: ";
            vehicleInfo->displayInfo();
        }
        if(serviceInfo) {
            cout << "Service: ";
            serviceInfo->displayInfo();
        }
        if(kaamKarneWala) {
            cout << "Assigned Employee: " << kaamKarneWala->getName() << "\n";
        }
        cout << "------------------------\n";
    }
};

class CarWashService {
private:
    vector<Customer*> sareCustomers;
    vector<Vehicle*> sariVehicles;
    vector<ServicePackage*> sariServices;
    vector<Employee*> sareEmployees;
    vector<Appointment*> sareAppointments;
    
    map<WashType, ServicePackage*> serviceLookup;

public:
    CarWashService() {
        initializeServices();
        initializeEmployees();
    }

    ~CarWashService() {
        for (auto p : sareCustomers) delete p;
        for (auto p : sariVehicles) delete p;
        for (auto p : sariServices) delete p;
        for (auto p : sareEmployees) delete p;
        for (auto p : sareAppointments) delete p;
    }

private:
    void initializeServices() {
        sariServices.push_back(new ServicePackage(
            WashType::BASIC, "Exterior wash and dry", 15.00, 20));
        sariServices.push_back(new ServicePackage(
            WashType::STANDARD, "Exterior wash, dry, and tire cleaning", 25.00, 30));
        sariServices.push_back(new ServicePackage(
            WashType::PREMIUM, "Exterior wash, dry, tire cleaning, and interior vacuum", 40.00, 45));
        sariServices.push_back(new ServicePackage(
            WashType::DELUXE, "Full exterior and interior detailing", 75.00, 90));

        for(const auto& service : sariServices) {
            serviceLookup[service->getWashType()] = service;
        }
    }

    void initializeEmployees() {
        sareEmployees.push_back(new Employee("E001", "John Smith", "Detailing"));
        sareEmployees.push_back(new Employee("E002", "Maria Garcia", "Exterior Wash"));
        sareEmployees.push_back(new Employee("E003", "David Johnson", "Interior Cleaning"));
    }

public:
    Customer* registerCustomer(const string& name, 
                                 const string& phone, 
                                 const string& email) {
        string customerId = "CUST" + to_string(sareCustomers.size() + 1);
        Customer* customer = new Customer(customerId, name, phone, email);
        sareCustomers.push_back(customer);
        return customer;
    }

    Vehicle* registerVehicle(Customer* customer,
                               const string& licensePlate,
                               const string& make,
                               const string& model,
                               int year,
                               VehicleType type,
                               const string& color) {
        Vehicle* vehicle = new Vehicle(licensePlate, make, model, year, type, color);
        customer->addVehicle(vehicle);
        sariVehicles.push_back(vehicle);
        return vehicle;
    }

    Appointment* scheduleAppointment(Customer* customer,
                                     Vehicle* vehicle,
                                     WashType washType,
                                     const string& dateTime) {
        ServicePackage* service = serviceLookup[washType];
        if(!service) {
            cout << "Service not found!\n";
            return nullptr;
        }

        string appointmentId = "APT" + to_string(sareAppointments.size() + 1);
        Appointment* appointment = new Appointment(
            appointmentId, customer, vehicle, service, dateTime);

        for(auto& employee : sareEmployees) {
            if(employee->isAvailable()) {
                appointment->assignEmployee(employee);
                employee->setAvailable(false);
                break;
            }
        }

        sareAppointments.push_back(appointment);
        return appointment;
    }

    void completeAppointment(const string& appointmentId) {
        for(auto& appointment : sareAppointments) {
            if(appointment->getAppointmentId() == appointmentId) {
                appointment->updateStatus(AppointmentStatus::COMPLETED);
                
                Employee* employee = appointment->getAssignedEmployee();
                if (employee) {
                    employee->setAvailable(true);
                }
                
                cout << "Appointment completed successfully!\n";
                return;
            }
        }
        cout << "Appointment not found!\n";
    }

    void displayAllServices() const {
        cout << "\n=== Available Services ===\n";
        for(const auto& service : sariServices) {
            cout << "- ";
            service->displayInfo();
            cout << "  Base Price: $" << service->getBasePrice() << "\n\n";
        }
    }

    void displayAllAppointments() const {
        cout << "\n=== All Appointments ===\n";
        if (sareAppointments.empty()) {
            cout << "No appointments found.\n";
            return;
        }
        for(const auto& appointment : sareAppointments) {
            appointment->displayInfo();
        }
    }

    void displayPendingAppointments() const {
        cout << "\n=== Pending Appointments ===\n";
        bool found = false;
        for(const auto& appointment : sareAppointments) {
            if(appointment->getStatus() == AppointmentStatus::SCHEDULED ||
               appointment->getStatus() == AppointmentStatus::IN_PROGRESS) {
                appointment->displayInfo();
                found = true;
            }
        }
        if (!found) {
            cout << "No pending appointments found.\n";
        }
    }

    ServicePackage* getServiceByType(WashType type) {
        return serviceLookup[type];
    }

    vector<Customer*> getAllCustomers() const {
        return sareCustomers;
    }
};

void runCarWashDemo() {
    CarWashService carWash;
    
    cout << "=== Car Wash Service System Demo ===\n\n";
    
    carWash.displayAllServices();
    
    Customer* customer1 = carWash.registerCustomer("Alice Johnson", "555-0101", "alice@email.com");
    Customer* customer2 = carWash.registerCustomer("Bob Wilson", "555-0102", "bob@email.com");
    
    Vehicle* vehicle1 = carWash.registerVehicle(customer1, "ABC123", "Toyota", "Camry", 2020, VehicleType::CAR, "Blue");
    Vehicle* vehicle2 = carWash.registerVehicle(customer2, "XYZ789", "Ford", "F-150", 2021, VehicleType::TRUCK, "Black");
    
    cout << "\n=== Registered Customers ===\n";
    customer1->displayInfo();
    cout << "\n";
    customer2->displayInfo();
    
    cout << "\n=== Scheduling Appointments ===\n";
    Appointment* appointment1 = carWash.scheduleAppointment(customer1, vehicle1, WashType::PREMIUM, "2024-01-15 10:00");
    Appointment* appointment2 = carWash.scheduleAppointment(customer2, vehicle2, WashType::DELUXE, "2024-01-15 11:30");
    
    carWash.displayAllAppointments();
    
    cout << "\n=== Completing Appointment ===\n";
    if(appointment1) {
        carWash.completeAppointment(appointment1->getAppointmentId());
    }
    
    carWash.displayPendingAppointments();
    
    cout << "\n=== Price Calculation Examples ===\n";
    ServicePackage* basicService = carWash.getServiceByType(WashType::BASIC);
    if(basicService) {
        cout << "Basic wash for CAR: $" << basicService->calculatePrice(VehicleType::CAR) << "\n";
        cout << "Basic wash for TRUCK: $" << basicService->calculatePrice(VehicleType::TRUCK) << "\n";
    }
}

int main() {
    CarWashService myCarWash;
    int pasand; // choice
    
    do {
        cout << "\n=== Car Wash Service System ===\n";
        cout << "1. Display Services\n";
        cout << "2. Register Customer\n";
        cout << "3. Register Vehicle\n";
        cout << "4. Schedule Appointment\n";
        cout << "5. View All Appointments\n";
        cout << "6. View Pending Appointments\n";
        cout << "7. Complete Appointment\n";
        cout << "8. Run Demo\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        
        cin >> pasand;
        
        if (cin.fail()) {
            cin.clear(); 
            cin.ignore(10000, '\n'); 
            cout << "Invalid input. Please enter a number.\n";
            pasand = -1; 
            continue;
        }
        
        cin.ignore(10000, '\n'); 

        switch(pasand) {
            case 1:
                myCarWash.displayAllServices();
                break;
            case 2: {
                string name, phone, email;
                cout << "Enter customer name: ";
                getline(cin, name);
                cout << "Enter phone: ";
                getline(cin, phone);
                cout << "Enter email: ";
                getline(cin, email);
                myCarWash.registerCustomer(name, phone, email);
                cout << "Customer registered successfully!\n";
                break;
            }
            case 3: {
                auto customers = myCarWash.getAllCustomers();
                if (customers.empty()) {
                    cout << "Please register a customer first.\n";
                    break;
                }
                
                cout << "Select a customer (by number):\n";
                for (size_t i = 0; i < customers.size(); ++i) {
                    cout << i + 1 << ". " << customers[i]->getName() << "\n";
                }
                int customerChoice;
                cin >> customerChoice;
                cin.ignore(10000, '\n');

                if (customerChoice < 1 || customerChoice > customers.size()) {
                    cout << "Invalid customer selection.\n";
                    break;
                }
                Customer* selectedCustomer = customers[customerChoice - 1];

                string plate, make, model, color;
                int year, typeChoice;
                VehicleType vehicleKaType;

                cout << "Enter License Plate: ";
                getline(cin, plate);
                cout << "Enter Make (e.g., Toyota): ";
                getline(cin, make);
                cout << "Enter Model (e.g., Camry): ";
                getline(cin, model);
                cout << "Enter Year: ";
                cin >> year;
                cout << "Enter Color: ";
                cin.ignore(10000, '\n');
                getline(cin, color);
                
                cout << "Select Vehicle Type:\n1. Car\n2. SUV\n3. Truck\n4. Van\nChoice: ";
                cin >> typeChoice;
                cin.ignore(10000, '\n');

                switch(typeChoice) {
                    case 1: vehicleKaType = VehicleType::CAR; break;
                    case 2: vehicleKaType = VehicleType::SUV; break;
                    case 3: vehicleKaType = VehicleType::TRUCK; break;
                    case 4: vehicleKaType = VehicleType::VAN; break;
                    default: cout << "Invalid type, defaulting to Car.\n"; vehicleKaType = VehicleType::CAR; break;
                }

                myCarWash.registerVehicle(selectedCustomer, plate, make, model, year, vehicleKaType, color);
                cout << "Vehicle registered successfully for " << selectedCustomer->getName() << "!\n";
                selectedCustomer->displayInfo();
                break;
            }
            case 4: {
                auto customers = myCarWash.getAllCustomers();
                if (customers.empty()) {
                    cout << "Please register a customer and vehicle first.\n";
                    break;
                }
                
                cout << "Select a customer (by number):\n";
                for (size_t i = 0; i < customers.size(); ++i) {
                    cout << i + 1 << ". " << customers[i]->getName() << "\n";
                }
                int customerChoice;
                cin >> customerChoice;
                cin.ignore(10000, '\n');

                if (customerChoice < 1 || customerChoice > customers.size()) {
                    cout << "Invalid customer selection.\n";
                    break;
                }
                Customer* selectedCustomer = customers[customerChoice - 1];
                
                auto vehicles = selectedCustomer->getVehicles();
                if (vehicles.empty()) {
                    cout << "This customer has no vehicles. Please register a vehicle first.\n";
                    break;
                }

                cout << "Select a vehicle (by number):\n";
                for (size_t i = 0; i < vehicles.size(); ++i) {
                    cout << i + 1 << ". ";
                    vehicles[i]->displayInfo();
                }
                int vehicleChoice;
                cin >> vehicleChoice;
                cin.ignore(10000, '\n');

                if (vehicleChoice < 1 || vehicleChoice > vehicles.size()) {
                    cout << "Invalid vehicle selection.\n";
                    break;
                }
                Vehicle* selectedVehicle = vehicles[vehicleChoice - 1];

                cout << "Select Service Type:\n1. Basic\n2. Standard\n3. Premium\n4. Deluxe\nChoice: ";
                int serviceChoice;
                cin >> serviceChoice;
                cin.ignore(10000, '\n');

                WashType washKaType;
                switch(serviceChoice) {
                    case 1: washKaType = WashType::BASIC; break;
                    case 2: washKaType = WashType::STANDARD; break;
                    case 3: washKaType = WashType::PREMIUM; break;
                    case 4: washKaType = WashType::DELUXE; break;
                    default: cout << "Invalid type, defaulting to Basic.\n"; washKaType = WashType::BASIC; break;
                }

                string dateTime;
                cout << "Enter Date and Time (e.g., 2024-01-20 14:30): ";
                getline(cin, dateTime);

                Appointment* nayaAppointment = myCarWash.scheduleAppointment(selectedCustomer, selectedVehicle, washKaType, dateTime);
                if (nayaAppointment) {
                    cout << "Appointment scheduled successfully!\n";
                    nayaAppointment->displayInfo();
                } else {
                    cout << "Failed to schedule appointment.\n";
                }
                break;
            }
            case 5:
                myCarWash.displayAllAppointments();
                break;
            case 6:
                myCarWash.displayPendingAppointments();
                break;
            case 7: {
                string aptId;
                cout << "Enter appointment ID to complete (e.g., APT1): ";
                getline(cin, aptId);
                myCarWash.completeAppointment(aptId);
                break;
            }
            case 8:
                runCarWashDemo();
                break;
            case 0:
                cout << "Thank you for using Car Wash Service System!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while(pasand != 0);
    
    return 0;
}

