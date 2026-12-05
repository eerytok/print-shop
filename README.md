# Typohrafiya: oformlennya ta vykonannya zavdan (variant 14)

Konsolna prohrama na C++ (OOP).
Etapy: pryyom maketa → perevirka → uzhodzhennya i peredoplata → cherha druku →
druk → pislyadruk → upakovka → vydacha/dostavka. Skasuvaty mozhna tilky do pochatku druku.

## Zapusk
    g++ -std=c++17 -o print_shop src/main.cpp
    ./print_shop 

## Fayly
- `Product.h` — bazovyy klas Product i yoho nashchadky (nasliduvannya, polimorfizm)
- `Order.h` — etapy protsesu, pravyla perekhodiv, klas Order
- `Shop.h` — funktsiyi protsesu (pryymannya, perevirka, druk, vydacha...)
- `main.cpp` — konsolne menyu

## Struktury danykh i alhorytmy
- vector — spysok zamovlen; queue — cherha druku ta operatsiyi pislyadruku
- stack — istoriya etapiv zamovlennya; map — sklad paperu
- sort — sortuvannya spysku; poshuk za nomerom i za chastynoyu imeni
