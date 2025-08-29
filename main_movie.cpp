#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <map>
#include <set>
#include <algorithm>
#include <sstream>
#include <limits>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

struct Show {
    int id;
    string movieName;
    string timing;
    vector<string> availableSeats;
    string city;
    float rating;
};

struct Booking {
    string username;
    int showId;
    vector<string> seats;
    string paymentMode;
};

vector<Show> shows;
const string movieDataFile = "movie_data.json";
const string bookingsFile = "bookings.txt";
const string usersFile = "users.txt";
const string reviewsFile = "reviews.txt";

map<string, string> users;
string loggedInUser;

// Load registered users
void loadUsers() {
    ifstream fin(usersFile);
    users.clear();
    string u, p;
    while (fin >> u >> p) {
        users[u] = p;
    }
    fin.close();
}

// Load shows from updated JSON structure
void loadShows() {
    ifstream fin(movieDataFile);
    if (!fin) {
        cerr << "Error opening " << movieDataFile << "\n";
        return;
    }

    json j;
    fin >> j;
    shows.clear();

    for (auto& item : j) {
        Show s;
        s.id = item.value("id", -1);
        s.movieName = item.value("movieName", "Unknown");
        s.timing = item.value("timing", "N/A");
        s.city = item.value("city", "N/A");
        s.rating = item.value("rating", 0.0f);

        s.availableSeats.clear();
        if (item.contains("availableSeats")) {
            for (auto& seat : item["availableSeats"]) {
                s.availableSeats.push_back(seat.get<string>());
            }
        }

        shows.push_back(s);
    }

    fin.close();
}

// Save updated shows to JSON (after booking)
void saveShows() {
    json j = json::array();
    for (auto& s : shows) {
        json item;
        item["id"] = s.id;
        item["movieName"] = s.movieName;
        item["timing"] = s.timing;
        item["availableSeats"] = s.availableSeats;
        item["city"] = s.city;
        item["rating"] = s.rating;
        j.push_back(item);
    }
    ofstream fout(movieDataFile);
    fout << setw(4) << j << endl;
    fout.close();
}

// Save booking to file
void saveBooking(const Booking& b) {
    ofstream fout(bookingsFile, ios::app);
    fout << b.username << " " << b.showId << " " << b.paymentMode << " ";
    for (size_t i = 0; i < b.seats.size(); ++i) {
        fout << b.seats[i];
        if (i != b.seats.size() - 1) fout << ",";
    }
    fout << "\n";
    fout.close();
}

// Register user
void registerUser() {
    string u, p;
    cout << "\nEnter new username: ";
    cin >> u;
    if (users.count(u)) {
        cout << "Username already exists!\n";
        return;
    }
    cout << "Enter password: ";
    cin >> p;
    users[u] = p;
    ofstream fout(usersFile, ios::app);
    fout << u << " " << p << "\n";
    fout.close();
    cout << "Registration successful!\n";
}

// Login
bool loginUser() {
    string u, p;
    cout << "\nUsername: ";
    cin >> u;
    cout << "Password: ";
    cin >> p;
    if (users.count(u) && users[u] == p) {
        loggedInUser = u;
        cout << "\nWelcome, " << u << "!\n";
        return true;
    } else {
        cout << "\nInvalid credentials.\n";
        return false;
    }
}

// Display shows (optionally by city)
void displayShows(string cityFilter = "") {
    cout << "\nAvailable Shows" << (cityFilter != "" ? (" in " + cityFilter) : "") << ":\n";
    cout << left << setw(5) << "ID" << setw(35) << "Movie Name" << setw(22)
         << "Timing" << setw(10) << "Seats" << setw(8) << "Rating" << "City" << endl;

    for (auto& s : shows) {
        if (cityFilter.empty() || s.city == cityFilter) {
            cout << left << setw(5) << s.id
                 << setw(35) << s.movieName
                 << setw(22) << s.timing
                 << setw(10) << s.availableSeats.size()
                 << setw(8) << s.rating
                 << s.city << endl;
        }
    }
}

// Book ticket from updated seat list
void bookTicket() {
    int id, num, pay;
    string city, payment;
    cout << "\nEnter your city: ";
    cin >> city;
    displayShows(city);

    cout << "\nEnter show ID: ";
    cin >> id;

    Show* selectedShow = nullptr;
    for (auto& s : shows) {
        if (s.id == id) {
            selectedShow = &s;
            break;
        }
    }

    if (!selectedShow) {
        cout << "Invalid show ID.\n";
        return;
    }

    cout << "\nAvailable Seats: ";
    for (auto& s : selectedShow->availableSeats) cout << s << " ";
    cout << "\nHow many seats? ";
    cin >> num;

    vector<string> seatNums, remainingSeats = selectedShow->availableSeats;
    cout << "Enter seat numbers (e.g., A1 A2): ";
    for (int i = 0; i < num; ++i) {
        string s;
        cin >> s;
        auto it = find(remainingSeats.begin(), remainingSeats.end(), s);
        if (it == remainingSeats.end()) {
            cout << "Seat " << s << " is not available!\n";
            return;
        }
        seatNums.push_back(s);
        remainingSeats.erase(it);
    }

    cout << "Select Payment Method (UPI / Credit / Debit): ";
    cin >> payment;

    selectedShow->availableSeats = remainingSeats;

    Booking b = {loggedInUser, id, seatNums, payment};
    saveBooking(b);
    saveShows();  // Persist seat updates

    cout << "\nBooking Confirmed!\n";
}

// View logged-in user's bookings
void viewBookings() {
    ifstream fin(bookingsFile);
    string line, u;
    cout << "\n--- Your Bookings ---\n";
    while (getline(fin, line)) {
        istringstream ss(line);
        ss >> u;
        if (u == loggedInUser) cout << line << endl;
    }
    fin.close();
}

// View all reviews
void viewReviews() {
    ifstream fin(reviewsFile);
    string line;
    cout << "\n--- Movie Reviews ---\n";
    while (getline(fin, line)) cout << line << endl;
    fin.close();
}

// Leave a new review
void leaveReview() {
    string review;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\nEnter your review: ";
    getline(cin, review);
    ofstream fout(reviewsFile, ios::app);
    fout << loggedInUser << ": " << review << "\n";
    fout.close();
}

int main() {
    loadUsers();
    loadShows();

    int choice;
    do {
        cout << "\n--- Welcome to CLI Movie Booking System ---\n";
        cout << "1. Register\n2. Login\n3. Exit\nChoice: ";
        cin >> choice;
        if (choice == 1) registerUser();
        else if (choice == 2 && loginUser()) break;
    } while (choice != 3);

    if (loggedInUser == "") return 0;

    do {
        cout << "\n1. View Shows\n2. Book Ticket\n3. My Bookings\n4. View Reviews\n5. Leave Review\n6. Logout\nChoice: ";
        cin >> choice;
        switch (choice) {
            case 1: displayShows(); break;
            case 2: bookTicket(); break;
            case 3: viewBookings(); break;
            case 4: viewReviews(); break;
            case 5: leaveReview(); break;
        }
    } while (choice != 6);

    return 0;
}
