#include <iostream>
#include "lol.h"

using namespace std;

void createListChampion(ListChampion &L) {
    L.first = nullptr;
}

void createListItem(ListItem &I) {
    I.first = nullptr;
}

adrChampion createElmChampion(string championName, string role, string attackType) {
    adrChampion P = new elmChampion;
    P->info.championName = championName;
    P->info.role = role;
    P->info.attackType = attackType;
    P->nextChampion = nullptr;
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

bool isEmptyChampion(ListChampion L) {
    return L.first == nullptr;
}

bool isEmptyItem(adrChampion P) {
    return P->nextItem == nullptr;
}

bool isFullItem(adrChampion H) {
    return countItem(H) >= 6;
}

void insertLastChampion(ListChampion &L, adrChampion P) {
    if (isEmptyChampion(L)) {
        L.first = P;
    } else {
        adrChampion Q = L.first;
        while (Q->nextChampion != nullptr) {
            Q = Q->nextChampion;
        }
        Q->nextChampion = P;
    }
}

adrChampion findChampion(ListChampion L, string championName) {
    adrChampion P = L.first;
    while (P != nullptr) {
        if (P->info.championName == championName) {
            return P;
        }
        P = P->nextChampion;
    }
    return nullptr;
}

void deleteChampionByName(ListChampion &L, string championName) {
    adrChampion target = findChampion(L, championName);
    if (target == nullptr) {
        cout << "Champion tidak ditemukan." << endl;
    } else {
        if (target == L.first) {
            L.first = target->nextChampion;
        } else {
            adrChampion prec = L.first;
            while (prec->nextChampion != target) {
                prec = prec->nextChampion;
            }
            prec->nextChampion = target->nextChampion;
        }
        adrItem Q = target->nextItem;
        while (Q != nullptr) {
            adrItem temp = Q;
            Q = Q->next;
            delete temp;
        }
        delete target;
        cout << "Champion dan item-nya dihapus." << endl;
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

void insertLastChampionItem(adrChampion H, adrItem P) {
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

adrItem findChampionItem(adrChampion H, string itemName) {
    adrItem Q = H->nextItem;
    while (Q != nullptr) {
        if (Q->info.itemName == itemName) {
            return Q;
        }
        Q = Q->next;
    }
    return nullptr;
}

void unequipItem(adrChampion H, string itemName) {
    adrItem target = findChampionItem(H, itemName);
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

int countItem(adrChampion H) {
    int n = 0;
    adrItem Q = H->nextItem;
    while (Q != nullptr) {
        n++;
        Q = Q->next;
    }
    return n;
}

int countActiveItem(adrChampion H) {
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

int totalPrice(adrChampion H) {
    int total = 0;
    adrItem Q = H->nextItem;
    while (Q != nullptr) {
        total = total + Q->info.price;
        Q = Q->next;
    }
    return total;
}

bool equipItem(ListItem catalog, adrChampion H, string itemName) {
    adrItem src = findCatalogItem(catalog, itemName);
    if (src == nullptr) {
        cout << "Item tidak ada di katalog." << endl;
        return false;
    }
    if (src->info.itemPassive == false && countActiveItem(H) >= 1) {
        cout << "Champion sudah memiliki 1 item active (maks 1 item active)." << endl;
        return false;
    }
    insertLastChampionItem(H, createElmItem(src->info.itemName, src->info.itemType,
                                    src->info.itemPassive, src->info.price));
    return true;
}

void showItemChampion(adrChampion H) {
    cout << "\t\t==== Item " << H->info.championName << " ====" << endl;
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
    } else {
        cout << "Total harga preset: " << totalPrice(H) << "G" << endl;
    }
}

void showChampionByName(ListChampion L, string championName) {
    adrChampion H = findChampion(L, championName);
    if (H == nullptr) {
        cout << "Champion tidak ditemukan." << endl;
    } else {
        cout << "Ditemukan: " << H->info.championName << " | " << H->info.role
             << " | " << H->info.attackType << " | " << countItem(H) << " item" << endl;
        if (isEmptyItem(H)) {
            cout << "(belum ada item)" << endl;
        } else {
            cout<<endl;
            showItemChampion(H);
        }
    }
}

void showAllChampion(ListChampion L) {
    if (isEmptyChampion(L)) {
        cout << "MLL masih kosong." << endl;
        return;
    }
    adrChampion P = L.first;
    while (P != nullptr) {
        cout << "Champion : " << P->info.championName << " | "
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
        if (!isEmptyItem(P)) {
            cout << "   Total harga preset: " << totalPrice(P) << "G" << endl;
        }
        cout << endl;
        P = P->nextChampion;
    }
}

void showMenu() {
    cout << "\n== MLL for Item in League of Legends: Wild Rift ==" << endl;
    cout << "1. Tambah champion" << endl;
    cout << "2. Pasang item ke champion" << endl;
    cout << "3. Lepas item dari champion" << endl;
    cout << "4. Hapus champion" << endl;
    cout << "5. Cari champion" << endl;
    cout << "6. Tampilkan semua champion" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilih: ";
}
