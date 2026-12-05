#include <iostream>
#include <string>
#include "Shop.h"
using namespace std;

int readNumber(int min, int max) {
    int x;
    cin >> x;
    while (cin.fail() || x < min || x > max) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Pomylka. Vvedit chyslo vid " << min << " do " << max << ": ";
        cin >> x;
    }
    return x;
}

Order* askOrder() {
    cout << "Nomer zamovlennya: ";
    int id = readNumber(1, 1000000);
    Order* o = findOrder(id);
    if (o == nullptr) {
        cout << "Zamovlennya ne znaydeno.\n";
    }
    return o;
}

void printMenu() {
    cout << "\n===== TYPOHRAFIYA =====\n";
    cout << " 1. Pryyom maketa (nove zamovlennya)\n";
    cout << " 2. Perevirka maketa\n";
    cout << " 3. Uzhodzhennya i peredoplata\n";
    cout << " 4. Zapustyty druk (nastupne z cherhy)\n";
    cout << " 5. Vyrobnytstvo (kinets druku / pislyadruk)\n";
    cout << " 6. Upakovka\n";
    cout << " 7. Vydacha abo dostavka\n";
    cout << " 8. Skasuvaty zamovlennya\n";
    cout << " 9. Spysok zamovlen\n";
    cout << "10. Poshuk za kliyentom\n";
    cout << "11. Istoriya etapiv\n";
    cout << "12. Sklad papery\n";
    cout << "13. Statystyka\n";
    cout << " 0. Vykhid\n";
}

void newOrder() {
    string client, fileName, format, color;
    cout << "Kliyent (odne slovo): ";
    cin >> client;
    cout << "1-Vizytky 2-Flayery 3-Plakaty 4-Broshury\n";
    cout << "Vyrib: ";
    int type = readNumber(1, 4);
    cout << "Tyrazh: ";
    int quantity = readNumber(1, 1000000);
    cout << "Termin (dniv): ";
    int days = readNumber(1, 365);
    cout << "1-samovyviz 2-dostavka: ";
    int way = readNumber(1, 2);
    cout << "Fayl maketa: ";
    cin >> fileName;
    cout << "Format (PDF, AI, TIFF abo PSD, velykymy literamy): ";
    cin >> format;
    cout << "Kolir (CMYK abo RGB, velykymy literamy): ";
    cin >> color;
    cout << "Rozdilnist dpi: ";
    int dpi = readNumber(1, 4800);

    int id = createOrder(client, type, quantity, days, way == 2, fileName, format, color, dpi);
    Order* o = findOrder(id);
    cout << "Zamovlennya #" << id << " stvoreno, suma " << o->total << " hrn.\n";
}

void checkOrder() {
    Order* o = askOrder();
    if (o == nullptr) return;
    if (o->status == REVISION) {
        string fileName, format, color;
        cout << "Kliyent nadsylaye novyy maket.\n";
        cout << "Fayl maketa: ";
        cin >> fileName;
        cout << "Format: ";
        cin >> format;
        cout << "Kolir: ";
        cin >> color;
        cout << "dpi: ";
        int dpi = readNumber(1, 4800);
        resubmitLayout(*o, fileName, format, color, dpi);
    }
    checkLayout(*o);
}

void agreeOrder() {
    Order* o = askOrder();
    if (o == nullptr) return;
    if (o->status != CHECKED) {
        cout << "Spershu maket maye buty perevirenyy. Status: " << statusName(o->status) << "\n";
        return;
    }
    cout << "Suma " << o->total << " hrn, peredoplata " << o->total / 2 << " hrn\n";
    cout << "Kliyent zhodnyy? 1-tak 2-ni: ";
    int answer = readNumber(1, 2);
    agreeAndPay(*o, answer == 1);
}

void showPaper() {
    cout << "Kreyda 300: " << paperStock["Kreyda 300"] << " ark.\n";
    cout << "Kreyda 130: " << paperStock["Kreyda 130"] << " ark.\n";
    cout << "Ofset 80: " << paperStock["Ofset 80"] << " ark.\n";
    cout << "Popovnyty? 1-tak 2-ni: ";
    int answer = readNumber(1, 2);
    if (answer == 2) return;
    cout << "1-Kreyda 300  2-Kreyda 130  3-Ofset 80\n";
    cout << "Yakyy papir: ";
    int paper = readNumber(1, 3);
    cout << "Skilky arkushiv: ";
    int sheets = readNumber(1, 1000000);
    if (paper == 1) paperStock["Kreyda 300"] += sheets;
    if (paper == 2) paperStock["Kreyda 130"] += sheets;
    if (paper == 3) paperStock["Ofset 80"] += sheets;
    cout << "Sklad popovneno.\n";
}

int main() {
    initStock();
    int choice = -1;
    while (choice != 0) {
        printMenu();
        cout << "Vash vybir: ";
        choice = readNumber(0, 13);
        Order* o = nullptr;
        switch (choice) {
            case 1:
                newOrder();
                break;
            case 2:
                checkOrder();
                break;
            case 3:
                agreeOrder();
                break;
            case 4:
                startPrint();
                break;
            case 5:
                o = askOrder();
                if (o != nullptr) production(*o);
                break;
            case 6:
                o = askOrder();
                if (o != nullptr) packOrder(*o);
                break;
            case 7:
                o = askOrder();
                if (o != nullptr) issueOrder(*o);
                break;
            case 8:
                o = askOrder();
                if (o != nullptr) cancelOrder(*o);
                break;
            case 9:
                cout << "1-za nomerom 2-za terminom 3-za sumoyu 4-za etapom: ";
                showOrders(readNumber(1, 4));
                break;
            case 10: {
                string part;
                cout << "Chastyna imeni kliyenta: ";
                cin >> part;
                searchClient(part);
                break;
            }
            case 11:
                o = askOrder();
                if (o != nullptr) showHistory(*o);
                break;
            case 12:
                showPaper();
                break;
            case 13:
                showStats();
                break;
        }
    }
    cout << "Robotu zaversheno.\n";
    return 0;
}