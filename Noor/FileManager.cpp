#include "FileManager.h"
#include <fstream>
using namespace std;

void FileManager::save(StudentRepository& repo, string fileName) {
    ofstream outFile(fileName);
    int count;
    Student* all = repo.getAll(count);

    for (int i = 0; i < count; i++) {
        outFile << all[i].regNo << endl;
        outFile << all[i].name << endl;
        outFile << all[i].department << endl;
        outFile << all[i].semester << endl;
        outFile << all[i].cgpa << endl;
        outFile << all[i].attendance << endl;
    }

    delete[] all;
    outFile.close();
}

void FileManager::load(StudentRepository& repo, string fileName) {
    ifstream inFile(fileName);
    if (!inFile) {
        return;
    }

    string line;
    while (getline(inFile, line)) {
        Student s;
        s.regNo = line;
        getline(inFile, s.name);
        getline(inFile, s.department);

        try {
            getline(inFile, line);
            s.semester = stoi(line);

            getline(inFile, line);
            s.cgpa = stod(line);

            getline(inFile, line);
            s.attendance = stoi(line);
        } catch (...) {
            break;
        }

        repo.addStudent(s);
    }

    inFile.close();
}
