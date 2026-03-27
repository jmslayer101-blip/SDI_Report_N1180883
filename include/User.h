#pragma once
#include <string>
using namespace std;

class User {
protected:
    int id;
    string name;
    string password;
    string role;
public:
    User(int id, const std::string& name, const std::string& password, const std::string& role);
    std::string getName() const;
    std::string getPassword() const;
    std::string getRole() const;
    int getId() const;

    void setName(const string& n);
    void setPassword(const string& p);
};