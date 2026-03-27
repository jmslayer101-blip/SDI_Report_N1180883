#include "Order.h"

Order::Order(int id) : id(id), employeeId(-1), status("pending") {}

int Order::getId() { return id; }
int Order::getEmployeeId() { return employeeId; }
string Order::getStatus() { return status; }
vector<pair<int,int>> Order::getItems() { return items; }
void Order::setEmployeeId(int eid) { employeeId = eid; }
void Order::setStatus(string s) { status = s; }
void Order::addItem(int productId, int quantity) {
    items.push_back({productId, quantity});
}