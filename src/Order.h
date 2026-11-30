#pragma once
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include "Product.h"
using namespace std;

enum Status {
    ACCEPTED,
    REVISION,
    CHECKED,
    IN_QUEUE,
    PRINTING,
    POSTPRESS,
    PACKAGING,
    READY,
    DONE,
    CANCELLED
};

string statusName(int s) {
    switch (s) {
        case ACCEPTED:  return "Maket pryynyato";
        case REVISION:  return "Doopratsyuvannya maketa";
        case CHECKED:   return "Maket perevireno";
        case IN_QUEUE:  return "U cherzi na druk";
        case PRINTING:  return "Druk";
        case POSTPRESS: return "Pislyadruk";
        case PACKAGING: return "Upakovka";
        case READY:     return "Hotovo do vydachi";
        case DONE:      return "Vydano";
        case CANCELLED: return "Skasovano";
    }
    return "?";
}

bool canMove(int from, int to) {
    if (from == ACCEPTED)  return to == CHECKED || to == REVISION || to == CANCELLED;
    if (from == REVISION)  return to == ACCEPTED || to == CANCELLED;
    if (from == CHECKED)   return to == IN_QUEUE || to == CANCELLED;
    if (from == IN_QUEUE)  return to == PRINTING || to == CANCELLED;
    if (from == PRINTING)  return to == POSTPRESS;
    if (from == POSTPRESS) return to == PACKAGING;
    if (from == PACKAGING) return to == READY;
    if (from == READY)     return to == DONE;
    return false;
}

class Order {
public:
    int id;
    string client;
    Product* product;
    int quantity;
    int days;
    bool delivery;
    double total;
    double paid;
    int attempts;
    int status;
    string fileName, format, color;
    int dpi;
    stack<int> history;
    queue<string> stepsQueue;

    Order(int id, string client, Product* product, int quantity, int days, bool delivery) {
        this->id = id;
        this->client = client;
        this->product = product;
        this->quantity = quantity;
        this->days = days;
        this->delivery = delivery;
        total = product->price() * quantity;
        if (quantity >= 1000) total = total * 0.9;
        paid = 0;
        attempts = 0;
        status = ACCEPTED;
        dpi = 0;
    }

    bool changeStatus(int to) {
        if (!canMove(status, to)) return false;
        history.push(status);
        status = to;
        return true;
    }
};
