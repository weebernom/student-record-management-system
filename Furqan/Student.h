#pragma once
#include <string>
using namespace std;

struct Student {
    string regNo;
    string name;
    string department;
    int semester;
    double cgpa;
    int attendance;
};

inline string examEligibility(Student s) {
    if (s.attendance >= 80) return "Eligible for Final Exam";
    return "Not Eligible - Attendance Shortage";
}

inline string academicStanding(Student s) {
    if (s.cgpa >= 2.00) return "Good Standing";
    return "On Academic Probation";
}
