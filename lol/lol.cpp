#include <iostream>
#include "lol.h"

using namespace std;

void createListHero(ListHero &L) {
    L.first = nullptr;
}

void createListItem(ListItem &I) {
    I.first = nullptr;
}

adrHero createElmHero(string heroName, string role, string attackType) {
    adrHero P = new elmHero;
    P->info.heroName = heroName;
    P->info.role = role;
    P->info.attackType = attackType;
    P->nextHero = nullptr;
    P->nextItem = nullptr;
    P->listItem = nullptr;
    return P;
}

adrItem createElmItem(string itemName, string itemType, bool passive, int price) {
    adrItem P = new elmItem;
    P->info.itemName = itemName;
    P->info.itemType = itemType;
    P->info.itemPassive = passive;
    P->info.price = price;
    P->next = nullptr;
    return P;
}

bool isEmptyHero(ListHero L) {
    return L.first == nullptr;
}

bool isEmptyItem(adrHero P) {
    return P->nextItem == nullptr;
}

bool isFullItem(adrHero H) {
    return countItem(H) >= 6;
}

void insertLastHero(ListHero &L, adrHero P) {
    if (isEmptyHero(L)) {
        L.first = P;
    } else {
        adrHero Q = L.first;
        while (Q->nextHero != nullptr) {
            Q = Q->nextHero;
        }
        Q->nextHero = P;
    }
}

adrHero findHero(ListHero L, string heroName) {
    adrHero P = L.first;
    while (P != nullptr) {
        if (P->info.heroName == heroName) {
            return P;
        }
        P = P->nextHero;
    }
    return nullptr;
}

void deleteHeroByName(ListHero &L, string heroName) {
    adrHero target = findHero(L, heroName);
    if (target == nullptr) {
        cout << "Hero tidak ditemukan." << endl;
    } else {
        if (target == L.first) {
            L.first = target->nextHero;
        } else {
            adrHero prec = L.first;
            while (prec->nextHero != target) {
                prec = prec->nextHero;
            }
            prec->nextHero = target->nextHero;
        }
        adrItem Q = target->nextItem;
        while (Q != nullptr) {
            adrItem temp = Q;
            Q = Q->next;
            delete temp;
        }
        delete target;
        cout << "Hero dan item-nya dihapus." << endl;
    }
}

