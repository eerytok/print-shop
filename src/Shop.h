#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
#include <map>
#include <algorithm>
#include "Order.h"
using namespace std;

vector<Order> orders;
queue<int> printQueue;
map<string, int> paperStock;
int nextId = 1;

void initStock() {
    paperStock["Kreyda 300"] = 500;
    paperStock["Kreyda 130"] = 2000;
    paperStock["Ofset 80"] = 3000;
}

Order* findOrder(int id) {
    for (int i = 0; i < (int)orders.size(); i++) {
        if (orders[i].id == id) return &orders[i];
    }
    return nullptr;
}

int createOrder(string client, int type, int quantity, int days, bool delivery,
                string fileName, string format, string color, int dpi) {
    Order o(nextId, client, getProduct(type), quantity, days, delivery);
    o.fileName = fileName;
    o.format = format;
    o.color = color;
    o.dpi = dpi;
    orders.push_back(o);
    nextId++;
    return o.id;
}

vector<string> layoutErrors(Order& o) {
    vector<string> errors;
    if (o.format != "PDF" && o.format != "AI" && o.format != "TIFF" && o.format != "PSD")
        errors.push_back("Format maye buty PDF, AI, TIFF abo PSD");
    if (o.dpi < 300)
        errors.push_back("Rozdilnist mensha za 300 dpi");
    if (o.color != "CMYK")
        errors.push_back("Kolirna model maye buty CMYK");
    return errors;
}

void checkLayout(Order& o) {
    if (o.status != ACCEPTED) {
        cout << "Perevirka nemozhlyva, status: " << statusName(o.status) << "\n";
        return;
    }
    vector<string> errors = layoutErrors(o);
    if (errors.empty()) {
        o.changeStatus(CHECKED);
        cout << "Maket u poryadku. Chekayemo uzhodzhennya z kliyentom.\n";
        return;
    }
    cout << "Maket ne proyshov perevirku:\n";
    for (int i = 0; i < (int)errors.size(); i++) cout << "  - " << errors[i] << "\n";
    o.attempts++;
    o.changeStatus(REVISION);
    if (o.attempts >= 3) {
        o.changeStatus(CANCELLED);
        cout << "3 nevdali sproby. Zamovlennya skasovano.\n";
    } else {
        cout << "Povernuto kliyentu (sproba " << o.attempts << " z 3).\n";
    }
}

void resubmitLayout(Order& o, string fileName, string format, string color, int dpi) {
    if (o.status != REVISION) {
        cout << "Novyy maket ne potriben, status: " << statusName(o.status) << "\n";
        return;
    }
    o.fileName = fileName;
    o.format = format;
    o.color = color;
    o.dpi = dpi;
    o.changeStatus(ACCEPTED);
}

void agreeAndPay(Order& o, bool agree) {
    if (o.status != CHECKED) {
        cout << "Spershu maket maye buty perevirenyy. Status: " << statusName(o.status) << "\n";
        return;
    }
    if (!agree) {
        o.changeStatus(CANCELLED);
        cout << "Kliyent ne pohodyv vartist. Zamovlennya skasovano.\n";
        return;
    }
    o.paid = o.total / 2;
    o.changeStatus(IN_QUEUE);
    printQueue.push(o.id);
    cout << "Peredoplatu " << fixed << setprecision(2) << o.paid << " hrn otrymano. Zamovlennya v cherzi na druk.\n";
}

void startPrint() {
    while (!printQueue.empty()) {
        Order* o = findOrder(printQueue.front());
        if (o != nullptr && o->status == IN_QUEUE) break;
        printQueue.pop();
    }
    if (printQueue.empty()) {
        cout << "Cherha druku porozhnya.\n";
        return;
    }
    Order* o = findOrder(printQueue.front());
    string paper = o->product->paper();
    int sheets = (o->quantity + o->product->perSheet() - 1) / o->product->perSheet();
    if (paperStock[paper] < sheets) {
        cout << "Ne vystachaye paperu \"" << paper << "\": treba " << sheets
             << ", ye " << paperStock[paper] << ". Popovnit sklad.\n";
        return;
    }
    paperStock[paper] -= sheets;
    printQueue.pop();
    o->changeStatus(PRINTING);
    cout << "Druk zamovlennya #" << o->id << " rozpochato (vytracheno " << sheets << " ark.).\n";
}

