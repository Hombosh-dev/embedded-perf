#include <concepts>
#include <cstdint>
#include <chrono>
#include <iostream>
#include <atomic>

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

    struct Record {
        const char* name;
        uint64_t start_time;
        uint64_t duration;
    };

    template <size_t N>
    class ProfilerRegistry {
    public:
        static ProfilerRegistry<N>& get() {
            static ProfilerRegistry instance;
            return instance;
        }

        void add_record(const char* name, uint64_t start, uint64_t duration) noexcept {
            size_t idx = m_index.fetch_add(1, std::memory_order_relaxed) % N;
            m_array[idx] = Record{name, start, duration};
        }

        void dump_to_json() const {
            std::cout << "[\n";
            for (const auto& r : m_array) {
                if (r.name != nullptr) {
                    std::cout << "  {\"name\": \"" << r.name 
                              << "\", \"start\": " << r.start_time 
                              << ", \"duration\": " << r.duration << "},\n";
                }
            }
            std::cout << "]\n";
        }

    private:
        std::array<Record, N> m_array{};
        std::atomic<size_t> m_index{0};
        ProfilerRegistry() noexcept = default;
    };

    template <ClockSource Clock = StandardClock>
    class ProfileZone {
        const char* m_name;
        uint64_t m_start;

    public:
        [[nodiscard]] explicit ProfileZone(const char* name) noexcept 
            : m_name(name), m_start(Clock::now()) {}

        ~ProfileZone() noexcept {
            uint64_t end = Clock::now();
            ProfilerRegistry<1024>::get().add_record(m_name, m_start, end - m_start);
        }

        ProfileZone(const ProfileZone&) = delete;
        ProfileZone& operator=(const ProfileZone&) = delete;
        ProfileZone(ProfileZone&&) = delete;
        ProfileZone& operator=(ProfileZone&&) = delete;
    };
}

#define MP_PROFILE_ZONE(name) mp::ProfileZone<> zone_##__LINE__{name}
#define MP_PROFILE_FUNCTION() MP_PROFILE_ZONE(__func__)
