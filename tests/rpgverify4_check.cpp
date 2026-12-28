// Cross-verification against real IBM i editing behaviour.
//
// Emits byte-for-byte the same report as tests/oracles/RPGVERIFY4.rpgle produces on a
// real system, and diffs against that program's captured spool output in
// tests/oracles/RPGVERIFY4_EXCEPT.txt. The IBM i output is the oracle here -- any
// difference is a divergence in this implementation, not a formatting choice.
//
// Layout mirrors RPGVERIFY4's O-specs exactly (1-based print columns):
//   label   right-aligned, ending at column 30
//   '>'     column 32
//   value   right-aligned, ending at column 60
//   '<'     column 61
// Section headings and the %EDITC lines print through prtTxt, which the O-spec
// places starting at column 6.
#include <cstdio>
#include <cstring>
#include <string>

#include "RPGTypes.h"
#include "rglobal.h"

static int failures = 0;

static FILE *out = NULL;

static void emit(const std::string &line)
{
	std::fprintf(out, "%s\n", line.c_str());
}

// A prtTxt line: starts at print column 6.
static void text(czstring s)
{
	emit(std::string(5, ' ') + s);
}

// A label/value probe line.
static void probe(czstring label, const std::string &edited)
{
	std::string line;
	int lab = (int)std::strlen(label);
	line.append(30 - lab, ' ');
	line += label;              // ends at column 30
	line += ' ';                // column 31
	line += '>';                // column 32
	line.append(28 - (int)edited.size(), ' ');
	line += edited;             // ends at column 60
	line += '<';                // column 61
	emit(line);
}

// A %EDITC line, printed through prtTxt like RPGVERIFY4 does.
static void editcLine(czstring label, const std::string &edited)
{
	emit(std::string(5, ' ') + label + edited + "<");
}

////////////////////////////////////////////////////////////////////////////////
static void section_a()
{
	text("SECTION A: digit grouping, edit code 1, widths 1-9");
	probe("A1 width 1  code 1", EDITC(Zoned<1,0>(5), '1'));
	probe("A2 width 2  code 1", EDITC(Zoned<2,0>(45), '1'));
	probe("A3 width 3  code 1", EDITC(Zoned<3,0>(345), '1'));
	probe("A4 width 4  code 1", EDITC(Zoned<4,0>(2345), '1'));
	probe("A5 width 5  code 1", EDITC(Zoned<5,0>(12345), '1'));
	probe("A6 width 6  code 1", EDITC(Zoned<6,0>(123456), '1'));
	probe("A7 width 7  code 1", EDITC(Zoned<7,0>(1234567), '1'));
	probe("A8 width 8  code 1", EDITC(Zoned<8,0>(12345678), '1'));
	probe("A9 width 9  code 1", EDITC(Zoned<9,0>(123456789), '1'));
}

static void section_b()
{
	text("SECTION B: zero balance, 6,0 and 6,2 fields holding zero");
	Zoned<6,0> z60(0);
	Zoned<6,2> z62(__D("0.00"));
	probe("B1 zero 6,0 code 1",  EDITC(z60, '1'));
	probe("B2 zero 6,0 code 2",  EDITC(z60, '2'));
	probe("B3 zero 6,0 code 3",  EDITC(z60, '3'));
	probe("B4 zero 6,0 code 4",  EDITC(z60, '4'));
	probe("B5 zero 6,0 code A",  EDITC(z60, 'A'));
	probe("B6 zero 6,0 code B",  EDITC(z60, 'B'));
	probe("B7 zero 6,0 code J",  EDITC(z60, 'J'));
	probe("B8 zero 6,0 code N",  EDITC(z60, 'N'));
	probe("B9 zero 6,2 code 1",  EDITC(z62, '1'));
	probe("B10 zero 6,2 code 2", EDITC(z62, '2'));
	probe("B11 zero 6,2 code 3", EDITC(z62, '3'));
	probe("B12 zero 6,2 code J", EDITC(z62, 'J'));
}

