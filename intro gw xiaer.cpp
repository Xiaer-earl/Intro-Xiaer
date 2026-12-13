#include <array>
#include <chrono>
#include <coroutine>
#include <iostream>
#include <string_view>
#include <thread>
#include <utility>
using namespace std::chrono_literals;

template <class T>
struct Generator {
    struct promise_type {
        T cur{};
        Generator get_return_object() { return Generator{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(T v) noexcept { cur = v; return {}; }
        void return_void() {}
        void unhandled_exception() { std::terminate(); }
    };
    std::coroutine_handle<promise_type> h;
    explicit Generator(std::coroutine_handle<promise_type> h) : h(h) {}
    Generator(Generator&& o) noexcept : h(std::exchange(o.h, {})) {}
    ~Generator() { if (h) h.destroy(); }
    bool next() { h.resume(); return !h.done(); }
    T value() const { return h.promise().cur; }
};

Generator<std::string_view> glyphs(std::string_view s) {
    for (std::size_t i = 0, n = 0; i < s.size(); i += n) {
        unsigned char c = s[i];
        n = c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
        co_yield s.substr(i, n);
    }
}

struct Count { std::size_t n = 0; constexpr void operator()(std::string_view s) { n += s.size(); } };
template <std::size_t N>
struct Write { std::array<char, N> d{}; std::size_t n = 0; constexpr void operator()(std::string_view s) { for (char c : s) d[n++] = c; } };

template <class Sink>
constexpr void script(Sink& out) {
    constexpr std::array<std::string_view, 4> sys{"SLI", "LVFE", "Phleg-Chol", "D/C"};
    constexpr std::array<std::string_view, 3> hobi{"Coding", "Gaming", "Editing/Design"};
    constexpr std::array<std::string_view, 4> suka{"Manhwa", "Manhua", "Anime", "Donghua"};
    auto list = [&](std::string_view key, const auto& a) {
        out("  "); out(key); out(" = ");
        for (std::size_t i = 0; i < a.size(); ++i) { if (i) out(" · "); out(a[i]); }
        out(";\n");
    };
    out("Xiaer 🤍\n\nstruct Me {\n  id = ISTP-T 9w8 954 sp/so;\n");
    list("sys", sys);
    out("  // O↑C↑E↓A↔/↓N↓ • RAI • DA\n  fav_color = White;\n");
    list("hobi", hobi);
    list("suka", suka);
    out("};\n\nHalo, gw Xiaer! Salam kenal~\n");
}

inline constexpr std::size_t kLen = [] { Count c; script(c); return c.n; }();
inline constexpr auto kBanner = [] { Write<kLen> w; script(w); return w.d; }();
static_assert(kBanner.front() == 'X' && kBanner.back() == '\n');

int main() {
    std::cout << "\033[97m";
    for (auto g = glyphs({kBanner.data(), kLen}); g.next();) {
        std::cout << g.value() << std::flush;
        std::this_thread::sleep_for(25ms);
    }
    std::cout << "\033[0m";
}
