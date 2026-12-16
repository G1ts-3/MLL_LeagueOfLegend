#ifndef LOL_H_INCLUDED
#define LOL_H_INCLUDED

#include <iostream>
using namespace std;

struct Hero {
    string heroName;
    string role;
    string attackType;
};

struct Item {
    string itemName;
    string itemType;
    bool itemPassive;
    int price;
};

struct elmHero;
struct elmItem;

typedef elmHero *adrHero;
typedef elmItem *adrItem;

struct elmItem {
    Item info;
    adrItem next;
};

struct elmHero {
    Hero info;
    adrHero nextHero;
    adrItem nextItem;
    adrItem listItem;
};

struct ListHero {
    adrHero first;
};

struct ListItem {
    adrItem first;
};

void createListHero(ListHero &L);
void createListItem(ListItem &I);
adrHero createElmHero(string heroName, string role, string attackType);
adrItem createElmItem(string itemName, string itemType, bool passive, int price);

bool isEmptyHero(ListHero L);
bool isEmptyItem(adrHero P);
bool isFullItem(adrHero H);

void insertLastHero(ListHero &L, adrHero P);
void deleteHeroByName(ListHero &L, string heroName);
adrHero findHero(ListHero L, string heroName);

void insertLastCatalogItem(ListItem &catalog, adrItem P);
adrItem findCatalogItem(ListItem catalog, string itemName);
void showCatalog(ListItem catalog);
bool equipItem(ListItem catalog, adrHero H, string itemName);

void insertLastHeroItem(adrHero H, adrItem P);
void unequipItem(adrHero H, string itemName);
adrItem findHeroItem(adrHero H, string itemName);
int countItem(adrHero H);
int countActiveItem(adrHero H);
void showItemHero(adrHero H);

void showHeroByName(ListHero L, string heroName);
void showAllHero(ListHero L);
void showMenu();

#endif