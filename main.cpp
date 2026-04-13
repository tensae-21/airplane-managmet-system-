#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>
#include <ctime>
#include <sstream>
#include <cctype>
#include <queue>
#include <map>

using namespace std;

// ===================== DATA STRUCTURES =====================
struct Passenger {
    string name, passport, id, contact;
    string seatNumber;
    Passenger* next;
    Passenger* prev;
};

struct Flight {
    string flightNo, destination, dayTime, distance, plane, duration;
    int totalSeats;
    float price;
    Passenger* passengerHead;
    map<string, bool> seatMap;
};

struct Booking {
    string bookingId, flightNo, passengerId, seatNumber;
    time_t bookingTime;
    bool isPaid;
};

struct Aircraft {
    string model;
    int totalSeats;
    vector<string> features;
};

// ===================== GLOBAL VARIABLES =====================
vector<Flight> flights;
vector<Passenger> passengers;
vector<Booking> bookings;
vector<Aircraft> aircrafts;
queue<string> userQueue;

// ===================== FUNCTION DECLARATIONS =====================
// Utility Functions
time_t getCurrentTime();
string timeToString(time_t t);
bool validatePhone(const string& phone);
bool validatePassport(const string& passport);
bool validateID(const string& id);
bool validateInput(const string& input);

// File Handling
void saveData();
void loadData();

// Seat Management
void initializeSeats(Flight& flight);
void displaySeatMap(const Flight& flight);
bool bookSeat(Flight& flight, Passenger* passenger, const string& seatNumber);

// Passenger List Management
void addPassengerToFlight(Flight& flight, Passenger* passenger);
void removePassengerFromFlight(Flight& flight, const string& passengerId);
void displayPassengerList(const Flight& flight);

// Flight Functions
void viewAllFlights();
void searchByDestination();

// Booking Functions
void bookFlight();
void cancelBooking();

// Admin Functions
bool authenticateAdmin();
void addAircraft();
void addFlight();
void viewAllPassengers();
void viewAllBookings();
void adminCancelBooking();
void autoCancelUnpaid();
void adminViewPassengers();

// Queue Management
void processUserQueue();

// Menu Functions
void passengerMenu();
void adminMenu();

// ===================== MAIN FUNCTION =====================
int main() {
    // Initialize with default flights if empty
    if (flights.empty()) {
        flights = {
            {"AF101", "Cairo", "Mon 08:00 AM", "1200 km", "Boeing 737", "2h", 100, 250.0f, nullptr, {}},
            {"AF202", "Nairobi", "Tue 10:30 AM", "1800 km", "Airbus A320", "3h", 100, 300.0f, nullptr, {}},
            // ... (other default flights)
        };
    }

    // Initialize seats and load data
    for (auto& flight : flights) {
        initializeSeats(flight);
    }
    loadData();

    int choice;
    do {
        cout << "\n===== AIRPLANE MANAGEMENT SYSTEM =====";
        cout << "\n1. Admin Login";
        cout << "\n2. Passenger Menu";
        cout << "\n3. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: adminMenu(); break;
            case 2: passengerMenu(); break;
            case 3: cout << "Exiting system...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 3);

    // Cleanup
    for (auto& flight : flights) {
        Passenger* current = flight.passengerHead;
        while (current) {
            Passenger* temp = current;
            current = current->next;
            delete temp;
        }
    }
    saveData();
    return 0;
}

// ===================== FUNCTION DEFINITIONS =====================
// [All function definitions go here, EXACTLY as in previous versions]
// Utility Functions
time_t getCurrentTime() { return time(nullptr); }

string timeToString(time_t t) {
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&t));
    return string(buffer);
}

bool validatePhone(const string& phone) {
    return phone.length() <= 15 && all_of(phone.begin(), phone.end(), ::isdigit);
}

bool validatePassport(const string& passport) {
    return passport.length() <= 10 && all_of(passport.begin(), passport.end(), ::isalnum);
}

bool validateID(const string& id) {
    return id.length() <= 10 && all_of(id.begin(), id.end(), ::isdigit);
}

bool validateInput(const string& input) {
    return !input.empty() && input.length() <= 20;
}

