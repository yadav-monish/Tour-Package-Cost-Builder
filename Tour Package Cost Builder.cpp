// P130 - Tour Package Cost Builder 
#include <iostream>
#include <cstring>
using namespace std;

struct Destination { char name[20]; int perDay; };
struct Activity { char name[20]; int cost; };

Destination dests[5] = { {"Jaipur", 2000}, {"Goa", 3500}, {"Manali", 3000},
                         {"Kerala", 3200}, {"Udaipur", 2500} };
Activity acts[4] = { {"City Tour", 800}, {"Camel Safari", 1500},
                     {"Scuba Diving", 4000}, {"Houseboat", 5000} };
const int HOTEL = 3000;   // hotel ka fixed rate per raat

class Package {
public:
    char place[40];
    int days, destCost, hotelCost, n;   // n = activities ki ginti
    char actName[8][20];
    int actCost[8];

    Package() {                          // constructor
        strcpy(place, "None");
        days = destCost = hotelCost = n = 0;
    }

    Package operator+(Package p) {       // operator overloading
        Package c = *this;
        strcat(c.place, " + ");
        strcat(c.place, p.place);
        c.days += p.days;
        c.destCost += p.destCost;
        c.hotelCost += p.hotelCost;
        for (int i = 0; i < p.n; i++) {
            strcpy(c.actName[c.n], p.actName[i]);
            c.actCost[c.n++] = p.actCost[i];
        }
        return c;
    }

    void display() {
        int base = destCost + hotelCost;
        cout << "\n===== " << place << " (" << days << " din) =====\n";
        cout << "Ghoomne ka kharcha : Rs. " << destCost << endl;
        cout << "Hotel (" << hotelCost / HOTEL << " raat x Rs. " << HOTEL
             << ") : Rs. " << hotelCost << endl;
        for (int i = 0; i < n; i++) {
            cout << actName[i] << " : Rs. " << actCost[i] << endl;
            base += actCost[i];
        }
        float margin = base * 0.10, gst = (base + margin) * 0.05;
        cout << "--------------------------------\n";
        cout << "Total          : Rs. " << base << endl;
        cout << "Margin (10%)   : Rs. " << margin << endl;
        cout << "GST (5%)       : Rs. " << gst << endl;
        cout << "Aapko dena hoga: Rs. " << base + margin + gst << endl;
    }
};

// Function overloading
Package buildPackage(int d, int days) {
    Package p;
    strcpy(p.place, dests[d].name);
    p.days = days;
    p.destCost = dests[d].perDay * days;
    p.hotelCost = HOTEL * (days - 1);
    return p;
}

Package buildPackage(int d, int days, int list[], int k) {
    Package p = buildPackage(d, days);
    for (int i = 0; i < k; i++) {
        strcpy(p.actName[i], acts[list[i]].name);
        p.actCost[i] = acts[list[i]].cost;
    }
    p.n = k;
    return p;
}

Package takeInput() {
    int d, days, k, list[4];
    for (int i = 0; i < 5; i++)
        cout << i + 1 << ". " << dests[i].name << " (Rs. " << dests[i].perDay << " per din)\n";
    do { cout << "Kahan jana hai (1-5)? "; cin >> d; } while (d < 1 || d > 5);
    do { cout << "Kitne din ke liye? "; cin >> days; } while (days < 1);

    cout << "\nHotel ka rate fixed hai: Rs. " << HOTEL << " per raat\n";
    for (int i = 0; i < 4; i++)
        cout << i + 1 << ". " << acts[i].name << " (Rs. " << acts[i].cost << ")\n";
    do { cout << "Kitni activities leni hain (0-4)? "; cin >> k; } while (k < 0 || k > 4);
    for (int i = 0; i < k; i++) {
        do { cout << "Activity number: "; cin >> list[i]; } while (list[i] < 1 || list[i] > 4);
        list[i]--;
    }

    if (k == 0) return buildPackage(d - 1, days);
    return buildPackage(d - 1, days, list, k);
}

int main() {
    Package q[2];                        // array of objects
    int count = 1, more;

    q[0] = takeInput();
    cout << "\nCombo ke liye ek aur package jodna hai? (1 = Haan, 0 = Nahi): ";
    cin >> more;
    if (more == 1) {
        q[1] = takeInput();
        count = 2;
    }

    for (int i = 0; i < count; i++)
        q[i].display();

    if (count == 2) {
        Package combo = q[0] + q[1];
        cout << "\n****** COMBO PACKAGE ******";
        combo.display();
    }
    return 0;
}
