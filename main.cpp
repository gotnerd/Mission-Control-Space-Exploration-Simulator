/*
 * MISSION CONTROL - Space Exploration Simulator
 *
 * University of Michigan-Flint
 * CSC 175 - Problem Solving and Programming I
 * Fall 2026
 *
 * Development Team:
 * Michael Bonacci - Project Lead & C++ Developer
 * Robby Godfrey   - C++ Developer
 * Tamia Perry     - C++ Developer
 *
 * Language: C++20
 * Build System: CMake
 * Development Environment: CLion
 */

// Standard library dependencies
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <sstream>
#include <iomanip>

using namespace std;

// Mission initialization and simulation control
struct Mission {
    string commanderName, destination;
    int missionday, totalDays;
    double fuel, oxygen, hullIntegrity;
    int supplies, score;
    bool missionActive, missionSuccess;
};
struct PerformanceRecord {
    string commanderName, destination;
    int score;
};

int getChoice(int maximum);
void startMission(PerformanceRecord &record);
void displayInstructions();
void displayRecord(const PerformanceRecord &record);
int calculateScore(const Mission &mission);
void displayMissionStatus(const Mission &mission);
double updatePercentage(double currentValue, double delta);
int updateSupplies(int currentSupplies, int delta);
void displayCrew();
void saveMissionLog(const Mission &mission);
void displayMissionLog();
PerformanceRecord readHighScore();
bool saveHighScore(const PerformanceRecord &record);
void solarStorm(Mission &mission);
void asteroidField(Mission &mission);
void engineFailure(Mission &mission);
void randomEvent(Mission &mission);


int main() {
    srand(time(0));
    PerformanceRecord record = readHighScore();
    int choice;
    do {
        cout << "\nMISSION CONTROL - SPACE EXPLORATION SIMULATOR\n";
        displayRecord(record);
        cout << "1. Start mission\n2. View performance record\n"
             << "3. View mission log\n4. Mission instructions\n5. Exit\n";
        choice = getChoice(5);
        switch (choice) {
            case 1: startMission(record); break;
            case 2: displayRecord(record); break;
            case 3: displayMissionLog(); break;
            case 4: displayInstructions(); break;
            case 5: cout << "Mission Control offline.\n"; break;
        }
    } while (choice != 5 && choice != 0);
    return 0;
}

int getChoice(int maximum) {
    string line;
    int choice;
    char extra;
    while (true) {
        cout << "Enter choice: ";
        if (!getline(cin, line)) return 0;
        istringstream input(line);
        if (input >> choice && !(input >> extra) && choice >= 1 && choice <= maximum)
            return choice;
        cout << "Invalid choice. Select 1 through " << maximum << ".\n";
    }
}

void displayInstructions() {
    cout << "Choose a destination and manage resources during simulated travel.\n"
         << "Each day consumes fuel, oxygen and supplies and presents an emergency.\n"
         << "Reach the destination with all resources above zero.\n"
         << "Successful missions qualify for the performance record.\n"
         << "Daily mission conditions are saved in the mission log.\n"
         << "Travel durations and scoring are simplified simulation rules.\n";
}

void startMission(PerformanceRecord &record) {
    Mission mission = {"", "", 0, 0, 100.0, 100.0, 100.0, 100, 0, true, false};
    cout << "Commander name: ";
    if (!getline(cin, mission.commanderName) || mission.commanderName.empty()) return;
    cout << "1. Moon (3 days)\n2. Mars (5 days)\n3. Europa (7 days)\n";
    switch (getChoice(3)) {
        case 1: mission.destination = "Moon"; mission.totalDays = 3; break;
        case 2: mission.destination = "Mars"; mission.totalDays = 5; break;
        case 3: mission.destination = "Europa"; mission.totalDays = 7; break;
        default: return;
    }
    displayCrew();
    cout << "Launch countdown: ";
    for (int i = 3; i > 0; i--) cout << i << " ";
    cout << "Launch!\n";
    while (mission.missionActive) {
        mission.missionday++;
        mission.fuel = updatePercentage(mission.fuel, -5.0);
        mission.oxygen = updatePercentage(mission.oxygen, -4.0);
        mission.supplies = updateSupplies(mission.supplies, -3);
        displayMissionStatus(mission);
        if (mission.fuel > 0 && mission.oxygen > 0 && mission.supplies > 0)
            randomEvent(mission);
        if (!cin) return;
        displayMissionStatus(mission);
        if (mission.fuel <= 0 || mission.oxygen <= 0 || mission.hullIntegrity <= 0 || mission.supplies <= 0) {
            mission.missionActive = false;
        } else if (mission.missionday == mission.totalDays) {
            mission.missionSuccess = true;
            mission.missionActive = false;

        }
        if (!mission.missionActive)
            mission.score = calculateScore(mission);
        saveMissionLog(mission);
    }
    cout << "\nPOST-MISSION REPORT\nCommander: " << mission.commanderName << '\n';
    displayMissionStatus(mission);
    cout << (mission.missionSuccess ? "MISSION SUCCESS\n" : "MISSION FAILURE\n");
    cout << "Mission performance score: " << mission.score << '\n';
    if (mission.missionSuccess && mission.score > record.score) {
        PerformanceRecord candidate = {mission.commanderName, mission.destination, mission.score};
        if (saveHighScore(candidate)) {
            record = candidate;
            cout << "NEW MISSION PERFORMANCE RECORD\n";
        }
    } else {
        cout << "Performance record unchanged.\n";
    }
}

