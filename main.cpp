#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

struct Product { string id, name, category, dateCreated, lastUpdated; double price{}; int quantity{}, minimumStock{}; };
struct Transaction { string id, productId, productName, type, dateTime; int quantity{}; double totalValue{}; };

const string PRODUCT_FILE = "products.txt";
const string TRANSACTION_FILE = "transactions.txt";
vector<Product> products;
vector<Transaction> transactions;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void pauseScreen() {
    cout << "\nPress Enter to return to the main menu...";
    cin.get();
}
string clean(string s) {
    replace(s.begin(), s.end(), '|', '/');
    return s;
}
string nowText() {
    // Philippine Time (UTC+8), regardless of the computer's configured timezone.
    time_t now = time(nullptr) + 8 * 60 * 60;
    tm local{};
#ifdef _WIN32
    gmtime_s(&local, &now);
#else
    gmtime_r(&now, &local);
#endif
    ostringstream out; out << put_time(&local, "%Y-%m-%d %H:%M:%S"); return out.str();
}
string generateId(const string& prefix, const vector<string>& existingIds) {
    string date = nowText().substr(0, 10);
    date.erase(remove(date.begin(), date.end(), '-'), date.end());
    string stem = prefix + date + "-";
    int highest = 0;
    for (const string& id : existingIds) {
        if (id.rfind(stem, 0) == 0) {
            try { highest = max(highest, stoi(id.substr(stem.size()))); }
            catch (...) { /* Ignore malformed ID suffixes. */ }
        }
    }
    ostringstream out;
    out << stem << setw(4) << setfill('0') << highest + 1;
    return out.str();
}
string nextProductId() {
    vector<string> ids;
    for (const auto& p : products) ids.push_back(p.id);
    return generateId("PRD-", ids);
}
string nextTransactionId() {
    vector<string> ids;
    for (const auto& t : transactions) ids.push_back(t.id);
    return generateId("TRX-", ids);
}
string formatAmount(double amount) {
    ostringstream raw;
    raw << fixed << setprecision(2) << amount;
    string result = raw.str();
    size_t decimalPoint = result.find('.');
    int firstDigit = (result[0] == '-') ? 1 : 0;
    for (int pos = static_cast<int>(decimalPoint) - 3; pos > firstDigit; pos -= 3)
        result.insert(static_cast<size_t>(pos), ",");
    return result;
}
string readText(const string& prompt) {
    string s;
    do { cout << prompt; getline(cin, s); s = clean(s);
         if (s.empty()) cout << "This field is required.\n";
    } while (s.empty());
    return s;
}
int readInt(const string& prompt, int minimum = 0) {
    int n;
    while (true) {
        cout << prompt;
        if (cin >> n && n >= minimum) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return n; }
        cout << "Invalid input. Enter a whole number >= " << minimum << ".\n";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
double readDouble(const string& prompt, double minimum = 0.01) {
    double n;
    while (true) {
        cout << prompt;
        if (cin >> n && n >= minimum) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return n; }
        cout << "Invalid input. Enter a number >= " << minimum << ".\n";
        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
int findProduct(const string& id) {
    for (int i = 0; i < static_cast<int>(products.size()); ++i)
        if (products[i].id == id) return i;
    return -1;
}
void saveProducts() {
    ofstream f(PRODUCT_FILE);
    for (const auto& p : products)
        f << p.id << '|' << p.name << '|' << p.category << '|'
          << fixed << setprecision(2) << p.price << '|' << p.quantity << '|' << p.minimumStock
          << '|' << p.dateCreated << '|' << p.lastUpdated << '\n';
    if (!f) cout << "Warning: could not save products file.\n";
}
void saveTransactions() {
    ofstream f(TRANSACTION_FILE);
    for (const auto& t : transactions)
        f << t.id << '|' << t.productId << '|' << t.productName << '|' << t.type << '|'
          << t.quantity << '|' << fixed << setprecision(2) << t.totalValue << '|' << t.dateTime << '\n';
    if (!f) cout << "Warning: could not save transactions file.\n";
}
void loadProducts() {
    ifstream f(PRODUCT_FILE); string line;
    while (getline(f, line)) {
        stringstream ss(line); Product p; string price, qty, minQty;
        if (getline(ss,p.id,'|') && getline(ss,p.name,'|') && getline(ss,p.category,'|') &&
            getline(ss,price,'|') && getline(ss,qty,'|') && getline(ss,minQty,'|')) {
            getline(ss, p.dateCreated, '|');
            getline(ss, p.lastUpdated);
            if (p.dateCreated.empty()) p.dateCreated = "N/A (legacy record)";
            if (p.lastUpdated.empty()) p.lastUpdated = p.dateCreated;
            try { p.price=stod(price); p.quantity=stoi(qty); p.minimumStock=stoi(minQty); products.push_back(p); }
            catch (...) { /* Ignore malformed records. */ }
        }
    }
}
void loadTransactions() {
    ifstream f(TRANSACTION_FILE); string line;
    while (getline(f, line)) {
        stringstream ss(line); Transaction t; string qty, value;
        if (getline(ss,t.id,'|') && getline(ss,t.productId,'|') && getline(ss,t.productName,'|') &&
            getline(ss,t.type,'|') && getline(ss,qty,'|') && getline(ss,value,'|') && getline(ss,t.dateTime)) {
            try { t.quantity=stoi(qty); t.totalValue=stod(value); transactions.push_back(t); }
            catch (...) { /* Ignore malformed records. */ }
        }
    }
}
void recordTransaction(const Product& p, const string& type, int qty, double value) {
    Transaction t;
    t.id = nextTransactionId(); t.productId=p.id; t.productName=p.name;
    t.type=type; t.quantity=qty; t.totalValue=value; t.dateTime=nowText();
    transactions.push_back(t); saveTransactions();
}
void productHeader() {
    cout << "  "
         << left
         << "| " << setw(18) << "PRODUCT ID"
         << "| " << setw(22) << "PRODUCT NAME"
         << "| " << setw(24) << "CATEGORY"
         << "| " << right << setw(16) << "PRICE (₱)"
         << " | " << setw(8) << "STOCK"
         << " | " << setw(8) << "MIN" << " |\n";
    cout << "  " << string(116, '-') << '\n';
}
void printProduct(const Product& p) {
    cout << "  " << left
         << "| " << setw(18) << p.id
         << "| " << setw(22) << p.name.substr(0,22)
         << "| " << setw(24) << p.category.substr(0,24)
         << "| " << right << setw(16) << ("₱" + formatAmount(p.price))
         << " | " << setw(8) << p.quantity
         << " | " << setw(8) << p.minimumStock << " |\n";
}
void printProductDetails(const Product& p) {
    cout << "  Product: " << p.id << " - " << p.name << '\n'
         << "    Created      : " << p.dateCreated << " PHT\n"
         << "    Last Updated : " << p.lastUpdated << " PHT\n";
}
void addProduct() {
    cout << "========================================= ADD PRODUCT =========================================\n";
    Product p;
    p.id = nextProductId();
    p.dateCreated = nowText();
    p.lastUpdated = p.dateCreated;
    cout << "Generated Product ID: " << p.id << '\n';
    p.name=readText("Product name: "); p.category=readText("Category: ");
    p.price=readDouble("Unit price: "); p.quantity=readInt("Initial quantity: ");
    p.minimumStock=readInt("Minimum stock level: ");
    products.push_back(p); saveProducts(); recordTransaction(p,"INITIAL STOCK",p.quantity,p.price*p.quantity);
    cout << "Product added successfully.\n"
         << "Product ID: " << p.id << "\nCreated: " << p.dateCreated << " (PHT)\n";
}
void viewProducts() {
    cout << string(118, '=') << '\n'
         << "                                      ALL PRODUCTS\n"
         << string(118, '=') << "\n\n";
    if (products.empty()) { cout << "  No products found.\n"; return; }

    productHeader();
    long long totalUnits = 0;
    for (const auto& p : products) {
        printProduct(p);
        totalUnits += p.quantity;
    }

    cout << "  " << string(116, '-') << "\n\n"
         << "  PRODUCT DETAILS\n";
    for (const auto& p : products) {
        printProductDetails(p);
        cout << '\n';
    }

    cout << string(118, '=') << '\n'
         << "  Total Products : " << products.size() << '\n'
         << "  Total Units    : " << totalUnits << '\n'
         << string(118, '=') << '\n';
}
void searchProduct() {
    string id=readText("Product ID: "); int i=findProduct(id);
    if (i<0) { cout << "Product not found.\n"; return; }
    productHeader(); printProduct(products[i]); printProductDetails(products[i]);
}
void updateProduct() {
    string id=readText("Product ID to update: "); int i=findProduct(id);
    if (i<0) { cout << "Product not found.\n"; return; }
    Product& p=products[i]; string s;
    cout << "Current name: " << p.name << "\nNew name (blank keeps current): "; getline(cin,s); if(!s.empty()) p.name=clean(s);
    cout << "Current category: " << p.category << "\nNew category (blank keeps current): "; getline(cin,s); if(!s.empty()) p.category=clean(s);
    cout << "Current price: ₱" << formatAmount(p.price) << "\nNew price (-1 keeps current): ";
    double price; while(!(cin>>price) || (price<0 && price!=-1)) { cout<<"Enter valid price or -1: "; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); }
    cin.ignore(numeric_limits<streamsize>::max(),'\n'); if(price>=0) p.price=price;
    cout << "Current minimum stock: " << p.minimumStock << "\nNew minimum stock (-1 keeps current): ";
    int m; while(!(cin>>m) || m < -1) { cout<<"Enter valid quantity or -1: "; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(),'\n'); }
    cin.ignore(numeric_limits<streamsize>::max(),'\n'); if(m>=0) p.minimumStock=m;
    p.lastUpdated = nowText();
    saveProducts();
    cout << "Product updated.\nLast updated: " << p.lastUpdated << " (PHT)\n";
}
void deleteProduct() {
    string id=readText("Product ID to delete: "); int i=findProduct(id);
    if(i<0) { cout<<"Product not found.\n"; return; }
    productHeader(); printProduct(products[i]); printProductDetails(products[i]); cout<<"Confirm deletion (Y/N): ";
    char c; cin>>c; cin.ignore(numeric_limits<streamsize>::max(),'\n');
    if(c=='Y'||c=='y') { products.erase(products.begin()+i); saveProducts(); cout<<"Product deleted. Transaction history retained.\n"; }
    else cout<<"Deletion cancelled.\n";
}
void stockIn() {
    string id=readText("Product ID: "); int i=findProduct(id);
    if(i<0) { cout<<"Product not found.\n"; return; }
    int q=readInt("Quantity to add: ",1); products[i].quantity+=q; saveProducts();
    recordTransaction(products[i],"STOCK IN",q,products[i].price*q);
    cout<<"Stock-in complete. New stock: "<<products[i].quantity<<'\n';
}
void stockOut() {
    string id=readText("Product ID: "); int i=findProduct(id);
    if(i<0) { cout<<"Product not found.\n"; return; }
    cout<<"Available stock: "<<products[i].quantity<<'\n'; int q=readInt("Quantity to release: ",1);
    if(q>products[i].quantity) { cout<<"Insufficient stock. Transaction rejected.\n"; return; }
    products[i].quantity-=q; saveProducts(); recordTransaction(products[i],"STOCK OUT",q,products[i].price*q);
    cout<<"Stock-out complete. Value: ₱"<<formatAmount(products[i].price*q)
        <<" | Remaining stock: "<<products[i].quantity<<'\n';
}
void lowStockReport() {
    cout<<"========================================= LOW STOCK REPORT =========================================\n"; bool found=false; productHeader();
    for(const auto& p:products) if(p.quantity<=p.minimumStock) { printProduct(p); found=true; }
    if(!found) cout<<"No products at or below minimum stock.\n";
}
void inventoryValuation() {
    long long units=0; double value=0;
    for(const auto& p:products) { units+=p.quantity; value+=p.price*p.quantity; }
    cout<<"Product types: "<<products.size()<<"\nTotal units: "<<units
        <<"\nTotal inventory value: ₱"<<formatAmount(value)<<'\n';
}
void transactionHistory() {
    if(transactions.empty()) { cout<<"No transactions recorded.\n"; return; }
    cout << left
         << "| " << setw(16) << "TRANSACTION ID"
         << "| " << setw(16) << "PRODUCT ID"
         << "| " << setw(20) << "PRODUCT"
         << "| " << setw(14) << "TYPE"
         << "| " << right << setw(6) << "QTY"
         << " | " << setw(14) << "VALUE (₱)" << " | DATE / TIME (PHT) |\n";
    cout << string(125, '-') << '\n';
    for(const auto& t:transactions)
        cout << left
             << "| " << setw(16) << t.id
             << "| " << setw(16) << t.productId
             << "| " << setw(20) << t.productName.substr(0,20)
             << "| " << setw(14) << t.type
             << "| " << right << setw(6) << t.quantity
             << " | " << setw(14) << formatAmount(t.totalValue)
             << " | " << t.dateTime << " |\n";
}
void dashboard() {
    long long units=0; double value=0; int low=0;
    for(const auto& p:products) { units+=p.quantity; value+=p.price*p.quantity; if(p.quantity<=p.minimumStock) ++low; }
    cout<<"========== INVENTORY DASHBOARD ==========\n"
        <<"Product types: "<<products.size()<<"\nTotal units: "<<units<<"\nLow-stock products: "<<low
        <<"\nTransactions: "<<transactions.size()<<"\nInventory value: ₱"<<formatAmount(value)<<'\n';
}
bool adminLogin() {
    const string USER="admin", PASS="admin123";
    for(int attempt=1;attempt<=3;++attempt) {
        string u,p; cout<<"========== ADMIN LOGIN ==========\nUsername: "; getline(cin,u);
        cout<<"Password: "; getline(cin,p);
        if(u==USER && p==PASS) { cout<<"Login successful.\n"; return true; }
        cout<<"Invalid credentials. Attempts remaining: "<<3-attempt<<'\n';
    }
    cout<<"Access denied.\n"; return false;
}
void showMenu() {
    cout<<"============================================\n"
        <<"       INVENTORY MANAGEMENT SYSTEM\n"
        <<"============================================\n"
        <<" 1. Dashboard\n 2. Add Product\n 3. View All Products\n 4. Search Product\n"
        <<" 5. Update Product\n 6. Delete Product\n 7. Stock In\n 8. Stock Out\n"
        <<" 9. Low Stock Report\n10. Inventory Valuation\n11. Transaction History\n 0. Exit\n"
        <<"============================================\n";
}
int main() {
#ifdef _WIN32
    // Set Windows console input/output to UTF-8 so ₱ displays correctly.
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    loadProducts(); loadTransactions(); clearScreen();
    if(!adminLogin()) return 0;
    int choice;
    do {
        clearScreen(); showMenu(); choice=readInt("Enter your choice: ",0);
        if(choice==0) { clearScreen(); cout<<"Thank you for using the Inventory Management System.\n"; break; }
        clearScreen();
        switch(choice) {
            case 1: dashboard(); break; case 2: addProduct(); break; case 3: viewProducts(); break;
            case 4: searchProduct(); break; case 5: updateProduct(); break; case 6: deleteProduct(); break;
            case 7: stockIn(); break; case 8: stockOut(); break; case 9: lowStockReport(); break;
            case 10: inventoryValuation(); break; case 11: transactionHistory(); break;
            default: cout<<"Invalid menu choice. Select 0 to 11.\n"; break;
        }
        pauseScreen();
    } while(true);
    return 0;
}
