#include "WorkoutSet.h"
WorkoutSet::WorkoutSet() {
    date = " ";
    exercise = " ";
    sets = 0;
    reps = 0;
    weight = 0;
    notes = " ";
    muscleGroup = "core";
}
WorkoutSet::WorkoutSet(string d, string e, int s, int r, int w, string n, string mg) {
    date = d;
    exercise = e;
    sets = s;
    reps = r;
    weight = w;
    notes = n;
    muscleGroup = mg;
}

//getters
string WorkoutSet::getDate() const {
    return date;
}
string WorkoutSet::getExercise() const {
    return exercise;
}
int WorkoutSet::getSets() const {
    return sets;
}
int WorkoutSet::getReps() const {
    return reps;
}
int WorkoutSet::getWeight() const {
    return weight;
}
string WorkoutSet::getNotes() const {
    return notes;
}
string WorkoutSet::getMuscleGroup() const {
    return muscleGroup;
}

//helpers
double WorkoutSet::calcVolume() const {
    if (reps <=0 || weight <= 0.0) {
        return 0.0;
    }
    return sets * weight * reps;
}
double WorkoutSet::estMax() const {
    return weight * (1 + reps/30.0);
}
bool WorkoutSet::isBodyweight() const{
    return weight == 0;
}
void getGroupVolume(const vector<WorkoutSet>& v) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (v.at(i).muscleGroup == "chest") {
            ++WorkoutSet::chestVol;
        }
        if (v.at(i).muscleGroup == "back") {
            ++WorkoutSet::backVol;
        }
        if (v.at(i).muscleGroup == "arms") {
            ++WorkoutSet::armVol;
        }
        if (v.at(i).muscleGroup == "legs") {
            ++WorkoutSet::legVol;
        }
        if (v.at(i).muscleGroup == "core") {
            ++WorkoutSet::coreVol;
        }
        if (v.at(i).muscleGroup == "shoulders") {
            ++WorkoutSet::shoulderVol;
        }
    }
}

//overloads
bool WorkoutSet::operator<(const WorkoutSet& w) const {
    if (w.date != this->date) {
        return w.date < this->date;
    }
    if (w.date == this->date && w.exercise != this->exercise){
        return w.exercise < this->exercise;
    }
    return w.weight < this->weight;
}
bool WorkoutSet::operator==(const WorkoutSet& w) const {
    return w.date == this->date;
}
ostream& operator<<(ostream& out, const WorkoutSet& w) {
    out << left << setw(15) << w.date << setw(15) << w.exercise <<
        setw(5) << w.sets << setw(5) << w.reps << setw(15) << w.notes
        << setw(10) << w.estMax() << setw(5) << w.calcVolume() <<
            setw(15) << w.muscleGroup;
    return out;
}
