>>Movie Ticket Booking System

This project is a command-line based Movie Ticket Booking System implemented in C++, simulating real-world booking scenarios. It uses a structured JSON file to dynamically load current movies, showtimes, and available seats. The system includes user login, seat selection, payment simulation, and booking history – all through an intuitive CLI interface.

Features

- User Registration & Login
- Realistic Movie Data from `movie_data.json`
- Location-based Show Listings
- Seat Map Selection (e.g., A1, A2, B1...)
- Payment Simulation (UPI/Credit/Debit)
- Booking History saved per user
- Movie Ratings & Review System
- Filter & Sort Shows by city, time, rating

Sample Commands (during runtime)

1. Register or login to begin
2. View movie listings by city
3. Choose a show and available seat
4. Select payment method (simulated)
5. See your booking history
6. Rate and review movies


How it Works

> Movie Data Loading  
C++ reads `movie_data.json` containing real movie details like name, city, timing, seat map, and rating.

> Authentication  
User credentials are stored in `users.txt`.

> Booking Engine  
Seat availability is checked from memory and updated in `bookings.txt`.

> Reviews  
Stored in `reviews.txt`, these can be viewed and added by users.


Requirements

- C++ Compiler (g++)
- [Optional] Python for movie scraping (`scrape_movies.py`)
- nlohmann/json header (`json.hpp`)

Compile & Run

g++ main.cpp -o booking
./booking
