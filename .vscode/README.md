Warehouse Inventory Management System
A console‑based C++ application for managing products, employees, and customer orders in a warehouse environment. The system supports role‑based access, CSV data persistence, stock deduction, and reporting.

Features

Manager Features
- Add, edit, delete, and search products
- Add, edit, delete employees
- Create and assign customer orders
- Update order status
- Generate inventory and order reports
- Automatic stock deduction
- CSV‑based data persistence

Employee Features
- View assigned orders
- Update order status
- Search products
- Generate personal reports

Requirements
To run the project, you need:
- A C++ compiler (GCC, MinGW, Clang, or MSVC)
- A terminal/command prompt
- CSV read/write support (included in standard C++ libraries)

Project Structure
/src
   Product.cpp
   User.cpp
   Order.cpp
   InventoryManager.cpp
   main.cpp

/data
   products.csv
   employees.csv
   orders.csv

/reports
   inventory_report.csv
   order_report.csv

README.md



How to Build the Project
Windows (MinGW / g++)
Open a terminal in the project folder and run:
g++ src/*.cpp -o warehouse


Linux / macOS
g++ src/*.cpp -std=c++17 -o warehouse


This will generate an executable named warehouse (or warehouse.exe on Windows).

How to Run the Program
After compiling, run:
Windows
warehouse.exe


Linux / macOS
./warehouse


The program will automatically load data from the /data folder.

Login Instructions
Manager Login Example
ID: Admin
Password: Admin


Employee Login Example
ID: Staff
Password: Staff


How to Use the System
1. Login
Enter your user ID and password.
Your role (Manager or Employee) determines which menu you see.

2. Manager Menu
Managers can:
- Manage Products
- Manage Employees
- Manage Orders
- Generate Reports
- Exit
Each option opens a submenu with clear instructions.

3. Employee Menu
Employees can:
- View Assigned Orders
- Update Order Status
- Search Products
- Generate Personal Report
- Exit

CSV File Format
products.csv
id,name,quantity,location,price
1,Wireless Mouse,150,Aisle B,12.99


employees.csv
id,name,password,role
1,Alice,pass123,Manager


orders.csv
id,employeeId,status,items
5,2,Pending,1:5|3:2



Reports
Reports are saved in the /reports folder:
- inventory_report.csv
- order_report.csv
- employee_report.csv
Each report is generated through the Manager or Employee menu.

Testing
The system has been tested for:
- Adding/searching products
- Creating and assigning orders
- Completing orders
- Stock deduction
- Insufficient stock handling
- Data persistence after restart
- Report generation
(See Appendix C for screenshots and evidence.)

Troubleshooting
Program won’t load data
Ensure the /data folder exists and contains:
- products.csv
- employees.csv
- orders.csv
Login fails
Check that:
- The ID exists in employees.csv
- The password matches exactly
Reports not generating
Ensure the /reports folder exists.

Notes
- This is a console‑based system (no GUI).
- All data is stored in CSV files for simplicity.
- The system is designed for educational use in SDI coursework.