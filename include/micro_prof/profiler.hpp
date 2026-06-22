#include <concepts>
#include <cstdint>
#include <chrono>

namespace mp{
    template <typename T>
    concept ClockSource = requires { 
        { T::now() } -> std::integral;
    };

    struct StandardClock{
        public:
            [[nodiscard]] 
            static uint64_t now();
    };

    [[nodiscard]] 
    uint64_t StandardClock::now() noexcept {
        return std::chrono::high_resolution_clock::now().time_since_epoch().count();
    };
}