// File Handling
void saveData() {
    ofstream ffile("flights.txt");
    for (const auto& f : flights) {
        ffile << f.flightNo << "," << f.destination << "," << f.dayTime << ","
              << f.distance << "," << f.plane << "," << f.duration << ","
              << f.totalSeats << "," << f.price << "\n";
    }
    ffile.close();

    ofstream pfile("passengers.txt");
    for (const auto& p : passengers) {
        pfile << p.name << "," << p.passport << "," << p.id << "," << p.contact << "\n";
    }
    pfile.close();

    ofstream bfile("bookings.txt");
    for (const auto& b : bookings) {
        bfile << b.bookingId << "," << b.flightNo << "," << b.passengerId << ","
              << b.seatNumber << "," << b.bookingTime << "," << b.isPaid << "\n";
    }
    bfile.close();
}

void loadData() {
    ifstream ffile("flights.txt");
    if (ffile) {
        flights.clear();
        string line;
        while (getline(ffile, line)) {
            stringstream ss(line);
            Flight f;
            getline(ss, f.flightNo, ',');
            getline(ss, f.destination, ',');
            getline(ss, f.dayTime, ',');
            getline(ss, f.distance, ',');
            getline(ss, f.plane, ',');
            getline(ss, f.duration, ',');
            ss >> f.totalSeats;
            ss.ignore();
            ss >> f.price;
            f.passengerHead = nullptr;
            initializeSeats(f);
            flights.push_back(f);
        }
        ffile.close();
    }

    ifstream pfile("passengers.txt");
    if (pfile) {
        passengers.clear();
        string line;
        while (getline(pfile, line)) {
            stringstream ss(line);
            Passenger p;
            getline(ss, p.name, ',');
            getline(ss, p.passport, ',');
            getline(ss, p.id, ',');
            getline(ss, p.contact, ',');
            passengers.push_back(p);
        }
        pfile.close();
    }

    ifstream bfile("bookings.txt");
    if (bfile) {
        bookings.clear();
        string line;
        while (getline(bfile, line)) {
            stringstream ss(line);
            Booking b;
            getline(ss, b.bookingId, ',');
            getline(ss, b.flightNo, ',');
            getline(ss, b.passengerId, ',');
            getline(ss, b.seatNumber, ',');
            ss >> b.bookingTime;
            ss.ignore();
            ss >> b.isPaid;
            bookings.push_back(b);
        }
        bfile.close();
    }
}

// Seat Management
void initializeSeats(Flight& flight) {
    flight.seatMap.clear();
    for (int row = 1; row <= 10; row++) {
        for (char col = 'A'; col <= 'J'; col++) {
            string seat = string(1, col) + to_string(row);
            flight.seatMap[seat] = false;
        }
    }
}

void displaySeatMap(const Flight& flight) {
    cout << "\n===== SEAT MAP FOR FLIGHT " << flight.flightNo << " =====";
    cout << "\n\n  ";
    for (char col = 'A'; col <= 'J'; col++) {
        cout << setw(4) << col;
    }
    cout << "\n";

    for (int row = 1; row <= 10; row++) {
        cout << setw(2) << row;
        for (char col = 'A'; col <= 'J'; col++) {
            string seat = string(1, col) + to_string(row);
            cout << setw(4) << (flight.seatMap.at(seat) ? "[X]" : "[ ]");
        }
        cout << "\n";
    }
    cout << "\n[X] = Booked\t[ ] = Available\n";
}

bool bookSeat(Flight& flight, Passenger* passenger, const string& seatNumber) {
    if (flight.seatMap[seatNumber]) {
        cout << "Seat already booked!\n";
        return false;
    }
    flight.seatMap[seatNumber] = true;
    passenger->seatNumber = seatNumber;
    return true;
}

// Passenger List Management
void addPassengerToFlight(Flight& flight, Passenger* passenger) {
    passenger->next = nullptr;
    passenger->prev = nullptr;

    if (!flight.passengerHead) {
        flight.passengerHead = passenger;
    } else {
        Passenger* current = flight.passengerHead;
        while (current->next) {
            current = current->next;
        }
        current->next = passenger;
        passenger->prev = current;
    }
    flight.totalSeats--;
}

