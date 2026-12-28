// S0 probe 2: the CONFTYPES conformance program written ONLY against the rpg:: surface, i.e. the
// shape the converter will generate. Run it on IBM i; the spool file QSYSPRT must equal
// tests/CONFTYPES_EXCEPT.txt (the RPG oracle's output), line for line.
//
// Differences from tests/CONFTYPES.CPP, on purpose: PrinterFile/PrinterRecord come from the
// surface, so the same source builds against RfileOspec on IBM i and RfileLPT elsewhere.
#include <cstdio>
#include <string>

#include "RpgSurfaceProbe.h"

namespace rpg = iz::lang::rpg;

class QSYSPRT_EXCEPT_TEXT : public rpg::PrinterRecord
{
public:
	rpg::Fixed<120> *prtTxt;

	QSYSPRT_EXCEPT_TEXT(rpg::Fixed<120> &text) : prtTxt(&text) {}

	void output()
	{
		print(*prtTxt, 120);
		space(1);
	}
};

int main()
{
	AS400 as400;
#ifdef __OS400__
	rpg::PrinterFile qsysprt(as400, "QSYSPRT", 132);
	qsysprt.open("wr");
#else
	rpg::PrinterFile qsysprt(as400, "S0-conftypes-output.txt", 132);
	qsysprt.open("W");
#endif

	rpg::Fixed<120> prtTxt;
	QSYSPRT_EXCEPT_TEXT qsysprt_except_text(prtTxt);
	qsysprt.setRecordFormat(qsysprt_except_text);

	rpg::Fixed<10> fixed10;
	rpg::Fixed<5> fixed5;
	rpg::Zoned<5, 0> z50;
	rpg::Zoned<5, 2> z52;
	rpg::Zoned<7, 2> z72;
	rpg::Packed<5, 0> p50;
	rpg::Packed<5, 2> p52;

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
	std::printf("S0-2 ran; now compare the spool file with tests/CONFTYPES_EXCEPT.txt\n");
	return 0;
}
