// S0 probe 1: the surface mechanics, using only what ILE C++ accepts (see RpgSurfaceProbe.h).
// Pass = compiles under ILE C++ LANGLVL(*EXTENDED0X), links against the I2CLASS *SRVPGM, runs,
// and prints "S0-1 PASS".
//
// No <type_traits>: on ILE C++ it is TR1-style (needs __IBMCPP_TR1__ and is not std::is_same).
#include <cstdio>

#include "RpgSurfaceProbe.h"

namespace rpg = iz::lang::rpg;

template <typename A, typename B> struct SameType { enum { value = 0 }; };
template <typename A> struct SameType<A, A> { enum { value = 1 }; };

// The names in rpg:: must be the original types, with the exact-layout guarantees intact.
static_assert(SameType<rpg::Fixed<10>, ::Fixed<10> >::value, "Fixed must be the same type");
static_assert(SameType<rpg::Zoned<5, 2>, ::Zoned<5, 2> >::value, "Zoned must be the same type");
static_assert(SameType<rpg::Packed<7, 2>, ::Packed<7, 2> >::value, "Packed must be the same type");
static_assert(SameType<rpg::Indicator, ::Indicator>::value, "Indicator must be the same type");
static_assert(sizeof(rpg::Fixed<10>) == 10, "Fixed<10> must be 10 bytes");
static_assert(sizeof(rpg::Zoned<5, 2>) == 5, "Zoned<5,2> must be 5 bytes");
static_assert(sizeof(rpg::Indicator) == 1, "Indicator must be 1 byte");

// rpg:: names used as template arguments and as class member types.
template <typename T> struct Holder { T value; };
struct Record
{
	rpg::Fixed<20> name;
	rpg::Zoned<7, 2> amount;
	rpg::Packed<9, 2> total;
};

// Generated code will write this style of declaration.
static rpg::Fixed<10> g_fixed10;

int main()
{
	int failures = 0;

	rpg::Fixed<10> a;
	a = "ABC";
	if (!(a == "ABC")) { std::printf("S0-1 FAIL: Fixed compare\n"); ++failures; }

	rpg::Fixed<5> b;
	b = "1234567";
	if (!(b == "12345")) { std::printf("S0-1 FAIL: Fixed truncation\n"); ++failures; }

	rpg::Zoned<5, 2> z = 123.45;
	if (!((double)z == 123.45)) { std::printf("S0-1 FAIL: Zoned value\n"); ++failures; }

	rpg::Packed<9, 2> p = 0.0;
	p = p + z;
	if (!((double)p == 123.45)) { std::printf("S0-1 FAIL: Packed arithmetic\n"); ++failures; }

	Holder<rpg::Fixed<3> > h;
	h.value = "XYZ";
	Record r;
	r.name = "WIDGET";
	r.amount = -42.00;
	std::printf("S0-1 INFO: sizeof(Record)=%d (padding is fine unless the struct is #pragma pack(1))\n", (int)sizeof(Record));

	g_fixed10 = "GLOBAL";
	if (!(g_fixed10 == "GLOBAL")) { std::printf("S0-1 FAIL: global Fixed\n"); ++failures; }

	std::printf(failures == 0 ? "S0-1 PASS\n" : "S0-1 FAILED (%d)\n", failures);
	return failures == 0 ? 0 : 1;
}
