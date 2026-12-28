# tests/ibmi

Sources that are built and run on IBM i. Everything under `tests/` that is portable also builds with CMake
(see the top-level `CMakeLists.txt`); the items here need a 5250/QSH session.

| Item | What |
|---|---|
| `s0/` | Toolchain probes (alias templates, surface, C++11 feature matrix); see `s0/README.md`. |
| `rfile400_smoke.cpp`, `i2class1.cpp` | Native file access smoke tests. |
| `../char_format_check.cpp` | **Run on IBM i** to confirm `Zoned<>`/`Packed<>::toString()` matches `%CHAR`; steps below. |

## char_format_check on IBM i

The test compares `toString()` with the captured IBM i output in `tests/oracles/RPGVERIFY6_EXCEPT.txt`
and, once it exists, `RPGVERIFY7_EXCEPT.txt`. It is written in the C++98 style ILE C++ accepts.

1. **Rebuild the I2CLASS service program**: `RPGTypes.cpp` changed (`zonedFormat` gained a `leadingZero` flag), so run
   `makei build` (or your usual build) in the project folder first. Without this the program below binds to
   the old library and fails with the old behaviour.
2. Compile, bind and run (adjust the path; same shape as the S0 probes, note `OPTION(*DUPPROC)` on `CRTPGM`):

```
CRTCPPMOD MODULE(I2CLASS/CHARFMT) SRCSTMF('/home/ACLARK/git/i2class-cpp/tests/char_format_check.cpp')
          INCDIR('/home/ACLARK/git/i2class-cpp/src' '/home/ACLARK/git/i2class-cpp/src/compat'
                 '/home/ACLARK/git/i2class-cpp/src/file' '/home/ACLARK/git/i2class-cpp/src/file/ibmi')
          LANGLVL(*EXTENDED0X) OPTION(*EVENTF *SHOWUSR) OUTPUT(*PRINT)
CRTPGM PGM(I2CLASS/CHARFMT) MODULE(I2CLASS/CHARFMT) BNDSRVPGM(I2CLASS/I2CLASS) ACTGRP(*NEW) OPTION(*DUPPROC)
CALL PGM(I2CLASS/CHARFMT) PARM('/home/ACLARK/git/i2class-cpp/tests/oracles')
```

Expected last line: `27 case(s) checked, 10 from predictions, 0 failure(s)` (the 17 `oracle` lines come from
RPGVERIFY6, the 10 `pred` lines are the non-zero fractions). Any `DIFF` line shows actual and expected text;
send me those. The predictions are unverified on IBM i until `RPGVERIFY7` has been run (see below).

## RPGVERIFY7 (non-zero fractions)

Run `tests/oracles/RPGVERIFY7.rpgle` the same way as the other oracles (`CRTBNDRPG`, `CALL`, `WRKSPLF`) and save
the spool output as `tests/oracles/RPGVERIFY7_EXCEPT.txt`. The next `char_format_check` run then replaces the
10 predictions with real oracle lines. If RPG disagrees with a prediction (for example `.50` vs `0.50`), the
test will show a `DIFF oracle` line and the formatter gets corrected.
