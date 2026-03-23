#pragma once
#include <string>

using namespace std;

class Material {
private:
    string name;
    double basePrice;
    double growthRate;
    int quantity;

public:
    Material(string name, double price, double growth);

    double getPrice(int week) const;
    void add(int amount);
    bool use(int amount);

    int getQuantity() const;
    string getName() const;
};