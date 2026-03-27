#include "InventoryManager.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <algorithm>
using namespace std;

const string DATA_PATH = "C:/Users/jmsla/Desktop/SDI_Report_N1180883/Data/";

// ─── REPORTS ───────────────────────────────────────────────────────────────

void exportInventoryReport(InventoryManager& im) {
    ofstream file(DATA_PATH + "report_inventory.csv");
    file << "ID,Name,Quantity,Location,Price\n";
    for (auto& p : im.products)
        file << p.getId() << "," << p.getName() << ","
             << p.getQuantity() << "," << p.getLocation() << ","
             << p.getPrice() << "\n";
    cout << "Inventory report saved\n";
}

void exportOrderReport(InventoryManager& im, string status) {
    ofstream file(DATA_PATH + "report_" + status + "_orders.csv");
    file << "OrderID,EmployeeID,Status,Items\n";
    for (auto& o : im.orders) {
        if (o.getStatus() == status) {
            file << o.getId() << "," << o.getEmployeeId() << ","
                 << o.getStatus() << ",";
            for (auto& item : o.getItems())
                file << item.first << "x" << item.second << " ";
            file << "\n";
        }
    }
    cout << "Report saved: report_" << status << "_orders.csv\n";
}

// ─── PRODUCTS ──────────────────────────────────────────────────────────────

void addProduct(InventoryManager& im) {
    int id, quantity;
    string name, location;
    double price;

    cout << "ID: ";
    cin >> id; cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Name: ";
    getline(cin, name);
    cout << "Quantity: ";
    cin >> quantity; cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Location: ";
    getline(cin, location);
    cout << "Price: ";
    cin >> price; cin.ignore(numeric_limits<streamsize>::max(), '\n');

    im.products.push_back(Product(id, name, quantity, location, price));
    im.saveAll();
    cout << "Product added\n";
}

void viewProducts(InventoryManager& im) {
    im.products.clear();
    im.loadAll();
    if (im.products.empty()) { cout << "No products found\n"; return; }
    cout << "\nProducts:\n";
    for (auto& p : im.products) {
        cout << "ID: "       << p.getId()       << "\n"
             << "Name: "     << p.getName()     << "\n"
             << "Quantity: " << p.getQuantity() << "\n"
             << "Location: " << p.getLocation() << "\n"
             << "Price: "    << p.getPrice()    << "\n"
             << "---------------------\n";
    }
}

void editProduct(InventoryManager& im) {
    int id;
    cout << "Enter Product ID to edit: ";
    cin >> id; cin.ignore(numeric_limits<streamsize>::max(), '\n');

    bool found = false;
    for (auto& p : im.products) {
        if (p.getId() == id) {
            found = true;
            string name, location;
            int quantity;
            double price;

            cout << "New Name (" << p.getName() << "): ";
            getline(cin, name);
            if (!name.empty()) p.setName(name);

            cout << "New Quantity (" << p.getQuantity() << "): ";
            cin >> quantity; cin.ignore(numeric_limits<streamsize>::max(), '\n');
            p.setQuantity(quantity);

            cout << "New Location (" << p.getLocation() << "): ";
            getline(cin, location);
            if (!location.empty()) p.setLocation(location);

            cout << "New Price (" << p.getPrice() << "): ";
            cin >> price; cin.ignore(numeric_limits<streamsize>::max(), '\n');
            p.setPrice(price);

            im.saveAll();
            cout << "Product updated\n";
            break;
        }
    }
    if (!found) cout << "Product not found\n";
}

void deleteProduct(InventoryManager& im) {
    int id;
    cout << "Enter Product ID to delete: ";
    cin >> id; cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (auto it = im.products.begin(); it != im.products.end(); ++it) {
        if (it->getId() == id) {
            char confirm;
            cout << "Delete " << it->getName() << "? (y/n): ";
            cin >> confirm; cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (confirm == 'y' || confirm == 'Y') {
                im.products.erase(it);
                im.saveAll();
                cout << "Product deleted\n";
            } else {
                cout << "Cancelled\n";
            }
            return;
        }
    }
    cout << "Product not found\n";
}

