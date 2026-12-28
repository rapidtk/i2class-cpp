// Conformance check: the text of Zoned<>/Packed<>::toString() against what IBM i's %CHAR returns.
//
// The IBM i output is the oracle: tests/oracles/RPGVERIFY6_EXCEPT.txt (extreme values of every
// zoned and packed shape) and, once captured, RPGVERIFY7_EXCEPT.txt (non-zero values below one).
// RPG's %CHAR prints the shortest exact text with NO zero before the decimal point (".05",
// "-.99999", ".00") and "0" only for a zero with no fractional digits.
//
// Cases listed with a predicted text are used only for lines absent from the oracle files; they are
// marked "pred" in the report and are replaced by real oracle lines as soon as RPGVERIFY7_EXCEPT.txt
// exists.
//
// Builds on MSVC, GCC and IBM ILE C++ (C++98 style on purpose: no lambdas, no range-for, no
// std::to_string -- see docs/notes/compiler-and-toolchain-notes.md in the izclass-mef umbrella).
// Run:  char_format_check [path-to-oracles-directory]
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "RPGTypes.h"

#ifndef I2CLASS_ORACLES_DIR
#define I2CLASS_ORACLES_DIR "tests/oracles"
#endif

static std::vector<std::string> expectedLines;
static int failures = 0;
static int checked = 0;
static int predicted = 0;

static std::string trim(const std::string &s)
{
	size_t b = 0;
	size_t e = s.size();
	while (b < e && (s[b] == ' ' || s[b] == '\t'))
		++b;
	while (e > b && (s[e-1] == ' ' || s[e-1] == '\t' || s[e-1] == '\r' || s[e-1] == '\n'))
		--e;
	return s.substr(b, e - b);
}

// Loads the lines of an oracle file; a missing file is not an error (RPGVERIFY7 may not exist yet).
static bool loadOracle(const std::string &path)
{
	FILE *fp = fopen(path.c_str(), "r");
	if (!fp)
		return false;
	char buf[512];
	while (fgets(buf, sizeof(buf), fp))
		expectedLines.push_back(trim(buf));
	fclose(fp);
	return true;
}

static std::string lineFor(const char *label, const std::string &text)
{
	char len[16];
	sprintf(len, "%d", static_cast<int>(text.size()));
	return std::string(label) + " >" + text + "< len=" + len;
}

// Finds the oracle line that starts with "<label> >", or an empty string.
static std::string findOracle(const char *label)
{
	std::string prefix = std::string(label) + " >";
	for (size_t i = 0; i < expectedLines.size(); ++i)
		if (expectedLines[i].compare(0, prefix.size(), prefix) == 0)
			return expectedLines[i];
	return std::string();
}

static void checkCase(const char *label, const std::string &text, const char *predictedText)
{
	std::string actual = lineFor(label, text);
	std::string oracle = findOracle(label);
	std::string expected;
	const char *source;
	if (!oracle.empty())
	{
		expected = oracle;
		source = "oracle";
	}
	else if (predictedText)
	{
		expected = lineFor(label, predictedText);
		source = "pred";
		++predicted;
	}
	else
	{
		std::printf("MISS %s: no oracle line and no prediction\n", label);
		++failures;
		return;
	}
	++checked;
	if (actual == expected)
		std::printf("ok   %-6s %s\n", source, actual.c_str());
	else
	{
		std::printf("DIFF %-6s actual   [%s]\n                  expected [%s]\n", source, actual.c_str(), expected.c_str());
		++failures;
	}
}

#define ZCASE(label, D, S, value) { Zoned<D, S> x; x = value; checkCase(label, x.toString(), 0); }
#define PCASE(label, D, S, value) { Packed<D, S> x; x = value; checkCase(label, x.toString(), 0); }
#define ZPRED(label, D, S, value, text) { Zoned<D, S> x; x = value; checkCase(label, x.toString(), text); }
#define PPRED(label, D, S, value, text) { Packed<D, S> x; x = value; checkCase(label, x.toString(), text); }

int main(int argc, char **argv)
{
	std::string dir = argc > 1 ? argv[1] : I2CLASS_ORACLES_DIR;
	if (!loadOracle(dir + "/RPGVERIFY6_EXCEPT.txt"))
	{
		std::printf("FAIL: cannot open %s/RPGVERIFY6_EXCEPT.txt\n", dir.c_str());
		return 2;
	}
	loadOracle(dir + "/RPGVERIFY7_EXCEPT.txt");

	// ---- RPGVERIFY6: extreme values ----
	ZCASE("Z(1:0) n", 1, 0, -9);
	ZCASE("Z(1:0) z", 1, 0, 0);
	ZCASE("Z(5:0) n", 5, 0, -99999);
	ZCASE("Z(5:0) z", 5, 0, 0);
	ZCASE("Z(5:2) n", 5, 2, -999.99);
	ZCASE("Z(5:2) z", 5, 2, 0);
	ZCASE("Z(7:2) n", 7, 2, -99999.99);
	ZCASE("Z(7:2) z", 7, 2, 0);
	ZCASE("Z(7:2) c", 7, 2, -42.00);
	ZCASE("Z(5:5) n", 5, 5, -0.99999);
	ZCASE("Z(5:5) z", 5, 5, 0);
	PCASE("P(5:0) n", 5, 0, -99999);
	PCASE("P(5:0) z", 5, 0, 0);
	PCASE("P(5:2) n", 5, 2, -999.99);
	PCASE("P(5:2) z", 5, 2, 0);
	PCASE("P(15:5) n", 15, 5, -9999999999.99999);
	PCASE("P(15:5) z", 15, 5, 0);

	// ---- RPGVERIFY7: non-zero values below one (predicted until RPGVERIFY7_EXCEPT.txt exists) ----
	ZPRED("Z(5:2) v=0.05", 5, 2, 0.05, ".05");
	ZPRED("Z(5:2) v=-0.05", 5, 2, -0.05, "-.05");
	ZPRED("Z(5:2) v=0.5", 5, 2, 0.5, ".50");
	ZPRED("Z(5:2) v=1", 5, 2, 1, "1.00");
	ZPRED("Z(7:2) v=12.5", 7, 2, 12.5, "12.50");
	ZPRED("Z(5:0) v=7", 5, 0, 7, "7");
	ZPRED("Z(5:5) v=0.00001", 5, 5, 0.00001, ".00001");
	PPRED("P(5:2) v=0.05", 5, 2, 0.05, ".05");
	PPRED("P(5:2) v=-0.05", 5, 2, -0.05, "-.05");
	PPRED("P(15:5) v=1.5", 15, 5, 1.5, "1.50000");

	std::printf("%d case(s) checked, %d from predictions, %d failure(s)\n", checked, predicted, failures);
	return failures == 0 ? 0 : 1;
}