void removePassengerFromFlight(Flight& flight, const string& passengerId) {
    Passenger* current = flight.passengerHead;
    while (current) {
        if (current->id == passengerId) {
            if (current->prev) current->prev->next = current->next;
            if (current->next) current->next->prev = current->prev;
            if (current == flight.passengerHead) flight.passengerHead = current->next;

            flight.seatMap[current->seatNumber] = false;
            flight.totalSeats++;
            delete current;
            return;
        }
        current = current->next;
    }
}

void displayPassengerList(const Flight& flight) {
    cout << "\nPassengers for Flight " << flight.flightNo << ":\n";
    cout << left << setw(20) << "Name" << setw(10) << "Seat" << setw(12) << "Passport" << "ID\n";

    Passenger* current = flight.passengerHead;
    while (current) {
        cout << setw(20) << current->name
             << setw(10) << current->seatNumber
             << setw(12) << current->passport
             << current->id << "\n";
        current = current->next;
    }
}

// Flight Functions
void viewAllFlights() {
    loadData();  // Reload data to ensure freshness
    cout << "\n===== AVAILABLE FLIGHTS =====";
    cout << left << setw(8) << "\nCode" << setw(15) << "Destination"
         << setw(14) << "Departure" << setw(10) << "Distance"
         << setw(10) << "Duration" << setw(12) << "Aircraft"
         << setw(6) << "Seats" << "Price\n";

    for (const auto& f : flights) {
        cout << setw(8) << f.flightNo << setw(15) << f.destination
             << setw(14) << f.dayTime << setw(10) << f.distance
             << setw(10) << f.duration << setw(12) << f.plane
             << setw(6) << f.totalSeats << "$" << f.price << "\n";
    }
}

void searchByDestination() {
    string dest;
    cout << "Enter destination: ";
    cin.ignore();
    getline(cin, dest);
    transform(dest.begin(), dest.end(), dest.begin(), ::tolower);

    cout << "\n===== SEARCH RESULTS =====\n";
    bool found = false;
    for (const auto& f : flights) {
        string fdest = f.destination;
        transform(fdest.begin(), fdest.end(), fdest.begin(), ::tolower);
        if (fdest.find(dest) != string::npos) {
            cout << "Flight: " << f.flightNo << " | " << f.destination
                 << " | " << f.dayTime << " | " << f.duration
                 << " | Seats: " << f.totalSeats << " | Price: $" << f.price << "\n";
            found = true;
        }
    }
    if (!found) cout << "No flights found!\n";
}

// Booking Functions
void bookFlight() {
    viewAllFlights();
    string flightNo;
    cout << "\nEnter flight number: ";
    cin >> flightNo;

    auto flightIt = find_if(flights.begin(), flights.end(),
        [&flightNo](const Flight& f) { return f.flightNo == flightNo; });

    if (flightIt == flights.end()) {
        cout << "Flight not found!\n";
        return;
    }

    if (flightIt->totalSeats <= 0) {
        cout << "No seats available!\n";
        return;
    }

    displaySeatMap(*flightIt);

    Passenger* p = new Passenger();
    do {
        cout << "Enter your name (max 20 chars): ";
        cin.ignore();
        getline(cin, p->name);
    } while (!validateInput(p->name));

    do {
        cout << "Enter passport (max 10 chars): ";
        cin >> p->passport;
    } while (!validatePassport(p->passport));

    do {
        cout << "Enter ID (max 10 digits): ";
        cin >> p->id;
    } while (!validateID(p->id));

do {
        cout << "Enter phone (max 15 digits): ";
        cin >> p->contact;
    } while (!validatePhone(p->contact));

    string seat;
    bool seatBooked = false;
    while (!seatBooked) {
        cout << "Choose your seat (e.g., A1, B3): ";
        cin >> seat;
        transform(seat.begin(), seat.end(), seat.begin(), ::toupper);
        seatBooked = bookSeat(*flightIt, p, seat);
    }

    cout << "\nTotal to pay: $" << flightIt->price;
    cout << "\nConfirm payment? (1=Yes, 0=No): ";
    int confirm;
    cin >> confirm;

    if (confirm == 1) {
        Booking b;
        b.bookingId = "B" + to_string(bookings.size() + 1000);
        b.flightNo = flightNo;
        b.passengerId = p->id;
        b.seatNumber = seat;
        b.bookingTime = getCurrentTime();
        b.isPaid = true;

        addPassengerToFlight(*flightIt, p);
        passengers.push_back(*p);
        bookings.push_back(b);
        userQueue.push(p->id);

        cout << "\nBooking successful! Your Booking ID: " << b.bookingId << "\n";
        cout << "Seat: " << seat << "\n";
    } else {
        delete p;
        cout << "Booking cancelled.\n";
    }
    saveData();
}

