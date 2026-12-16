#include <iostream>
#include "lol.h"
using namespace std;

int main() {
    ListHero L;
    ListItem I;
    createListHero(L);
    createListItem(I);

    insertLastCatalogItem(I, createElmItem("PlatedSteelCaps","Defense",true,  1200));
    insertLastCatalogItem(I, createElmItem("BlackCleaver","Attack",true, 3000));
    insertLastCatalogItem(I, createElmItem("Stridebreaker","Attack",false, 3300));
    insertLastCatalogItem(I, createElmItem("DeadMan'sPlate","Defense",true, 2800));
    insertLastCatalogItem(I, createElmItem("TheCollector","Attack Crit",true,  3000));
    insertLastCatalogItem(I, createElmItem("BootOfDynamism","Move Speed",true,  1200));
    insertLastCatalogItem(I, createElmItem("CuicksilverSash","Defense",false, 1300));

    adrHero garen  = createElmHero("Garen","Tank/Fighter","Mele");
    adrHero aatrox = createElmHero("Aatrox","Fighter","Mele");
    adrHero jhin   = createElmHero("Jhin","Marksman","Range");

    garen->listItem  = I.first;
    aatrox->listItem = I.first;
    jhin->listItem   = I.first;

    insertLastHero(L, garen);
    insertLastHero(L, aatrox);
    insertLastHero(L, jhin);

    insertLastHeroItem(garen, createElmItem("PlatedSteelCaps","Defense",true,  1200));
    insertLastHeroItem(garen, createElmItem("Stridebreaker","Attack",false, 3300));
    insertLastHeroItem(garen, createElmItem("DeadMan'sPlate","Defense",true, 2800));
    insertLastHeroItem(jhin,  createElmItem("TheCollector","Attack Crit",true,  3000));
    insertLastHeroItem(jhin,  createElmItem("BootOfDynamism","Move Speed",true,  1200));

    int choice;
    string heroName, role, attackType, itemName;
    adrHero H;

    do {
        showMenu();
        cin >> choice;
        cout << endl;

        if (choice == 1) {
            cout << "Nama hero : ";
            cin >> heroName;
            if (findHero(L, heroName) != nullptr) {
                cout << "Hero sudah ada di list." << endl;
            } else {
                cout << "Role      : ";
                cin >> role;
                cout << "Mele/Range: ";
                cin >> attackType;

                adrHero newHero = createElmHero(heroName, role, attackType);
                newHero->listItem = I.first;
                insertLastHero(L, newHero);
                cout << "Hero ditambahkan." << endl;
            }

        } else if (choice == 2) {
            cout << "Nama hero : ";
            cin >> heroName;
            H = findHero(L, heroName);
            if (H == nullptr) {
                cout << "Hero tidak ditemukan." << endl;
            } else if (isFullItem(H)) {
                cout << "Slot item penuh (maks 6)." << endl;
            } else {
                showCatalog(I);
                cout << "Nama item yang dipasang: ";
                cin >> itemName;
                if (equipItem(I, H, itemName)) {
                    cout << "Item berhasil dipasang." << endl;
                    cout << "Jumlah item " << H->info.heroName << " sekarang: "
                         << countItem(H) << endl;
                }
            }

        } else if (choice == 3) {
            cout << "Nama hero : ";
            cin >> heroName;
            H = findHero(L, heroName);
            if (H == nullptr) {
                cout << "Hero tidak ditemukan." << endl;
            } else if (isEmptyItem(H)) {
                cout << "Hero belum punya item." << endl;
            } else {
                showItemHero(H);
                cout << "Nama item yang dilepas: ";
                cin >> itemName;
                unequipItem(H, itemName);
            }

        } else if (choice == 4) {
            cout << "Nama hero : ";
            cin >> heroName;
            deleteHeroByName(L, heroName);

        } else if (choice == 5) {
            cout << "Nama hero : ";
            cin >> heroName;
            showHeroByName(L, heroName);

        } else if (choice == 6) {
            showAllHero(L);

        } else if (choice != 0) {
            cout << "Menu tidak valid." << endl;
        }

    } while (choice != 0);
    cout << "Selamat tinggal!";

    return 0;
}