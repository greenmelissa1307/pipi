#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <map>

#define MAX_DISCOUNT 10
#define SERVICE_FEE 5
#define CHECK_PRICE(p) ((p)>=0 ? (p) : throw invalid_argument("Хрень"))

using namespace std;

struct Item {
    string name;
    double price;
    int quantity;

    Item(string n, double p, int q) : name(n), price(CHECK_PRICE(p)), quantity(q) {}
    double total() const { return price * quantity; }
};

struct Order {
    int id;
    string customer;
    vector<Item> items;

    Order(int i = 0, string c = "") : id(i), customer(c) {}

    double sum() const {
        double s = 0;
        for(auto& item : items) s += item.total();
        s += s * SERVICE_FEE / 100.0;
        return s;
    }

    void print() const {
        cout << "Order #" << id << " for " << customer << ":\n";
        for(auto& item : items)
            cout << "  " << item.name << " x" << item.quantity << " = " << item.total() << "\n";
        cout << "Total (with service fee): " << sum() << "\n\n";
    }

    double operator+(const Order& other) const {
        double totalSum = sum() + other.sum();
        totalSum -= totalSum * MAX_DISCOUNT / 100.0;
        return totalSum;
    }
};

struct Store {
    vector<Order> orders;

    void loadOrders(string filename) {
        ifstream file(filename);
        if(!file.is_open()) {
            cout << "Не удалось открыть файл " << filename << "\n";
            return;
        }
        string line;
        while(getline(file, line)) {
            if(line.empty()) continue;
            stringstream ss(line);
            string part;
            getline(ss, part, ';');
            int id = stoi(part);
            getline(ss, part, ';');
            string customer = part;

            Order order(id, customer);

            while(getline(ss, part, ';')) {
                stringstream itemStream(part);
                string name, priceStr, qtyStr;
                getline(itemStream, name, ',');
                getline(itemStream, priceStr, ',');
                getline(itemStream, qtyStr, ',');
                order.items.push_back(Item(name, stod(priceStr), stoi(qtyStr)));
            }

            if(!order.items.empty())
                orders.push_back(order);
        }
    }

    void sortOrders(bool(*cmp)(const Order&, const Order&)) {
        sort(orders.begin(), orders.end(), cmp);
    }

    double totalRevenue() const {
        double sumAll = 0;
        for(auto& o : orders) sumAll += o.sum();
        return sumAll;
    }

    double averageCheck() const {
        if(orders.empty()) return 0;
        return totalRevenue() / orders.size();
    }

    Order maxOrder() const {
        return *max_element(orders.begin(), orders.end(), [](const Order& a, const Order& b){ return a.sum() < b.sum(); });
    }

    string topCustomer() const {
        map<string,double> cust;
        for(auto& o : orders) cust[o.customer] += o.sum();
        auto it = max_element(cust.begin(), cust.end(), [](auto a, auto b){ return a.second < b.second; });
        return it->first;
    }

    string mostPopularItem() const {
        map<string,int> count;
        for(auto& o : orders)
            for(auto& i : o.items) count[i.name] += i.quantity;
        auto it = max_element(count.begin(), count.end(), [](auto a, auto b){ return a.second < b.second; });
        return it->first;
    }

    void searchItem(string sub) const {
        cout << "\nЗакази с товаром содержащим \"" << sub << "\":\n";
        for(auto& o : orders)
            for(auto& i : o.items)
                if(i.name.find(sub) != string::npos) {
                    o.print();
                    break;
                }
    }
};

// функции сортировки
bool sortBySum(const Order& a, const Order& b) { return a.sum() < b.sum(); }
bool sortByName(const Order& a, const Order& b) { return a.customer < b.customer; }
bool sortByItemCount(const Order& a, const Order& b) { return a.items.size() < b.items.size(); }

int main() {
    Store store;
    store.loadOrders("orders.txt");

    cout << "Все закази:\n";
    for(auto& o : store.orders) o.print();

    if(store.orders.size() >= 2)
        cout << "Сумма первых двух закази с учетом скидки: "
             << store.orders[0] + store.orders[1] << "\n\n";

    store.sortOrders(sortBySum);
    cout << "Заказы после сортировки по сумме:\n";
    for(auto& o : store.orders) o.print();

    cout << "Выручка: " << store.totalRevenue() << "\n";
    cout << "Средний чек: " << store.averageCheck() << "\n";

    cout << "Самый дорогой заказ:\n";
    store.maxOrder().print();

    cout << "Лучший клиент (маладец): " << store.topCustomer() << "\n";
    cout << "Лучший товар: " << store.mostPopularItem() << "\n";

    string searchStr;
    cout << "\nВведите строку для поиска товара: ";
    getline(cin, searchStr);
    store.searchItem(searchStr);

    return 0;
}