static void section_c()
{
	text("SECTION C: sign placement on -.125 (7,3) and -125 (3,0)");
	Zoned<7,3> v73n(__D("-0.125"));
	Zoned<3,0> v30n(-125);
	probe("C1 -.125 7,3 code A",  EDITC(v73n, 'A'));
	probe("C2 -.125 7,3 code C",  EDITC(v73n, 'C'));
	probe("C3 -.125 7,3 code J",  EDITC(v73n, 'J'));
	probe("C4 -.125 7,3 code L",  EDITC(v73n, 'L'));
	probe("C5 -.125 7,3 code N",  EDITC(v73n, 'N'));
	probe("C6 -.125 7,3 code P",  EDITC(v73n, 'P'));
	probe("C7 -125 3,0 code A",   EDITC(v30n, 'A'));
	probe("C8 -125 3,0 code C",   EDITC(v30n, 'C'));
	probe("C9 -125 3,0 code J",   EDITC(v30n, 'J'));
	probe("C10 -125 3,0 code L",  EDITC(v30n, 'L'));
	probe("C11 -125 3,0 code N",  EDITC(v30n, 'N'));
	probe("C12 -125 3,0 code P",  EDITC(v30n, 'P'));
}

static void section_d()
{
	text("SECTION D: asterisk fill and floating currency");
	Zoned<7,2> v72(__D("12345.67"));
	Zoned<6,0> z60(0);
	Zoned<6,2> z62(__D("0.00"));
	Zoned<7,3> v73n(__D("-0.125"));
	Zoned<7,2> sales(__D("-12345.67"));
	Zoned<8,2> salary(__D("123456.78"));

	editcLine("D1  1 astfill  12345.67  >", EDITC(v72, '1', '*'));
	editcLine("D2  1 astfill  0 (6,0)   >", EDITC(z60, '1', '*'));
	editcLine("D3  1 astfill  0 (6,2)   >", EDITC(z62, '1', '*'));
	editcLine("D4  J astfill  -.125     >", EDITC(v73n, 'J', '*'));
	editcLine("D5  N astfill  -.125     >", EDITC(v73n, 'N', '*'));
	editcLine("D6  1 cursym   12345.67  >", EDITC(v72, '1', '$'));
	editcLine("D7  1 cursym   0 (6,0)   >", EDITC(z60, '1', '$'));
	editcLine("D8  J cursym   -.125     >", EDITC(v73n, 'J', '$'));
	editcLine("D9  N cursym   -.125     >", EDITC(v73n, 'N', '$'));
	editcLine("D10 K cursym   -12345.67 >", EDITC(sales, 'K', '$'));
	editcLine("D11 1 astfill  123456.78 >", EDITC(salary, '1', '*'));
}

static void section_e()
{
	text("SECTION E: DDS examples from EDTCDE");
	probe("E1 PRICE 5,2 EDTCDE(J)", EDITC(Zoned<5,2>(__D("-123.45")), 'J'));
	editcLine("E2 SALES  7,2 EDTCDE(K $) >",
		EDITC(Zoned<7,2>(__D("-12345.67")), 'K', '$'));
	editcLine("E3 SALARY 8,2 EDTCDE(1 *) >",
		EDITC(Zoned<8,2>(__D("123456.78")), '1', '*'));
}

