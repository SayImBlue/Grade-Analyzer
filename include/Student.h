#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <optional>
#include <utility>
#include <algorithm>

using namespace std;

class Student {
private:
    string name;
    double grade;
public:
    Student(string s, double g);
    // Getters
    const string& getName() const;
    double getGrade() const;
    // Setters
    void setName(string s);
    void setGrade(double g);
    // Helpers
    void display() const;
};

// Sorting functions
void sortByName(vector<Student> &stds);
void sortByGrade(vector<Student> &stds);
void sortByLength(vector<Student> &stds);

// Searching functions
optional<Student> searchByExactName(const vector<Student> &stds);
vector<Student> searchByPartialName(const vector<Student> &stds);

// Statistics functions
double averageGrade(const vector<Student> &stds);
Student highestGrade(const vector<Student> &stds);
Student lowestGrade(const vector<Student> &stds);
int successRate(const vector<Student> &stds);

// Pair template for generic data
template<typename T, typename U>
class Pair {
private:
    T first;
    U second;
public:
    Pair(T f, U s) : first(move(f)), second(move(s)) {}

    T getFirst() const { return first; }
    U getSecond() const { return second; }

    static optional<Pair<double,double>> gradeRange(const vector<Student> &stds) {
        if(stds.empty()) return nullopt;
        return Pair<double,double>(lowestGrade(stds).getGrade(), highestGrade(stds).getGrade());
    }
};


// Generic filter function template
template<typename Container, typename Pred>
Container filter(const Container &cont, Pred predicate) {
    Container output;
    for(const auto &item : cont) {
        if(predicate(item)) {
            output.push_back(item);
        }
    }
    return output;
}
