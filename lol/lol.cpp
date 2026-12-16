#include <iostream>
#include "lol.h"

using namespace std;

void createListHero(ListHero &L) {
    L.first = nullptr;
}

void createListItem(ListItem &I) {
    I.first = nullptr;
}

adrHero createElmHero(string name, string role, string type) {
    adrHero P = new elmHero;
    P->info.heroName = name;
    P->info.role = role;
    P->info.attackType = type;
    P->nextHero = nullptr;
    P->nextItem = nullptr;
    P->listItem = nullptr;
    return P;
}

adrItem createElmItem(string name, string itemType, bool passive, int harga) {
    adrItem P = new elmItem;
    P->info.itemName = name;
    P->info.itemType = itemType;
    P->info.itemPassive = passive;
    P->info.harga = harga;
    P->next = nullptr;
    return P;
}

bool isEmpty(ListHero L) {
    return L.first == nullptr;
}

bool isEmptyItem(adrHero p) {
    return p->nextItem == nullptr;
}

bool isFullItem(adrHero H) {
    return countItem(H) >= 6;
}

void insertLastHero(ListHero &L, adrHero P) {
    if (isEmpty(L)) {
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
        adrItem I = target->nextItem;
        while (I != nullptr) {
            adrItem hapus = I;
            I = I->next;
            delete hapus;
        }
        delete target;
        cout << "Hero dan item-nya dihapus." << endl;
    }
}

void insertLastCatalogItem(ListItem &katalog, adrItem p) {
    if (katalog.first == nullptr) {
        katalog.first = p;
    } else {
        adrItem q = katalog.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

adrItem findCatalogItem(ListItem katalog, string itemName) {
    adrItem q = katalog.first;
    while (q != nullptr) {
        if (q->info.itemName == itemName) {
            return q;
        }
        q = q->next;
    }
    return nullptr;
}

void showCatalog(ListItem katalog) {
    cout << "\t\t==== LIST ITEM ====" << endl;
    cout << "Nama Item\tHarga\tPassive\tTipe" << endl;
    adrItem q = katalog.first;
    while (q != nullptr) {
        cout << q->info.itemName << "\t" << q->info.harga << "G\t";
        if (q->info.itemPassive) {
            cout << "true\t";
        } else {
            cout << "false\t";
        }
        cout << q->info.itemType << endl;
        q = q->next;
    }
}

void insertLastItem(adrHero H, adrItem P) {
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

adrItem findItem(adrHero H, string itemName) {
    adrItem Q = H->nextItem;
    while (Q != nullptr) {
        if (Q->info.itemName == itemName) {
            return Q;
        }
        Q = Q->next;
    }
    return nullptr;
}

void deleteItemByName(adrHero H, string itemName) {
    adrItem target = findItem(H, itemName);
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

bool pasangItem(ListItem katalog, adrHero H, string itemName) {
    adrItem src = findCatalogItem(katalog, itemName);
    if (src == nullptr) {
        cout << "Item tidak ada di katalog." << endl;
        return false;
    }
    if (src->info.itemPassive == false && countActiveItem(H) >= 1) {
        cout << "Hero sudah memiliki 1 item active (maks 1 item active)." << endl;
        return false;
    }
    insertLastItem(H, createElmItem(src->info.itemName, src->info.itemType,
                                    src->info.itemPassive, src->info.harga));
    return true;
}

void showItemHero(adrHero H) {
    cout << "\t\t==== ITEM " << H->info.heroName << " ====" << endl;
    cout << "Nama Item\tHarga\tPassive\tTipe" << endl;
    adrItem q = H->nextItem;
    while (q != nullptr) {
        cout << q->info.itemName << "\t" << q->info.harga << "G\t";
        if (q->info.itemPassive) {
            cout << "true\t";
        } else {
            cout << "false\t";
        }
        cout << q->info.itemType << endl;
        q = q->next;
    }
    if (isEmptyItem(H)) {
        cout << "(belum ada item)" << endl;
    }
}


void showAll(ListHero L) {
    if (isEmpty(L)) {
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
                 << Q->info.itemType << " | " << Q->info.harga << "G | passive: "
                 << (Q->info.itemPassive ? "true" : "false") << endl;
            Q = Q->next;
        }
        cout << endl;
        P = P->nextHero;
    }
}
