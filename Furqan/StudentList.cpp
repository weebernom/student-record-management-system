#include "StudentList.h"
#include <iostream>
using namespace std;

StudentList::StudentList() {
    head = NULL;
    count = 0;
}

StudentList::~StudentList() {
    Node* current = head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
}

Node* StudentList::addStudent(Student s) {
    Node* newNode = new Node;
    newNode->data = s;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        Node* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    count++;
    return newNode;
}

bool StudentList::deleteStudent(string regNo) {
    Node* current = head;
    Node* previous = NULL;

    while (current != NULL) {
        if (current->data.regNo == regNo) {
            if (previous == NULL) {
                head = current->next;
            } else {
                previous->next = current->next;
            }
            delete current;
            count--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

Node* StudentList::search(string regNo) {
    Node* current = head;
    while (current != NULL) {
        if (current->data.regNo == regNo) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void StudentList::printAll() {
    Node* current = head;
    while (current != NULL) {
        cout << current->data.regNo << " " << current->data.name << " "
             << current->data.department << " " << current->data.cgpa << endl;
        current = current->next;
    }
}

Student* StudentList::toArray(int& outCount) {
    Student* arr = new Student[count];
    Node* current = head;
    int i = 0;
    while (current != NULL) {
        arr[i] = current->data;
        i++;
        current = current->next;
    }
    outCount = count;
    return arr;
}

int StudentList::totalStudents() {
    return count;
}

bool StudentList::isSmaller(Student a, Student b, int key) {
    if (key == 0) return a.name < b.name;
    if (key == 1) return a.cgpa < b.cgpa;
    return a.regNo < b.regNo;
}

Node* StudentList::merge(Node* left, Node* right, int key) {
    if (left == NULL) return right;
    if (right == NULL) return left;

    Node* result = NULL;
    if (isSmaller(left->data, right->data, key)) {
        result = left;
        result->next = merge(left->next, right, key);
    } else {
        result = right;
        result->next = merge(left, right->next, key);
    }
    return result;
}

Node* StudentList::mergeSort(Node* start, int key) {
    if (start == NULL || start->next == NULL) {
        return start;
    }

    Node* slow = start;
    Node* fast = start->next;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    Node* secondHalf = slow->next;
    slow->next = NULL;

    Node* left = mergeSort(start, key);
    Node* right = mergeSort(secondHalf, key);

    return merge(left, right, key);
}

void StudentList::sortByName() {
    head = mergeSort(head, 0);
}

void StudentList::sortByCgpa() {
    head = mergeSort(head, 1);
}

void StudentList::sortByRegNo() {
    head = mergeSort(head, 2);
}
