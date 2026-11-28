#include <iostream>
#include "Product.h"
using namespace std;

int main() {
    for (int t = 1; t <= 4; t++) {
        Product* p = getProduct(t);
        cout << p->name() << ": " << p->price() << " hrn, papir " << p->paper() << "\n";
    }
    return 0;
}
