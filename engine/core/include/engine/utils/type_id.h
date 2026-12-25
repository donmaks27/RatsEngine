#pragma once

#include <engine/core.h>

#include <string_view>
#include <limits>

namespace engine::utils
{
    template<typename T>
    [[nodiscard]] constexpr std::string_view type_name()
    {
#if defined(_MSC_VER)
        constexpr std::string_view signature = __FUNCSIG__;
        constexpr std::string_view prefix = "type_name<";
        constexpr auto start = signature.find(prefix) + prefix.size();
        constexpr auto end = signature.rfind(">(void)");
#elif defined(__clang__)
        constexpr std::string_view signature = __PRETTY_FUNCTION__;
        constexpr std::string_view prefix = "T = ";
        constexpr auto start = signature.find(prefix) + prefix.size();
        constexpr auto end = signature.rfind(']');
#elif defined(__GNUC__)
        constexpr std::string_view signature = __PRETTY_FUNCTION__;
        constexpr std::string_view prefix = "T = ";
        constexpr auto start = signature.find(prefix) + prefix.size();
        constexpr auto end = signature.find(';', start);
#else
#error Unsupported compiler for type_name
#endif
        return signature.substr(start, end - start);
    }

    using type_id = std::uint64_t;
    constexpr type_id invalid_type_id = std::numeric_limits<type_id>::max();

    RATS_ENGINE_EXPORT type_id get_type_id(std::string_view name);
    template<typename T>
    [[nodiscard]] type_id get_type_id()
    {
        static const type_id value = get_type_id(type_name<T>());
        return value;
    }

    [[nodiscard]] RATS_ENGINE_EXPORT std::string_view get_type_name(type_id id);
}