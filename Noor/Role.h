#pragma once
#include <string>
using namespace std;

enum Role { ADMIN, FACULTY, STUDENT };

bool canAdd(Role role);
bool canEdit(Role role);
bool canDelete(Role role);
bool canView(Role role);
bool checkPassword(Role role, string password);
