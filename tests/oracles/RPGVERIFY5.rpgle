      // ============================================================
      // RPGVERIFY5 -- empirical probes for edit code Y.
      //
      // Values are printed between > and < so suppressed leading zeroes,
      // inserted slashes, and trailing blanks are visible in QSYSPRT.
      //
      // Compile: CRTBNDRPG PGM(RPGVERIFY5)
      //   SRCSTMF('/home/ACLARK/git/i2class-cpp/tests/oracles/
      //   RPGVERIFY5.rpgle')
      // Run:     CALL RPGVERIFY5, then WRKSPLF to inspect QSYSPRT.
      //
      // Y is a valid simple edit code for 3- to 9-digit date fields. W2 in
      // the reference table is a footnote marker, not an edit code W.
      // https://www.ibm.com/docs/en/i/7.4.0?topic=e-edtcde-display-files
      // ============================================================

       dcl-f qsysprt printer(132);

       dcl-s prtTxt char(120);

      // One value at each width whose W/Y pattern is documented or implied.
       dcl-s d3 zoned(3:0) inz(125);
       dcl-s d5 zoned(5:0) inz(12345);
       dcl-s d6 zoned(6:0) inz(123456);
       dcl-s d7 zoned(7:0) inz(1234567);
       dcl-s d8 zoned(8:0) inz(12345678);

            except HEAD;
            prtTxt = 'SECTION A: Y in O-specs by field width';
       except TEXT;
            except Y3;
            except Y5;
            except Y6;
            except Y7;
            except Y8;

            prtTxt = 'SECTION B: %EDITC Y by field width';
       except TEXT;
            prtTxt = 'Y3 >' + %editc(d3:'Y') + '<';
            except TEXT;
            prtTxt = 'Y5 >' + %editc(d5:'Y') + '<';
            except TEXT;
            prtTxt = 'Y6 >' + %editc(d6:'Y') + '<';
            except TEXT;
            prtTxt = 'Y7 >' + %editc(d7:'Y') + '<';
            except TEXT;
            prtTxt = 'Y8 >' + %editc(d8:'Y') + '<';
            except TEXT;

            prtTxt = '=== DONE ===';
       except TEXT;
       *inlr = *on;

      //*.. 1 ...+... 2 ...+... 3 ...+... 4 ...+... 5 ...+... 6 ...+... 7
      //OFilename++DF..N01N02N03Excnam++++B++A++Sb+Sa+
      //O..............N01N02N03Field+++++++++YB.End++PConstant/editword+++

     OQSYSPRT   E            HEAD           1
     O                                           30 'RPGVERIFY5 W/Y EDIT CODES'
     OQSYSPRT   E            TEXT           1
     O                       prtTxt             125

     OQSYSPRT   E            Y3             1
     O                                           30 'Y width 3 (125)'
     O                                           32 '>'
     O                       d3            Y     60
     O                                           61 '<'

     OQSYSPRT   E            Y5             1
     O                                           30 'Y width 5 (12345)'
     O                                           32 '>'
     O                       d5            Y     60
     O                                           61 '<'

     OQSYSPRT   E            Y6             1
     O                                           30 'Y width 6 (123456)'
     O                                           32 '>'
     O                       d6            Y     60
     O                                           61 '<'

     OQSYSPRT   E            Y7             1
     O                                           30 'Y width 7 (1234567)'
     O                                           32 '>'
     O                       d7            Y     60
     O                                           61 '<'

     OQSYSPRT   E            Y8             1
     O                                           30 'Y width 8 (12345678)'
     O                                           32 '>'
     O                       d8            Y     60
     O                                           61 '<'
