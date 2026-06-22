#include <concepts>
#include <cstdint>
#include <chrono>
#include <iostream>

namespace mp{
    template <typename T>
    concept ClockSource = requires { 
        { T::now() } -> std::integral;
    };

    struct StandardClock{
        public:
            [[nodiscard]] 
            static uint64_t now() noexcept;
    };

    [[nodiscard]] 
    uint64_t StandardClock::now() noexcept {
        return std::chrono::high_resolution_clock::now().time_since_epoch().count();
    };

    template <typename Clock = StandardClock>
    class ProfileZone {
        const char* m_name;
        uint64_t m_start;

    public:
        [[nodiscard]] explicit ProfileZone(const char* name) noexcept 
            : m_name(name), m_start(Clock::now()) {}

        ~ProfileZone() noexcept {
            uint64_t end = Clock::now();
            uint64_t duration = end - m_start;
            Log(m_name, duration);
        }

        static void Log(const char* name, uint64_t duration) noexcept {
            std::cout << name << ": " << duration << "ms\n";
        }

        ProfileZone(const ProfileZone&) = delete;
        ProfileZone& operator=(const ProfileZone&) = delete;
        ProfileZone(ProfileZone&&) = delete;
        ProfileZone& operator=(ProfileZone&&) = delete;
    };
}

#define MP_PROFILE_ZONE(name) mp::ProfileZone<> zone_##__LINE__{name}
#define MP_PROFILE_FUNCTION() MP_PROFILE_ZONE(__func__)
