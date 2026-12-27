#ifndef ENV_UTILS_H
#define ENV_UTILS_H

#include <utils/mystl/mystring.h>

#include <optional>

template <typename T = my::string>
std::optional<T> tryenv(const std::string& var_name) {
    auto var = std::getenv(var_name.c_str());
    if (!var || *var == '\0') {
        return std::nullopt;
    }

    if constexpr (std::is_same_v<T, my::string>) {
        return my::string(var);
    }

    else if constexpr (std::is_same_v<T, bool>) {
        auto str_var = std::string_view(var);
        if (str_var == "0") {
            return false;
        }
        if (str_var == "1") {
            return true;
        }
        return std::nullopt;
    }

    else if constexpr (std::is_integral_v<T>) {
        auto str_var = std::string_view(var);
        T result;
        auto [ptr, errcode] = std::from_chars(str_var.data(), str_var.data() + str_var.size(), result);

        // if no error and the entire string was consumed
        if (errcode == std::errc() && ptr == str_var.data() + str_var.size()) {
            return result;
        }
        return std::nullopt;
    }

    else {
        static_assert(false, "Type unsupported by tryenv()");
    }
}

#endif // ENV_UTILS_H
