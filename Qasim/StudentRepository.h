#pragma once
#include "../Furqan/StudentList.h"
#include "HashTable.h"

const int UNDO_SIZE = 50;

class StudentRepository {
public:
    StudentRepository();

    bool addStudent(Student s);
    bool removeStudent(string regNo);
    bool updateStudent(Student s);
    Student* findStudent(string regNo);

    Student* getAll(int& outCount);
    int totalStudents();

    void sortByName();
    void sortByCgpa();
    void sortByRegNo();

    bool undoDelete();

private:
    StudentList list;
    HashTable table;

    Student undoStack[UNDO_SIZE];
    int undoTop;
};
