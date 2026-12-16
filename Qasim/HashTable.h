#pragma once
#include "../Furqan/StudentList.h"

const int TABLE_SIZE = 1009;

struct HashEntry {
    string regNo;
    Node* studentNode;
    HashEntry* next;
};

class HashTable {
public:
    HashTable();
    ~HashTable();

    void insert(string regNo, Node* studentNode);
    void remove(string regNo);
    Node* find(string regNo);

private:
    HashEntry* buckets[TABLE_SIZE];

    int hashFunction(string regNo);
};
