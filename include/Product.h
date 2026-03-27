#pragma once
#include <string>
using namespace std;

class Product {
private:
    int id;
    string name;
    int quantity;
    string location;
    double price;

public:
    Product(int id, string name, int quantity, string location, double price);

    // Getters (must be const)
    int getId() const;
    const string& getName() const;
    int getQuantity() const;
    const string& getLocation() const;
    double getPrice() const;

    // Setters
    void setName(const string& n);
    void setQuantity(int q);
    void setLocation(const string& loc);
    void setPrice(double p);
};