void insertLastCatalogItem(ListItem &catalog, adrItem P) {
    if (catalog.first == nullptr) {
        catalog.first = P;
    } else {
        adrItem Q = catalog.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrItem findCatalogItem(ListItem catalog, string itemName) {
    adrItem Q = catalog.first;
    while (Q != nullptr) {
        if (Q->info.itemName == itemName) {
            return Q;
        }
        Q = Q->next;
    }
    return nullptr;
}

void showCatalog(ListItem catalog) {
    cout << "\t\t==== LIST ITEM ====" << endl;
    cout << "Nama Item\tHarga\tPassive\tTipe" << endl;
    adrItem Q = catalog.first;
    while (Q != nullptr) {
        cout << Q->info.itemName << "\t" << Q->info.price << "G\t";
        if (Q->info.itemPassive) {
            cout << "true\t";
        } else {
            cout << "false\t";
        }
        cout << Q->info.itemType << endl;
        Q = Q->next;
    }
}

void insertLastHeroItem(adrHero H, adrItem P) {
    if (isFullItem(H)) {
        cout << "Slot item penuh (maks 6)." << endl;
        delete P;
    } else {
        if (isEmptyItem(H)) {
            H->nextItem = P;
        } else {
            adrItem Q = H->nextItem;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = P;
        }
    }
}

adrItem findHeroItem(adrHero H, string itemName) {
    adrItem Q = H->nextItem;
    while (Q != nullptr) {
        if (Q->info.itemName == itemName) {
            return Q;
        }
        Q = Q->next;
    }
    return nullptr;
}

void unequipItem(adrHero H, string itemName) {
    adrItem target = findHeroItem(H, itemName);
    if (target == nullptr) {
        cout << "Item tidak ditemukan." << endl;
    } else {
        if (target == H->nextItem) {
            H->nextItem = target->next;
        } else {
            adrItem prec = H->nextItem;
            while (prec->next != target) {
                prec = prec->next;
            }
            prec->next = target->next;
        }
        delete target;
        cout << "Item dilepas." << endl;
    }
}

int countItem(adrHero H) {
    int n = 0;
    adrItem Q = H->nextItem;
    while (Q != nullptr) {
        n++;
        Q = Q->next;
    }
    return n;
}

int countActiveItem(adrHero H) {
    int n = 0;
    adrItem Q = H->nextItem;
    while (Q != nullptr) {
        if (Q->info.itemPassive == false) {
            n++;
        }
        Q = Q->next;
    }
    return n;
}

bool equipItem(ListItem catalog, adrHero H, string itemName) {
    adrItem src = findCatalogItem(catalog, itemName);
    if (src == nullptr) {
        cout << "Item tidak ada di katalog." << endl;
        return false;
    }
    if (src->info.itemPassive == false && countActiveItem(H) >= 1) {
        cout << "Hero sudah memiliki 1 item active (maks 1 item active)." << endl;
        return false;
    }
    insertLastHeroItem(H, createElmItem(src->info.itemName, src->info.itemType,
                                    src->info.itemPassive, src->info.price));
    return true;
}

void showItemHero(adrHero H) {
    cout << "\t\t==== Item " << H->info.heroName << " ====" << endl;
    cout << "Nama Item\tHarga\tPassive\tTipe" << endl;
    adrItem Q = H->nextItem;
    while (Q != nullptr) {
        cout << Q->info.itemName << "\t" << Q->info.price << "G\t";
        if (Q->info.itemPassive) {
            cout << "true\t";
        } else {
            cout << "false\t";
        }
        cout << Q->info.itemType << endl;
        Q = Q->next;
    }
    if (isEmptyItem(H)) {
        cout << "(belum ada item)" << endl;
    }
}

void showHeroByName(ListHero L, string heroName) {
    adrHero H = findHero(L, heroName);
    if (H == nullptr) {
        cout << "Hero tidak ditemukan." << endl;
    } else {
        cout << "Ditemukan: " << H->info.heroName << " | " << H->info.role
             << " | " << H->info.attackType << " | " << countItem(H) << " item" << endl;
        if (isEmptyItem(H)) {
            cout << "(belum ada item)" << endl;
        } else {
            cout<<endl;
            showItemHero(H);
        }
    }
}

void showAllHero(ListHero L) {
    if (isEmptyHero(L)) {
        cout << "MLL masih kosong." << endl;
        return;
    }
    adrHero P = L.first;
    while (P != nullptr) {
        cout << "Hero : " << P->info.heroName << " | "
             << P->info.role << " | " << P->info.attackType << endl;

        if (isEmptyItem(P)) {
            cout << "   (belum ada item)" << endl;
        }
        adrItem Q = P->nextItem;
        while (Q != nullptr) {
            cout << "   - " << Q->info.itemName << " | "
                 << Q->info.itemType << " | " << Q->info.price << "G | passive: "
                 << (Q->info.itemPassive ? "true" : "false") << endl;
            Q = Q->next;
        }
        cout << endl;
        P = P->nextHero;
    }
}

void showMenu() {
    cout << "\n== MLL for Item in League of Legends: Wild Rift ==" << endl;
    cout << "1. Tambah hero" << endl;
    cout << "2. Pasang item ke hero" << endl;
    cout << "3. Lepas item dari hero" << endl;
    cout << "4. Hapus hero" << endl;
    cout << "5. Cari hero" << endl;
    cout << "6. Tampilkan semua hero" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilih: ";
}
