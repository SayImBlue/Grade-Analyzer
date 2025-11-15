#pragma once
#include<iostream>
#include<vector>
#include<string>
#include<optional>
#include<utility>

using namespace std;

class Student {
    private:
        string name;
        double grade;
    public:
        Student(string s, double g);
        //Getters
        const string& getName() const;
        double getGrade() const;
        //Setters
        void setName(string s);
        void setGrade(double g);
        //Helpers
        void display() const;
};

//Sorting functions
void sortByName(vector<Student> &stds);
void sortByGrade(vector<Student> &stds);
void sortByLength(vector<Student> &stds);

//Searching functions
std::optional<Student> searchByExactName(const vector<Student> &stds);
vector<Student> searchByPartialName(const vector<Student> &stds);
//Statitics functions
double averageGrade(vector<Student> &stds);
Student highestGrade(vector<Student> &stds);
Student lowestGrade(vector<Student> &stds);
int successRate(vector<Student> &stds);

template<typename T, typename U>
class Pair {
    private:
        T first;
        U second;
    public:
        Pair(T f, U s) : first(move(f)), second(move(s)) {};
        Pair<double,double> gradeRange(const vector<Student> &stds) {
    if(stds.empty()) return {0.0, 0.0};
    return {lowestGrade(stds).getGrade(), highestGrade(stds).getGrade()};
}
};

template<typename Container, typename Pred>
Container filter(const Container &cont, Pred predicate) {
    Container output;
    for(const auto &m : cont){
        if(predicate(m)) {
            output.push_back(m);
        }
    }
    return output;
}