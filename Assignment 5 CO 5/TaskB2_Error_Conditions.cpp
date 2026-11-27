#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>
#include <new>
struct Resource {
    ~Resource() { std::cout << "resource released\n"; }
};
void validateCharge(double x) {
    if (x < 0) throw std::invalid_argument("negative charge");
}
void validateClaim(double billed, double cover) {
    if (billed > cover) throw std::runtime_error("claim exceeds cover");
}
double parseAmount(const std::string& s) { return std::stod(s); }
int main() {
    try {
        Resource r;
        try { validateCharge(-10); }
        catch (const std::exception& e) { std::cout << "negative: " << e.what() << '\n'; }
        try { validateClaim(70000, 50000); }
        catch (const std::exception& e) { std::cout << "claim: " << e.what() << '\n'; }
        try { throw std::runtime_error("unknown package code"); }
        catch (const std::exception& e) { std::cout << "package: " << e.what() << '\n'; }
        try { (void)parseAmount("abc"); }
        catch (const std::invalid_argument& e) { std::cout << "parse: " << e.what() << '\n'; }
        try {
            std::vector<int> huge;
            huge.reserve(huge.max_size());
            huge.reserve(huge.max_size()); // allocation may fail; implementation-dependent
        } catch (const std::bad_alloc&) {
            std::cout << "allocation: bad_alloc\n";
        } catch (const std::exception& e) {
            std::cout << "allocation request failed: " << e.what() << '\n';
        }
    } catch (...) {
        std::cout << "top-level: unknown error\n";
    }
    std::cout << "program continues\n";
}