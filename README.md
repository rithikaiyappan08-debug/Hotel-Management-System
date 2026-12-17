# Hotel Management System (C++)

A console-based hotel room booking application. It stores room and active booking data in text files, prevents double booking, and prints a bill during check-out.

## Features
- `Room` class: room number, room type, price per night, and availability.
- `Booking` class: guest name, phone, room number, check-in date, and number of nights.
- Show free rooms, book rooms, check out and calculate bills, and list current bookings.
- Prevents a room from being booked again while it has an active booking.
- Saves `rooms.txt` and `bookings.txt` after every booking/check-out and when exiting.
- Loads saved data when the program starts.

## Requirements
- A C++ compiler that supports C++17 (for example, g++).
- No external libraries are required.

## Compile
```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o hotel
```

## Run
Linux/macOS:
```bash
./hotel
```
Windows (MinGW):
```bash
hotel.exe
```

Run the program from the project folder so it can read and write `rooms.txt` and `bookings.txt`.

## Data files
- `rooms.txt`: `room-number|room-type|price-per-night`
- `bookings.txt`: `guest-name|phone|room-number|check-in-date|nights`

If `rooms.txt` does not exist on the first run, the program creates five sample rooms. Booking records are active bookings; after check-out, the booking is removed and the room becomes available.

## Sample test cycle
1. Start the program and choose `1` to view free rooms.
2. Choose `2`, book room `101` for a sample guest, and enter a positive number of nights.
3. Choose `4` to confirm the booking appears.
4. Exit using `5`.
5. Start the program again and choose `4`. The booking should still appear.
6. Try to book room `101` again. The program must reject the duplicate booking.
7. Choose `3` and check out room `101`. The bill should equal `nights × room price per night`.
8. Choose `1`. Room `101` should now appear as free.

## GitHub submission
Create a **public** repository on GitHub, then upload `main.cpp`, `README.md`, and the sample text data files. Do not upload a compiled executable unless your instructor specifically asks for it.
