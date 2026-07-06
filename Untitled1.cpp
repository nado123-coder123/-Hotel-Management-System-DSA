#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
using namespace std;

const int MAX_MENU_ITEMS = 100;
const int MAX_CUSTOMERS = 100;

class MenuItem {
protected:
    string name;          
    double price;         
    int availability;    
    string category;      
    int salesCount;       

public:
    // Default constructor
    MenuItem() : name(""), price(0.0), availability(0), category(""), salesCount(0) {}

    // Parameterized constructor
    MenuItem(string n, double p, int a, string c) : name(n), price(p), availability(a), category(c), salesCount(0) {}

    // Getters
    string getName() const { return name; }
    double getPrice() const { return price; }
    int getAvailability() const { return availability; }
    string getCategory() const { return category; }
    int getSalesCount() const { return salesCount; }

    // Display menu item details
    virtual void display() const {
        cout << name << " - $" << price << " (Available: " << availability << ") [" << category << "]" << endl;
    }

    // Increase sales count and decrease availability
    virtual void increaseSales(int quantity) {
        if (quantity <= availability) {
            availability -= quantity;
            salesCount += quantity;
        } else {
            cout << "Not enough availability for " << name << endl;
        }
    }

    virtual ~MenuItem() {}
};

class Customer {
private:
    string name;                  
    string contact;               
    string dietaryPreference;    
    int customerID;              
    double loyaltyPoints;         
    string orderHistory;          

public:
    // Default constructor
    Customer() : name(""), contact(""), dietaryPreference(""), customerID(0), loyaltyPoints(0.0), orderHistory("") {}

    // Parameterized constructor
    Customer(string n, string c, string d, int id)
        : name(n), contact(c), dietaryPreference(d), customerID(id), loyaltyPoints(0.0), orderHistory("") {}

    // Getters
    string getName() const { return name; }
    int getCustomerID() const { return customerID; }
    double getLoyaltyPoints() const { return loyaltyPoints; }

    // Add order to history
    void addOrderToHistory(const string& order) { orderHistory += order + "\n"; }

    // View order history
    void viewOrderHistory() const {
        cout << "Order History for " << name << ":\n" << orderHistory << endl;
    }

    // Add loyalty points
    void addLoyaltyPoints(double amount) { loyaltyPoints += int(amount / 50.0); }

    // Redeem loyalty points
    void redeemLoyaltyPoints(double& total) {
        double discount = (loyaltyPoints * 5.0 > total) ? total : loyaltyPoints * 5.0;
        total -= discount;
        loyaltyPoints -= discount / 5.0;
        cout << "Discount Applied: $" << discount << endl;
    }
};

class Cafeteria {
private:
    MenuItem* menu[MAX_MENU_ITEMS]; 
    Customer customers[MAX_CUSTOMERS]; 
    int menuItemCount;               
    int customerCount;              
    double totalSales;               
    double monthlySales;             

public:
    // Default Constructor
    Cafeteria() : menuItemCount(0), customerCount(0), totalSales(0.0), monthlySales(0.0) {}

    // Destructor
    ~Cafeteria() {
        for (int i = 0; i < menuItemCount; i++) {
            delete menu[i];
        }
    }

    // Add a menu item
    void addMenuItem(string name, double price, int availability, string category) {
        if (menuItemCount >= MAX_MENU_ITEMS) {
            cout << "Cannot add more menu items. Maximum limit reached." << endl;
            return;
        }
        menu[menuItemCount++] = new MenuItem(name, price, availability, category);

        // Append the new menu item to the CSV file
        ofstream menuFile("menu.csv", ios::app);
        if (!menuFile) {
            cout << "Error opening file.\n";
            return;
        }
        menuFile << name << "," << price << "," << availability << "," << category << "\n";
        menuFile.close();
        cout << "Menu item added successfully.\n";
    }

    // Display the menu
    void displayMenu() {
        ifstream menuFile("menu.csv");
        if (!menuFile) {
            cout << "Error opening file.\n";
            return;
        }

        string line;
        cout << "\nCafeteria Menu:\n";
        while (getline(menuFile, line)) {
            stringstream ss(line);
            string name, category;
            double price;
            int availability;

            getline(ss, name, ',');
            ss >> price;
            ss.ignore();
            ss >> availability;
            ss.ignore();
            getline(ss, category, ',');

            cout << "Name: " << name << ", Price: " << price
                 << ", Availability: " << availability
                 << ", Category: " << category << "\n";
        }

        menuFile.close(); 
    }

