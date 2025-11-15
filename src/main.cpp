#include "Student.h"
#include <iostream>
#include <vector>
#include <limits>
#include "Pair.h"  // Make sure you have your Pair template here

using namespace std;

void menu() {
    cout << "\n=== Grade Analyzer ===\n"
         << "1. Add student\n"
         << "2. List students\n"
         << "3. Sort by name (A->Z)\n"
         << "4. Sort by grade (high->low)\n"
         << "5. Search exact name\n"
         << "6. Search partial name\n"
         << "7. Show statistics (average, highest & lowest)\n"
         << "8. Exit\n"
         << "Choice: ";
}

// Bonus: returns a pair of <lowest grade student, highest grade student>
Pair<Student, Student> getExtremeStudents(const vector<Student> &stds) {
    if(stds.empty()) return Pair<Student, Student>({}, {});
    auto minIt = min_element(stds.begin(), stds.end(), [](const Student &a, const Student &b){ return a.getGrade() < b.getGrade(); });
    auto maxIt = max_element(stds.begin(), stds.end(), [](const Student &a, const Student &b){ return a.getGrade() < b.getGrade(); });
    return Pair<Student, Student>(*minIt, *maxIt);
}

int main() {
    vector<Student> students;
    int choice;

    while(true) {
        menu();
        if(!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch(choice) {
            case 1: {
                string name;
                double grade;
                cout << "Name: ";
                getline(cin, name);
                cout << "Grade: ";
                cin >> grade;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                students.emplace_back(name, grade);
                cout << "Added.\n";
                break;
            }
            case 2: {
                if(students.empty()) { cout << "No students.\n"; break; }
                for(auto &s : students) s.display();
                break;
            }
            case 3: {
                sortByName(students);
                cout << "Sorted by name.\n";
                break;
            }
            case 4: {
                sortByGrade(students);
                cout << "Sorted by grade.\n";
                break;
            }
            case 5: {
                auto result = searchByExactName(students);
                if(result) result->display();
                break;
            }
            case 6: {
                searchByPartialName(students);
                break;
            }
            case 7: {
                double avg = averageGrade(students);
                cout << "Average grade: " << avg << "\n";

                auto extremes = getExtremeStudents(students);
                cout << "\nLowest grade student:\n";
                extremes.getFirst().display();
                cout << "\nHighest grade student:\n";
                extremes.getSecond().display();

                int rate = successRate(students);
                cout << "Success rate: " << rate << "%\n";
                break;
            }
            case 8:
                cout << "Bye.\n";
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }
}
