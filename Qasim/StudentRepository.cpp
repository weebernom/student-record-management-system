#include "StudentRepository.h"

StudentRepository::StudentRepository() {
    undoTop = 0;
}

bool StudentRepository::addStudent(Student s) {
    if (table.find(s.regNo) != NULL) {
        return false;
    }
    Node* newNode = list.addStudent(s);
    table.insert(s.regNo, newNode);
    return true;
}

bool StudentRepository::removeStudent(string regNo) {
    Node* n = table.find(regNo);
    if (n == NULL) {
        return false;
    }

    if (undoTop < UNDO_SIZE) {
        undoStack[undoTop] = n->data;
        undoTop++;
    }

    table.remove(regNo);
    list.deleteStudent(regNo);
    return true;
}

bool StudentRepository::updateStudent(Student s) {
    Node* n = table.find(s.regNo);
    if (n == NULL) {
        return false;
    }
    n->data = s;
    return true;
}

Student* StudentRepository::findStudent(string regNo) {
    Node* n = table.find(regNo);
    if (n == NULL) {
        return NULL;
    }
    return &(n->data);
}

Student* StudentRepository::getAll(int& outCount) {
    return list.toArray(outCount);
}

int StudentRepository::totalStudents() {
    return list.totalStudents();
}

void StudentRepository::sortByName() {
    list.sortByName();
}

void StudentRepository::sortByCgpa() {
    list.sortByCgpa();
}

void StudentRepository::sortByRegNo() {
    list.sortByRegNo();
}

bool StudentRepository::undoDelete() {
    if (undoTop == 0) {
        return false;
    }
    undoTop--;
    Student s = undoStack[undoTop];
    return addStudent(s);
}
