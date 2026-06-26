#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdlib>

using namespace std;

struct GymEquipment {
    int id;
    string name;
    string status;
    int totalSessions;
    double totalMinutes;
};

// Function Prototypes
void clearScreen();
void displayMenu();
void pauseSystem();
void initializeEquipment(GymEquipment equip[], int size);
void showDashboard(const GymEquipment equip[], int size);
void logSession(GymEquipment equip[], int size);
void viewStatistics(const GymEquipment equip[], int size);
void searchEquipment(const GymEquipment equip[], int size);
void showTopPerformer(const GymEquipment equip[], int size);
void saveToFile(const GymEquipment equip[], int size);
void loadFromFile(GymEquipment equip[], int size);

// =========================
// MAIN FUNCTION
// =========================
int main() {
    const int MAX_EQUIPMENT = 5;
    GymEquipment gymInventory[MAX_EQUIPMENT];

    loadFromFile(gymInventory, MAX_EQUIPMENT);
    int choice;

    do {
        displayMenu();
        // Input validation for menu
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Enter again: ";
        }
        cin.ignore(1000, '\n'); // Clean buffer

        clearScreen();
        switch (choice) {
            case 1: showDashboard(gymInventory, MAX_EQUIPMENT); pauseSystem(); break;
            case 2: logSession(gymInventory, MAX_EQUIPMENT); saveToFile(gymInventory, MAX_EQUIPMENT); break;
            case 3: viewStatistics(gymInventory, MAX_EQUIPMENT); pauseSystem(); break;
            case 4: searchEquipment(gymInventory, MAX_EQUIPMENT); pauseSystem(); break;
            case 5: cout << "System exiting...\n"; break;
            default: cout << "Invalid choice!\n"; pauseSystem();
        }
    } while (choice != 5);

    return 0;
}

// =========================
// UTILITY FUNCTIONS
// =========================
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseSystem() {
    cout << "\nPress Enter to continue...";
    cin.get(); // Waits for user to press Enter
}

void displayMenu() {
    clearScreen();
    cout << "=========================================\n";
    cout << "      HOSTEL GYM EQUIPMENT TRACKER       \n";
    cout << "=========================================\n";
    cout << "1. View Dashboard\n2. Log Gym Session\n3. View Analytics\n4. Search Equipment\n5. Exit\n";
    cout << "=========================================\nChoice : ";
}

// =========================
// LOG SESSION
// =========================
void logSession(GymEquipment equip[], int size) {
    int targetId, index = -1;
    cout << "Enter Equipment ID : ";
    cin >> targetId;
    cin.ignore(1000, '\n'); // Clear buffer after ID input

    for (int i = 0; i < size; i++) {
        if (equip[i].id == targetId) { index = i; break; }
    }

    if (index == -1) {
        cout << "Equipment ID not found.\n";
        pauseSystem();
        return;
    }

    if (equip[index].status == "Available") {
        equip[index].status = "Occupied";
        cout << "Equipment is now Occupied.\n";
    } else {
        int hour, minute;
        cout << "Enter hours: "; cin >> hour;
        do {
            cout << "Enter minutes (0-59): "; cin >> minute;
        } while (minute < 0 || minute > 59);
        
        cin.ignore(1000, '\n'); // Clear buffer after numeric inputs
        
        equip[index].totalMinutes += hour * 60 + minute;
        equip[index].totalSessions++;
        equip[index].status = "Available";
        cout << "Session recorded successfully.\n";
    }
    pauseSystem();
}

// =========================
// DASHBOARD & SEARCH
// =========================
void showDashboard(const GymEquipment equip[], int size) {
    cout << "===============================================================\n";
    cout << left << setw(10) << "ID" << setw(22) << "Equipment" << setw(15) << "Status" 
         << setw(12) << "Sessions" << "Minutes\n";
    cout << "===============================================================\n";
    for (int i = 0; i < size; i++) {
        cout << left << setw(10) << equip[i].id << setw(22) << equip[i].name << setw(15) 
             << equip[i].status << setw(12) << equip[i].totalSessions << equip[i].totalMinutes << endl;
    }
}

void searchEquipment(const GymEquipment equip[], int size) {
    int id;
    cout << "Enter Equipment ID : "; cin >> id;
    cin.ignore(1000, '\n');
    bool found = false;
    for (int i = 0; i < size; i++) {
        if (equip[i].id == id) {
            cout << "\nEquipment Found: " << equip[i].name << " | Status: " << equip[i].status << endl;
            found = true; break;
        }
    }
    if (!found) cout << "Equipment not found.\n";
}

// =========================
// ANALYTICS & FILE I/O
// =========================
void viewStatistics(const GymEquipment equip[], int size) {
    double total = 0;
    cout << "\n========== ANALYTICS ==========\n";
    for (int i = 0; i < size; i++) {
        cout << left << setw(22) << equip[i].name << " : " << equip[i].totalMinutes << " minutes" << endl;
        total += equip[i].totalMinutes;
    }
    cout << "\nTotal Usage : " << total << " minutes\n\n";
    showTopPerformer(equip, size);
}

void showTopPerformer(const GymEquipment equip[], int size) {
    int maxIndex = 0;
    for (int i = 1; i < size; i++) if (equip[i].totalMinutes > equip[maxIndex].totalMinutes) maxIndex = i;
    cout << "Most Used Equipment : " << equip[maxIndex].name << " (" << equip[maxIndex].totalMinutes << " mins)\n";
}

void saveToFile(const GymEquipment equip[], int size) {
    ofstream outFile("gym_tracker.txt");
    for (int i = 0; i < size; i++) {
        outFile << equip[i].id << "|" << equip[i].name << "|" << equip[i].status << "|" 
                << equip[i].totalSessions << "|" << equip[i].totalMinutes << endl;
    }
    outFile.close();
}

void loadFromFile(GymEquipment equip[], int size) {
    ifstream inFile("gym_tracker.txt");
    if (!inFile) { initializeEquipment(equip, size); saveToFile(equip, size); return; }
    string id, session, minute;
    for (int i = 0; i < size && getline(inFile, id, '|'); i++) {
        equip[i].id = stoi(id);
        getline(inFile, equip[i].name, '|');
        getline(inFile, equip[i].status, '|');
        getline(inFile, session, '|'); equip[i].totalSessions = stoi(session);
        getline(inFile, minute); equip[i].totalMinutes = stod(minute);
    }
    inFile.close();
}

void initializeEquipment(GymEquipment equip[], int size) {
    string names[5] = {"Treadmill A", "Stationary Bike", "Dumbbell Rack", "Bench Press", "Elliptical"};
    for (int i = 0; i < size; i++) {
        equip[i] = {101 + i, names[i], "Available", 0, 0.0};
    }
}
