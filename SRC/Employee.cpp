#include "Employee.h"

Employee::Employee(int id, string name, string password)
    : User(id, name, password, "employee") {}