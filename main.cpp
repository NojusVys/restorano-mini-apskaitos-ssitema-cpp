#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

const int MAX_ITEMS = 100;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

int getData(menuItemType menuList[]);
void showMenu(menuItemType menuList[], int uzsakymas[][2], int itemCount);

int main() {
    menuItemType menuList[MAX_ITEMS];
    int uzsakymas[MAX_ITEMS][2];
    bool isRunning = true;
    int itemCount = getData(menuList);
    while(isRunning) {
        showMenu(menuList, uzsakymas, itemCount);
    }
    return 0;
}

int getData(menuItemType menuList[]) {
    ifstream fin("menu.txt");
    string input;
    if(!fin.is_open()) {
        cout << "Nepavyko atidaryti duomenu failo.\n";
        return 1;
    }
    getline(fin, input);
    int i = 0;
    while(i < MAX_ITEMS && getline(fin, input)) {
        if(input.empty()) continue;
        stringstream ss(input);
        string price;
        if(getline(ss, menuList[i].menuItem, ',') && getline(ss, price)) {
            menuList[i].menuPrice = stod(price);
            i++;
        }
    }
    fin.close();
    return i;
}

void showMenu(menuItemType menuList[], int uzsakymas[][2], int itemCount) {
    bool more = true;
    bool checkInput = true;
    int x;
    int j = 0;
    while(more) {
        cout << "Prasome pasirinkti patiekala:\n";
        for(size_t i = 0; i < itemCount; i++) {
            cout << i + 1 << ". " << left << setw(30) << menuList[i].menuItem << right << setw(6) << menuList[i].menuPrice << "\u20AC\n";
        }
        cin >> uzsakymas[j][0];
        cout << "Kiek porciju sio patiekalo noresite?\n";
        cin >> uzsakymas[j][1];
        j++;
        while(checkInput){
            cout << "Ar norite testi uzsakyma?\n";
            cout << "1. Taip.\n";
            cout << "2. Ne\n";
            cin >> x;
            switch (x) {
                case 1: {
                    checkInput = false;
                    break;
                }
                case 2: {
                    checkInput = false;
                    more = false;
                    break;
                }
                default:
                    cout << "Pasirinkimas negalimas, bandykite dar karta.\n";
            }
        }
    }
}
