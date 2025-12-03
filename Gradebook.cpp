// Gradebook.cpp
#include <iostream>
#include <iomanip>
#include "Gradebook.h"
#include "FinalGrade.h"

using namespace std;

// --- default constructor ---
Gradebook::Gradebook() : scores{} {}

// --- size of current gradebook ---
int Gradebook::getSize() const {
    return static_cast<int>(scores.size());
}

// --- insert a FinalGrade at end ---
void Gradebook::insert(FinalGrade newFG) {
    scores.push_back(newFG);
}

// --- return FinalGrade holding the maximum score ---
FinalGrade Gradebook::getMax() const {
    if (scores.empty()) {
        // if empty, return a default FinalGrade (score = 0)
        return FinalGrade{};
    }
    const FinalGrade* best = &scores.front();
    for (const auto& fg : scores) {
        if (fg.getScore() > best->getScore()) best = &fg;
    }
    return *best; // return a copy
}

// --- return FinalGrade holding the minimum score ---
FinalGrade Gradebook::getMin() const {
    if (scores.empty()) {
        return FinalGrade{};
    }
    const FinalGrade* worst = &scores.front();
    for (const auto& fg : scores) {
        if (fg.getScore() < worst->getScore()) worst = &fg;
    }
    return *worst; // return a copy
}

// --- return average score among all scores ---
double Gradebook::getAverage() const {
    if (scores.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& fg : scores) sum += fg.getScore();
    return sum / static_cast<double>(scores.size());
}

// --- curve each score upward by value, but do not exceed MAX_SCORE ---
void Gradebook::incrementScore(double value) {
    for (auto& fg : scores) {
        double newScore = fg.getScore() + value;
        if (newScore > MAX_SCORE) newScore = MAX_SCORE;   // cap at 100
        fg.setScore(newScore); // FinalGrade::setScore guards [0,100]
    }
}

// --- print every FinalGrade in the current gradebook ---
void Gradebook::print() const {
    for (const auto& fg : scores) {
        cout << "Score: " << fixed << setprecision(SIGDIGITS) << setw(WIDTH)
             << fg.getScore() << "  "  // exactly two spaces
             << "Letter Grade: " << fg.decideLetterGrade() << '\n';
    }
}
