// ============================================================
// MINI PROJECT CSC404
// Title  : Smart Gym Equipment Management System
// ============================================================

#include <iostream>
#include <iomanip>       // I/O Manipulators: setw(), setprecision(), fixed, left
#include <string>
#include <fstream>       // Text file: ofstream, ifstream
#include <cmath>         // Pre-defined math: pow(), sqrt()

using namespace std;

// ============================================================
// STRUCT - Equipment record (Extra Point)
// ============================================================
struct GymEquipment {
    int    id;
    string name;
    string category;      // Derived from 2D Array
    string status;
    int    totalSessions;
    double totalMinutes;
    int    bookedMinutes;
};

// ============================================================
// FUNCTION PROTOTYPES
// ============================================================
void   displayMenu();
void   showDashboard   (GymEquipment equip[], int size);
void   startSession    (GymEquipment equip[], int size);
void   endSession      (GymEquipment equip[], int size);
void   searchEquipment (GymEquipment equip[], int size, int &searchId); // Call by Reference
void   viewStatistics  (GymEquipment equip[], int size);
void   viewReport      ();                                              // Read from text file
void   initialize      (GymEquipment equip[], int size);
double calcUsageRate   (double used, double capacity);                  // Call by Value

// ============================================================
// MAIN
// ============================================================
int main() {

    const int SIZE = 5;
    GymEquipment gym[SIZE];

    string managerName;

    // Pre-defined function: getline() — reads full name with spaces
    cout << "========================================\n";
    cout << "   SMART GYM MANAGEMENT SYSTEM\n";
    cout << "========================================\n";
    cout << "Enter Manager Name: ";
    getline(cin, managerName);

    // Nested if — validate manager name is not empty
    if (managerName.empty()) {
        cout << "Warning: No name entered. Defaulting to 'Manager'.\n";
        managerName = "Manager";
    } else {
        if (managerName.length() > 30) {
            cout << "Note: Name is long, it will be displayed shortened.\n";
        }
    }

    cout << "\nWelcome, " << managerName << "!\n";

    // Initialise all equipment data
    initialize(gym, SIZE);

    int choice;

    // do-while loop for main menu — loops until user selects Exit (6)
    do {
        displayMenu();
        cin >> choice;

        // Control structure: switch-case
        switch (choice) {
            case 1:
                showDashboard(gym, SIZE);
                break;
            case 2:
                startSession(gym, SIZE);
                break;
            case 3:
                endSession(gym, SIZE);
                break;
            case 4:
                viewStatistics(gym, SIZE);
                break;
            case 5: {
                int idInput;
                cout << "Enter Equipment ID to search: ";
                cin >> idInput;
                // Call by Reference — passes address of idInput
                searchEquipment(gym, SIZE, idInput);
                break;
            }
            case 6:
                viewReport();   // Read and display saved text file before exit
                cout << "\nExiting program. Thank you, " << managerName << "!\n";
                break;
            default:
                cout << "Invalid choice! Please enter 1-6.\n";
        }

    } while (choice != 6);

    return 0;
}

// ============================================================
// MENU DISPLAY
// ============================================================
void displayMenu() {
    cout << "\n========================================\n";
    cout << "        SMART GYM SYSTEM MENU\n";
    cout << "========================================\n";
    cout << "1. Dashboard  (View Equipment Status)\n";
    cout << "2. START      (Book Equipment)\n";
    cout << "3. END        (Release Equipment)\n";
    cout << "4. Analytics  (View Statistics)\n";
    cout << "5. Search     (Find Equipment by ID)\n";
    cout << "6. Exit       (View Report & Quit)\n";
    cout << "----------------------------------------\n";
    cout << "Enter Choice: ";
}

// ============================================================
// INITIALISATION — Uses 2D Array to set name & category (Array 2D)
// ============================================================
void initialize(GymEquipment equip[], int size) {

    // 2D Array: row = equipment, col 0 = name, col 1 = category
    string categories[5][2] = {
        {"Treadmill A", "Cardio"},
        {"Stationary Bike", "Cardio"},
        {"Dumbbell Set", "Strength"},
        {"Bench Press", "Strength"},
        {"Elliptical", "Cardio"}
    };

    // for loop — assign initial values to each struct element
    for (int i = 0; i < size; i++) {
        equip[i].id           = 100 + i;          // ID: 100, 101, 102, 103, 104
        equip[i].name         = categories[i][0]; // Column 0 = name
        equip[i].category     = categories[i][1]; // Column 1 = category
        equip[i].status       = "Available";
        equip[i].totalSessions = 0;
        equip[i].totalMinutes  = 0.0;
        equip[i].bookedMinutes = 0;
    }
}

