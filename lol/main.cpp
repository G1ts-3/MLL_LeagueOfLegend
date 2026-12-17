#include <iostream>
#include "lol.h"
using namespace std;

int main() {
    ListChampion L;
    ListItem I;
    createListChampion(L);
    createListItem(I);

    insertLastCatalogItem(I, createElmItem("PlatedSteelCaps","Defense",true,  1200));
    insertLastCatalogItem(I, createElmItem("BlackCleaver","Attack",true, 3000));
    insertLastCatalogItem(I, createElmItem("Stridebreaker","Attack",false, 3300));
    insertLastCatalogItem(I, createElmItem("DeadMan'sPlate","Defense",true, 2800));
    insertLastCatalogItem(I, createElmItem("TheCollector","Attack Crit",true,  3000));
    insertLastCatalogItem(I, createElmItem("BootOfDynamism","Move Speed",true,  1200));
    insertLastCatalogItem(I, createElmItem("CuicksilverSash","Defense",false, 1300));

    adrChampion garen  = createElmChampion("Garen","Tank/Fighter","Mele");
    adrChampion aatrox = createElmChampion("Aatrox","Fighter","Mele");
    adrChampion jhin   = createElmChampion("Jhin","Marksman","Range");

    garen->listItem  = I.first;
    aatrox->listItem = I.first;
    jhin->listItem   = I.first;

    insertLastChampion(L, garen);
    insertLastChampion(L, aatrox);
    insertLastChampion(L, jhin);

    insertLastChampionItem(garen, createElmItem("PlatedSteelCaps","Defense",true,  1200));
    insertLastChampionItem(garen, createElmItem("Stridebreaker","Attack",false, 3300));
    insertLastChampionItem(garen, createElmItem("DeadMan'sPlate","Defense",true, 2800));
    insertLastChampionItem(jhin,  createElmItem("TheCollector","Attack Crit",true,  3000));
    insertLastChampionItem(jhin,  createElmItem("BootOfDynamism","Move Speed",true,  1200));

    int choice;
    string championName, role, attackType, itemName;
    adrChampion H;

    do {
        showMenu();
        cin >> choice;
        cout << endl;

        if (choice == 1) {
            cout << "Nama champion : ";
            cin >> championName;
            if (findChampion(L, championName) != nullptr) {
                cout << "Champion sudah ada di list." << endl;
            } else {
                cout << "Role      : ";
                cin >> role;
                cout << "Mele/Range: ";
                cin >> attackType;

                adrChampion newChampion = createElmChampion(championName, role, attackType);
                newChampion->listItem = I.first;
                insertLastChampion(L, newChampion);
                cout << "Champion ditambahkan." << endl;
            }

        } else if (choice == 2) {
            cout << "Nama champion : ";
            cin >> championName;
            H = findChampion(L, championName);
            if (H == nullptr) {
                cout << "Champion tidak ditemukan." << endl;
            } else if (isFullItem(H)) {
                cout << "Slot item penuh (maks 6)." << endl;
            } else {
                showCatalog(I);
                cout << "Nama item yang dipasang: ";
                cin >> itemName;
                if (equipItem(I, H, itemName)) {
                    cout << "Item berhasil dipasang." << endl;
                    cout << "Jumlah item " << H->info.championName << " sekarang: "
                         << countItem(H) << endl;
                }
            }

        } else if (choice == 3) {
            cout << "Nama champion : ";
            cin >> championName;
            H = findChampion(L, championName);
            if (H == nullptr) {
                cout << "Champion tidak ditemukan." << endl;
            } else if (isEmptyItem(H)) {
                cout << "Champion belum punya item." << endl;
            } else {
                showItemChampion(H);
                cout << "Nama item yang dilepas: ";
                cin >> itemName;
                unequipItem(H, itemName);
            }

        } else if (choice == 4) {
            cout << "Nama champion : ";
            cin >> championName;
            deleteChampionByName(L, championName);

        } else if (choice == 5) {
            cout << "Nama champion : ";
            cin >> championName;
            showChampionByName(L, championName);

        } else if (choice == 6) {
            showAllChampion(L);

        } else if (choice != 0) {
            cout << "Menu tidak valid." << endl;
        }

    } while (choice != 0);
    cout << "Selamat tinggal!";

    return 0;
}
