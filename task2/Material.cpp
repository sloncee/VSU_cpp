#include "Material.h"

using namespace std;

Material::Material(string name, double price, double growth)
    : name(name), basePrice(price), growthRate(growth), quantity(0) {
}

double Material::getPrice(int week) const {
    return basePrice * (1 + growthRate * week);
}

void Material::add(int amount) {
    quantity += amount;
}

bool Material::use(int amount) {
    if (quantity >= amount) {
        quantity -= amount;
        return true;
    }
    return false;
}

int Material::getQuantity() const {
    return quantity;
}

string Material::getName() const {
    return name;
}