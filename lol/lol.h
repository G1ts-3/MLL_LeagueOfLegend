#ifndef LOL_H_INCLUDED
#define LOL_H_INCLUDED

#include <iostream>
using namespace std;

struct Champion {
    string championName;
    string role;
    string attackType;
};

struct Item {
    string itemName;
    string itemType;
    bool itemPassive;
    int price;
};

struct elmChampion;
struct elmItem;

typedef elmChampion *adrChampion;
typedef elmItem *adrItem;

struct elmItem {
    Item info;
    adrItem next;
};

struct elmChampion {
    Champion info;
    adrChampion nextChampion;
    adrItem nextItem;
    adrItem listItem;
};

struct ListChampion {
    adrChampion first;
};

struct ListItem {
    adrItem first;
};

void createListChampion(ListChampion &L);
void createListItem(ListItem &I);
adrChampion createElmChampion(string championName, string role, string attackType);
adrItem createElmItem(string itemName, string itemType, bool passive, int price);

bool isEmptyChampion(ListChampion L);
bool isEmptyItem(adrChampion P);
bool isFullItem(adrChampion H);

void insertLastChampion(ListChampion &L, adrChampion P);
void deleteChampionByName(ListChampion &L, string championName);
adrChampion findChampion(ListChampion L, string championName);

void insertLastCatalogItem(ListItem &catalog, adrItem P);
adrItem findCatalogItem(ListItem catalog, string itemName);
void showCatalog(ListItem catalog);
bool equipItem(ListItem catalog, adrChampion H, string itemName);

void insertLastChampionItem(adrChampion H, adrItem P);
void unequipItem(adrChampion H, string itemName);
adrItem findChampionItem(adrChampion H, string itemName);
int countItem(adrChampion H);
int countActiveItem(adrChampion H);
int totalPrice(adrChampion H);
void showItemChampion(adrChampion H);

void showChampionByName(ListChampion L, string championName);
void showAllChampion(ListChampion L);
void showMenu();

#endif
