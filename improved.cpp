// Restaurant Billing and Rewards System
// Place menu.txt in the CLion working directory before running.

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <map>
#include <iomanip>     // Display prices with two decimal places
#include <stdexcept>   // out_of_range exception

using namespace std;

class menu {
    string item;
    int cal;
    float price;
public:
    menu(string i, int c, float p) {
        item = i;
        cal = c;
        price = p;
    }
    void display() const {
        cout << item << ", " << cal << " cal, $" << price << endl;
    }
    string getItem() const { return item; }
    float getPrice() const { return price; }
};
struct rewards {
    // array for spending thresholds.
    const int thresholds[2] = {5, 70}; // $5 per point, $70 per coupon
    float total = 0.0;
    int points = 0;
    int coupons = 0;
    void addP(float amnt) {
        if (amnt <=0.0) return;
        total += amnt;
        points = static_cast<int>(total / thresholds[0]);
        coupons = static_cast<int>(total / thresholds[1]);
    }
    int getTotalCV() const {
        return coupons * 5;
    }

};
int main() {
    // appetizers
    menu bloom("Bloomin' Onion", 1920, 10.99);
    menu cheese("Cheese Fries", 2860, 13.79);
    menu spin_dip("3 Cheese Spinach Dip", 680, 7.99);
    menu mozzie("Fried Mozzarella Sticks", 920, 9.99);

    // entrees
    menu sirloin("8oz Sirloin", 400, 20.79);
    menu filet("8oz Filet", 570, 34.29);
    menu strip("New York Strip", 880, 26.49);
    menu ribeye("Rockhampton Ribeye", 1030, 29.99);
    menu alice("Alice Springs Chicken", 910, 21.79);
    menu tenders("Chicken Tenders", 1000, 18.99);
    menu salmon("Perfectly Grilled Salmon", 600, 26.99);

    // sides
    menu cup_pot("Potato Soup", 250, 4.99);
    menu fo_crock("French Onion Soup", 410, 7.99);
    menu chili("Tasmanian Chili", 200, 4.99);
    menu salad("Side Salad", 0, 4.99);
    menu premium_sal("Premium Side Salad", 0, 5.99);

    // more sides
    menu fries("Side Fries", 500, 3.99);
    menu pot("Loaded Baked Potato", 440, 3.99);
    menu swt_pot("Loaded Sweet Potato", 410, 3.99);
    menu stk_mac("Steakhouse Mac N Cheese", 870, 5.99);

    // desserts
    menu thunder("Chocolate Thunder from Down Under", 800, 11.29);
    menu lg_cake("New York-Style Cheesecake", 940, 9.99);
    menu carrot("Triple-Layer Carrot Cake", 1100, 9.99);
    menu skillet_cookie("Chocolate Chip Cookie Skillet", 820, 9.99);

    // drinks... did not know what to put for calorie count here :(
    menu fountain("Fountain Drink", 0, 3.99);
    menu flav_lemotea("Flavored Lemonade or Tea", 0, 4.99);
    menu gallong("Gallon of Tea or Lemonade", 0, 7.99);

    ifstream inputFile("menu.txt");
    if (!inputFile.is_open()) {
        cerr << "Could not find or open menu.txt!" << endl;
        return 1;
    }

    string line;
    while (getline(inputFile, line)) {
        cout << line << endl;
    }
    inputFile.close();

    map<int, menu> menuLookup = {
        {1, bloom}, {2, cheese}, {3, spin_dip}, {4, mozzie},
        {5, sirloin}, {6, filet}, {7, strip}, {8, ribeye},
        {9, alice}, {10, tenders}, {11, salmon},
        {12, cup_pot}, {13, fo_crock}, {14, chili}, {15, salad}, {16, premium_sal},
        {17, fries}, {18, pot}, {19, swt_pot}, {20, stk_mac},
        {21, thunder}, {22, lg_cake}, {23, carrot}, {24, skillet_cookie},
        {25, fountain}, {26, flav_lemotea}, {27, gallong}
    };

    vector<menu> customerOrder;
    rewards user;
    rewards* rewardsPtr = &user; // pointer to the current rewards record
    int choice;
    cout << fixed << setprecision(2); // consistent money formatting
    cout << "\nEnter ITC to add to your order (type '0' to finish):\n";

    while (true) {
        cout << "> ";
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cout << "Invalid input. Please enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        if (choice == 0) {
            break;
        }

        // Exception handling for an item code not in the menu.
        try {
            auto it = menuLookup.find(choice);
            if (it == menuLookup.end()) {
                throw out_of_range("Item number not found. Try again.");
            }
            customerOrder.push_back(it->second);
            cout << "Added! ";
            it->second.display();
            rewardsPtr->addP(it->second.getPrice()); // Access through pointer
        }
        catch (const out_of_range& error) {
            cout << error.what() << endl;
        }
    }

    float totalPrice = 0.0f;
    cout << "\n -Your Final Order- \n";
    if (customerOrder.empty()) {
        cout << "No items were ordered."<< endl;
    } else {
        for (const menu& m : customerOrder) {
            cout << m.getItem() << " - $" << m.getPrice() << endl;
            totalPrice += m.getPrice();
        }
        cout << "------------------------\n";
        cout << "Total Price: $" << totalPrice << endl;
        cout << "Points Earned: " << user.points << endl;
        cout << "Coupons Earned: " << user.coupons << " ($" << user.getTotalCV()
             << " total value)" << endl;

        // Save a copy of this transaction to a text file (append mode).
        ofstream receiptFile("receipts.txt", ios::app);
        if (!receiptFile.is_open()) {
            cerr << "Could not save the receipt to receipts.txt!" << endl;
            return 1;
        }
        receiptFile << fixed << setprecision(2);
        receiptFile << "--- Restaurant Order ---" << endl;
        for (const menu& m : customerOrder) {
            receiptFile << m.getItem() << " - $" << m.getPrice() << endl;
        }
        receiptFile << "Total Price: $" << totalPrice << endl;
        receiptFile << "Points Earned: " << user.points << endl;
        receiptFile << "Coupons Earned: " << user.coupons
                    << " ($" << user.getTotalCV() << " total value)" << endl;
        receiptFile << "------------------------" << endl;
        if (!receiptFile) {
            cerr << "Error while writing the receipt." << endl;
            return 1;
        }
        receiptFile.close();
        cout << "Order saved to receipts.txt" << endl;
    }

    return 0;
}
