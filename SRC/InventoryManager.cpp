#include "InventoryManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
using namespace std;

void InventoryManager::loadAll() {

    // LOAD PRODUCTS
    ifstream pFile("data/products.csv");
    string line;
    getline(pFile, line); // skip header

    while (getline(pFile, line)) {
        if (line.empty()) continue;

        // Remove CR for Windows CSV
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        stringstream ss(line);
        string token;

        try {
            int id, quantity;
            string name, location;
            double price;

            // ID
            getline(ss, token, ',');
            if (token.empty()) continue;
            id = stoi(token);

            // Name
            getline(ss, name, ',');

            // Quantity
            getline(ss, token, ',');
            quantity = stoi(token);

            // Location
            getline(ss, location, ',');

            // Price
            getline(ss, token, ',');
            price = stod(token);

            products.push_back(Product(id, name, quantity, location, price));
        }
        catch (...) {
            cout << "Bad product line skipped\n";
        }
    }

    // LOAD EMPLOYEES
    ifstream eFile("data/employees.csv");
    getline(eFile, line);

    while (getline(eFile, line)) {
        if (line.empty()) continue;

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        stringstream ss(line);
        string token, name, password, role;
        int id;

        getline(ss, token, ','); id = stoi(token);
        getline(ss, name, ',');
        getline(ss, password, ',');
        getline(ss, role, ',');

        employees.push_back(User(id, name, password, role));
    }

    // LOAD ORDERS
    ifstream oFile("data/orders.csv");
    getline(oFile, line);

    while (getline(oFile, line)) {

        if (line.empty())
            continue;

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        stringstream ss(line);
        string token, itemsStr;

        // Order ID
        if (!getline(ss, token, ',')) continue;
        int id = stoi(token);

        // Employee ID
        if (!getline(ss, token, ',')) continue;
        int employeeId = stoi(token);

        // Status
        string status;
        if (!getline(ss, status, ',')) continue;

        status.erase(0, status.find_first_not_of(" \t"));
        status.erase(status.find_last_not_of(" \t") + 1);

        // Items
        if (!getline(ss, itemsStr)) continue;

        Order order(id);
        order.setEmployeeId(employeeId);
        order.setStatus(status);

        stringstream itemStream(itemsStr);
        string itemToken;

        while (getline(itemStream, itemToken, '|')) {
            if (itemToken.empty()) continue;

            stringstream pair(itemToken);
            string pid, qty;

            getline(pair, pid, ':');
            getline(pair, qty, ':');

            if (!pid.empty() && !qty.empty())
                order.addItem(stoi(pid), stoi(qty));
        }

        orders.push_back(order);
    }
}

// SAVE ALL DATA
void InventoryManager::saveAll() {

    // -------------------------
    // SAVE PRODUCTS
    // -------------------------
    ofstream pFile("data/products.csv");
    pFile << "id,name,quantity,location,price\n";

    for (auto& p : products) {
        pFile << p.getId() << ","
              << p.getName() << ","
              << p.getQuantity() << ","
              << p.getLocation() << ","
              << p.getPrice() << "\n";
    }

    // SAVE EMPLOYEES
    ofstream eFile("data/employees.csv");
    eFile << "id,name,password,role\n";

    for (auto& e : employees) {
        eFile << e.getId() << ","
              << e.getName() << ","
              << e.getPassword() << ","
              << e.getRole() << "\n";
    }

    // SAVE ORDERS
    ofstream oFile("data/orders.csv");
    oFile << "id,employeeId,status,items\n";

    for (auto& o : orders) {
        oFile << o.getId() << ","
              << o.getEmployeeId() << ","
              << o.getStatus() << ",";

        auto items = o.getItems();
        for (int i = 0; i < (int)items.size(); i++) {
            oFile << items[i].first << ":" << items[i].second;
            if (i < (int)items.size() - 1)
                oFile << "|";
        }
        oFile << "\n";
    }
}