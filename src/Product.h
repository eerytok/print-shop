#pragma once
#include <string>
#include <vector>
using namespace std;

class Product {
public:
    virtual string name() = 0;
    virtual double price() = 0;
    virtual string paper() = 0;
    virtual int perSheet() = 0;
    virtual vector<string> steps() = 0;
    virtual ~Product() {}
};

class BusinessCard : public Product {
public:
    string name() { return "Vizytky"; }
    double price() { return 1.2; }
    string paper() { return "Kreyda 300"; }
    int perSheet() { return 24; }
    vector<string> steps() { return {"Rizka", "Laminatsiya"}; }
};

class Flyer : public Product {
public:
    string name() { return "Flayery"; }
    double price() { return 2.5; }
    string paper() { return "Kreyda 130"; }
    int perSheet() { return 4; }
    vector<string> steps() { return {"Rizka", "Faltsyuvannya"}; }
};

class Poster : public Product {
public:
    string name() { return "Plakaty"; }
    double price() { return 18.0; }
    string paper() { return "Kreyda 130"; }
    int perSheet() { return 1; }
    vector<string> steps() { return {"Obrizka po formatu"}; }
};

class Brochure : public Product {
public:
    string name() { return "Broshury"; }
    double price() { return 35.0; }
    string paper() { return "Ofset 80"; }
    int perSheet() { return 1; }
    vector<string> steps() { return {"Rizka", "Faltsyuvannya", "Broshuruvannya", "Laminatsiya obkladynky"}; }
};

Product* getProduct(int type) {
    static BusinessCard card;
    static Flyer flyer;
    static Poster poster;
    static Brochure brochure;
    if (type == 1) return &card;
    if (type == 2) return &flyer;
    if (type == 3) return &poster;
    if (type == 4) return &brochure;
    return nullptr;
}
