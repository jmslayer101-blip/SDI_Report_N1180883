#include "Manager.h"

Manager::Manager(int id, string name, string password)
    : User(id, name, password, "manager") {}