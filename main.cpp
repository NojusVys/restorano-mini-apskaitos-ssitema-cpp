#include <cstddef>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

const int MAX_ITEMS = 100;
const double PVM = 0.21;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

int getData(menuItemType menuList[]);
void showMenu(menuItemType menuList[], int uzsakymas[][2], int itemCount);
int printCheck(menuItemType menuList[], int uzsakymas[][2], int numOfOrders);
size_t utf8Length(const string& str);

int main() {
    menuItemType menuList[MAX_ITEMS];
    int uzsakymas[MAX_ITEMS][2];
    int itemCount = getData(menuList);
    showMenu(menuList, uzsakymas, itemCount);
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
    int x;
    int pasirinkimas;
    int j = 0;
    while(more) {
        cout << "Restorano \u201EPingvinas\u201C meniu\n";
        for(size_t i = 0; i < itemCount; i++) {
            size_t extraBytes = menuList[i].menuItem.length() - utf8Length(menuList[i].menuItem);
            cout  << left << setw(4) << (to_string(i + 1) + ".") << left << setw(50 + extraBytes) << menuList[i].menuItem << right << setw(6) << fixed << setprecision(2) << menuList[i].menuPrice << "\u20AC\n";
        }
        cout  << left << setw(4) << "0." << "Baigti programa.\n";
        cout << "Prasome pasirinkti: ";
        cin >> pasirinkimas;
        if(pasirinkimas == 0) {
            cout << "Programa baigiama.\n";
            break;
        } else if(pasirinkimas < 0 || pasirinkimas > itemCount) {
            cout << "Tokio patiekalo nera, bandykite dar karta. (Galimi patiekalai: 1 - " << itemCount << ")\n";
            continue;
        }
        uzsakymas[j][0] = pasirinkimas - 1;
        cout << "Kiek porciju sio patiekalo noresite? ";
        cin >> pasirinkimas;
        while(pasirinkimas <= 0) {
            cout << "Porciju kiekis negalimas, iveskite teigiama sveikaji skaiciu (1+): ";
            cin >> pasirinkimas;
        }
        uzsakymas[j][1] = pasirinkimas;
        j++;
        bool checkInput = true;
        while(checkInput){
            cout << "Ar norite testi uzsakyma?\n";
            cout << "1. Taip.\n";
            cout << "2. Ne\n";
            cout << "Pasirinkti: ";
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
    if(j > 0) {
        printCheck(menuList, uzsakymas, j);
    }
}

int printCheck(menuItemType menuList[], int uzsakymas[][2], int numOfOrders) {
    ofstream fout("receipt.txt");
    double total = 0;
    if(!fout.is_open()) {
        cout << "Nepavyko atidaryti isvesties failo.\n";
        return 1;
    }
    cout << "Restoranas \u201EPingvinas\u201C\n";
    cout << string(61, '-') << "\n";
    fout << "Restoranas \u201EPingvinas\u201C\n";
    fout << string(61, '-') << "\n";
    for(size_t i = 0; i < numOfOrders; i++) {
        total += menuList[uzsakymas[i][0]].menuPrice * uzsakymas[i][1];
        size_t extraBytes = menuList[uzsakymas[i][0]].menuItem.length() - utf8Length(menuList[uzsakymas[i][0]].menuItem);
        cout  << left << setw(4) << uzsakymas[i][1] << left << setw(50 + extraBytes) << menuList[uzsakymas[i][0]].menuItem << right << setw(6) << fixed << setprecision(2) << menuList[uzsakymas[i][0]].menuPrice * uzsakymas[i][1] << "\u20AC\n";
        fout  << left << setw(4) << uzsakymas[i][1] << left << setw(50 + extraBytes) << menuList[uzsakymas[i][0]].menuItem << right << setw(6) << fixed << setprecision(2) << menuList[uzsakymas[i][0]].menuPrice * uzsakymas[i][1] << "\u20AC\n";
    }
    cout << string(61, '-') << "\n";
    cout << fixed << setprecision(2) << left << setw(54) <<  "Tarpine suma" << right << setw(6) << total <<"\u20AC\n";
    cout << fixed << setprecision(2) << left << setw(54) <<  "Mokesciai (21%)" << right << setw(6) << total * PVM <<"\u20AC\n";
    cout << fixed << setprecision(2) << left << setw(54) <<  "Galutine suma" << right << setw(6) << total + total * PVM <<"\u20AC\n";
    fout << string(61, '-') << "\n";
    fout << fixed << setprecision(2) << left << setw(54) <<  "Tarpine suma" << right << setw(6) << total <<"\u20AC\n";
    fout << fixed << setprecision(2) << left << setw(54) <<  "Mokesciai (21%)" << right << setw(6) << total * PVM <<"\u20AC\n";
    fout << fixed << setprecision(2) << left << setw(54) <<  "Galutine suma" << right << setw(6) << total + total * PVM <<"\u20AC\n";
    fout.close();
    cout << "Cekis issaugotas.\n";
    return 0;
}

size_t utf8Length(const string& str) {
    size_t length = 0;
    for(unsigned char c : str) {
        if((c & 0xC0) != 0x80) {
            length++;
        }
    }
    return length;
}
