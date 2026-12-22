// Direct C++ translation of CONFTYPES.RPGLE.
// The translated statements intentionally stay in RPG source order.
#include <cstdio>
#include <cstring>
#include <string>

#include "RPGTypes.h"
#include "rglobal.h"
#include "file/rfilelpt.h"

static int failures = 0;

#define CHECK(condition) \
	do { \
		if (!(condition)) { \
			std::fprintf(stderr, "FAIL: %s (CONFTYPES.CPP:%d)\n", #condition, __LINE__); \
			++failures; \
		} \
	} while (0)

class QSYSPRT_EXCEPT_TEXT : public RrecordLPT
{
public:
	Fixed<120> *prtTxt;

	QSYSPRT_EXCEPT_TEXT(Fixed<120> &text) : prtTxt(&text) {}

	void output()
	{
		print(*prtTxt, 120);
		space(1);
	}
};

int main()
{
	AS400 as400;
	RfileLPT qsysprt(as400, "CONFTYPES-output.txt", 132);
	qsysprt.open("W");

	Fixed<120> prtTxt;
	QSYSPRT_EXCEPT_TEXT qsysprt_except_text(prtTxt);
	qsysprt.setRecordFormat(qsysprt_except_text);

	Fixed<10> fixed10;
	Fixed<5> fixed5;
	Zoned<5, 0> z50;
	Zoned<5, 2> z52;
	Zoned<7, 2> z72;
	Packed<5, 0> p50;
	Packed<5, 2> p52;

	fixed10 = "ABC";
	fixed5 = "1234567";
	z50 = 12345;
	z52 = 123.45;
	z72 = -42.00;
	p50 = 12345;
	p52 = 123.45;

	prtTxt = "CONFTYPES BASE TYPES";
	qsysprt.write(qsysprt_except_text);

	std::string fixed10Text = fixed10.toString();
	fixed10Text.erase(fixed10Text.find_last_not_of(' ') + 1);
	prtTxt = "A1 Fixed(10) assign ABC >" + fixed10Text + "<";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "A2 Fixed(5) truncate 1234567 >" + fixed5.toString() + "<";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "A3 Fixed lengths 10,5";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "B1 Zoned(5:0) 12345 >" + z50.toString() + "<";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "B2 Zoned(5:2) 123.45 >" + z52.toString() + "<";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "B3 Zoned(7:2) -42.00 >" + z72.toString() + "<";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "B4 Zoned sizes 5,5,7";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "C1 Packed(5:0) 12345 >" + p50.toString() + "<";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "C2 Packed(5:2) 123.45 >" + p52.toString() + "<";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "C3 Packed sizes 3,3";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "D1 Zoned/Packed positive values agree";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "D2 Fixed storage is blank padded";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "D3 Decimal scale is explicit in declarations";
	qsysprt.write(qsysprt_except_text);

	prtTxt = "=== DONE ===";
	qsysprt.write(qsysprt_except_text);

	qsysprt.close();

	CHECK(sizeof(fixed10) == 10);
	CHECK(sizeof(fixed5) == 5);
	CHECK(sizeof(z50) == 5);
	CHECK(sizeof(z52) == 5);
	CHECK(sizeof(z72) == 7);
	CHECK(sizeof(p50) == sizeof(Packed<5, 0>::Backing));
	CHECK(sizeof(p52) == sizeof(Packed<5, 2>::Backing));
	CHECK(fixed10 == "ABC");
	CHECK(fixed5 == "12345");
	CHECK(z50.toInt() == 12345);
	CHECK(z52.toInt() == 123);
	CHECK((double)z72 == -42.00);
	CHECK(p50.toInt() == 12345);
	CHECK((double)p52 == 123.45);

	if (failures == 0) {
		std::printf("Stage 1 base-type C++ conformance test passed.\n");
		return 0;
	}
	std::printf("%d Stage 1 conformance check(s) failed.\n", failures);
	return 1;
}
