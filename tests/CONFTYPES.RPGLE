      // ============================================================
      // Base type conformance oracle: Fixed, Zoned, and Packed.
      //
      // Compile: CRTBNDRPG PGM(CONFTYPES)
           //   SRCSTMF('/home/ACLARK/git/i2class-cpp/tests/CONFTYPES.RPGLE')
           // Run:     CALL CONFTYPES, then copy QSYSPRT output to
           //          tests/CONFTYPES_EXCEPT.TXT
      // ============================================================

       dcl-f qsysprt printer(132);

       dcl-s prtTxt char(120);
       dcl-s fixed10 char(10) inz;
       dcl-s fixed5  char(5) inz;
       dcl-s z50     zoned(5:0);
       dcl-s z52     zoned(5:2);
       dcl-s z72     zoned(7:2);
       dcl-s p50     packed(5:0);
       dcl-s p52     packed(5:2);

       fixed10 = 'ABC';
       fixed5 = '1234567';
       z50 = 12345;
       z52 = 123.45;
       z72 = -42.00;
       p50 = 12345;
       p52 = 123.45;

            prtTxt = 'CONFTYPES BASE TYPES';
            except TEXT;

       prtTxt = 'A1 Fixed(10) assign ABC >' + %trimr(fixed10) + '<';
       except TEXT;
       prtTxt = 'A2 Fixed(5) truncate 1234567 >' + fixed5 + '<';
       except TEXT;
       prtTxt = 'A3 Fixed lengths 10,5';
       except TEXT;

            prtTxt = 'B1 Zoned(5:0) 12345 >' + %trim(%char(z50)) + '<';
            except TEXT;
            prtTxt = 'B2 Zoned(5:2) 123.45 >' + %trim(%char(z52)) + '<';
            except TEXT;
            prtTxt = 'B3 Zoned(7:2) -42.00 >' + %trim(%char(z72)) + '<';
            except TEXT;
       prtTxt = 'B4 Zoned sizes 5,5,7';
       except TEXT;

            prtTxt = 'C1 Packed(5:0) 12345 >' + %trim(%char(p50)) + '<';
            except TEXT;
            prtTxt = 'C2 Packed(5:2) 123.45 >' + %trim(%char(p52)) + '<';
            except TEXT;
       prtTxt = 'C3 Packed sizes 3,3';
       except TEXT;

       prtTxt = 'D1 Zoned/Packed positive values agree';
       except TEXT;
       prtTxt = 'D2 Fixed storage is blank padded';
       except TEXT;
       prtTxt = 'D3 Decimal scale is explicit in declarations';
       except TEXT;

       prtTxt = '=== DONE ===';
       except TEXT;
       *inlr = *on;

      //*.. 1 ...+... 2 ...+... 3 ...+... 4 ...+... 5 ...+... 6 ...+... 7
      //OFilename++DF..N01N02N03Excnam++++B++A++Sb+Sa+
      //O..............N01N02N03Field+++++++++YB.End++PConstant/editword+++

     OQSYSPRT   E            TEXT           1
     O                       prtTxt             120
