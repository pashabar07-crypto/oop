#pragma once
extern void lab3();
#include <iostream>
using namespace std;
class Person {
protected:
    string fullName;
    int age;
public:
    Person() {
        fullName = "Неизвестно";
        age = 0;
    }
    Person(string fullName, int age) {
        this->fullName = fullName;
        this->age = age;
    }

    void setFullName(string fullName) {
        this->fullName = fullName;
    }
    string getFullName() const {
        return fullName;
    }
    void setAge(int age) {
        this->age = age;
    }
    int getAge() const {
        return age;
    }
};