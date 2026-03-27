#pragma once
#include <vector>
#include "Product.h"
#include "Order.h"
#include "User.h"
using namespace std;

class InventoryManager {
public:
    vector<Product> products;
    vector<Order> orders;
    vector<User> employees;

    void loadAll();
    void saveAll();
};
