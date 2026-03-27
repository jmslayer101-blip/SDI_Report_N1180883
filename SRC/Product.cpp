#include "Product.h"

Product::Product(int id, string name, int quantity, string location, double price)
    : id(id), name(name), quantity(quantity), location(location), price(price) {}

// Getters
int Product::getId() const { return id; }
const string& Product::getName() const { return name; }
int Product::getQuantity() const { return quantity; }
const string& Product::getLocation() const { return location; }
double Product::getPrice() const { return price; }

// Setters
void Product::setName(const string& n) { name = n; }
void Product::setQuantity(int q) { quantity = q; }
void Product::setLocation(const string& loc) { location = loc; }
void Product::setPrice(double p) { price = p; }
