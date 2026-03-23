#include <iostream>
using namespace std;
// ---------------- CLASSES ----------------
class User {
public:
    string username, password;
};
class Bus {
public:
    int busID, seats;
    string busName, from, to;
    float fare;
    Bus& setDetails(int id, string name, string f, string t, float fare, int seats) {
        this->busID   = id;
        this->busName = name;
        this->from    = f;
        this->to      = t;
        this->fare    = fare;
        this->seats   = seats;
        return *this;  
    }
    friend void showBusInfo(Bus b);      // Friend Function Declaration
};

// ---------------- FRIEND FUNCTION Access----------------
void showBusInfo(Bus b) {
    cout << "ID: "    << b.busID
         << " | Name: " << b.busName
         << " | From: " << b.from
         << " | To: "   << b.to
         << " | Fare: " << b.fare
         << " | Seats: "<< b.seats << endl;
}
// Length Check
bool isSame(string a, string b) {
    if (a.length() != b.length()) return false;
    for (int i = 0; i < a.length(); i++) {
        if (tolower(a[i]) != tolower(b[i])) return false;
    }
    return true;
}
// ---------------- FUNCTION DECLARATIONS ----------------
void signup(User* users, int& userCount);
bool login(User* users, int userCount, string& currentUser);
void adminPanel(Bus* buses, int& busCount);
void userPanel(Bus* buses, int busCount, string currentUser);
// ---------------- SIGNUP ----------------
void signup(User* users, int& userCount) {
    cout << "Enter Username: ";
    cin >> users[userCount].username;
    cout << "Enter Password: ";
    cin >> users[userCount].password;
    userCount++;
    cout << "Signup Successful!\n";
}
// ---------------- LOGIN ----------------
bool login(User* users, int userCount, string& currentUser) {
    string u, p;
    cout << "Enter Username: ";
    cin >> u;
    cout << "Enter Password: ";
    cin >> p;
    for (int i = 0; i < userCount; i++) {
        if (users[i].username == u && users[i].password == p) {
            currentUser = u;
            return true;
        }
    }
    return false;
}
// ---------------- ADMIN PANEL ----------------
void adminPanel(Bus* buses, int& busCount) {
    int ch;
    do {
        cout << "\n---   Admin Panel ---\n";
        cout << "1. Add Bus\n2. Delete Bus\n3. View Buses\n4. Logout\nChoice: ";
        cin >> ch;

        if (ch == 1) {
            int id, seats;
            string name, f, t;
            float fare;
            cout << "Enter Bus ID: ";    cin >> id;
            cout << "Enter Bus Name: ";  cin >> name;
            cout << "From: ";            cin >> f;
            cout << "To: ";              cin >> t;
            cout << "Fare: ";            cin >> fare;
            cout << "Seats: ";           cin >> seats;
            buses[busCount].setDetails(id, name, f, t, fare, seats);
            busCount++;
            cout << "Bus Added!\n";
        }
        else if (ch == 2) {
            int id;
            cout << "Enter Bus ID: ";
            cin >> id;
            bool found = false;
            for (int i = 0; i < busCount; i++) {
                if (buses[i].busID == id) {
                    for (int j = i; j < busCount - 1; j++) {
                        buses[j] = buses[j + 1];
                    }
                    busCount--;
                    found = true;
                    cout << "Bus Deleted!\n";
                    break;
                }
            }
            if (!found) {
                cout << "Bus Not Found!\n";
            }
        }
        else if (ch == 3) {
            if (busCount == 0) {
                cout << "No buses available!\n";
            } else {
                for (int i = 0; i < busCount; i++) {
                    showBusInfo(buses[i]);  // Friend function use ho raha hai
                }
            }
        }
    } while (ch != 4);
}
// ---------------- USER PANEL ----------------
void userPanel(Bus* buses, int busCount, string currentUser) {
    int ch;
    do {
        cout << "\n--- User Panel ---\n";
        cout << "1. View Buses\n2. Book Ticket\n3. Logout\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            for (int i = 0; i < busCount; i++) {
                showBusInfo(buses[i]);  // Friend function use ho raha hai
            }
        }
        else if (ch == 2) {
            string f, t;
            cout << "From: ";
            cin >> f;
            cout << "To: ";
            cin >> t;
            bool found = false;
            cout << "\nAvailable Buses:\n";
            for (int i = 0; i < busCount; i++) {
                if (isSame(buses[i].from, f) && isSame(buses[i].to, t)) {
                    showBusInfo(buses[i]);  // Friend function use ho raha hai
                    found = true;
                }
            }
            if (!found) {
                cout << "Route not available!\n";
                continue;
            }
            int id, seats;
            cout << "Enter Bus ID: ";
            cin >> id;
            cout << "Seats: ";
            cin >> seats;
            for (int i = 0; i < busCount; i++) {
                if (buses[i].busID == id &&
                    isSame(buses[i].from, f) &&
                    isSame(buses[i].to, t)) {
                    if (seats <= buses[i].seats) {
                        buses[i].seats -= seats;
                        cout << "\nTicket Booked!\n";
                        cout << "User: " << currentUser << endl;
                        cout << "Bus: "  << buses[i].busName << endl;
                        cout << "Total Fare: " << buses[i].fare * seats << endl;
                    } else {
                        cout << "Not enough seats!\n";
                    }
                    break;
                }
            }
        }

    } while (ch != 3);
}
// ---------------- MAIN Function----------------
int main() {
    User* users = new User[100];  // Dynamci Memory
    Bus* buses  = new Bus[100];
    int userCount = 0;
    int busCount  = 0;
    string currentUser;
    int choice;
    while (true) {
        cout<<"========================================\n";
        cout <<"\nWELCOME TO  BUS  MANAGEMENT  SYSTEM  \n";
        cout<<"=========================================\n";
        cout << "1. Signup\n2. Login\n3. Exit\nChoice: ";
        cin >> choice;
        if (choice == 1) {
            signup(users, userCount);
        }
        else if (choice == 2) {
            if (!login(users, userCount, currentUser)) {
                cout << "Invalid Credentials!\n";
                continue;
            }
            cout << "Login Successful!\n";
            int role;
            cout << "1. Admin\n2. User\nChoice: ";
            cin >> role;
            if (role == 1) adminPanel(buses, busCount);
            else           userPanel(buses, busCount, currentUser);
        }
        else if (choice == 3) break;
    }
    delete[] users;
    delete[] buses;
    return 0;
}