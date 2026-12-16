#pragma once
#include "../Furqan/Student.h"

const int QUEUE_SIZE = 20;

class RequestQueue {
public:
    RequestQueue();

    bool enqueue(Student s);
    bool dequeue(Student& outStudent);
    bool isEmpty();
    int totalPending();

private:
    Student items[QUEUE_SIZE];
    int front;
    int rear;
    int size;
};
