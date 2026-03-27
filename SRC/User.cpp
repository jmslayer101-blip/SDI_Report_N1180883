#include "User.h"

User::User(int id, const std::string& name, const std::string& password, const std::string& role)
    : id(id), name(name), password(password), role(role) {}

std::string User::getName() const { return name; }
std::string User::getPassword() const { return password; }
std::string User::getRole() const { return role; }
int User::getId() const { return id; }

void User::setName(const string& n) {
    name = n;
}

void User::setPassword(const string& p) {
    password = p;
}