// ─── EMPLOYEES ─────────────────────────────────────────────────────────────

void registerEmployee(InventoryManager& im) {
    string username, password;

    cout << "=== Register New Employee ===\n";
    cout << "Username: ";
    getline(cin, username);

    for (const auto& u : im.employees) {
        if (u.getName() == username) {
            cout << "Username already exists\n";
            return;
        }
    }

    cout << "Password: ";
    getline(cin, password);

    int id = 1;
    for (const auto& u : im.employees)
        if (u.getId() >= id) id = u.getId() + 1;

    im.employees.push_back(User(id, username, password, "employee"));
    im.saveAll();
    cout << "Employee registered\n";
}

void viewEmployees(InventoryManager& im) {
    cout << "\n--- Employees ---\n";
    bool found = false;
    for (auto& e : im.employees) {
        if (e.getRole() == "employee") {
            cout << "ID: " << e.getId() << " | Name: " << e.getName() << "\n";
            found = true;
        }
    }
    if (!found) cout << "No employees found\n";
}

void editEmployee(InventoryManager& im) {
    int id;
    cout << "Enter Employee ID to edit: ";
    cin >> id; cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (auto& e : im.employees) {
        if (e.getId() == id && e.getRole() == "employee") {
            string name, password;
            cout << "New Name (" << e.getName() << "): ";
            getline(cin, name);
            if (!name.empty()) e.setName(name);
            cout << "New Password: ";
            getline(cin, password);
            if (!password.empty()) e.setPassword(password);
            im.saveAll();
            cout << "Employee updated\n";
            return;
        }
    }
    cout << "Employee not found\n";
}

// ─── ORDERS ────────────────────────────────────────────────────────────────

