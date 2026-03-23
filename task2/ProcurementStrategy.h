#pragma once
#include <string>

using namespace std;

class ProcurementStrategy {
public:
    virtual int calculateAmount(int required) const = 0;
    virtual string getName() const = 0;
    virtual ~ProcurementStrategy() {}
};

class JustInTimeStrategy : public ProcurementStrategy {
public:
    int calculateAmount(int required) const override;
    string getName() const override { return "Закупка по необходимости"; }
};

class ModerateStockStrategy : public ProcurementStrategy {
public:
    int calculateAmount(int required) const override;
    string getName() const override { return "Закупка с запасом (20%)"; }
};

class LargeStockStrategy : public ProcurementStrategy {
public:
    int calculateAmount(int required) const override;
    string getName() const override { return "Закупка с большим запасом (50%)"; }
};