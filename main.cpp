#include <iostream>
#include "HashTable.hpp"

using namespace std;

void print(HashTable<int>& table) {
    for (auto it = table.begin(); it != table.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;
}

int main() {
    HashTable<int> table(5);

    table.add(10);
    table.add(25);
    table.add(3);

    cout << "is empty " << table.isEmpty() << endl;

    cout << "contains 10: " << table.contains(10) << endl;

    print(table);

    table.remove(10);

    cout << "contains 10: " << table.contains(10) << endl;

    print(table);

    return 0;
}