#pragma once
#include "User.h"

class Manager : public User {
public:
    Manager(int id, string name, string password);
};