#include <fstream>
#include <sstream>
#include "WorkoutSet.h"

int main() {
    //data abstraction
    ifstream inFile;
    string filename;
    stringstream ss;
    vector<WorkoutSet> log;
    string d, e, n, trash, line, mg;
    int s, r, w;
    char comma;

    //input
    do {
        cout << "Enter the filename: ";
        cin >> filename;
        cout << filename << endl;

        inFile.open(filename);

        if (!inFile.is_open()) {
            cout << "Wrong filename. Please try again." << endl;
        }
        inFile.clear();
    } while (!inFile);

    //process
    getline(inFile, trash);
    while (getline(inFile, line)) {
        ss.str(line);
        getline(ss, d, ',');
        getline(ss, e, ',');
        ss >> s >> comma >> r >> comma >> w >> comma;
        getline(ss, n, ',');
        getline(ss, mg);
        log.emplace_back(d, e, s, r, w, n, mg);
        ss.str(" ");
        ss.clear();
    }
    inFile.close();

    getGroupVolume(log);
    //output
    cout << fixed << setprecision(1);
    cout << left << setw(15) << "Date" << setw(15) << "Exercise"
        << setw(5) << "Sets" << setw(5) << "Reps" << setw(15) << "Notes"
        << setw(10) << "1RM" << setw(5) << "Volume" <<
            setw(15) << "Muscle Group" << endl;
    for (size_t i = 0; i < log.size(); ++i) {
        cout << log.at(i) << endl;
    }
    cout << "--------------------------------"
            "-----------------------------------------\n"
         << "Total Muscle Group Volume: " << endl;
    cout << "Arms: " << WorkoutSet::armVol << endl;
    cout << "Back: " << WorkoutSet::backVol << endl;
    cout << "Chest: " << WorkoutSet::chestVol << endl;
    cout << "Shoulders: " << WorkoutSet::shoulderVol << endl;
    cout << "Legs: " << WorkoutSet::legVol << endl;
    cout << "Core: " << WorkoutSet::coreVol << endl;

    return 0;
}