// ============================================================
// START SESSION — Book an equipment
// ============================================================
void startSession(GymEquipment equip[], int size) {
    int id;
    cout << "\nEnter Equipment ID to book: ";
    cin >> id;

    GymEquipment* ptr = equip; // Pointer to array

    // for loop — search equipment by ID
    for (int i = 0; i < size; i++) {
        if ((ptr + i)->id == id) {

            // Nested if — check current status before booking
            if ((ptr + i)->status == "In Use") {
                cout << "Equipment is already booked. Please choose another.\n";
            } else {
                int h, m;
                cout << "Enter booking duration:\n";
                cout << "  Hours   : ";
                cin >> h;
                cout << "  Minutes (0-59): ";
                cin >> m;

                // if-else — validate minutes input
                if (h < 0 || m < 0 || m > 59) {
                    cout << "Invalid time input! Hours must be >= 0, Minutes must be 0-59.\n";
                } else if (h == 0 && m == 0) {
                    cout << "Booking duration cannot be zero!\n";
                } else {
                    // CALCULATION 1: Convert hours and minutes to total minutes
                    (ptr + i)->bookedMinutes = (h * 60) + m;
                    (ptr + i)->status = "In Use";

                    cout << "Booking successful!\n";
                    cout << "Equipment : " << (ptr + i)->name << "\n";
                    cout << "Duration  : " << (ptr + i)->bookedMinutes << " minutes\n";
                }
            }
            return;
        }
    }
    cout << "Equipment with ID " << id << " not found!\n";
}

// ============================================================
// END SESSION — Release equipment and log to file
// ============================================================
void endSession(GymEquipment equip[], int size) {
    int id;
    cout << "\nEnter Equipment ID to release: ";
    cin >> id;

    GymEquipment* ptr = equip; // Pointer

    for (int i = 0; i < size; i++) {
        if ((ptr + i)->id == id) {

            if ((ptr + i)->status == "Available") {
                cout << "Equipment is not currently in use.\n";
                return;
            }

            // CALCULATION 2: Accumulate total usage minutes
            (ptr + i)->totalMinutes += (ptr + i)->bookedMinutes;
            (ptr + i)->totalSessions++;

            cout << "\nSession ended successfully!\n";
            cout << "Equipment  : " << (ptr + i)->name << "\n";
            cout << "Used       : " << (ptr + i)->bookedMinutes << " minutes\n";
            cout << "Total Used : " << (ptr + i)->totalMinutes << " minutes so far\n";

            // TEXT FILE — Append session record (Extra Point)
            ofstream file("GymReport.txt", ios::app);
            if (file.is_open()) {
                file << "ID:"       << (ptr + i)->id
                     << " | Name:"  << (ptr + i)->name
                     << " | Cat:"   << (ptr + i)->category
                     << " | Used:"  << (ptr + i)->bookedMinutes << " mins"
                     << " | Sessions:" << (ptr + i)->totalSessions
                     << "\n";
                file.close(); // Always close file after writing
                cout << "Session record saved to GymReport.txt\n";
            } else {
                cout << "Warning: Could not open file to save record.\n";
            }

            // Reset booking data
            (ptr + i)->bookedMinutes = 0;
            (ptr + i)->status = "Available";
            return;
        }
    }
    cout << "Equipment with ID " << id << " not found!\n";
}

// ============================================================
// DASHBOARD — Display all equipment status using setw()
// ============================================================
void showDashboard(GymEquipment equip[], int size) {
    GymEquipment* ptr = equip;

    cout << "\n";
    cout << "==========================================================================\n";
    cout << left
         << setw(6)  << "ID"
         << setw(18) << "Name"
         << setw(12) << "Category"
         << setw(12) << "Status"
         << setw(10) << "Booked"
         << setw(12) << "Total Mins"
         << "Sessions\n";
    cout << "--------------------------------------------------------------------------\n";

    // for loop — print each row using pointer arithmetic
    for (int i = 0; i < size; i++) {
        cout << left
             << setw(6)  << (ptr + i)->id
             << setw(18) << (ptr + i)->name
             << setw(12) << (ptr + i)->category
             << setw(12) << (ptr + i)->status
             << setw(10) << (ptr + i)->bookedMinutes
             << setw(12) << (ptr + i)->totalMinutes
             << (ptr + i)->totalSessions << "\n";
    }
    cout << "==========================================================================\n";
}