    // Remove a menu item
    void removeMenuItem(string name) {
        ifstream menuFile("menu.csv");
        if (!menuFile) {
            cout << "Error opening file.\n";
            return;
        }

        ofstream tempFile("temp.csv");
        if (!tempFile) {
            cout << "Error creating temporary file.\n";
            return;
        }

        string line;
        bool found = false;
        while (getline(menuFile, line)) {
            stringstream ss(line);
            string itemName;
            getline(ss, itemName, ',');
            if (itemName != name) {
                tempFile << line << "\n";
            } else {
                found = true;
            }
        }

        menuFile.close();
        tempFile.close();

        if (found) {
            remove("menu.csv");
            rename("temp.csv", "menu.csv");
            cout << "Menu item \"" << name << "\" removed successfully.\n";
        } else {
            cout << "Item not found in the menu.\n";
            remove("temp.csv"); // Clean up temporary file if not needed
        }
    }
    
    void loadMenu() {
    ifstream menuFile("menu.csv");
    if (!menuFile) {
        cout << "Error opening menu file.\n";
        return;
    }

    string line;
    menuItemCount = 0; // Reset the count to avoid duplicates
    while (getline(menuFile, line) && menuItemCount < MAX_MENU_ITEMS) {
        stringstream ss(line);
        string name, category;
        double price;
        int availability;

        getline(ss, name, ',');
        ss >> price;
        ss.ignore();
        ss >> availability;
        ss.ignore();
        getline(ss, category, ',');

        menu[menuItemCount++] = new MenuItem(name, price, availability, category);
    }

    menuFile.close();
}


