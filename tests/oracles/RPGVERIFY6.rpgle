      // ============================================================
      // RPGVERIFY6 -- empirical probes for the length of %CHAR(numeric).
      //
      // Why: the converter types %CHAR(x) as a varying string and needs
      // its maximum length. The working assumption is
      //   digits + 1 (sign) + 1 (decimal point, only if scale > 0)
      // and it may be one short when scale = digits, because the result
      // then has a leading zero ("-0.99999"). This program prints the
      // actual text and %LEN of %CHAR(x) for the extreme values of each
      // type, so the rule can be checked and, if needed, corrected.
      //
      // Variable suffixes: n = most negative (or maximum for unsigned),
      //                    z = zero, c = the value used by CONFTYPES.
      // Values are printed between > and < so a leading blank or sign
      // is visible in QSYSPRT.
      //
      // Compile: CRTBNDRPG PGM(RPGVERIFY6)
      //   SRCSTMF('/home/ACLARK/git/i2class-cpp/tests/oracles/
      //   RPGVERIFY6.rpgle')
      // Run:     CALL RPGVERIFY6, then WRKSPLF to inspect QSYSPRT.
      // Save the spool output as tests/oracles/RPGVERIFY6_EXCEPT.txt.
      // ============================================================

       dcl-f qsysprt printer(132);

       dcl-s prtTxt char(120);
       dcl-s v varchar(40);

      // zoned
       dcl-s z1n zoned(1:0) inz(-9);
       dcl-s z1z zoned(1:0) inz(0);
       dcl-s z50n zoned(5:0) inz(-99999);
       dcl-s z50z zoned(5:0) inz(0);
       dcl-s z52n zoned(5:2) inz(-999.99);
       dcl-s z52z zoned(5:2) inz(0);
       dcl-s z72n zoned(7:2) inz(-99999.99);
       dcl-s z72z zoned(7:2) inz(0);
       dcl-s z72c zoned(7:2) inz(-42.00);
       dcl-s z55n zoned(5:5) inz(-0.99999);
       dcl-s z55z zoned(5:5) inz(0.0);

      // packed
       dcl-s p50n packed(5:0) inz(-99999);
       dcl-s p50z packed(5:0) inz(0);
       dcl-s p52n packed(5:2) inz(-999.99);
       dcl-s p52z packed(5:2) inz(0);
       dcl-s p155n packed(15:5) inz(-9999999999.99999);
       dcl-s p155z packed(15:5) inz(0);

      // integer and unsigned (declared by digits)
       dcl-s i3 int(3) inz(-128);
       dcl-s i5 int(5) inz(-32768);
       dcl-s i10 int(10) inz(-2147483648);
       dcl-s i20 int(20) inz(-9223372036854775807);
       dcl-s u3 uns(3) inz(255);
       dcl-s u10 uns(10) inz(4294967295);

       except HEAD;
       prtTxt = 'SECTION A: zoned';
       except TEXT;

       v = %char(z1n);
       prtTxt = 'Z(1:0) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(z1z);
       prtTxt = 'Z(1:0) z >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(z50n);
       prtTxt = 'Z(5:0) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(z50z);
       prtTxt = 'Z(5:0) z >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(z52n);
       prtTxt = 'Z(5:2) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(z52z);
       prtTxt = 'Z(5:2) z >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(z72n);
       prtTxt = 'Z(7:2) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(z72z);
       prtTxt = 'Z(7:2) z >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(z72c);
       prtTxt = 'Z(7:2) c >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(z55n);
       prtTxt = 'Z(5:5) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(z55z);
       prtTxt = 'Z(5:5) z >' + v + '< len=' + %char(%len(v));
       except TEXT;

       prtTxt = 'SECTION B: packed';
       except TEXT;
       v = %char(p50n);
       prtTxt = 'P(5:0) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(p50z);
       prtTxt = 'P(5:0) z >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(p52n);
       prtTxt = 'P(5:2) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(p52z);
       prtTxt = 'P(5:2) z >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(p155n);
       prtTxt = 'P(15:5) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(p155z);
       prtTxt = 'P(15:5) z >' + v + '< len=' + %char(%len(v));
       except TEXT;

       prtTxt = 'SECTION C: integer and unsigned';
       except TEXT;
       v = %char(i3);
       prtTxt = 'I(3) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(i5);
       prtTxt = 'I(5) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(i10);
       prtTxt = 'I(10) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(i20);
       prtTxt = 'I(20) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(u3);
       prtTxt = 'U(3) n >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(u10);
       prtTxt = 'U(10) n >' + v + '< len=' + %char(%len(v));
       except TEXT;

      // %LEN applied directly to the expression, without the variable v
       prtTxt = 'SECTION D: %LEN(%CHAR(x)) directly';
       except TEXT;
       prtTxt = 'Z(5:0) n len=' + %char(%len(%char(z50n)));
       except TEXT;
       prtTxt = 'P(15:5) n len=' + %char(%len(%char(p155n)));
       except TEXT;

       prtTxt = '=== DONE ===';
       except TEXT;
       *inlr = *on;

      //*.. 1 ...+... 2 ...+... 3 ...+... 4 ...+... 5 ...+... 6 ...+... 7
      //OFilename++DF..N01N02N03Excnam++++B++A++Sb+Sa+
      //O..............N01N02N03Field+++++++++YB.End++PConstant/editword+++

     OQSYSPRT   E            HEAD           1
     O                                           30 'RPGVERIFY6 %CHAR LEN'
     OQSYSPRT   E            TEXT           1
     O                       prtTxt             125