static void section_f()
{
	text("SECTION F: edit words");
	Zoned<7,0> e70(1234567), e70s(35), e70z(0), e70n(-35), e70d(1230576);
	Zoned<7,2> e72(__D("12345.67")), e72n(__D("-12345.67"));
	Zoned<7,2> e72s(__D("0.05")), e72t(__D("0.07")), e72z(__D("0.00"));
	Zoned<7,2> e72a(__D("1357.92"));

	probe("F1  7,0 1234567 no stop",  EDITWRD(e70,  "       "));
	probe("F2  7,0 35 no stop",       EDITWRD(e70s, "       "));
	probe("F3  7,0 35 stop at units", EDITWRD(e70s, "      0"));
	probe("F4  7,0 0 stop at units",  EDITWRD(e70z, "      0"));
	probe("F5  7,0 0 stop pre-units", EDITWRD(e70z, "     0 "));
	probe("F6  7,2 12345.67 commas",  EDITWRD(e72,  "  ,  0.  "));
	probe("F7  7,2 0.07 commas",      EDITWRD(e72t, "  ,  0.  "));
	probe("F8  7,2 0.00 commas",      EDITWRD(e72z, "  ,  0.  "));
	probe("F9  7,2 -12345.67 CR",     EDITWRD(e72n, "  ,  0.  CR"));
	probe("F10 7,2 12345.67 CR",      EDITWRD(e72,  "  ,  0.  CR"));
	probe("F11 7,2 -12345.67 minus",  EDITWRD(e72n, "  ,  0.  -"));
	probe("F12 7,2 12345.67 minus",   EDITWRD(e72,  "  ,  0.  -"));
	probe("F13 7,0 -35 minus nostop", EDITWRD(e70n, "       -"));
	probe("F14 7,2 1357.92 astfill",  EDITWRD(e72a, "  ,  *.  "));
	probe("F15 7,2 0.00 astfill",     EDITWRD(e72z, "  ,  *.  "));
	probe("F16 7,0 35 astfill",       EDITWRD(e70s, "      *"));
	probe("F17 7,2 12345.67 float $", EDITWRD(e72,  "    $0.  "));
	probe("F18 7,2 0.05 float $",     EDITWRD(e72s, "    $0.  "));
	probe("F19 7,2 0.00 float $",     EDITWRD(e72z, "    $0.  "));
	probe("F20 7,2 12345.67 fixed $", EDITWRD(e72,  "$    0.  "));
	probe("F21 7,2 0.05 fixed $",     EDITWRD(e72s, "$    0.  "));
	probe("F22 7,2 12345.67 $comma",  EDITWRD(e72,  "  ,  $0.  "));
	probe("F23 7,0 1234567 amps",     EDITWRD(e70,  "   &  &  "));
	probe("F24 7,0 1230576 consts",   EDITWRD(e70d, "  0/  /  "));
}

static void generate(czstring path)
{
	out = std::fopen(path, "w");
	if (out == NULL) {
		std::fprintf(stderr, "FAIL: cannot write %s\n", path);
		++failures;
		return;
	}

	// The HEAD record: two constants ending at columns 26 and 43.
	std::string head(4, ' ');
	head += "RPGVERIFY4 EDIT CODE /";   // ends at column 26
	head += "  ";
	head += "EDIT WORD PROBE";          // ends at column 43
	emit(head);

	section_a();
	section_b();
	section_c();
	section_d();
	section_e();
	section_f();
	text("=== DONE ===");

	std::fclose(out);
	out = NULL;
}

////////////////////////////////////////////////////////////////////////////////
static void rstrip(char *s)
{
	size_t n = std::strlen(s);
	while (n && (s[n-1] == '\n' || s[n-1] == '\r' || s[n-1] == ' '))
		s[--n] = '\0';
}

static bool compare(czstring actual_path, czstring expected_path)
{
	FILE *fa = std::fopen(actual_path, "r");
	FILE *fe = std::fopen(expected_path, "r");
	if (fa == NULL) {
		std::fprintf(stderr, "FAIL: cannot open %s\n", actual_path);
		if (fe) std::fclose(fe);
		return false;
	}
	if (fe == NULL) {
		std::fprintf(stderr, "FAIL: cannot open IBM i reference %s\n", expected_path);
		std::fclose(fa);
		return false;
	}

	bool equal = true;
	int lineno = 0, diffs = 0;
	char la[512], le[512];
	for (;;) {
		char *ra = std::fgets(la, sizeof(la), fa);
		char *re = std::fgets(le, sizeof(le), fe);
		++lineno;
		if (ra == NULL && re == NULL)
			break;
		if (ra == NULL || re == NULL) {
			std::fprintf(stderr, "FAIL: report length differs at line %d\n", lineno);
			equal = false;
			break;
		}
		rstrip(la);
		rstrip(le);
		if (std::strcmp(la, le) != 0) {
			std::fprintf(stderr,
				"DIFF line %d\n  IBM i : [%s]\n  ours  : [%s]\n", lineno, le, la);
			equal = false;
			++diffs;
		}
	}
	if (diffs)
		std::fprintf(stderr, "\n%d line(s) differ from the IBM i reference.\n", diffs);

	std::fclose(fa);
	std::fclose(fe);
	return equal;
}

int main()
{
	const char *actual   = "rpgverify4-output.txt";
	const char *expected = I2CLASS_ORACLES_DIR "/RPGVERIFY4_EXCEPT.txt";

	generate(actual);
	if (!compare(actual, expected))
		++failures;

	if (failures == 0) {
		std::printf("Output matches the IBM i RPGVERIFY4 reference exactly.\n");
		return 0;
	}
	std::printf("%d check(s) failed against the IBM i reference.\n", failures);
	return 1;
}
