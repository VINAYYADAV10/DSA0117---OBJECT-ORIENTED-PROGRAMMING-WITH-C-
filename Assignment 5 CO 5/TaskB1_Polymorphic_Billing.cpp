#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
using namespace std;

class Bill {
protected:
    string patient;
    explicit Bill(const string& p) : patient(p) {}
public:
    virtual ~Bill() = default;
    virtual double total() const = 0;
    virtual string type() const { return "Bill"; }
    void print() const {
        cout << type() << ' ' << patient << ": " << total() << '\n';
    }
};
class OutPatient : public Bill {
    double consultation, tests;
public:
    OutPatient(const string& p, double c, double t) : Bill(p), consultation(c), tests(t) {
        if (c < 0 || t < 0) throw invalid_argument("negative charge");
    }
    double total() const override { return consultation + tests; }
    string type() const override { return "OP"; }
};
class InPatient : public Bill {
    int days; double perDay, surgery;
public:
    InPatient(const string& p, int d, double rate, double s) : Bill(p), days(d), perDay(rate), surgery(s) {
        if (d < 0 || rate < 0 || s < 0) throw invalid_argument("negative charge");
    }
    double total() const override { return days * perDay + surgery; }
    string type() const override { return "IP"; }
};
class DayCare : public Bill {
    double packagePrice;
public:
    DayCare(const string& p, double price) : Bill(p), packagePrice(price) {
        if (price < 0) throw invalid_argument("negative charge");
    }
    double total() const override { return packagePrice; }
    string type() const override { return "DAY"; }
};
class Emergency : public Bill {
    double base, hourly; int hours;
public:
    Emergency(const string& p, double b, double h, int hrs) : Bill(p), base(b), hourly(h), hours(hrs) {
        if (b < 0 || h < 0 || hrs < 0) throw invalid_argument("negative charge");
    }
    double total() const override { return base + hourly * hours; }
    string type() const override { return "ER"; }
};

class Payer {
public:
    virtual ~Payer() = default;
    virtual double amountCovered(const Bill& bill) const = 0;
    virtual string name() const = 0;
};
class SelfPay : public Payer {
public:
    double amountCovered(const Bill& b) const override { return b.total(); }
    string name() const override { return "SelfPay"; }
};
class Insurance : public Payer {
    double limit, coPayPercent;
public:
    Insurance(double l, double cp) : limit(l), coPayPercent(cp) {
        if (l < 0 || cp < 0 || cp > 100) throw invalid_argument("invalid insurance policy");
    }
    double amountCovered(const Bill& b) const override {
        return min(b.total() * (1.0 - coPayPercent / 100.0), limit);
    }
    string name() const override { return "Insurance"; }
};
class GovernmentScheme : public Payer {
    double packageRate;
public:
    explicit GovernmentScheme(double rate) : packageRate(rate) {
        if (rate < 0) throw invalid_argument("invalid package rate");
    }
    double amountCovered(const Bill& b) const override { return min(b.total(), packageRate); }
    string name() const override { return "GovernmentScheme"; }
};

int main() {
    vector<unique_ptr<Bill>> bills;
    bills.push_back(make_unique<OutPatient>("Ravi", 500, 1200));
    bills.push_back(make_unique<InPatient>("Meena", 3, 2500, 40000));
    bills.push_back(make_unique<DayCare>("Arun", 18000));
    bills.push_back(make_unique<Emergency>("Sara", 2000, 500, 4));

    double grandTotal = 0;
    for (const auto& b : bills) { b->print(); grandTotal += b->total(); }
    cout << "Grand total " << grandTotal << '\n';

    SelfPay self;
    Insurance insurance(30000, 20);
    GovernmentScheme scheme(15000);
    const Payer* payers[] = {&self, &insurance, &scheme};
    for (const auto* payer : payers) {
        cout << payer->name() << " coverage:";
        for (const auto& b : bills) cout << ' ' << payer->amountCovered(*b);
        cout << '\n';
    }
}