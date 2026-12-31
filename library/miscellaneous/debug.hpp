
#pragma once

#ifdef LOCAL

#include <bits/stdc++.h>

namespace cp_debug {

using namespace std;

// --------------------------------------------------
// Type traits
// --------------------------------------------------

template <typename T>
struct is_pair : false_type {};

template <typename A, typename B>
struct is_pair<pair<A, B>> : true_type {};

template <typename T>
struct is_tuple : false_type {};

template <typename... T>
struct is_tuple<tuple<T...>> : true_type {};

template <typename T>
struct is_optional : false_type {};

template <typename T>
struct is_optional<optional<T>> : true_type {};

template <typename T>
struct is_variant : false_type {};

template <typename... T>
struct is_variant<variant<T...>> : true_type {};

template <typename T>
struct is_stack : false_type {};

template <typename T, typename C>
struct is_stack<stack<T, C>> : true_type {};

template <typename T>
struct is_queue : false_type {};

template <typename T, typename C>
struct is_queue<queue<T, C>> : true_type {};

template <typename T>
struct is_priority_queue : false_type {};

template <typename T, typename C, typename Comp>
struct is_priority_queue<priority_queue<T, C, Comp>> : true_type {};

template <typename T>
struct is_bitset : false_type {};

template <size_t N>
struct is_bitset<bitset<N>> : true_type {};

template <typename T>
struct is_valarray : false_type {};

template <typename T>
struct is_valarray<valarray<T>> : true_type {};

// --------------------------------------------------
// Streamability
// --------------------------------------------------

template <typename T>
concept Streamable = requires(ostream& os, const T& value) {
    os << value;
};

// --------------------------------------------------
// Main printer
// --------------------------------------------------

template <typename T>
void print(const T& value) {
    using U = remove_cvref_t<T>;

    // Strings and characters
    if constexpr (is_same_v<U, string> || is_same_v<U, string_view>) {
        cerr << quoted(string(value));
    }
    else if constexpr (is_same_v<U, char>) {
        cerr << '\'' << value << '\'';
    }
    else if constexpr (is_same_v<U, bool>) {
        cerr << (value ? "true" : "false");
    }
    else if constexpr (is_same_v<U, nullptr_t>) {
        cerr << "nullptr";
    }

    // Character pointers
    else if constexpr (
        is_pointer_v<U> &&
        is_same_v<remove_cv_t<remove_pointer_t<U>>, char>
    ) {
        if (value == nullptr) {
            cerr << "nullptr";
        }
        else {
            cerr << quoted(string(value));
        }
    }

    // Character arrays and string literals
    else if constexpr (
        is_array_v<U> &&
        is_same_v<remove_cv_t<remove_extent_t<U>>, char>
    ) {
        constexpr size_t N = extent_v<U>;

        if constexpr (N > 0) {
            if (value[N - 1] == '\0') {
                cerr << quoted(string(value, N - 1));
            }
            else {
                cerr << quoted(string(value, N));
            }
        }
    }

    // Pairs
    else if constexpr (is_pair<U>::value) {
        cerr << '(';
        print(value.first);
        cerr << ", ";
        print(value.second);
        cerr << ')';
    }

    // Tuples
    else if constexpr (is_tuple<U>::value) {
        cerr << '(';

        size_t index = 0;

        apply([&](const auto&... elements) {
            ((cerr << (index++ ? ", " : ""), print(elements)), ...);
        }, value);

        cerr << ')';
    }

    // Optional
    else if constexpr (is_optional<U>::value) {
        if (value.has_value()) {
            cerr << "optional(";
            print(*value);
            cerr << ')';
        }
        else {
            cerr << "nullopt";
        }
    }

    // Variant
    else if constexpr (is_variant<U>::value) {
        if (value.valueless_by_exception()) {
            cerr << "valueless_by_exception";
        }
        else {
            visit([](const auto& element) {
                print(element);
            }, value);
        }
    }

    // Stack, queue and priority queue
    else if constexpr (
        is_stack<U>::value ||
        is_queue<U>::value ||
        is_priority_queue<U>::value
    ) {
        auto copy = value;

        cerr << '[';
        bool first = true;

        while (!copy.empty()) {
            if (!first) cerr << ", ";
            first = false;

            if constexpr (
                is_stack<U>::value ||
                is_priority_queue<U>::value
            ) {
                print(copy.top());
            }
            else {
                print(copy.front());
            }

            copy.pop();
        }

        cerr << ']';
    }

    // Bitset
    else if constexpr (is_bitset<U>::value) {
        cerr << value;
    }

    // Valarray
    else if constexpr (is_valarray<U>::value) {
        cerr << '[';

        for (size_t i = 0; i < value.size(); i++) {
            if (i) cerr << ", ";
            print(value[i]);
        }

        cerr << ']';
    }

    // Custom classes and other streamable types
    else if constexpr (Streamable<U>) {
        cerr << value;
    }

    // Ranges: vectors, arrays, sets, maps, C-style arrays, etc.
    else if constexpr (
        ranges::range<U> &&
        !is_same_v<U, string> &&
        !is_same_v<U, string_view>
    ) {
        cerr << '{';

        bool first = true;

        for (const auto& element : value) {
            if (!first) cerr << ", ";
            first = false;

            print(element);
        }

        cerr << '}';
    }

    // Unsupported types
    else {
        cerr << "<unprintable>";
    }
}

// --------------------------------------------------
// Debug functions
// --------------------------------------------------

template <typename... T>
void debug(const T&... values) {
    size_t index = 0;

    ((cerr << (index++ ? " | " : " "), print(values)), ...);

    cerr << '\n';
}

} // namespace cp_debug

// --------------------------------------------------
// Debug macros
// --------------------------------------------------

#define dbg(...) \
    do { \
        cerr << "[" << #__VA_ARGS__ << "]"; \
        cp_debug::debug(__VA_ARGS__); \
    } while (0)

#define dbg_graph(graph) \
    do { \
        for (size_t i = 0; i < (graph).size(); i++) { \
            cerr << i << ": "; \
            cp_debug::print((graph)[i]); \
            cerr << '\n'; \
        } \
    } while (0)

#else

#define dbg(...) ((void)0)
#define dbg_graph(...) ((void)0)

#endif
