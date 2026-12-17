#include "FileManager.h"
#include <fstream>
using namespace std;

static string csvField(string& line, int& pos) {
    int comma = (int)line.find(',', pos);
    string field;
    if (comma < 0) {
        field = line.substr(pos);
        pos = (int)line.size();
    } else {
        field = line.substr(pos, comma - pos);
        pos = comma + 1;
    }
    return field;
}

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

int FileManager::importClassList(StudentRepository& repo, string fileName) {
    ifstream inFile(fileName);
    if (!inFile) {
        return 0;
    }

    int added = 0;
    string line;
    getline(inFile, line);

    while (getline(inFile, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        int pos = 0;
        Student s;
        s.regNo = csvField(line, pos);
        s.name = csvField(line, pos);
        s.department = csvField(line, pos);

        try {
            s.semester = stoi(csvField(line, pos));
        } catch (...) {
            continue;
        }

        s.cgpa = 0.0;
        s.attendance = 0;

        if (repo.addStudent(s)) {
            added++;
        }
    }

    inFile.close();
    return added;
}

int FileManager::importAttendance(StudentRepository& repo, string fileName) {
    ifstream inFile(fileName);
    if (!inFile) {
        return 0;
    }

    int updated = 0;
    string line;
    getline(inFile, line);
    getline(inFile, line);
    getline(inFile, line);

    while (getline(inFile, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;

        int pos = 0;
        string regNo = csvField(line, pos);
        csvField(line, pos);

        if (regNo.empty()) continue;

        int present = 0;
        int total = 0;
        while (pos < (int)line.size()) {
            string mark = csvField(line, pos);
            if (mark == "P" || mark == "p") {
                present++;
                total++;
            } else if (mark == "A" || mark == "a") {
                total++;
            }
        }

        if (total == 0) continue;

        Student* found = repo.findStudent(regNo);
        if (found == NULL) {
            continue;
        }

        Student s = *found;
        s.attendance = (present * 100) / total;
        repo.updateStudent(s);
        updated++;
    }

    inFile.close();
    return updated;
}
