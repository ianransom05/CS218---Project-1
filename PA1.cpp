// PA1.cpp
// CS218 Project 1 - Curve Calculator for Grades
// Build: g++ FinalGrade.cpp Gradebook.cpp PA1.cpp -o Project1
// Run: ./Project1


#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
#include <cctype>
#include "FinalGrade.h"
#include "Gradebook.h"

using namespace std;

static bool isQuit(const string& s) {
    return s == "Q" || s == "q";
}

static bool parseDouble(const string& s, double& out){
    //strict parse allows leading and trailing space; rejects other text
    try{
        size_t idx = 0;
        out = stod(s, &idx);
        while (idx < s.size()) {
            if (!isspace(static_cast<unsigned char>(s[idx]))) return false;
            ++idx;
        }
        return true;
    } catch (...) {
        return false;
    }
}

static double round2(double x){
    return std::round(x * 100.0) / 100.0;
}

static void printOriginalReport(const Gradebook& gb) {
    cout << "The original gradebook for CS218:\n";
    gb.print(); //prints each line "Score: xx.xx Letter Grade: X"
    cout << "The number of scores is: " << gb.getSize() << '\n';

    FinalGrade mx = gb.getMax();
    FinalGrade mn = gb.getMin();

    cout << "The maximum score is: "
        << "Score: " << fixed << setprecision(SIGDIGITS) << setw(WIDTH) << mx.getScore()
        << "    Letter Grade: " << mx.decideLetterGrade() << '\n';

    cout << "The minimum score is: "
        << "Score: " << fixed << setprecision(SIGDIGITS) << setw(WIDTH) << mn.getScore()
        << "    Letter Grade: " << mn.decideLetterGrade() << '\n';

    cout << "The original average score is: "
        << fixed << setprecision(SIGDIGITS) << round2(gb.getAverage()) << "\n\n";
}

static void printCurvedReport(const Gradebook& gb_curved, double expectedAvg) {
    cout << "The expected average score is: "
        << fixed << setprecision(SIGDIGITS) << round2(expectedAvg) << '\n';

    cout << "The curved gradebook for CS218:\n";
    gb_curved.print();
    cout << "The number of scores is: " << gb_curved.getSize() <<'\n';

    FinalGrade mx = gb_curved.getMax();
    FinalGrade mn = gb_curved.getMin();

    cout << "The maximum score is: "
        << "Score: " << fixed << setprecision(SIGDIGITS) << setw(WIDTH) << mx.getScore()
        << "    Letter Grade: " << mx.decideLetterGrade() << '\n';

    cout << "The minimum score is: "
        << "Score: " << fixed << setprecision(SIGDIGITS) << setw(WIDTH)
<< mn.getScore()
        << "    Letter Grade: " << mn.decideLetterGrade() << '\n'; 

    cout << "The actual average score is: "
        << fixed << setprecision(SIGDIGITS) << round2(gb_curved.getAverage()) << "\n\n";
}

int main() {
    Gradebook original;

    // ===== Input loop for scores =====
    while (true) {
        cout << "Please enter a score for CS218 (type 'Q' or 'q' to quit):  ";
        string line;
        if (!getline(cin, line)) break;
        if (isQuit(line)) break;

        double val = 0.0;
        if (!parseDouble(line, val)) {
            cout << "Invalid input, please try again...\n";
            continue;
        }
        if (val < MIN_SCORE || val > MAX_SCORE) {
            cout << "The score is not in the correct range, please try again...\n";
            continue;
        }
        original.insert(FinalGrade(val));
    }

    if (original.getSize() == 0) {
        cout << "The gradebook is Empty!\n";
        cout << "Thank you for using CS218 Grade Curve Calculator.\n";
        return 0;
    }

    // ===== Loop for expected average (curving) =====
    while (true) {
        cout << "The original average score is: "
             << fixed << setprecision(SIGDIGITS) << round2(original.getAverage()) << '\n';

        cout << "Please enter your expected average score to curve (type 'Q' \n"
                "or 'q' to quit):  ";

        string line;
        if (!getline(cin, line)) break;
        if (isQuit(line)) {
            cout << "Thank you for using CS218 Grade Curve Calculator.\n";
            break;
        }

        double expected = 0.0;
        if (!parseDouble(line, expected)) {
            cout << "Invalid input, please try again...\n\n";
            continue;
        }

        const double origAvg = original.getAverage();

        // Special “perfect” message if the two-decimal-rounded values match.
        if (round2(expected) == round2(origAvg)) {
            cout << "The scores are perfect, no need for the grading curve!\n\n";
            continue;
        }

        // Must be > original average and <= 100
        if (!(expected > origAvg && expected <= MAX_SCORE)) {
            cout << "The expected average is not in the correct range, please\n"
                    "try again...\n\n";
            continue;
        }

        // Curve: copy original, then add delta and cap at 100
        Gradebook curved = original;
        const double delta = expected - origAvg;
        curved.incrementScore(delta);

        // Reports exactly like the sample
        printOriginalReport(original);
        printCurvedReport(curved, expected);
    }

    return 0;
int main() {
    Gradebook original;

    // ===== Input loop for scores =====
    while (true) {
        cout << "Please enter a score for CS218 (type 'Q' or 'q' to quit):  ";
        string line;
        if (!getline(cin, line)) break;
        if (isQuit(line)) break;

        double val = 0.0;
        if (!parseDouble(line, val)) {
            cout << "Invalid input, please try again...\n";
            continue;
        }
        if (val < MIN_SCORE || val > MAX_SCORE) {
            cout << "The score is not in the correct range, please try again...\n";
            continue;
        }
        original.insert(FinalGrade(val));
    }

    if (original.getSize() == 0) {
        cout << "The gradebook is Empty!\n";
        cout << "Thank you for using CS218 Grade Curve Calculator.\n";
        return 0;
    }

    // ===== Loop for expected average (curving) =====
    while (true) {
        cout << "The original average score is: "
             << fixed << setprecision(SIGDIGITS) << round2(original.getAverage()) << '\n';

        cout << "Please enter your expected average score to curve (type 'Q' \n"
                "or 'q' to quit):  ";

        string line;
        if (!getline(cin, line)) break;
        if (isQuit(line)) {
            cout << "Thank you for using CS218 Grade Curve Calculator.\n";
            break;
        }

        double expected = 0.0;
        if (!parseDouble(line, expected)) {
            cout << "Invalid input, please try again...\n\n";
            continue;
        }

        const double origAvg = original.getAverage();

        // Special “perfect” message if the two-decimal-rounded values match.
        if (round2(expected) == round2(origAvg)) {
            cout << "The scores are perfect, no need for the grading curve!\n\n";
            continue;
        }

        // Must be > original average and <= 100
        if (!(expected > origAvg && expected <= MAX_SCORE)) {
            cout << "The expected average is not in the correct range, please\n"
                    "try again...\n\n";
            continue;
        }

        // Curve: copy original, then add delta and cap at 100
        Gradebook curved = original;
        const double delta = expected - origAvg;
        curved.incrementScore(delta);

        // Reports exactly like the sample
        printOriginalReport(original);
        printCurvedReport(curved, expected);
    }

    return 0;
}
}
