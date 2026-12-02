#include <cstdint>
std::uint64_t factorial(unsigned n) {
    std::uint64_t result = 1;
    for (unsigned k = 2; k <= n; ++k) result *= k;
    return result;
}
