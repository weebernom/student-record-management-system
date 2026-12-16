#pragma once
#include "Student.h"

struct Node {
    Student data;
    Node* next;
};

class StudentList {
public:
    StudentList();
    ~StudentList();

    Node* addStudent(Student s);
    bool deleteStudent(string regNo);
    Node* search(string regNo);
    void printAll();
    int totalStudents();
    Student* toArray(int& outCount);

    void sortByName();
    void sortByCgpa();
    void sortByRegNo();

private:
    Node* head;
    int count;

    Node* mergeSort(Node* start, int key);
    Node* merge(Node* left, Node* right, int key);
    bool isSmaller(Student a, Student b, int key);
};
