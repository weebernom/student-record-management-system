#pragma once
#include "../Qasim/StudentRepository.h"

class FileManager {
public:
    static void save(StudentRepository& repo, string fileName);
    static void load(StudentRepository& repo, string fileName);
    static int importClassList(StudentRepository& repo, string fileName);
    static int importAttendance(StudentRepository& repo, string fileName);
};
