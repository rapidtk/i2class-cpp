// S0 probe 3 (v2): C++11 feature matrix for ILE C++ (LANGLVL(*EXTENDED0X)). One independent block
// per feature, printed as "S0-3 Pnn name ok".
//
// Run 1 (2026-12-28, V7R4M0) showed these FAIL on ILE C++: P2 range-for, P3 lambda, P6 override/final,
// P10 brace-init of a local (int x{5}), P11 alias template, P14 unique_ptr, P15 std::function,
// P17 noexcept, P20 lambda. Run 2 (v2) added: P18 raw strings, P10b vector = {..} (no initializer_list),
// P22 std::to_string, P25 std::array (not in std:: even with __IBMCPP_TR1__), P27 std::move.
// All of those are OFF by default (compile them with DEFINE('TRY_KNOWN_FAIL') to re-confirm).
// The standard LIBRARY is pre-C++11 (TR1-era). Everything else is ON by default.
// If a default-on block fails to compile, bisect with DEFINE('SKIP_P5') etc. and report it.
#include <cstdio>
#include <string>
#include <vector>
#include <map>
#ifdef TRY_KNOWN_FAIL
#include <array>   // needs -D__IBMCPP_TR1__ on ILE C++ (CZP0859), and still gives no std::array
#endif
#include <utility>

// ---- expected to compile (run 1: P1 P4 P5 P7 P8 P9 P13 P16 P19 gave no error; P18 unknown) ----

#ifndef SKIP_P1
static int p1() { auto x = 5; auto s = std::string("a"); return (x == 5 && s == "a") ? 0 : 1; }
#endif

#ifndef SKIP_P4
enum class Color { Red, Green };
static int p4() { Color c = Color::Green; return c == Color::Green ? 0 : 1; }
#endif

#ifndef SKIP_P5
static int p5() { std::vector<std::string> v; v.push_back("x"); v.push_back("y"); return v.size() == 2 ? 0 : 1; }
#endif

#ifndef SKIP_P7
struct NoCopy { NoCopy() = default; NoCopy(const NoCopy &) = delete; };
static int p7() { NoCopy n; (void)n; return 0; }
#endif

#ifndef SKIP_P8
static int p8() { int *p = nullptr; return p == nullptr ? 0 : 1; }
#endif

#ifndef SKIP_P9
constexpr int square(int x) { return x * x; }
static int p9() { int arr[square(3)]; (void)arr; return square(4) == 16 ? 0 : 1; }
#endif

#ifndef SKIP_P13
template <typename... Args> int count(Args... a) { return (int)sizeof...(a); }
static int p13() { return count(1, 2.0, "x") == 3 ? 0 : 1; }
#endif

#ifndef SKIP_P16
struct Deleg { int a, b; Deleg() : Deleg(1, 2) {} Deleg(int x, int y) : a(x), b(y) {} };
static int p16() { Deleg d; return (d.a == 1 && d.b == 2) ? 0 : 1; }
#endif

#if defined(TRY_KNOWN_FAIL) && !defined(SKIP_P18)
static int p18() { const char *s = R"(raw "string" \n)"; return s[0] == 'r' ? 0 : 1; }
#endif

#ifndef SKIP_P19
static int p19() { static_assert(sizeof(char) == 1, "char"); return 0; }
#endif

// ---- new in v2 ----

#if defined(TRY_KNOWN_FAIL) && !defined(SKIP_P10B)
// Brace-init of a container only (the local "int x{5}" form failed in run 1).
static int p10b() { std::vector<int> v = {1, 2, 3}; return v.size() == 3 ? 0 : 1; }
#endif

#ifndef SKIP_P21
static int p21() { std::vector<std::vector<int>> vv(2); return vv.size() == 2 ? 0 : 1; }  // ">>" closing
#endif

#if defined(TRY_KNOWN_FAIL) && !defined(SKIP_P22)
static int p22() { return std::to_string(42) == "42" ? 0 : 1; }
#endif

#ifndef SKIP_P23
// Needs the *LONGLONG compiler option (the listing shows *NOLONGLONG by default).
static int p23() { long long v = 1LL << 40; return v > 0 ? 0 : 1; }
#endif

#ifndef SKIP_P24
static int p24() { int a = 3; decltype(a) b = 4; return (a + b == 7) ? 0 : 1; }
#endif

#if defined(TRY_KNOWN_FAIL) && !defined(SKIP_P25)
static int p25() { std::array<int, 3> a; a[0] = 1; return a.size() == 3 ? 0 : 1; }
#endif

#ifndef SKIP_P26
static int p26() { std::map<std::string, int> m; m["a"] = 1; return m.size() == 1 ? 0 : 1; }
#endif