    // Place an order
   void placeOrder() {
    loadMenu(); // Load the menu from the file to ensure it's up to date
    int customerID, orderSize;
    cout << "Enter customer ID: ";
    cin >> customerID;

    if (customerID < 1 || customerID > customerCount) {
        cout << "Invalid customer ID.\n";
        return;
    }

    cout << "Enter number of items in the order: ";
    cin >> orderSize;

    string* orderItems = new string[orderSize];
    cin.ignore();
    double total = 0.0;
    stringstream orderDetails;

    for (int i = 0; i < orderSize; i++) {
        cout << "Enter item name: ";
        getline(cin, orderItems[i]);

        bool found = false;
        for (int j = 0; j < menuItemCount; j++) {
            if (menu[j]->getName() == orderItems[i] && menu[j]->getAvailability() > 0) {
                total += menu[j]->getPrice();
                menu[j]->increaseSales(1); // Decreases availability
                orderDetails << orderItems[i] << ", ";
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "Item \"" << orderItems[i] << "\" is unavailable or out of stock.\n";
        }
    }

    customers[customerID - 1].redeemLoyaltyPoints(total);
    customers[customerID - 1].addLoyaltyPoints(total);
    customers[customerID - 1].addOrderToHistory(orderDetails.str());
    totalSales += total;
    monthlySales += total;

    cout << "Total Order Amount: $" << total << endl;

    ofstream salesOutFile("sales_report.csv", ios::app);
    if (salesOutFile.is_open()) {
        salesOutFile << "Customer ID: " << customerID << "\nOrder Total: $" << total << "\n\n";
        salesOutFile.close();
        cout << "Sales information saved to file.\n";
    } else {
        cout << "Error opening sales report file.\n";
    }

    delete[] orderItems;

    // Save the updated menu to the file
    saveMenuToFile();
}
void saveMenuToFile() {
    ofstream menuFile("menu.csv");
    if (!menuFile) {
        cout << "Error opening menu file for saving.\n";
        return;
    }

    for (int i = 0; i < menuItemCount; i++) {
        menuFile << menu[i]->getName() << "," 
                 << menu[i]->getPrice() << "," 
                 << menu[i]->getAvailability() << "," 
                 << menu[i]->getCategory() << "\n";
    }

    menuFile.close();
    cout << "Menu saved successfully.\n";
}



    // Register a new customer
    void registerCustomer() {
    string name, contact, dietaryPreference;

    cin.ignore();
    cout << "Enter customer name: ";
    getline(cin, name);
    cout << "Enter contact: ";
    getline(cin, contact);
    cout << "Enter dietary preference: ";
    getline(cin, dietaryPreference);

    if (customerCount >= MAX_CUSTOMERS) {
        cout << "Cannot register more customers. Maximum limit reached." << endl;
        return;
    }

    customers[customerCount++] = Customer(name, contact, dietaryPreference, customerCount);

    ofstream customerFile("customers.csv", ios::app);
    if (customerFile.is_open()) {
        customerFile << name << "," << contact << "," << dietaryPreference << "," << customerCount << "\n";
        customerFile.close();
        cout << "Customer registered successfully with ID: " << customerCount << endl;
    } else {
        cout << "Error saving customer data.\n";
    }
}

void loadCustomers() {
    ifstream customerFile("customers.csv");
    if (customerFile.is_open()) {
        string line;
        customerCount = 0;
        while (getline(customerFile, line)) {
            stringstream ss(line);
            string name, contact, dietaryPreference;
            int id;

            getline(ss, name, ',');
            getline(ss, contact, ',');
            getline(ss, dietaryPreference, ',');
            ss >> id;

            if (customerCount < MAX_CUSTOMERS) {
                customers[customerCount++] = Customer(name, contact, dietaryPreference, id);
            }
        }
        customerFile.close();
    } else {
        cout << "No existing customer data found. Starting fresh.\n";
    }
}


    // Update customer information
    void updateCustomerInfo(int customerID, string newName, string newContact, string newDietaryPreference) {
        if (customerID < 1 || customerID > customerCount) {
            cout << "Invalid customer ID.\n";
            return;
        }
        customers[customerID - 1] = Customer(newName, newContact, newDietaryPreference, customerID);
        cout << "Customer information updated successfully.\n";
    }

  void generateDailyReport() {
    ifstream salesLog("sales_report.csv");
    if (!salesLog.is_open()) {
        cout << "Error opening sales log file." << endl;
        return;
    }

    double totalSales = 0;
    int totalOrders = 0;
    string line;

    cout << "\n--- Daily Sales Report ---\n";

    while (getline(salesLog, line)) {
        size_t pos = line.find("Order Total: $");
        if (pos != string::npos) {
            // Extract the amount after "Order Total: $"
            double orderTotal = stod(line.substr(pos + 14));
            totalSales += orderTotal;
            totalOrders++;
        }
    }

    salesLog.close();

    cout << "Total Orders: " << totalOrders << "\n";
    cout << "Total Sales: $" << totalSales << "\n";
}


    // Generate monthly sales report
    void generateMonthlySalesReport() {
        ofstream outFile("monthly_sales.csv", ios::app);
        if (outFile.is_open()) {
            outFile << "Total Sales for the Month: $" << monthlySales << endl;
            outFile << "Popular Items:" << endl;
            for (int i = 0; i < menuItemCount; i++) {
                outFile << menu[i]->getName() << " : " << menu[i]->getSalesCount() << " sold" << endl;
            }
            outFile.close();
            cout << "Monthly sales report generated successfully." << endl;
        } else {
            cout << "Error opening file for writing." << endl;
        }
    }

    // Display popular items based on sales count
    void displayPopularItems() {
        cout << "\n--- Popular Items ---\n";
        for (int i = 0; i < menuItemCount; i++) {
            cout << menu[i]->getName() << " - Sold: " << menu[i]->getSalesCount() << endl;
        }
    }

    // View customer order history
    void viewCustomerOrderHistory(int customerID) const {
        if (customerID < 1 || customerID > customerCount) {
            cout << "Invalid customer ID.\n";
            return;
        }
        customers[customerID - 1].viewOrderHistory();
    }
};

int main() {
    Cafeteria campusBites;
    cout << "\n#################################################################\n";
    cout << "----------------------  WELCOME TO CAMPUS BITES  ---------------\n";
    cout << "##################################################################\n";
    cout << "\nEnter 1 to continue and 0 to exit: ";
    int ch;
    cin >> ch;

    if (ch == 1) {
        while (true) {
           // system("cls");
            cout << "\n#################################################################\n";
            cout << "----------------------   CAMPUS BITES CAFETERIA SYSTEM ---------------\n";
            cout << "##################################################################\n";

            cout << "\n1. Add Menu Item\n2. Display Menu\n3. Register Customer\n4. Place Order\n5. Generate Daily Sales Report\n"
                 << "6. View Customer Order History\n7. Remove Menu Item\n8. Generate Monthly Sales Report\n"
                 << "9. Update Customer Info\n10. popular item\n11. Exit\n";

            int choice;
            cin >> choice;

            switch (choice) {
            case 1: {
               // system("cls");
                cout << "\n#################################################################\n";
                cout << "----------------------   CAMPUS BITES CAFETERIA SYSTEM ---------------\n";
                cout << "##################################################################\n";
                cout << "\n--------------- Adding New Item -----------------\n";
                string name, category;
                double price;
                int quantity;
                cout << "Enter menu item name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter price: ";
                cin >> price;
                cout << "Enter quantity: ";
                cin >> quantity;
                cout << "Enter category: ";
                cin.ignore();
                getline(cin, category);
                campusBites.addMenuItem(name, price, quantity, category);
                break;
            }
            case 2: {
               // system("cls");
                cout << "\n#################################################################\n";
                cout << "----------------------   CAMPUS BITES CAFETERIA SYSTEM ---------------\n";
                cout << "##################################################################\n";
                cout << "\n----------------- Available Items -------------------\n";
                campusBites.displayMenu();
                break;
            }
            case 3: {
               // system("cls");
                cout << "\n#################################################################\n";
                cout << "----------------------   CAMPUS BITES CAFETERIA SYSTEM ---------------\n";
                cout << "##################################################################\n";
                cout << "\n----------------- Registering New Customer -------------------\n";
                campusBites.registerCustomer();
                break;
            }
            case 4: {
               // system("cls");
                cout << "\n#################################################################\n";
                cout << "----------------------   CAMPUS BITES CAFETERIA SYSTEM ---------------\n";
                cout << "##################################################################\n";
                cout << "\n----------------- Available Items -------------------\n";
                campusBites.displayMenu();
                cout<<"\n";
                cout << "\n----------------- Taking Order -------------------\n";
                campusBites.loadCustomers();
                campusBites.placeOrder();
                break;
            }
            case 5: {
               // system("cls");
                cout << "\n#################################################################\n";
                cout << "----------------------   CAMPUS BITES CAFETERIA SYSTEM ---------------\n";
                cout << "##################################################################\n";
                cout << "\n----------------- Generating Daily Report -----------------\n";
                campusBites.generateDailyReport();
                break;
            }
            case 6: {
               // system("cls");
                cout << "\n#################################################################\n";
                cout << "----------------------   CAMPUS BITES CAFETERIA SYSTEM ---------------\n";
                cout << "##################################################################\n";
                cout << "\n----------------- Customer Order History -------------------\n";
                int customerID;
                cout << "Enter customer ID: ";
                cin >> customerID;
                campusBites.viewCustomerOrderHistory(customerID);
                break;
            }
            case 7: {
               // system("cls");
                cout << "\n#################################################################\n";
                cout << "----------------------   CAMPUS BITES CAFETERIA SYSTEM ---------------\n";
                cout << "##################################################################\n";
                cout << "\n----------------- Removing Item -------------------\n";
                string itemName;
                cout << "Enter name of the menu item to remove: ";
                cin.ignore();
                getline(cin, itemName);
                campusBites.removeMenuItem(itemName);
                break;
            }
            case 8: {
              //  system("cls");
                cout << "\n#################################################################\n";
                cout << "----------------------   CAMPUS BITES CAFETERIA SYSTEM ---------------\n";
                cout << "##################################################################\n";
                cout << "\n----------------- Generating Monthly Report -------------------\n";
                campusBites.generateMonthlySalesReport();
                break;
            }
            case 9: {
               // system("cls");
                cout << "\n#################################################################\n";
                cout << "----------------------   CAMPUS BITES CAFETERIA SYSTEM ---------------\n";
                cout << "##################################################################\n";
                cout << "\n----------------- Updating Customer Info -------------------\n";
                int customerID;
                string newName, newContact, newDietaryPreference;
                cout << "Customer ID: ";
                cin >> customerID;
                cout << "Name: ";
                cin.ignore();
                getline(cin, newName);
                cout << "Contact: ";
                getline(cin, newContact);
                cout << "Dietary Preference: ";
                getline(cin, newDietaryPreference);
                campusBites.updateCustomerInfo(customerID, newName, newContact, newDietaryPreference);
                break;
            }
            case 10:
    cout << "\n#################################################################\n";
    cout << "----------------------   CAMPUS BITES CAFETERIA SYSTEM ---------------\n";
    cout << "##################################################################\n";
    cout << "\n----------------- Displaying Popular Items -------------------\n";
    campusBites.displayPopularItems();
    break;

            case 11:
                cout << "\nThank you for using the Campus Bites Cafeteria System. Goodbye!\n";
            default:
                cout << "Invalid choice. Try again.\n";
            }

            // Pause and return to menu
            cout << "\nEnter 1 to return to the main menu or 0 to exit: ";
            int returnChoice;
            cin >> returnChoice;
            if (returnChoice == 0) {
               goto label;
                return 0;
            }
        }
    } else if (ch == 0) {
    	label:
        cout << "\nThank you for using the Campus Bites Cafeteria System. Goodbye!\n";
    }

    return 0;
}