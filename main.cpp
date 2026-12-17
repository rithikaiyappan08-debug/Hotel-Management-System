#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <algorithm>

using namespace std;

class Room {
public:
    int number{};
    string type;
    double pricePerNight{};
    bool booked{};

    Room() = default;
    Room(int no, const string& roomType, double price)
        : number(no), type(roomType), pricePerNight(price), booked(false) {}
};

class Booking {
public:
    string guestName;
    string phone;
    int roomNumber{};
    string checkInDate;
    int nights{};

    Booking() = default;
    Booking(const string& name, const string& mobile, int room,
            const string& date, int numberOfNights)
        : guestName(name), phone(mobile), roomNumber(room),
          checkInDate(date), nights(numberOfNights) {}
};

class HotelManagementSystem {
private:
    vector<Room> rooms;
    vector<Booking> bookings;
    const string roomsFile = "rooms.txt";
    const string bookingsFile = "bookings.txt";

    static string cleanField(string value) {
        // The text-file format uses | as a separator.
        replace(value.begin(), value.end(), '|', '/');
        return value;
    }

    Room* findRoom(int roomNumber) {
        for (auto& room : rooms)
            if (room.number == roomNumber) return &room;
        return nullptr;
    }

    int findBookingIndex(int roomNumber) const {
        for (int i = 0; i < static_cast<int>(bookings.size()); ++i)
            if (bookings[i].roomNumber == roomNumber) return i;
        return -1;
    }

    void seedRoomsIfNeeded() {
        ifstream input(roomsFile);
        if (input.good()) return;

        rooms = {
            Room(101, "Single", 1000),
            Room(102, "Single", 1000),
            Room(201, "Double", 1800),
            Room(202, "Double", 1800),
            Room(301, "Deluxe", 2500)
        };
        saveRooms();
    }

    void saveRooms() const {
        ofstream out(roomsFile);
        if (!out) {
            cerr << "Error: Could not save " << roomsFile << ".\n";
            return;
        }
        for (const auto& room : rooms)
            out << room.number << '|' << cleanField(room.type) << '|'
                << fixed << setprecision(2) << room.pricePerNight << '\n';
    }

    void saveBookings() const {
        ofstream out(bookingsFile);
        if (!out) {
            cerr << "Error: Could not save " << bookingsFile << ".\n";
            return;
        }
        for (const auto& booking : bookings)
            out << cleanField(booking.guestName) << '|'
                << cleanField(booking.phone) << '|'
                << booking.roomNumber << '|'
                << cleanField(booking.checkInDate) << '|'
                << booking.nights << '\n';
    }

