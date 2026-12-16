#include "HashTable.h"

HashTable::HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        buckets[i] = NULL;
    }
}

HashTable::~HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashEntry* current = buckets[i];
        while (current != NULL) {
            HashEntry* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

int HashTable::hashFunction(string regNo) {
    int sum = 0;
    for (int i = 0; i < (int)regNo.length(); i++) {
        sum = sum * 31 + regNo[i];
    }
    if (sum < 0) {
        sum = -sum;
    }
    return sum % TABLE_SIZE;
}

void HashTable::insert(string regNo, Node* studentNode) {
    int index = hashFunction(regNo);
    HashEntry* newEntry = new HashEntry;
    newEntry->regNo = regNo;
    newEntry->studentNode = studentNode;
    newEntry->next = buckets[index];
    buckets[index] = newEntry;
}

void HashTable::remove(string regNo) {
    int index = hashFunction(regNo);
    HashEntry* current = buckets[index];
    HashEntry* previous = NULL;

    while (current != NULL) {
        if (current->regNo == regNo) {
            if (previous == NULL) {
                buckets[index] = current->next;
            } else {
                previous->next = current->next;
            }
            delete current;
            return;
        }
        previous = current;
        current = current->next;
    }
}

Node* HashTable::find(string regNo) {
    int index = hashFunction(regNo);
    HashEntry* current = buckets[index];
    while (current != NULL) {
        if (current->regNo == regNo) {
            return current->studentNode;
        }
        current = current->next;
    }
    return NULL;
}