void cancelBooking() {
    string bookingId;
    cout << "Enter booking ID: ";
    cin >> bookingId;

    auto booking = find_if(bookings.begin(), bookings.end(),
        [&bookingId](const Booking& b) { return b.bookingId == bookingId; });

    if (booking == bookings.end()) {
        cout << "Booking not found!\n";
        return;
    }

    auto flight = find_if(flights.begin(), flights.end(),
        [&booking](const Flight& f) { return f.flightNo == booking->flightNo; });

    if (flight != flights.end()) {
        removePassengerFromFlight(*flight, booking->passengerId);
    }

    bookings.erase(booking);
    saveData();
    cout << "Booking cancelled successfully!\n";
}

// Admin Functions
bool authenticateAdmin() {
    string password;
    cout << "Enter admin password: ";
    cin >> password;
    return password == "ela2121";
}

void addAircraft() {
    Aircraft a;
    cout << "Enter plane model: ";
    cin.ignore();
    getline(cin, a.model);

    cout << "Enter total seats: ";
    cin >> a.totalSeats;

    cout << "Enter features (comma separated): ";
    string features;
    cin.ignore();
    getline(cin, features);

    stringstream ss(features);
    string feature;
    while (getline(ss, feature, ',')) {
        a.features.push_back(feature);
    }

    aircrafts.push_back(a);
    cout << "Aircraft added successfully!\n";
    saveData();
}

void addFlight() {
    if (aircrafts.empty()) {
        cout << "No aircrafts available! Add one first.\n";
        return;
    }

    cout << "\nAvailable Aircrafts:\n";
    for (const auto& a : aircrafts) {
        cout << "- " << a.model << " (" << a.totalSeats << " seats)\n";
    }

    Flight f;
    cout << "\nEnter flight number: ";
    cin >> f.flightNo;

    cout << "Select plane model: ";
    string selectedModel;
    cin.ignore();
    getline(cin, selectedModel);

    auto plane = find_if(aircrafts.begin(), aircrafts.end(),
        [&selectedModel](const Aircraft& a) { return a.model == selectedModel; });

    if (plane == aircrafts.end()) {
        cout << "Invalid plane model!\n";
        return;
    }

    f.plane = plane->model;
    f.totalSeats = plane->totalSeats;
    f.passengerHead = nullptr;
    initializeSeats(f);

    cout << "Enter destination: ";
    getline(cin, f.destination);

    cout << "Enter day/time: ";
    getline(cin, f.dayTime);

    cout << "Enter distance: ";
    getline(cin, f.distance);

    cout << "Enter duration: ";
    getline(cin, f.duration);

    cout << "Enter price: $";
    cin >> f.price;

    flights.push_back(f);
    saveData();
    cout << "Flight added successfully using " << plane->model << "!\n";
}

void viewAllPassengers() {
    cout << "\n===== ALL PASSENGERS =====\n";
    cout << left << setw(20) << "Name" << setw(12) << "Passport"
         << setw(12) << "ID" << "Contact\n";
    for (const auto& p : passengers) {
        cout << setw(20) << p.name << setw(12) << p.passport
             << setw(12) << p.id << p.contact << "\n";
    }
}

