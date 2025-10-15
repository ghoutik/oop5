#include <iostream>
#include <stdexcept>
using namespace std;

class Currency {
protected:
    double amount;
public:
    Currency(double a) : amount(a) {}
    virtual ~Currency() {}

    virtual double toEuro() const = 0;
    virtual double toDollar() const = 0;
    virtual double toHryvnia() const = 0;

    virtual void show() const {
        cout << "Amount in hryvnias: " << amount << " UAH" << endl;
    }
};

class Hryvnia : public Currency {
public:
    Hryvnia(double a) : Currency(a) {}

    double toEuro() const override { return amount / 43.5; }
    double toDollar() const override { return amount / 40.0; }
    double toHryvnia() const override { return amount; }

    void show() const override {
        cout << "Hryvnia: " << amount << " UAH" << endl;
        cout << "Equivalent in euros: " << toEuro() << " EUR" << endl;
        cout << "Equivalent in dollars: " << toDollar() << " $" << endl;
    }
};

class Euro : public Currency {
public:
    Euro(double a) : Currency(a) {}

    double toHryvnia() const override { return amount * 43.5; }
    double toDollar() const override { return amount * 1.16; }
    double toEuro() const override { return amount; }

    void show() const override {
        cout << "Euro: " << amount << " ˆ" << endl;
        cout << "Equivalent in hryvnias: " << toHryvnia() << " UAH" << endl;
        cout << "Equivalent in dollars: " << toDollar() << " $" << endl;
    }
};

class Dollar : public Currency {
public:
    Dollar(double a) : Currency(a) {}

    double toHryvnia() const override { return amount * 40.0; }
    double toEuro() const override { return amount * 0.86; }
    double toDollar() const override { return amount; }

    void show() const override {
        cout << "Dollar: " << amount << " $" << endl;
        cout << "Equivalent in euros: " << toEuro() << " EUR" << endl;
        cout << "Equivalent in hryvnias: " << toHryvnia() << " UAH" << endl;
    }
};

int main() {
    while (true) {
        try {
            int choice;
            cout << "\n1. Convert from Hryvnia\n";
            cout << "2. Convert from Euro\n";
            cout << "3. Convert from Dollar\n";
            cout << "4. Exit\n";
            cout << "Choose option: ";

            if (!(cin >> choice)) {
                cin.clear();
                string bad;
                cin >> bad;
                throw invalid_argument("Invalid menu option!");
            }

            if (choice == 4) {
                break;
            }

            cout << "Enter amount: ";
            double amount;
            if (!(cin >> amount)) {
                cin.clear();
                string bad;
                cin >> bad;
                throw invalid_argument("You must enter a number!");
            }

            if (amount < 0)
                throw invalid_argument("Amount cannot be negative!");

            Currency* c = nullptr;

            switch (choice) {
            case 1: c = new Hryvnia(amount); break;
            case 2: c = new Euro(amount); break;
            case 3: c = new Dollar(amount); break;
            default: throw invalid_argument("Invalid option!");
            }

            c->show();
            delete c;
        }
        catch (const invalid_argument& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}
