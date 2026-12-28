      // ============================================================
      // RPGVERIFY7 -- %CHAR of non-zero numeric values below one, and
      // values whose integer part is short. RPGVERIFY6 showed RPG prints
      // no zero before the decimal point (".00", "-.99999"); this checks
      // the same holds for ordinary non-zero fractions and that small
      // integers print with no padding.
      //
      // Prediction (what tests/char_format_check.cpp assumes until this
      // output is captured): .05  -.05  .50  1.00  12.50  7  .00001
      //
      // Compile: CRTBNDRPG PGM(RPGVERIFY7)
      //   SRCSTMF('/home/ACLARK/git/i2class-cpp/tests/oracles/
      //   RPGVERIFY7.rpgle')
      // Run:     CALL RPGVERIFY7, then WRKSPLF to inspect QSYSPRT.
      // Save the spool output as tests/oracles/RPGVERIFY7_EXCEPT.txt.
      // ============================================================

       dcl-f qsysprt printer(132);

       dcl-s prtTxt char(120);
       dcl-s v varchar(40);

       dcl-s za zoned(5:2) inz(0.05);
       dcl-s zb zoned(5:2) inz(-0.05);
       dcl-s zc zoned(5:2) inz(0.5);
       dcl-s zd zoned(5:2) inz(1);
       dcl-s ze zoned(7:2) inz(12.5);
       dcl-s zf zoned(5:0) inz(7);
       dcl-s zg zoned(5:5) inz(0.00001);
       dcl-s pa packed(5:2) inz(0.05);
       dcl-s pb packed(5:2) inz(-0.05);
       dcl-s pc packed(15:5) inz(1.5);

       except HEAD;

       v = %char(za);
       prtTxt = 'Z(5:2) v=0.05 >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(zb);
       prtTxt = 'Z(5:2) v=-0.05 >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(zc);
       prtTxt = 'Z(5:2) v=0.5 >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(zd);
       prtTxt = 'Z(5:2) v=1 >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(ze);
       prtTxt = 'Z(7:2) v=12.5 >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(zf);
       prtTxt = 'Z(5:0) v=7 >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(zg);
       prtTxt = 'Z(5:5) v=0.00001 >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(pa);
       prtTxt = 'P(5:2) v=0.05 >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(pb);
       prtTxt = 'P(5:2) v=-0.05 >' + v + '< len=' + %char(%len(v));
       except TEXT;
       v = %char(pc);
       prtTxt = 'P(15:5) v=1.5 >' + v + '< len=' + %char(%len(v));
       except TEXT;

       prtTxt = '=== DONE ===';
       except TEXT;
       *inlr = *on;

      //*.. 1 ...+... 2 ...+... 3 ...+... 4 ...+... 5 ...+... 6 ...+... 7
      //OFilename++DF..N01N02N03Excnam++++B++A++Sb+Sa+
      //O..............N01N02N03Field+++++++++YB.End++PConstant/editword+++

     OQSYSPRT   E            HEAD           1
     O                                           30 'RPGVERIFY7 %CHAR < 1'
     OQSYSPRT   E            TEXT           1
     O                       prtTxt             125