void viewAllBookings() {
    cout << "\n===== ALL BOOKINGS =====\n";
    cout << left << setw(10) << "Booking ID" << setw(10) << "Flight"
         << setw(12) << "Passenger ID" << setw(10) << "Seat"
         << setw(20) << "Booking Time" << "Status\n";
    for (const auto& b : bookings) {
        cout << setw(10) << b.bookingId << setw(10) << b.flightNo
             << setw(12) << b.passengerId << setw(10) << b.seatNumber
             << setw(20) << timeToString(b.bookingTime)
             << (b.isPaid ? "Paid" : "Unpaid") << "\n";
    }
}

void adminCancelBooking() {
    viewAllBookings();
    string bookingId;
    cout << "Enter booking ID to cancel: ";
    cin >> bookingId;

    auto booking = find_if(bookings.begin(), bookings.end(),
        [&bookingId](const Booking& b) { return b.bookingId == bookingId; });

    if (booking == bookings.end()) {
        cout << "Booking not found!\n";
        return;
    }

    auto flight = find_if(flights.begin(), flights.end(),
        [&booking](const Flight& f) { return f.flightNo == booking->flightNo; });

    if (flight != flights.end()) {
        removePassengerFromFlight(*flight, booking->passengerId);
    }

    bookings.erase(booking);
    saveData();
    cout << "Admin: Booking cancelled successfully!\n";
}

void autoCancelUnpaid() {
    const time_t now = getCurrentTime();
    const time_t twentyFourHours = 24 * 60 * 60;

    int cancelled = 0;
    for (auto it = bookings.begin(); it != bookings.end(); ) {
        if (!it->isPaid && (now - it->bookingTime) > twentyFourHours) {
            auto flight = find_if(flights.begin(), flights.end(),
                [&it](const Flight& f) { return f.flightNo == it->flightNo; });
            if (flight != flights.end()) {
                removePassengerFromFlight(*flight, it->passengerId);
            }
            it = bookings.erase(it);
            cancelled++;
        } else {
            ++it;
        }
    }

    if (cancelled > 0) {
        saveData();
        cout << "Admin: Cancelled " << cancelled << " unpaid bookings.\n";
    } else {
        cout << "No unpaid bookings to cancel.\n";
    }
}

void adminViewPassengers() {
    viewAllFlights();
    string flightNo;
    cout << "Enter flight number to view passengers: ";
    cin >> flightNo;

    auto flight = find_if(flights.begin(), flights.end(),
        [&flightNo](const Flight& f) { return f.flightNo == flightNo; });

    if (flight != flights.end()) {
        displayPassengerList(*flight);
    } else {
        cout << "Flight not found!\n";
    }
}

// Queue Management
void processUserQueue() {
    while (!userQueue.empty()) {
        string userId = userQueue.front();
        cout << "Processing user: " << userId << endl;
        userQueue.pop();
    }
}

// Menu Functions
void passengerMenu() {
    loadData(); // Force reload before showing flights
    int choice;
    do {
        cout << "\n===== PASSENGER MENU =====\n";
        cout << "1. View All Flights\n";
        cout << "2. Search by Destination\n";
        cout << "3. Book a Flight\n";
        cout << "4. Cancel Booking\n";
        cout << "5. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: viewAllFlights(); break;
            case 2: searchByDestination(); break;
            case 3: bookFlight(); break;
            case 4: cancelBooking(); break;
            case 5: break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);
}

void adminMenu() {
    if (!authenticateAdmin()) {
        cout << "Access denied!\n";
        return;
    }

int choice;
    do {
        cout << "\n===== ADMIN MENU =====\n";
        cout << "1. Add Aircraft\n";
        cout << "2. Add Flight\n";
        cout << "3. View All Passengers\n";
        cout << "4. View All Bookings\n";
        cout << "5. View Flight Passengers\n";
        cout << "6. Cancel Any Booking\n";
        cout << "7. Auto-Cancel Unpaid\n";
        cout << "8. Return to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addAircraft(); break;
            case 2: addFlight(); break;
            case 3: viewAllPassengers(); break;
            case 4: viewAllBookings(); break;
            case 5: adminViewPassengers(); break;
            case 6: adminCancelBooking(); break;
            case 7: autoCancelUnpaid(); break;
            case 8: break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 8);
}
