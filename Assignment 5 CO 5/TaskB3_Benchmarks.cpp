#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <variant>
#include <memory>
#include <vector>
using namespace std;
using Clock = chrono::steady_clock;

struct VBill {
    virtual ~VBill() = default;
    virtual double total() const = 0;
};
struct VOP : VBill { double a,b; VOP(double x,double y):a(x),b(y){} double total() const override{return a+b;} };
struct VIP : VBill { double a,b; VIP(double x,double y):a(x),b(y){} double total() const override{return a*3+b;} };

struct SBill { int type; double a,b; };
struct OP { double a,b; double total() const{return a+b;} };
struct IP { double a,b; double total() const{return a*3+b;} };
using VarBill = variant<OP,IP>;

template<class F> long long timed(F f) {
    auto start=Clock::now(); volatile double result=f(); (void)result;
    return chrono::duration_cast<chrono::milliseconds>(Clock::now()-start).count();
}
int main() {
    cout << "B3 timing comparison (milliseconds; compiler optimization recommended)\n";
    for (size_t n : {size_t(1000), size_t(1000000), size_t(10000000)}) {
        vector<unique_ptr<VBill>> virt; virt.reserve(n);
        vector<SBill> sw; sw.reserve(n);
        vector<VarBill> vars; vars.reserve(n);
        for(size_t i=0;i<n;++i) {
            double x=double(i%100), y=double(i%50);
            if(i%2==0){virt.push_back(make_unique<VOP>(x,y));sw.push_back({0,x,y});vars.emplace_back(OP{x,y});}
            else {virt.push_back(make_unique<VIP>(x,y));sw.push_back({1,x,y});vars.emplace_back(IP{x,y});}
        }
        auto tv=timed([&]{double s=0;for(auto& p:virt)s+=p->total();return s;});
        auto ts=timed([&]{double s=0;for(auto& p:sw)s+=(p.type==0?p.a+p.b:p.a*3+p.b);return s;});
        auto tvar=timed([&]{double s=0;for(auto& p:vars)s+=visit([](auto const& x){return x.total();},p);return s;});
        cout<<"n="<<n<<" virtual="<<tv<<" switch="<<ts<<" variant="<<tvar<<'\n';
    }
    for (int invalidPct : {0,1,50}) {
        constexpr int N=1000000;
        vector<double> values(N, 100.0);
        for(int i=0;i<N*invalidPct/100;++i) values[i]=-1;
        auto ret=timed([&]{long long ok=0;for(double x:values){if(x<0) continue; ++ok;}return double(ok);});
        auto exc=timed([&]{long long ok=0;for(double x:values){try{if(x<0)throw 1;++ok;}catch(int){}}return double(ok);});
        cout<<"invalid="<<invalidPct<<"% return-code="<<ret<<" exception="<<exc<<'\n';
    }
}