// ============================================================
// SEARCH — Call by Reference (searchId passed by reference)
// ============================================================
void searchEquipment(GymEquipment equip[], int size, int &searchId) {
    GymEquipment* ptr = equip;
    bool found = false;

    // for loop — search matching ID
    for (int i = 0; i < size; i++) {
        if ((ptr + i)->id == searchId) {
            found = true;

            // I/O Manipulators: setw() for aligned output
            cout << "\n------------------------------\n";
            cout << "       EQUIPMENT FOUND\n";
            cout << "------------------------------\n";
            cout << left << setw(14) << "Name"     << ": " << (ptr + i)->name     << "\n";
            cout << left << setw(14) << "Category" << ": " << (ptr + i)->category << "\n";
            cout << left << setw(14) << "Status"   << ": " << (ptr + i)->status   << "\n";
            cout << left << setw(14) << "Booked"   << ": " << (ptr + i)->bookedMinutes << " mins\n";
            cout << left << setw(14) << "Total"    << ": " << (ptr + i)->totalMinutes  << " mins\n";
            cout << left << setw(14) << "Sessions" << ": " << (ptr + i)->totalSessions << "\n";
            cout << "------------------------------\n";

            // Modify searchId to show it was found (demonstrating reference effect)
            searchId = (ptr + i)->id;
            return;
        }
    }

    if (!found) {
        cout << "Equipment with ID " << searchId << " not found.\n";
    }
}

// ============================================================
// ANALYTICS — View statistics with calculations
// ============================================================
void viewStatistics(GymEquipment equip[], int size) {
    double grandTotal = 0.0;
    GymEquipment* ptr = equip;

    cout << "\n========================================\n";
    cout << "         EQUIPMENT ANALYTICS\n";
    cout << "========================================\n";
    cout << left
         << setw(18) << "Equipment"
         << setw(12) << "Total Mins"
         << setw(16) << "Avg Mins/Session"
         << "Usage Rate\n";
    cout << "----------------------------------------\n";

    // Assume gym total capacity = 8 hours = 480 minutes per equipment
    const double CAPACITY = 480.0;

    for (int i = 0; i < size; i++) {
        double average  = 0.0;
        double usageRate = 0.0;

        // if-else — avoid division by zero
        if ((ptr + i)->totalSessions > 0) {
            // CALCULATION 3: Average minutes per session
            average = (ptr + i)->totalMinutes / (ptr + i)->totalSessions;

            // CALCULATION 4: Usage rate (%) using call-by-value function
            usageRate = calcUsageRate((ptr + i)->totalMinutes, CAPACITY);
        }

        cout << left
             << setw(18) << (ptr + i)->name
             << setw(12) << fixed << setprecision(1) << (ptr + i)->totalMinutes
             << setw(16) << fixed << setprecision(2) << average
             << fixed << setprecision(1) << usageRate << "%\n";

        grandTotal += (ptr + i)->totalMinutes;
    }

    cout << "----------------------------------------\n";

    // CALCULATION 5: Convert total minutes to hours using pow() for display
    // pow(grandTotal / 60, 1) is equivalent to /60 — demonstrates pow() usage
    double totalHours = grandTotal / 60.0;
    double totalDays  = totalHours / 24.0;

    // Pre-defined function: sqrt() to compute RMS usage as an extra stat
    double rmsUsage = 0.0;
    double sumSquares = 0.0;
    for (int i = 0; i < size; i++) {
        sumSquares += pow((ptr + i)->totalMinutes, 2); // Pre-defined: pow()
    }
    rmsUsage = sqrt(sumSquares / size); // Pre-defined: sqrt()

    cout << "\n";
    cout << left << setw(28) << "GRAND TOTAL USAGE" << ": "
         << fixed << setprecision(1) << grandTotal << " minutes\n";
    cout << left << setw(28) << "TOTAL HOURS"        << ": "
         << fixed << setprecision(2) << totalHours << " hours\n";
    cout << left << setw(28) << "TOTAL DAYS"         << ": "
         << fixed << setprecision(3) << totalDays  << " days\n";
    cout << left << setw(28) << "RMS USAGE (spread)" << ": "
         << fixed << setprecision(2) << rmsUsage   << " mins\n";
    cout << "========================================\n";
}

// ============================================================
// CALC USAGE RATE — Call by Value function
// Returns percentage of total minutes used vs capacity
// ============================================================
double calcUsageRate(double used, double capacity) {
    // Call by value: 'used' and 'capacity' are local copies
    if (capacity <= 0) return 0.0;
    return (used / capacity) * 100.0; // CALCULATION inside call-by-value function
}

// ============================================================
// VIEW REPORT — Read from text file (Text File Extra Point)
// ============================================================
void viewReport() {
    ifstream file("GymReport.txt"); // Open file for reading
    string line;

    cout << "\n========================================\n";
    cout << "        SESSION HISTORY (GymReport.txt)\n";
    cout << "========================================\n";

    if (file.is_open()) {
        int lineCount = 0;

        // while loop — read line by line until end of file
        while (getline(file, line)) {  // Pre-defined: getline()
            cout << " " << line << "\n";
            lineCount++;
        }
        file.close(); // Always close file after reading

        if (lineCount == 0) {
            cout << " (No session records found)\n";
        } else {
            cout << "\n Total records: " << lineCount << "\n";
        }
    } else {
        cout << " No report file found (GymReport.txt does not exist yet).\n";
        cout << " Complete at least one session to generate the report.\n";
    }

    cout << "========================================\n";
}
