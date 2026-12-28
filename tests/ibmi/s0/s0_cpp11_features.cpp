// S0 probe 3: C++11 features the generator might emit. Each block is independent and guarded by
// SKIP_Pn, so a compile failure can be bisected: add DEFINE('SKIP_P7') etc. to the compile command
// for the blocks that fail and re-run. The program prints one line per block that was compiled.
// P12 (default member initializers) is a known-unsupported control: it is only compiled with
// TRY_P12 and is expected to FAIL on ILE C++ (docs/notes/compiler-and-toolchain-notes.md).
#include <cstdio>
#include <string>
#include <vector>
#include <memory>
#include <functional>

#ifndef SKIP_P1
static int p1() { auto x = 5; auto s = std::string("a"); return (x == 5 && s == "a") ? 0 : 1; }
#endif

#ifndef SKIP_P2
static int p2() { int a[3] = {1, 2, 3}; int sum = 0; for (int v : a) sum += v; return sum == 6 ? 0 : 1; }
#endif

#ifndef SKIP_P3
static int p3() { int k = 2; auto f = [k](int v) { return v * k; }; return f(4) == 8 ? 0 : 1; }
#endif

#ifndef SKIP_P4
enum class Color { Red, Green };
static int p4() { Color c = Color::Green; return c == Color::Green ? 0 : 1; }
#endif

#ifndef SKIP_P5
static int p5() { std::vector<std::string> v; v.push_back("x"); v.push_back("y"); return v.size() == 2 ? 0 : 1; }
#endif

#ifndef SKIP_P6
struct Base { virtual ~Base() {} virtual int f() const { return 1; } };
struct Derived : Base { int f() const override { return 2; } };
struct Leaf final : Derived { };
static int p6() { Leaf l; const Base &b = l; return b.f() == 2 ? 0 : 1; }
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

#ifndef SKIP_P10
static int p10() { int x{5}; std::vector<int> v{1, 2, 3}; return (x == 5 && v.size() == 3) ? 0 : 1; }
#endif

#ifndef SKIP_P11
template <typename T> struct Box { T v; };
template <typename T> using BoxVec = std::vector<Box<T> >;
static int p11() { BoxVec<int> b; b.push_back(Box<int>()); return b.size() == 1 ? 0 : 1; }
#endif

#ifdef TRY_P12
struct DefaultInit { int x{5}; };
static int p12() { DefaultInit d; return d.x == 5 ? 0 : 1; }
#endif

#ifndef SKIP_P13
template <typename... Args> int count(Args... a) { return (int)sizeof...(a); }
static int p13() { return count(1, 2.0, "x") == 3 ? 0 : 1; }
#endif

#ifndef SKIP_P14
static int p14() { std::unique_ptr<int> p(new int(7)); return *p == 7 ? 0 : 1; }
#endif

#ifndef SKIP_P15
static int p15() { std::function<int(int)> f = [](int v) { return v + 1; }; return f(1) == 2 ? 0 : 1; }
#endif

#ifndef SKIP_P16
struct Deleg { int a, b; Deleg() : Deleg(1, 2) {} Deleg(int x, int y) : a(x), b(y) {} };
static int p16() { Deleg d; return (d.a == 1 && d.b == 2) ? 0 : 1; }
#endif

#ifndef SKIP_P17
static int p17() noexcept { return 0; }
#endif

#ifndef SKIP_P18
static int p18() { const char *s = R"(raw "string" \n)"; return s[0] == 'r' ? 0 : 1; }
#endif

#ifndef SKIP_P19
static int p19() { static_assert(sizeof(char) == 1, "char"); return 0; }
#endif

#ifndef SKIP_P20
// Nested struct with a lambda capturing by reference, passed through a function pointer-like template.
template <typename F> int callIt(F f) { return f(); }
static int p20() { int n = 0; callIt([&n]() { ++n; return n; }); return n == 1 ? 0 : 1; }
#endif

#define RUN(n) do { int r = n(); std::printf("S0-3 %-4s %s\n", #n, r == 0 ? "ok" : "WRONG RESULT"); if (r) ++bad; } while (0)

int main()
{
	int bad = 0;
#ifndef SKIP_P1
	RUN(p1);
#endif
#ifndef SKIP_P2
	RUN(p2);
#endif
#ifndef SKIP_P3
	RUN(p3);
#endif
#ifndef SKIP_P4
	RUN(p4);
#endif
#ifndef SKIP_P5
	RUN(p5);
#endif
#ifndef SKIP_P6
	RUN(p6);
#endif
#ifndef SKIP_P7
	RUN(p7);
#endif
#ifndef SKIP_P8
	RUN(p8);
#endif
#ifndef SKIP_P9
	RUN(p9);
#endif
#ifndef SKIP_P10
	RUN(p10);
#endif
#ifndef SKIP_P11
	RUN(p11);
#endif
#ifdef TRY_P12
	RUN(p12);
#endif
#ifndef SKIP_P13
	RUN(p13);
#endif
#ifndef SKIP_P14
	RUN(p14);
#endif
#ifndef SKIP_P15
	RUN(p15);
#endif
#ifndef SKIP_P16
	RUN(p16);
#endif
#ifndef SKIP_P17
	RUN(p17);
#endif
#ifndef SKIP_P18
	RUN(p18);
#endif
#ifndef SKIP_P19
	RUN(p19);
#endif
#ifndef SKIP_P20
	RUN(p20);
#endif
	std::printf(bad == 0 ? "S0-3 DONE (all compiled blocks ok)\n" : "S0-3 DONE with %d wrong result(s)\n", bad);
	return bad == 0 ? 0 : 1;
}
