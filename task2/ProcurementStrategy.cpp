#include "ProcurementStrategy.h"

int JustInTimeStrategy::calculateAmount(int required) const {
    return required;
}

int ModerateStockStrategy::calculateAmount(int required) const {
    return required * 1.2;
}

int LargeStockStrategy::calculateAmount(int required) const {
    return required * 1.5;
}