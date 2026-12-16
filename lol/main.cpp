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

    insertLastItem(garen, createElmItem("PlatedSteelCaps","Defense",true,  1200));
    insertLastItem(garen, createElmItem("Stridebreaker","Attack",false, 3300));
    insertLastItem(garen, createElmItem("DeadMan'sPlate","Defense",true, 2800));
    insertLastItem(jhin,  createElmItem("TheCollector","Attack Crit",true,  3000));
    insertLastItem(jhin,  createElmItem("BootOfDynamism","Move Speed",true,  1200));

    int pilih;
    string namaHero, role, tipeSerangan, namaItem;
    adrHero H;

    do {
        cout << "\n== MLL for Item in League Of Legend: Wild Rift ==" << endl;
        cout << "1. Tambah hero" << endl;
        cout << "2. Pasang item ke hero" << endl;
        cout << "3. Lepas item dari hero" << endl;
        cout << "4. Hapus hero" << endl;
        cout << "5. Cari hero" << endl;
        cout << "6. Tampilkan semua hero" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih: ";
        cin >> pilih;
        cout << endl;

        if (pilih == 1) {
            cout << "Nama hero : ";
            cin >> namaHero;
            if (findHero(L, namaHero) != nullptr) {
                cout << "Hero sudah ada di list." << endl;
            } else {
                cout << "Role      : ";
                cin >> role;
                cout << "Mele/Range: ";
                cin >> tipeSerangan;

                adrHero baru = createElmHero(namaHero, role, tipeSerangan);
                baru->listItem = I.first;
                insertLastHero(L, baru);
                cout << "Hero ditambahkan." << endl;
            }

        } else if (pilih == 2) {
            cout << "Nama hero : ";
            cin >> namaHero;
            H = findHero(L, namaHero);
            if (H == nullptr) {
                cout << "Hero tidak ditemukan." << endl;
            } else if (isFullItem(H)) {
                cout << "Slot item penuh (maks 6)." << endl;
            } else {
                showCatalog(I);
                cout << "Nama item yang dipasang: ";
                cin >> namaItem;
                if (pasangItem(I, H, namaItem)) {
                    cout << "Item berhasil dipasang." << endl;
                    cout << "Jumlah item " << H->info.heroName << " sekarang: "
                         << countItem(H) << endl;
                }
            }

        } else if (pilih == 3) {
            cout << "Nama hero : ";
            cin >> namaHero;
            H = findHero(L, namaHero);
            if (H == nullptr) {
                cout << "Hero tidak ditemukan." << endl;
            } else if (isEmptyItem(H)) {
                cout << "Hero belum punya item." << endl;
            } else {
                showItemHero(H);
                cout << "Nama item yang dilepas: ";
                cin >> namaItem;
                deleteItemByName(H, namaItem);
            }

        } else if (pilih == 4) {
            cout << "Nama hero : ";
            cin >> namaHero;
            deleteHeroByName(L, namaHero);

        } else if (pilih == 5) {
            cout << "Nama hero : ";
            cin >> namaHero;
            adrHero H = findHero(L, namaHero);
            if (H == nullptr) {
                cout << "Hero tidak ditemukan." << endl;
            } else {
                cout << "Ditemukan: " << H->info.heroName << " | " << H->info.role << " | " << H->info.attackType << " | "<< countItem(H) << " item" << endl;
                if (isEmptyItem(H)) {
                    cout << "(belum ada item)" << endl;
                } else {
                    showItemHero(H);
                }
            }

        } else if (pilih == 6) {
            showAll(L);

        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }

    } while (pilih != 0);
    cout << "Selamat tinggal!";

    return 0;
}