    void loadRooms() {
        ifstream in(roomsFile);
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string number, type, price;
            if (getline(ss, number, '|') && getline(ss, type, '|') &&
                getline(ss, price)) {
                try {
                    rooms.emplace_back(stoi(number), type, stod(price));
                } catch (...) {
                    cerr << "Skipping invalid room record: " << line << '\n';
                }
            }
        }
    }

    void loadBookings() {
        ifstream in(bookingsFile);
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string name, phone, room, date, nights;
            if (getline(ss, name, '|') && getline(ss, phone, '|') &&
                getline(ss, room, '|') && getline(ss, date, '|') &&
                getline(ss, nights)) {
                try {
                    int roomNo = stoi(room);
                    int nightCount = stoi(nights);
                    if (findRoom(roomNo) && nightCount > 0) {
                        bookings.emplace_back(name, phone, roomNo, date, nightCount);
                        findRoom(roomNo)->booked = true;
                    }
                } catch (...) {
                    cerr << "Skipping invalid booking record: " << line << '\n';
                }
            }
        }
    }

    static int readInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    static double readPositivePrice(const string& prompt) {
        double value;
        while (true) {
            cout << prompt;
            if (cin >> value && value > 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Please enter a price greater than zero.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    void showFreeRooms() const {
        cout << "\n--------------- FREE ROOMS ---------------\n";
        cout << left << setw(12) << "Room No." << setw(15) << "Type"
             << "Price / night\n";
        bool found = false;
        for (const auto& room : rooms) {
            if (!room.booked) {
                found = true;
                cout << left << setw(12) << room.number << setw(15) << room.type
                     << "Rs. " << fixed << setprecision(2) << room.pricePerNight << '\n';
            }
        }
        if (!found) cout << "No free rooms available.\n";
    }

    void bookRoom() {
        showFreeRooms();
        int roomNo = readInt("\nEnter room number to book: ");
        Room* room = findRoom(roomNo);
        if (!room) {
            cout << "Room number not found.\n";
            return;
        }
        if (room->booked) {
            cout << "This room is already booked. Choose another room.\n";
            return;
        }

        string name, phone, date;
        cout << "Guest name: ";
        getline(cin, name);
        cout << "Phone number: ";
        getline(cin, phone);
        cout << "Check-in date (DD-MM-YYYY): ";
        getline(cin, date);
        int nights = readInt("Number of nights: ");

        if (name.empty() || phone.empty() || date.empty() || nights <= 0) {
            cout << "Invalid booking details. Booking was not created.\n";
            return;
        }

        bookings.emplace_back(name, phone, roomNo, date, nights);
        room->booked = true;
        saveRooms();
        saveBookings();
        cout << "\nBooking successful! Room " << roomNo
             << " is booked for " << name << ".\n";
    }

    void checkOutAndBill() {
        int roomNo = readInt("Enter room number for check-out: ");
        int index = findBookingIndex(roomNo);
        if (index == -1) {
            cout << "No active booking found for this room.\n";
            return;
        }

        const Booking booking = bookings[index];
        Room* room = findRoom(roomNo);
        if (!room) {
            cout << "Room information is missing. Check-out cancelled.\n";
            return;
        }

        double total = booking.nights * room->pricePerNight;
        cout << "\n=============== HOTEL BILL ===============\n";
        cout << "Guest name       : " << booking.guestName << '\n';
        cout << "Phone number     : " << booking.phone << '\n';
        cout << "Room number      : " << booking.roomNumber << '\n';
        cout << "Room type        : " << room->type << '\n';
        cout << "Check-in date    : " << booking.checkInDate << '\n';
        cout << "Number of nights : " << booking.nights << '\n';
        cout << "Price per night  : Rs. " << fixed << setprecision(2)
             << room->pricePerNight << '\n';
        cout << "------------------------------------------\n";
        cout << "TOTAL AMOUNT     : Rs. " << total << '\n';
        cout << "==========================================\n";

        bookings.erase(bookings.begin() + index);
        room->booked = false;
        saveRooms();
        saveBookings();
        cout << "Check-out completed. Room " << roomNo << " is now free.\n";
    }

    void listBookings() const {
        cout << "\n--------------- CURRENT BOOKINGS ---------------\n";
        if (bookings.empty()) {
            cout << "There are no current bookings.\n";
            return;
        }
        cout << left << setw(20) << "Guest" << setw(15) << "Phone"
             << setw(12) << "Room" << setw(15) << "Check-in" << "Nights\n";
        for (const auto& b : bookings) {
            cout << left << setw(20) << b.guestName.substr(0, 19)
                 << setw(15) << b.phone.substr(0, 14)
                 << setw(12) << b.roomNumber << setw(15) << b.checkInDate
                 << b.nights << '\n';
        }
    }

public:
    HotelManagementSystem() {
        seedRoomsIfNeeded();
        loadRooms();
        loadBookings();
    }

    void run() {
        while (true) {
            cout << "\n========== HOTEL MANAGEMENT SYSTEM ==========\n";
            cout << "1. Show free rooms\n";
            cout << "2. Book a room\n";
            cout << "3. Check-out and print bill\n";
            cout << "4. List current bookings\n";
            cout << "5. Exit\n";
            int choice = readInt("Enter your choice: ");

            switch (choice) {
                case 1: showFreeRooms(); break;
                case 2: bookRoom(); break;
                case 3: checkOutAndBill(); break;
                case 4: listBookings(); break;
                case 5:
                    saveRooms();
                    saveBookings();
                    cout << "Thank you. Data has been saved. Goodbye!\n";
                    return;
                default:
                    cout << "Invalid choice. Please select 1 to 5.\n";
            }
        }
    }
};

int main() {
    HotelManagementSystem hotel;
    hotel.run();
    return 0;
}