void production(Order& o) {
    if (o.status == PRINTING) {
        vector<string> st = o.product->steps();
        for (int i = 0; i < (int)st.size(); i++) o.stepsQueue.push(st[i]);
        o.changeStatus(POSTPRESS);
        cout << "Druk zaversheno. Operatsiy pislyadruku: " << o.stepsQueue.size() << "\n";
    } else if (o.status == POSTPRESS) {
        cout << "Vykonano: " << o.stepsQueue.front() << "\n";
        o.stepsQueue.pop();
        if (o.stepsQueue.empty()) {
            o.changeStatus(PACKAGING);
            cout << "Pislyadruk zaversheno. Peredayemo na upakovku.\n";
        } else {
            cout << "Dali: " << o.stepsQueue.front() << "\n";
        }
    } else {
        cout << "Vyrobnytstvo nedostupne, status: " << statusName(o.status) << "\n";
    }
}

void packOrder(Order& o) {
    if (o.status != PACKAGING) {
        cout << "Upakovka nemozhlyva, status: " << statusName(o.status) << "\n";
        return;
    }
    o.changeStatus(READY);
    cout << "Zamovlennya upakovano.\n";
}

void issueOrder(Order& o) {
    if (o.status != READY) {
        cout << "Vydacha nemozhlyva, status: " << statusName(o.status) << "\n";
        return;
    }
    double rest = o.total - o.paid;
    o.paid = o.total;
    o.changeStatus(DONE);
    cout << "Doplata: " << fixed << setprecision(2) << rest << " hrn. ";
    cout << (o.delivery ? "Zamovlennya dostavleno.\n" : "Zamovlennya vydano kliyentu.\n");
}

void cancelOrder(Order& o) {
    if (!canMove(o.status, CANCELLED)) {
        cout << "Skasuvaty ne mozhna, status: " << statusName(o.status) << "\n";
        return;
    }
    cout << "Skasovano. Povernennya peredoplaty: " << fixed << setprecision(2) << o.paid << " hrn.\n";
    o.paid = 0;
    o.changeStatus(CANCELLED);
}

bool byDays(const Order& a, const Order& b) { return a.days < b.days; }
bool bySum(const Order& a, const Order& b) { return a.total > b.total; }
bool byStatus(const Order& a, const Order& b) { return a.status < b.status; }

void showOrders(int mode) {
    vector<Order> list = orders;
    if (mode == 2) sort(list.begin(), list.end(), byDays);
    if (mode == 3) sort(list.begin(), list.end(), bySum);
    if (mode == 4) sort(list.begin(), list.end(), byStatus);
    if (list.empty()) {
        cout << "Zamovlen nemaye.\n";
        return;
    }
    for (int i = 0; i < (int)list.size(); i++) {
        Order& o = list[i];
        cout << "#" << o.id << " | " << o.client << " | " << o.product->name() << " x" << o.quantity
             << " | " << o.days << " dn. | " << fixed << setprecision(2) << o.total << " hrn | "
             << statusName(o.status) << "\n";
    }
}

void searchClient(string part) {
    bool found = false;
    for (int i = 0; i < (int)orders.size(); i++) {
        if (orders[i].client.find(part) != string::npos) {
            cout << "#" << orders[i].id << " " << orders[i].client << " - " << statusName(orders[i].status) << "\n";
            found = true;
        }
    }
    if (!found) cout << "Nichoho ne znaydeno.\n";
}

void showHistory(Order& o) {
    stack<int> copy = o.history;
    cout << "Zaraz: " << statusName(o.status) << "\nBulo (vid ostannoho):\n";
    while (!copy.empty()) {
        cout << "  <- " << statusName(copy.top()) << "\n";
        copy.pop();
    }
}

void showStats() {
    int count[10] = {0};
    double money = 0;
    for (int i = 0; i < (int)orders.size(); i++) {
        count[orders[i].status]++;
        money += orders[i].paid;
    }
    cout << "Zamovlen usoho: " << orders.size() << "\n";
    for (int s = 0; s < 10; s++) {
        if (count[s] > 0) cout << "  " << statusName(s) << ": " << count[s] << "\n";
    }
    cout << "Otrymano koshtiv: " << fixed << setprecision(2) << money << " hrn\n";
}
