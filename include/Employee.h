#pragma once
#include "User.h"

class Employee : public User {
public:
    Employee(int id, string name, string password);
};