void createOrder(InventoryManager& im) {
    int id = 1;
    for (auto& o : im.orders)
        if (o.getId() >= id) id = o.getId() + 1;

    cout << "New Order ID: " << id << "\n";
    Order order(id);

    int more = 1;
    while (more == 1) {
        int pid, qty;
        cout << "Product ID: ";  cin >> pid;
        cout << "Quantity: ";    cin >> qty;
        order.addItem(pid, qty);
        cout << "Add another item? (1=yes 0=no): "; cin >> more;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    im.orders.push_back(order);
    im.saveAll();
    cout << "Order created\n";
}

void viewOrders(InventoryManager& im) {
    if (im.orders.empty()) { cout << "No orders found\n"; return; }
    cout << "\n--- Orders ---\n";
    for (auto& o : im.orders) {
        cout << "Order ID: "    << o.getId()         << "\n"
             << "Employee ID: " << o.getEmployeeId() << "\n"
             << "Status: "      << o.getStatus()     << "\n"
             << "Items: ";
        for (auto& item : o.getItems())
            cout << "ProductID=" << item.first << " Qty=" << item.second << "  ";
        cout << "\n---\n";
    }
}

void editOrder(InventoryManager& im) {
    int id;
    cout << "Order ID to edit: "; cin >> id;
    for (auto& o : im.orders) {
        if (o.getId() == id) {
            int pid, qty;
            cout << "Add item: Product ID: "; cin >> pid;
            cout << "Quantity: ";              cin >> qty;
            o.addItem(pid, qty);
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            im.saveAll();
            cout << "Order updated\n";
            return;
        }
    }
    cout << "Order not found\n";
}

void assignOrder(InventoryManager& im) {
    int oid, eid;
    cout << "Order ID: ";    cin >> oid;
    cout << "Employee ID: "; cin >> eid;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (auto& o : im.orders) {
        if (o.getId() == oid) {
            o.setEmployeeId(eid);
            im.saveAll();
            cout << "Order assigned\n";
            return;
        }
    }
    cout << "Order not found\n";
}

// ─── EMPLOYEE ACTIONS ──────────────────────────────────────────────────────

void viewAssignedOrders(InventoryManager& im, int employeeId) {
    cout << "\n--- Your Orders ---\n";
    bool found = false;
    for (auto& o : im.orders) {
        if (o.getEmployeeId() == employeeId && o.getStatus() == "pending") {
            cout << "Order ID: " << o.getId() << "\nItems: ";
            for (auto& item : o.getItems())
                cout << "ProductID=" << item.first << " Qty=" << item.second << "  ";
            cout << "\n---\n";
            found = true;
        }
    }
    if (!found) cout << "No assigned orders\n";
}

void findProduct(InventoryManager& im) {
    cout << "Search by (1) Name or (2) ID: ";
    int choice; 
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string name;
    int id;
    bool searchByName = (choice == 1);

    if (searchByName) {
        cout << "Name: ";
        getline(cin, name);
    } else {
        cout << "ID: ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    auto it = std::find_if(im.products.begin(), im.products.end(),
        [&](const Product& p) {
            return searchByName ? p.getName() == name : p.getId() == id;
        });

    if (it != im.products.end()) {
        cout << "Name: " << it->getName()
             << " | ID: " << it->getId()
             << " | Qty: " << it->getQuantity()
             << " | Location: " << it->getLocation() << "\n";
    } else {
        cout << "Not found\n";
    }
}

void completeOrder(InventoryManager& im, int employeeId) {
    int oid;
    cout << "Order ID to complete: "; cin >> oid;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (auto& o : im.orders) {
        if (o.getId() == oid && o.getEmployeeId() == employeeId) {
            for (auto& item : o.getItems())
                for (auto& p : im.products)
                    if (p.getId() == item.first)
                        p.setQuantity(p.getQuantity() - item.second);
            o.setStatus("completed");
            im.saveAll();
            cout << "Order completed\n";
            return;
        }
    }
    cout << "Order not found or not assigned to you\n";
}

// ─── LOGIN ─────────────────────────────────────────────────────────────────

User* login(InventoryManager& im) {
    string username, password;

    cout << "\n=== Warehouse System ===" << endl;
    cout << "1. Login" << endl;
    cout << "2. Quit" << endl;
    cout << "Choice: " << flush;

    int choice;
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullptr;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (choice == 2) {
        cout << "Goodbye\n";
        exit(0);
    }

    if (choice != 1) return nullptr;

    cout << "\n=== Login ===\n";
    cout << "Username: ";
    getline(cin, username);
    cout << "Password: ";
    getline(cin, password);

    for (auto& user : im.employees)
        if (user.getName() == username && user.getPassword() == password)
            return &user;

    return nullptr;
}

// ─── Delete Employee ───────────────────────────────────────────────────────

void deleteEmployee(InventoryManager& im) {
    int id;
    cout << "Enter Employee ID to delete: ";
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (auto it = im.employees.begin(); it != im.employees.end(); ++it) {
        if (it->getId() == id && it->getRole() == "employee") {
            cout << "Are you sure you want to delete employee " << it->getName() << "? (y/n): ";
            char confirm;
            cin >> confirm;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (confirm == 'y' || confirm == 'Y') {
                im.employees.erase(it);
                im.saveAll();
                cout << "Employee deleted.\n";
            } else {
                cout << "Cancelled.\n";
            }
            return;
        }
    }
    cout << "Employee not found.\n";
}

// ─── MAIN ──────────────────────────────────────────────────────────────────

int main() {
    std::cout << "Program started" << std::endl;

    InventoryManager im;
    im.loadAll();

    User* currentUser = nullptr;
    while (true) {
        currentUser = login(im);
        if (!currentUser) {
            cout << "Invalid login. Try again.\n";
            continue;
        }

        cout << "Logged in as: " << currentUser->getName()
             << " (" << currentUser->getRole() << ")\n";

        // ── Manager menu ──────────────────────────────────────────────────
        if (currentUser->getRole() == "manager") {
            int choice = 0;
            while (true) {
                cout << "\n============ Manager Menu ============\n"
                     << " \n"
                     << "-----------------------------\n"
                     << "----------Products-----------\n"
                     << "-----------------------------\n"
                     << " \n"
                     << "1.  Add Product\n"
                     << "2.  View Products\n"
                     << "3.  Edit Product\n"
                     << "4.  Delete Product\n"
                     << "-----------------------------\n"
                     << "----------Employees----------\n"
                     << "-----------------------------\n"
                     << " \n"
                     << "5.  Register Employee\n"
                     << "6.  View Employees\n"
                     << "7.  Edit Employee\n"
                     << "8.  Delete Employee\n"
                     << " \n"
                     << "------------------------------\n"
                     << "------------Orders------------\n"
                     << "------------------------------\n"
                     << " \n"
                     << "9.  Create Order\n"
                     << "10. View Orders\n"
                     << "11. Edit Order\n"
                     << "12. Assign Order\n"
                     << " \n"
                     << "-----------------------------\n"
                     << "-----------Reports-----------\n"
                     << "-----------------------------\n"
                     << " \n"
                     << "13. Export Inventory Report\n"
                     << "14. Export Completed Orders Report\n"
                     << "15. Export Pending Orders Report\n"
                     << " \n"
                     << "-----------------------------\n"
                     << "16. Logout\n"
                     << "-----------------------------\n"
                     << " \n"
                     << "Choice: ";
                if (!(cin >> choice)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Please enter a number.\n";
                    continue;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if      (choice == 1)  addProduct(im);
                else if (choice == 2)  viewProducts(im);
                else if (choice == 3)  editProduct(im);
                else if (choice == 4)  deleteProduct(im);
                else if (choice == 5)  registerEmployee(im);
                else if (choice == 6)  viewEmployees(im);
                else if (choice == 7)  editEmployee(im);
                else if (choice == 8)  deleteEmployee(im);
                else if (choice == 9)  createOrder(im);
                else if (choice == 10) viewOrders(im);
                else if (choice == 11) editOrder(im);
                else if (choice == 12) assignOrder(im);
                else if (choice == 13) exportInventoryReport(im);
                else if (choice == 14) exportOrderReport(im, "completed");
                else if (choice == 15) exportOrderReport(im, "pending");
                else if (choice == 16) { currentUser = nullptr; break; }
                else cout << "Invalid choice\n";
            }

        // ── Employee menu ─────────────────────────────────────────────────
        } else {
            int choice = 0;
            while (true) {
                cout << "\n============ Employee Menu ============\n"
                     << "-----------------------------\n"
                     << "----------Orders-------------\n"
                     << "-----------------------------\n"
                     << " \n"
                     << "1. View Assigned Orders\n"
                     << "2. Find Product\n"
                     << "3. Complete Order\n"
                     << "4. Export Completed Orders Report\n"
                     << "5. Export Pending Orders Report\n"
                     << " \n"
                     << "-----------------------------\n"
                     << "6. Logout\n"
                     << "-----------------------------\n"
                     << " \n"
                     << "Choice: ";
                if (!(cin >> choice)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input. Please enter a number.\n";
                    continue;
                }
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if      (choice == 1) viewAssignedOrders(im, currentUser->getId());
                else if (choice == 2) findProduct(im);
                else if (choice == 3) completeOrder(im, currentUser->getId());
                else if (choice == 4) exportOrderReport(im, "completed");
                else if (choice == 5) exportOrderReport(im, "pending");
                else if (choice == 6) { currentUser = nullptr; break; }
                else cout << "Invalid choice\n";
            }
        }
    }

    return 0;
}