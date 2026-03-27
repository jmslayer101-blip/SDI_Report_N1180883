#pragma once
#include <string>
#include <vector>
using namespace std;

class Order {
private:
    int id;
    int employeeId;
    string status; // "pending" or "completed"
    vector<pair<int,int>> items; // productId, quantity
public:
    Order(int id);
    int getId();
    int getEmployeeId();
    string getStatus();
    vector<pair<int,int>> getItems();
    void setEmployeeId(int eid);
    void setStatus(string s);
    void addItem(int productId, int quantity);
};