int calculateScore(const Mission &mission) {
    if (!mission.missionSuccess) return 0;
    double base = 40 + mission.fuel * .20 + mission.oxygen * .15
                + mission.hullIntegrity * .15 + mission.supplies * .10;
    double multiplier = 1.0;
    if (mission.destination == "Mars") multiplier = 1.15;
    else if (mission.destination == "Europa") multiplier = 1.30;
    return static_cast<int>(round(base * multiplier * 10));
}

void displayRecord(const PerformanceRecord &record) {
    if (record.score == 0) cout << "No performance record yet.\n";
    else cout << "Performance record: " << record.commanderName << " | "
              << record.destination << " | " << record.score << " points\n";
}

void displayCrew() {
    vector<string> crew = {"Robby", "Tamia", "Michael"};
    cout << "CREW MEMBERS:\n";
    for (const string &member : crew) cout << member << '\n';
}
void displayMissionStatus(const Mission &mission) {
    cout << "\nMISSION STATUS\nDay: " << mission.missionday << " / " << mission.totalDays
         << "\nDestination: " << mission.destination << '\n';
    cout << "Fuel: " << mission.fuel << "%\nOxygen: " << mission.oxygen
         << "%\nHull Integrity: " << mission.hullIntegrity << "%\nSupplies: " << mission.supplies << '\n';
    // Nested loops: render one ten-segment gauge for each resource.
    vector<string> labels = {"Fuel", "Oxygen", "Hull", "Supplies"};
    vector<double> levels = {mission.fuel, mission.oxygen, mission.hullIntegrity, double(mission.supplies)};
    for (int i = 0; i < 4; i++) {
        cout << left << setw(9) << labels[i] << "[";
        for (int j = 1; j <= 10; j++) {
            string segment = "░";
            if (levels[i] >= j * 10) segment = "█";
            cout << segment;
        }
        cout << "]\n";
    }
}
void saveMissionLog(const Mission &mission) {
    ofstream outFile("missionlog.txt", ios::app);
    if (outFile.is_open()) {
        if (mission.missionday == 1)
            outFile << "\n=== NEW MISSION ===\n";
        outFile << "Commander: " << mission.commanderName << "\n";
        outFile << "Day: " << mission.missionday << " / " << mission.totalDays << "\n";
        outFile << "Destination: " << mission.destination << "\n";
        outFile << "Fuel: " << mission.fuel << "%\n";
        outFile << "Oxygen: " << mission.oxygen << "%\n";
        outFile << "Hull Integrity: " << mission.hullIntegrity << "%\n";
        outFile << "Supplies: " << mission.supplies << "\n";
        if (!mission.missionActive) {
            outFile << (mission.missionSuccess ? "MISSION SUCCESS\n" : "MISSION FAILURE\n");
            outFile << "Mission performance score: " << mission.score << "\n";
        }
        outFile << "--------------------\n";
        outFile.close();
        if (!outFile) cout << "Unable to finish writing mission log.\n";
    } else {
        cout << "Unable to write mission log.\n";
    }
}

void displayMissionLog() {
    ifstream inFile("missionlog.txt");
    string line;
    if (inFile.is_open()) {
        cout << "\nMISSION LOG\n";
        while (getline(inFile, line)) {
            cout << line << "\n";
        }
        inFile.close();
    } else {
        cout << "No mission log available (or file could not be opened).\n";
    }
}

