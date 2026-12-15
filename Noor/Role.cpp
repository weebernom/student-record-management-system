#include "Role.h"

bool canAdd(Role role) {
    return role == ADMIN;
}

bool canEdit(Role role) {
    return role == ADMIN || role == FACULTY;
}

bool canDelete(Role role) {
    return role == ADMIN;
}

bool canView(Role role) {
    return true;
}

bool checkPassword(Role role, string password) {
    if (role == ADMIN) {
        return password == "admin123";
    }
    if (role == FACULTY) {
        return password == "faculty123";
    }
    return true;
}