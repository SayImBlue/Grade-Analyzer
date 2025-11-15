#include "Student.h"
#include <iostream>
#include <vector>
#include <limits>
#include <optional>
using namespace std;

void menu() {
    cout << "\n=== Grade Analyzer ===\n"
         << "1. Add student\n"
         << "2. List students\n"
         << "3. Sort by name (A->Z)\n"
         << "4. Sort by grade (high->low)\n"
         << "5. Search exact name\n"
         << "6. Search partial name\n"
         << "7. Show statistics\n"
         << "8. Exit\n"
         << "Choice: ";
}

double getValidatedGrade() {
    double grade;
    while (true) {
        cout << "Grade (0-100): ";
        if (cin >> grade && grade >= 0.0 && grade <= 100.0) break;
        cout << "Invalid grade. Enter a number between 0 and 100.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear newline
    return grade;
}

int main() {
    vector<Student> students;
    int choice;

    while (true) {
        menu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // remove leftover newline

        switch (choice) {
            case 1: {
                string name;
                cout << "Name: ";
                getline(cin, name);
                double grade = getValidatedGrade();
                students.emplace_back(name, grade);
                cout << "Student added.\n";
                break;
            }
            case 2: {
                if (students.empty()) {
                    cout << "No students available.\n";
                    break;
                }
                cout << "--- Students List ---\n";
                for (const auto &s : students) s.display();
                break;
            }
            case 3:
                sortByName(students);
                cout << "Sorted by name (A->Z).\n";
                break;
            case 4:
                sortByGrade(students);
                cout << "Sorted by grade (high->low).\n";
                break;
            case 5: {
                auto result = searchByExactName(students);
                if (result) result->display();
                break;
            }
            case 6:
                searchByPartialName(students);
                break;
            case 7: {
                if (students.empty()) {
                    cout << "No students to calculate statistics.\n";
                    break;
                }
                cout << "--- Statistics ---\n";
                cout << "Average grade: " << averageGrade(students) << "\n";
                cout << "Highest grade: "; highestGrade(students).display();
                cout << "Lowest grade: "; lowestGrade(students).display();
                cout << "Success rate: " << successRate(students) << "%\n";
                break;
            }
            case 8:
                cout << "Exiting... Bye!\n";
                return 0;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
}
