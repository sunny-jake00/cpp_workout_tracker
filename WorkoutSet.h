#ifndef MAIN_H
#define MAIN_H
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
using namespace std;
//each object is a part (exercise) of the larger class (workout)
class WorkoutSet {
private:
    string date;
    string exercise;
    int sets;
    int reps;
    int weight;
    string notes;
    string muscleGroup;
public:
    //constructors
    WorkoutSet();
    WorkoutSet(string d, string e, int s, int r, int w, string n, string mg);

    //getters
    string getDate() const;
    string getExercise() const;
    int getSets() const;
    int getReps() const;
    int getWeight() const;
    string getNotes() const;
    string getMuscleGroup() const;

    //helpers
    double calcVolume() const; //sets x reps x weight across workout
    double estMax() const; // estimates 1RM using Epley Formula
    bool isBodyweight() const; // returns true if weight == 0.0



    //overloads
    bool operator<(const WorkoutSet& w) const; // compares by date, exercise, then weight
    bool operator==(const WorkoutSet& w) const; // compares two entries entirely
    friend ostream& operator<<(ostream& out, const WorkoutSet& w); //writes to the medium
    friend void getGroupVolume(const vector<WorkoutSet>& v);

    inline static int armVol = 0, backVol = 0,
        chestVol = 0, legVol = 0, coreVol = 0, shoulderVol = 0;
};



#endif //MAIN_H