PerformanceRecord readHighScore() {
    PerformanceRecord record = {"", "", 0};
    ifstream inFile("mission_performance.txt");
    if (!inFile) return record;
    if (!getline(inFile, record.commanderName) || !getline(inFile, record.destination)
        || !(inFile >> record.score) || record.score <= 0 || record.score > 1300
        || record.commanderName.empty() || (record.destination != "Moon" && record.destination != "Mars" && record.destination != "Europa")) {
        cout << "Invalid performance record. Starting without a record.\n";
        return {"", "", 0};
    }
    return record;
}
bool saveHighScore(const PerformanceRecord &record) {
    ofstream outFile("mission_performance.txt");
    if (!outFile) { cout << "Unable to save performance record.\n"; return false; }
    outFile << record.commanderName << '\n' << record.destination << '\n' << record.score << '\n';
    outFile.close();
    if (!outFile) { cout << "Unable to finish saving performance record.\n"; return false; }
    return true;
}
double updatePercentage(double currentValue, double delta) {
    double updated = currentValue + delta;
    if (updated < 0.0) {
        updated = 0.0;
    } else if (updated > 100.0) {
        updated = 100.0;
    }
    return updated;
}
int updateSupplies(int currentSupplies, int delta) {
    int updated = currentSupplies + delta;
    if (updated < 0) {
        updated = 0;
    }
    return updated;
}

void solarStorm(Mission &mission) {
    cout << "*** MISSION ALERT ***" << endl;
    cout << "Solar Storm detected!" << endl;
    cout << "1. Alter course" << endl;
    cout << "2. Enter radiation shelter" << endl;
    cout << "3. Continue current trajectory" << endl;
    int choice = getChoice(3);
    if (choice == 0) return;
    if (choice == 1) {
        mission.fuel = updatePercentage(mission.fuel, -12.0);
    }
    else if (choice == 2) {
        mission.oxygen = updatePercentage(mission.oxygen, -6.0);
    }
    else if (choice == 3) {
        mission.hullIntegrity = updatePercentage(mission.hullIntegrity, -18.0);
    }
    cout << "Fuel remaining: " << mission.fuel << endl;
    cout << "Oxygen remaining: " << mission.oxygen << endl;
    cout << "Hull integrity remaining: " << mission.hullIntegrity << endl;
}
void asteroidField(Mission &mission) {
    cout << "*** MISSION ALERT ***" << endl;
    cout << "Asteroid Field detected!" << endl;
    cout << "1. Navigate around asteroid field" << endl;
    cout << "2. Use shields" << endl;
    cout << "3. Continue through asteroid field" << endl;
    int choice = getChoice(3);
    if (choice == 0) return;
    if (choice == 1) {
        mission.fuel = updatePercentage(mission.fuel, -10.0);
    }
    else if (choice == 2) {
        mission.hullIntegrity = updatePercentage(mission.hullIntegrity, -8.0);
    }
    else if (choice == 3) {
        mission.hullIntegrity = updatePercentage(mission.hullIntegrity, -15.0);
    }
    cout << "Fuel remaining: " << mission.fuel << endl;
    cout << "Hull integrity remaining: " << mission.hullIntegrity << endl;
}
void engineFailure(Mission &mission) {
    cout << "*** MISSION ALERT ***" << endl;
    cout << "Engine Failure detected!" << endl;
    cout << "1. Attempt emergency repair" << endl;
    cout << "2. Reduce engine power" << endl;
    cout << "3. Continue at current power" << endl;
    int choice = getChoice(3);
    if (choice == 0) return;
    if (choice == 1) {
        mission.fuel = updatePercentage(mission.fuel, -8.0);
    }
    else if (choice == 2) {
        mission.fuel = updatePercentage(mission.fuel, -5.0);
    }
    else if (choice == 3) {
        mission.fuel = updatePercentage(mission.fuel, -15.0);
    }
    cout << "Fuel remaining: " << mission.fuel << endl;
    cout << "Hull integrity remaining: " << mission.hullIntegrity << endl;
    cout << "Engine Status: Failure handled" << endl;
}
void randomEvent(Mission &mission) {
    int event = rand() % 3 + 1;
    if (event == 1) {
        solarStorm(mission);
    }
    else if (event == 2) {
        asteroidField(mission);
    }
    else if (event == 3) {
        engineFailure(mission);
    }
}


