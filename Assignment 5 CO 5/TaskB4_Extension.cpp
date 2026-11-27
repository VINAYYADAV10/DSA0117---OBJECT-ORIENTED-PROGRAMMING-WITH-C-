#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
class Bill {
protected:
    string patient;
public:
    explicit Bill(string p):patient(std::move(p)){}
    virtual ~Bill()=default;
    virtual double total() const=0;
    virtual string type() const=0;
    void print() const { cout<<type()<<' '<<patient<<": "<<total()<<'\n'; }
};
class OutPatient:public Bill {
    double consult,tests;
public:
    OutPatient(string p,double c,double t):Bill(std::move(p)),consult(c),tests(t){}
    double total()const override{return consult+tests;}
    string type()const override{return "OP";}
};
class CorporateBill:public Bill { // New bill type: negotiated corporate package + extras
    double packageFee, extras;
public:
    CorporateBill(string p,double fee,double extra):Bill(std::move(p)),packageFee(fee),extras(extra){}
    double total()const override{return packageFee+extras;}
    string type()const override{return "CORP";}
};
class Payer {
public:
    virtual ~Payer()=default;
    virtual double amountCovered(const Bill&)const=0;
    virtual string name()const=0;
};
class SelfPay:public Payer {
public:
    double amountCovered(const Bill& b)const override{return b.total();}
    string name()const override{return "SelfPay";}
};
class CorporateTieUp:public Payer { // New payer; existing classes remain unchanged
    double discount;
public:
    explicit CorporateTieUp(double d):discount(d){}
    double amountCovered(const Bill& b)const override{return max(0.0,b.total()-discount);}
    string name()const override{return "CorporateTieUp";}
};
int main(){
    vector<unique_ptr<Bill>> bills;
    bills.push_back(make_unique<OutPatient>("Ravi",500,1200));
    bills.push_back(make_unique<CorporateBill>("Anu",25000,3000));
    for(const auto& b:bills)b->print();
    CorporateTieUp tieup(2000);
    cout<<tieup.name()<<" covers:";
    for(const auto& b:bills)cout<<' '<<tieup.amountCovered(*b);
    cout<<'\n';
}