#include <iostream>
#include "Order.h"
using namespace std;

int main() {
    Order o(1, "Ivanenko", getProduct(1), 500, 5, false);
    cout << "Suma: " << o.total << "\n";
    cout << "Odrazu na druk (ne mozhna): " << o.changeStatus(PRINTING) << "\n";
    cout << "Na perevirku (mozhna): " << o.changeStatus(CHECKED) << "\n";
    cout << "Etap: " << statusName(o.status) << "\n";
    return 0;
}
