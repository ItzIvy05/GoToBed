#pragma once

namespace Gotobed::Patch {
    constexpr std::size_t SCAN_RANGE = 0x800;

    [[noreturn]] inline void Fail(std::string_view a_name, std::uintptr_t a_func, std::string_view a_what, std::size_t a_count) {
        SKSE::stl::report_and_fail(std::format("{}: expected 1 {} in function at +{:X}, found {}. Game {} is not supported.", a_name, a_what, a_func - REL::Module::get().base(), a_count, REL::Module::get().version().string()));
    }

    template <SKSE::stl::nttp::string S>
    std::uintptr_t FindUnique(std::string_view a_name, std::uintptr_t a_func) {
        auto pattern = REL::make_pattern<S>();
        std::uintptr_t found = 0;
        std::size_t count = 0;

        for (std::size_t i = 0; i < SCAN_RANGE; ++i) {
            if (pattern.match(a_func + i)) {
                found = a_func + i;
                ++count;
            }
        }

        if (count != 1) {
            Fail(a_name, a_func, "pattern match", count);
        }

        return found;
    }

    template <SKSE::stl::nttp::string S, std::ptrdiff_t TARGET, class T>
    void Write(std::string_view a_name, std::uintptr_t a_func, T a_value) {
        REL::Relocation<std::uintptr_t> site{FindUnique<S>(a_name, a_func) + TARGET};
        site.write(a_value);
    }

    inline std::uintptr_t FindCallTo(std::string_view a_name, std::uintptr_t a_func, std::uintptr_t a_target) {
        std::uintptr_t found = 0;
        std::size_t count = 0;

        for (std::size_t i = 0; i < SCAN_RANGE; ++i) {
            auto at = a_func + i;

            if (*reinterpret_cast<const std::uint8_t*>(at) == 0xE8 && at + 5 + *reinterpret_cast<const std::int32_t*>(at + 1) == a_target) {
                found = at;
                ++count;
            }
        }

        if (count != 1) {
            Fail(a_name, a_func, "call", count);
        }

        return found;
    }
}
