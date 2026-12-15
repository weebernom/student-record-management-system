#include "RequestQueue.h"

RequestQueue::RequestQueue() {
    front = 0;
    rear = -1;
    size = 0;
}

bool RequestQueue::enqueue(Student s) {
    if (size == QUEUE_SIZE) {
        return false;
    }
    rear = (rear + 1) % QUEUE_SIZE;
    items[rear] = s;
    size++;
    return true;
}

bool RequestQueue::dequeue(Student& outStudent) {
    if (size == 0) {
        return false;
    }
    outStudent = items[front];
    front = (front + 1) % QUEUE_SIZE;
    size--;
    return true;
}

bool RequestQueue::isEmpty() {
    return size == 0;
}

int RequestQueue::totalPending() {
    return size;
}
