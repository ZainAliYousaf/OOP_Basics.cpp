#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_ITEMS = 100;

// Base class for items in the warehouse
class Item {
protected:
    int id;
    string name;
    int quantity;
public:
    Item(int id = 0, const string& name = "", int quantity = 0)
        : id(id), name(name), quantity(quantity) {}

    int getId() const { return id; }
    string getName() const { return name; }
    int getQuantity() const { return quantity; }

    void updateQuantity(int qty) {
        if (qty < 0) {
            throw "Quantity cannot be negative";
        }
        quantity = qty;
    }

     void display() const {
        cout << "ID: " << id << ", Name: " << name << ", Quantity: " << quantity << endl;
    }
};

// Derived class for perishable items
class PerishableItem : public Item {
    string expiryDate;
public:
    PerishableItem(int id = 0, const string& name = "", int quantity = 0, const string& expiryDate = "")
        : Item(id, name, quantity), expiryDate(expiryDate) {}

    void display() const  {
        cout << "ID: " << id << ", Name: " << name << ", Quantity: " << quantity << ", Expiry Date: " << expiryDate << endl;
    }
};

// Warehouse class to manage items
class Warehouse {
    Item* inventory[MAX_ITEMS];
    int itemCount;

public:
    Warehouse() : itemCount(0) {}

    ~Warehouse() {
        for (int i = 0; i < itemCount; ++i) {
            delete inventory[i];
        }
    }

    void addItem(Item* item) {
        if (itemCount >= MAX_ITEMS) {
            throw "Warehouse is full";
        }
        inventory[itemCount++] = item;
    }

    void updateStock(int id, int quantity) {
        for (int i = 0; i < itemCount; ++i) {
            if (inventory[i]->getId() == id) {
                inventory[i]->updateQuantity(quantity);
                return;
            }
        }
        throw "Item not found";
    }

    int getItemQuantity(int id) const {
        for (int i = 0; i < itemCount; ++i) {
            if (inventory[i]->getId() == id) {
                return inventory[i]->getQuantity();
            }
        }
        throw "Item not found";
    }

    void displayInventory() const {
        for (int i = 0; i < itemCount; ++i) {
            inventory[i]->display();
        }
    }

    void saveInventory(const string& filename) const {
        ofstream file("filename");
        if (!file.is_open()) {
            throw "Could not open file";
        }
        for (int i = 0; i < itemCount; ++i) {
            file << inventory[i]->getId() << "," << inventory[i]->getName() << "," << inventory[i]->getQuantity() << endl;
        }
        file.close();
    }

    void loadInventory(const string& filename) {
        ifstream file("filename");
        if (!file.is_open()) {
            throw "Could not open file";
        }
        itemCount = 0;
        int id, quantity;
        string name;
        while (file >> id >> ws && getline(file, name, ',') && file >> quantity) {
            addItem(new Item(id, name, quantity));
        }
        file.close();
    }
};

// Order class to manage orders
class Order {
    int orderId;
    pair<int, int> items[MAX_ITEMS]; // Pair of item ID and quantity
    int itemCount;

public:
    Order(int orderId) : orderId(orderId), itemCount(0) {}

    void addItem(int itemId, int quantity) {
        if (quantity <= 0) {
            throw "Quantity must be positive";
        }
        if (itemCount >= MAX_ITEMS) {
            throw "Order is full";
        }
        items[itemCount++] = { itemId, quantity };
    }

    void processOrder(Warehouse& warehouse) {
        for (int i = 0; i < itemCount; ++i) {
            int itemId = items[i].first;
            int quantity = items[i].second;
            warehouse.updateStock(itemId, warehouse.getItemQuantity(itemId) - quantity);
        }
    }

    void displayOrder() const {
        cout << "Order ID: " << orderId << endl;
        for (int i = 0; i < itemCount; ++i) {
            cout << "Item ID: " << items[i].first << ", Quantity: " << items[i].second << endl;
        }
    }
};

int main() {
    try {
        Warehouse warehouse;
        warehouse.addItem(new Item(1, "Item1", 100));
        warehouse.addItem(new PerishableItem(2, "Milk", 50, "2024-07-01"));

        warehouse.displayInventory();

        warehouse.updateStock(1, 80);
        warehouse.displayInventory();

        warehouse.saveInventory("inventory.txt");
        warehouse.loadInventory("inventory.txt");

        warehouse.displayInventory();

        Order order(1);
        order.addItem(1, 20);
        order.addItem(2, 10);

        order.displayOrder();

        order.processOrder(warehouse);
        warehouse.displayInventory();

    } catch (const char* e) {
        cerr << "Error: " << e << endl;
    }

    return 0;
}

