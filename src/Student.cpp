#include "Student.h"
#include<iostream>
#include<vector>
#include<algorithm>
#include<string>
#include<cctype>
#include<numeric>
#include<optional>
#include<utility>

using namespace std;

Student::Student(string s, double g) : name(move(s)), grade(g) {}
//Getters
const string& Student::getName() const {return this->name;}
double Student::getGrade() const {return this->grade;}
//Setter
void Student::setName(string s) {this->name = move(s);}
void Student::setGrade(double g) {this->grade = g;}
//Helpers
void Student::display() const {
    cout << "- Student -\n * Name : " << name << "\n * Grade : " << grade << endl; 
}

//Sorting functions
void sortByName(vector<Student> &stds) {
    sort(stds.begin(), stds.end(), [](const Student &s1, const Student &s2) {
        return s1.getName() < s2.getName();
    });
}
void sortByGrade(vector<Student> &stds) {
    sort(stds.begin(), stds.end(), [](const Student &s1, const Student &s2) {
        return s1.getGrade() > s2.getGrade();
    });
}
void sortByLength(vector<Student> &stds) {
    sort(stds.begin(), stds.end(), [](const Student &s1, const Student &s2) {
        return (s1.getName()).length() < (s2.getName()).length();
    });
}

//Searching functions
optional<Student> searchByExactName(const vector<Student> &stds) {
    string n;
    cout << "Please enter the exact name of the student : ";
    getline(cin, n);
    auto it = find_if(stds.begin(), stds.end(), [&n](const Student &std) {
        return std.getName() == n;
    });
    if(it != stds.end()) return *it;
    cout << "Student not found" << endl;
    return nullopt;
}
vector<Student> searchByPartialName(const vector<Student> &stds) {
    vector<Student> results;
    string n;
    cout << "Please enter the name of the student (doesn't have to be exact): ";
    getline(cin, n);
    transform(n.begin(), n.end(), n.begin(), [](unsigned char c) { return tolower(c); });
    for(const auto &std : stds) {
        string lower = std.getName();
        transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char c) { return tolower(c); });
        if(lower.find(n) != string::npos) {
            results.push_back(std);
        }
    }
    if(results.empty()) cout << "No students found.\n";
    else {
        cout << "Results:\n";
        for(const auto &std : results) std.display();
    }

    return results;
}

//Statitics functions
double averageGrade(const vector<Student> &stds) {
    if (stds.empty()) return 0.0;
    double sum = accumulate(stds.begin(), stds.end(), 0.0,
        [](double acc, const Student& s) { return acc + s.getGrade(); });
    return sum / static_cast<double>(stds.size());
}
Student highestGrade(const vector<Student> &stds) {
    return *max_element(stds.begin(), stds.end(), [](const Student &s1, const Student &s2) {
        return s1.getGrade() < s2.getGrade();
    });
}
Student lowestGrade(const vector<Student> &stds) {
    return *min_element(stds.begin(), stds.end(), [](const Student &s1, const Student &s2) {
        return s1.getGrade() < s2.getGrade();
    });
}
int successRate(const vector<Student> &stds, double passThreshold = 50.0) {
    if(stds.empty()) return 0;
    int passed = count_if(stds.begin(), stds.end(), [passThreshold](const Student &s) {
        return s.getGrade() >= passThreshold;
    });
    return static_cast<int>((static_cast<double>(passed)/stds.size())*100);
}
