// P130 - Tour Package Cost Builder (simple version)
// Concepts: Function Overloading, Operator Overloading,
//           Classes & Objects, Constructors, Structures, Array of Objects
#include <iostream>
#include <cstring>
using namespace std;

// ---------- Structures ----------
struct Hotel {
    char name[20];
    int perNight;
};

struct Activity {
    char name[30];
    int cost;
};

// ---------- Cost tables (array of structures) ----------
Hotel hotels[3] = { {"Budget", 1500}, {"Standard", 3000}, {"Luxury", 8000} };
Activity acts[4] = { {"City Tour", 800}, {"Camel Safari", 1500},
                     {"Scuba Diving", 4000}, {"Houseboat", 5000} };

const int DAILY_COST = 2000;   // food + transport per day
const float MARGIN = 0.10;     // agency margin 10%
const float TAX = 0.05;        // GST 5%

// ---------- Package class ----------
class Package {
public:
    char destination[50];
    int days;
    int cost;                  // cost before margin and tax

    // Constructor
    Package() {
        strcpy(destination, "None");
        days = 0;
        cost = 0;
    }

    // Operator overloading: combine two packages
    Package operator+(Package p) {
        Package combo;
        strcpy(combo.destination, destination);
        strcat(combo.destination, " + ");
        strcat(combo.destination, p.destination);
        combo.days = days + p.days;
        combo.cost = cost + p.cost;
        return combo;
    }

    void display() {
        float margin = cost * MARGIN;
        float tax = (cost + margin) * TAX;
        float total = cost + margin + tax;

        cout << "\n----- Package Summary -----\n";
        cout << "Destination : " << destination << endl;
        cout << "Days        : " << days << endl;
        cout << "Base cost   : Rs. " << cost << endl;
        cout << "Margin 10%  : Rs. " << margin << endl;
        cout << "GST 5%      : Rs. " << tax << endl;
        cout << "TOTAL       : Rs. " << total << endl;
    }
};

// ---------- Function overloading: buildPackage ----------

// 1) destination + days
Package buildPackage(const char dest[], int days) {
    Package p;
    strcpy(p.destination, dest);
    p.days = days;
    p.cost = days * DAILY_COST;
    return p;
}

// 2) destination + days + hotel (0=Budget, 1=Standard, 2=Luxury)
Package buildPackage(const char dest[], int days, int hotel) {
    Package p = buildPackage(dest, days);
    p.cost = p.cost + hotels[hotel].perNight * (days - 1);
    return p;
}

// 3) destination + days + hotel + activities
Package buildPackage(const char dest[], int days, int hotel, int list[], int n) {
    Package p = buildPackage(dest, days, hotel);
    for (int i = 0; i < n; i++)
        p.cost = p.cost + acts[list[i]].cost;
    return p;
}

// ---------- main ----------
int main() {
    Package quotes[3];   // array of objects

    quotes[0] = buildPackage("Jaipur", 3);
    quotes[1] = buildPackage("Goa", 4, 1);

    int chosen[2] = { 0, 3 };   // City Tour, Houseboat
    quotes[2] = buildPackage("Kerala", 5, 2, chosen, 2);

    for (int i = 0; i < 3; i++)
        quotes[i].display();

    Package combo = quotes[1] + quotes[2];   // operator +
    cout << "\n===== COMBO PACKAGE =====";
    combo.display();

    return 0;
}