#if defined(TRY_KNOWN_FAIL) && !defined(SKIP_P27)
static std::string make() { return std::string("moved"); }
static int p27() { std::string s = std::move(make()); std::string t(std::move(s)); return t == "moved" ? 0 : 1; }
#endif

#ifndef SKIP_P28
struct Flag { bool v; Flag() : v(true) {} explicit operator bool() const { return v; } };
static int p28() { Flag f; return f ? 0 : 1; }
#endif

#ifndef SKIP_P29
static int p29() { std::vector<int> v(3, 1); int sum = 0; for (std::vector<int>::iterator it = v.begin(); it != v.end(); ++it) sum += *it; return sum == 3 ? 0 : 1; }
#endif

#ifndef SKIP_P30
static int p30() { auto it = std::vector<int>(2, 5).begin(); (void)it; return 0; }  // auto with iterator type
#endif

#ifndef SKIP_P31
static int p31() { std::pair<int, std::string> p = std::make_pair(1, std::string("a")); return p.first == 1 ? 0 : 1; }
#endif

// ---- known failures (run 1): only with DEFINE('TRY_KNOWN_FAIL') ----

#ifdef TRY_KNOWN_FAIL
static int p2() { int a[3] = {1, 2, 3}; int sum = 0; for (int v : a) sum += v; return sum == 6 ? 0 : 1; }
static int p3() { int k = 2; auto f = [k](int v) { return v * k; }; return f(4) == 8 ? 0 : 1; }
struct Base { virtual ~Base() {} virtual int f() const { return 1; } };
struct Derived : Base { int f() const override { return 2; } };
struct Leaf final : Derived { };
static int p6() { Leaf l; const Base &b = l; return b.f() == 2 ? 0 : 1; }
static int p10() { int x{5}; return x == 5 ? 0 : 1; }
template <typename T> struct Box { T v; };
template <typename T> using BoxVec = std::vector<Box<T> >;
static int p11() { BoxVec<int> b; return b.size() == 0 ? 0 : 1; }
static int p17() noexcept { return 0; }
#endif

#define RUN(n, label) do { int r = n(); std::printf("S0-3 %-5s %-24s %s\n", #n, label, r == 0 ? "ok" : "WRONG RESULT"); if (r) ++bad; } while (0)

int main()
{
	int bad = 0;
#ifndef SKIP_P1
	RUN(p1, "auto");
#endif
#ifndef SKIP_P4
	RUN(p4, "enum class");
#endif
#ifndef SKIP_P5
	RUN(p5, "std::string/vector");
#endif
#ifndef SKIP_P7
	RUN(p7, "= default / = delete");
#endif
#ifndef SKIP_P8
	RUN(p8, "nullptr");
#endif
#ifndef SKIP_P9
	RUN(p9, "constexpr");
#endif
#ifndef SKIP_P13
	RUN(p13, "variadic templates");
#endif
#ifndef SKIP_P16
	RUN(p16, "delegating ctor");
#endif
#if defined(TRY_KNOWN_FAIL) && !defined(SKIP_P18)
	RUN(p18, "raw string literal");
#endif
#ifndef SKIP_P19
	RUN(p19, "static_assert in func");
#endif
#if defined(TRY_KNOWN_FAIL) && !defined(SKIP_P10B)
	RUN(p10b, "vector = {1,2,3}");
#endif
#ifndef SKIP_P21
	RUN(p21, "'>>' closing angle");
#endif
#if defined(TRY_KNOWN_FAIL) && !defined(SKIP_P22)
	RUN(p22, "std::to_string");
#endif
#ifndef SKIP_P23
	RUN(p23, "long long");
#endif
#ifndef SKIP_P24
	RUN(p24, "decltype");
#endif
#if defined(TRY_KNOWN_FAIL) && !defined(SKIP_P25)
	RUN(p25, "std::array");
#endif
#ifndef SKIP_P26
	RUN(p26, "std::map");
#endif
#if defined(TRY_KNOWN_FAIL) && !defined(SKIP_P27)
	RUN(p27, "rvalue ref / std::move");
#endif
#ifndef SKIP_P28
	RUN(p28, "explicit operator bool");
#endif
#ifndef SKIP_P29
	RUN(p29, "classic iterator loop");
#endif
#ifndef SKIP_P30
	RUN(p30, "auto = iterator");
#endif
#ifndef SKIP_P31
	RUN(p31, "std::pair/make_pair");
#endif
#ifdef TRY_KNOWN_FAIL
	RUN(p2, "range-for");
	RUN(p3, "lambda");
	RUN(p6, "override/final");
	RUN(p10, "int x{5}");
	RUN(p11, "alias template");
	RUN(p17, "noexcept");
#endif
	std::printf(bad == 0 ? "S0-3 DONE (all compiled blocks ok)\n" : "S0-3 DONE with %d wrong result(s)\n", bad);
	return bad == 0 ? 0 : 1;
}
