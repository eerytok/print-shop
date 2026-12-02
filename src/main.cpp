#include <iostream>
#include "Shop.h"
using namespace std;

int main() {
    initStock();
    int id = createOrder("Ivanenko", 1, 500, 5, false, "card.pdf", "PDF", "CMYK", 300);
    Order* o = findOrder(id);
    checkLayout(*o);
    agreeAndPay(*o, true);
    startPrint();
    production(*o);
    while (o->status == POSTPRESS) production(*o);
    packOrder(*o);
    issueOrder(*o);
    showStats();
    return 0;
}
