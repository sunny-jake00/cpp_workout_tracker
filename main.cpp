#include <fstream>
#include <sstream>
#include "WorkoutSet.h"

int main() {
    //data abstraction
    ifstream inFile("workouts.csv");
    ofstream outFile("workouts.csv", ios::app);
    string dateToken, exToken, nToken, mgToken, filename;
    int setsToken, repsToken, weToken;
    stringstream ss;
    vector<WorkoutSet> log;
    string d, e, n, trash, line, mg;
    int s, r, w;
    char comma;
    char mainchar = '\0';

    //"main menu" sequence
    while (mainchar != 'e') {
        cout << "What would you like to do?" << endl;
        cout << "To read workout history - press 'r'" << endl;
        cout << "To log a new workout - press 'l'" << endl;
        cout << "To view PRs - press 'p'" << endl;
        cout << "To exit - press 'e'" << endl;

        cin >> mainchar;

        //logging workout sequence
        if (mainchar == 'l'){

            if (!outFile){
                cout << "Error: File not open" << endl;
            }

            cin.ignore();
            cout << "Enter workout date (YYYY-MM-DD):" << endl;
            getline(cin, dateToken);
            outFile << endl << dateToken << ',';

            cout << "Enter exercise:" << endl;
            getline(cin, exToken);
            outFile << exToken << ',';

            cout << "Enter number of sets:" << endl;
            cin >> setsToken;
            outFile << setsToken << ',';

            cout << "Enter number of reps:" << endl;
            cin >> repsToken;
            outFile << repsToken << ',';

            cout << "Enter weight (lbs):" << endl;
            cin >> weToken;
            outFile << weToken << ',';
            cin.ignore();

            cout << "Enter notes: " << endl;
            getline(cin, nToken);
            outFile << nToken << ',';


            cout << "Enter muscle group" << endl;
            getline(cin, mgToken);
            outFile << mgToken << endl;

            cout << "What would you like to do next?" << endl;
            cout << "To log another workout - press 'l'" << endl;
            cout << "To read workout history - press 'r'" << endl;
            cout << "To view PRs - press 'p'" << endl;
            cout << "To exit - press 'e'" << endl;
            cin >> mainchar;
        }

        //reading file & report sequence
        else if (mainchar == 'r')   {
            //file reading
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
                << setw(10) << "1RM" << setw(8) << "Volume" <<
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
            cout << "Core: " << WorkoutSet::coreVol << endl << endl;


            cout << "What would you like to do next?" << endl;
            cout << "To log a new workout - press 'l'" << endl;
            cout << "To view PRs - press 'p'" << endl;
            cout << "To exit - press 'e'" << endl;
            cin >> mainchar;
        }

        //exit sequence
        else if (mainchar == 'e') {
            if (outFile.is_open()) { outFile.close(); }
            cout << "Thank you! Getting stronger!";
            break;
        }

        else {
            cout << "Invalid choice. Try 'r', 'l', 'p', or 'e'. \n";
        }
    }

    return 0;
}