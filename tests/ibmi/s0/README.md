# S0: IBM i toolchain check

Roadmap step S0 (`docs/iz2class-roadmap.md` in the izclass-mef umbrella). It answers one question
before the runtime surface is designed: **does ILE C++ (`LANGLVL(*EXTENDED0X)`) accept what the
generated code will rely on?** Windows (MSVC) results are already known and recorded below; only the
IBM i column is open.

## Probes

| File | Tests | Pass criterion |
|---|---|---|
| `s0_alias_templates.cpp` | The `rpg::` surface built from C++98 using-declarations (`using ::Fixed;`) and `typedef`, checked with `static_assert`/a local `SameType`, as member types and template arguments. (Name kept from the first version, which tried alias templates and failed, see Results.) | compiles, links, prints `S0-1 PASS` |
| `s0_surface_conftypes.cpp` | `CONFTYPES` written only against `iz::lang::rpg::*` (`RpgSurfaceProbe.h`), including `PrinterFile`/`PrinterRecord` mapped to `RfileOspec`/`RrecordOspec` on IBM i | spool file QSYSPRT equals `tests/CONFTYPES_EXCEPT.txt` line for line |
| `s0_cpp11_features.cpp` | C++11 feature matrix: 17 default-on blocks (`auto`, `enum class`, `nullptr`, `constexpr`, `>>`, `decltype`, `std::map`, `explicit operator bool`, `long long`, ...) and 14 known-failing blocks behind `TRY_KNOWN_FAIL` | every default block prints `ok` (no `DEFINE` needed) |

## IBM i results

**Run 1 (2026-12-28, 5770WDS V7R4M0, `*EXTENDED0X`, `DEFINE(__IBMCPP_TR1__)`) of the first `s0_alias_templates.cpp`: FAIL, as a compiler limitation, not a probe typo.**

- `using X = T;` is rejected, **even non-template** (`using Indicator = ::Indicator;` gives `CZP0064 ";" was expected but "=" was found`). Alias templates are therefore impossible; everything that named `rpg::Fixed` then failed (`CZP0130`).
- `std::is_same` is not declared, even with `<type_traits>` included and `__IBMCPP_TR1__` defined (TR1-style header). The probe no longer uses `<type_traits>`.
- No error was reported inside `i2class-cpp`'s own headers.

The probe and `RpgSurfaceProbe.h` were rewritten around using-declarations and `typedef` (not yet run on IBM i). Details: `docs/notes/compiler-and-toolchain-notes.md` in the umbrella repo.

**Run 2 (2026-12-28), revised `s0_alias_templates.cpp` (using-declarations + `typedef`, no `__IBMCPP_TR1__`): PASS.** Output: `S0-1 INFO: sizeof(Record)=32` and `S0-1 PASS`. The `CRTPGM` step first failed with "Definition supplied multiple times for symbol `__nw__FUiPv`"; `OPTION(*DUPPROC)` on `CRTPGM` fixes it (known issue, see the toolchain notes and the command below). Note `sizeof(Record)` is 32 on IBM i vs 36 on MSVC: padding/packed-decimal sizes differ, so records that must match file layouts need `#pragma pack(1)` plus `static_assert`ed sizes.

**Run 5 (2026-12-28), probe 3 v2 compile with `__IBMCPP_TR1__` defined: FAILED, 5 errors, all genuine.** Raw string literals (`CZP0063`), `std::vector<int> v = {1,2,3}` (`CZP0227`, no `initializer_list`), `std::to_string`, `std::array`, `std::move` (`CZP0130` not declared, even with TR1 defined). Without the define, `#include <array>` alone gives `CZP0859` (must define `__IBMCPP_TR1__`). Compiled with no error: `>>`, `decltype`, `std::map`, `std::pair`, `explicit operator bool`, iterator loops, `auto` = iterator, `long long`. **The standard library is pre-C++11.** The probe now puts all five behind `TRY_KNOWN_FAIL` and no longer includes `<array>` by default, so the default build needs no `DEFINE` at all. **Re-run once more as S0FEAT** (no defines, no `BNDSRVPGM`): it should compile and print `ok` for 17 blocks, which verifies run-time behaviour of the passing features.

**Run 6 (2026-12-28), probe 3 v3 (no defines): PASS.** All 17 default blocks compiled and printed `ok` on IBM i (`auto`, `enum class`, `std::string/vector`, `= default/= delete`, `nullptr`, `constexpr`, variadic templates, delegating ctors, `static_assert`, `>>`, `long long`, `decltype`, `std::map`, `explicit operator bool`, iterator loops, `auto` = iterator, `std::pair`). **S0 is complete: all three probes pass on IBM i.**

**Run 4 (2026-12-28), probe 3 (`S0FEAT`, v1): COMPILE FAILED, 14 errors, all genuine ILE C++ limits** (not typos). Failing: P2 range-for, P3 lambda, P6 `override`/`final`, P10 `int x{5}`, P11 alias template, P14 `unique_ptr`, P15 `std::function`, P17 `noexcept`, P20 lambda. No error on P1 `auto`, P4 `enum class`, P5 string/vector, P7 `= default/= delete`, P8 `nullptr`, P9 `constexpr`, P13 variadics, P16 delegating ctors, P19 `static_assert`; P18 (raw strings) was lost in error recovery. Full matrix and the resulting rule for generated code: `docs/notes/compiler-and-toolchain-notes.md`. Probe 3 was rewritten (v2): the known-failing blocks are off by default (`DEFINE('TRY_KNOWN_FAIL')` re-enables them) and new blocks test raw strings, `>>`, `decltype`, `std::array`, `std::map`, `std::to_string`, rvalue refs, `explicit operator bool`, `long long`. **Re-run it as S0FEAT** (no `BNDSRVPGM`, so no `*DUPPROC` needed). It builds clean on MSVC in both modes.

**Run 3 (2026-12-28), probe 2 (`S0SURF`): PASS.** `CONFTYPES` written only against `iz::lang::rpg::*` (using-declarations + `typedef`, `PrinterFile` = `RfileOspec`) compiled, bound and ran on IBM i; the QSYSPRT spool output is **identical, line for line, to `tests/CONFTYPES_EXCEPT.txt`** (15 lines, no trailing-blank differences). The only source change needed was the open mode: IBM i requires `"wr"` for a printer file (`"w"` fails), so the surface must hide open modes (docs/runtime-strategy.md section 3).

## Windows/MSVC results (2026-12-23 and 2026-12-28, VS 18, x64 Release)

All probes build and pass; `s0_surface_conftypes` output is byte-identical to `CONFTYPES_EXCEPT.txt`
(15 lines). The features probe passes all 19 blocks; P12 also compiles on MSVC (it is *expected* to
fail only on ILE C++).

## Running on IBM i

Prerequisite: the repo checked out in the IFS (the existing `makei build` of the I2CLASS service
program already done, so `I2CLASS/I2CLASS` *SRVPGM exists). Adjust `PROJ`.

```
PROJ=/home/ACLARK/git/i2class-cpp
INC="'$PROJ/src' '$PROJ/src/compat' '$PROJ/src/file' '$PROJ/src/file/ibmi' '$PROJ/tests/ibmi/s0'"
```

For each probe `NAME` (`S0ALIAS`, `S0SURF`, `S0FEAT`) and source file, run from a 5250 session or
`system "..."` in QSH (put the long INCDIR on one line):

```
CRTCPPMOD MODULE(I2CLASS/S0ALIAS) SRCSTMF('/home/ACLARK/git/i2class-cpp/tests/ibmi/s0/s0_alias_templates.cpp')
          INCDIR('/home/ACLARK/git/i2class-cpp/src' '/home/ACLARK/git/i2class-cpp/src/compat'
                 '/home/ACLARK/git/i2class-cpp/src/file' '/home/ACLARK/git/i2class-cpp/src/file/ibmi'
                 '/home/ACLARK/git/i2class-cpp/tests/ibmi/s0')
          LANGLVL(*EXTENDED0X) OPTION(*EVENTF *SHOWUSR) OUTPUT(*PRINT)
CRTPGM PGM(I2CLASS/S0ALIAS) MODULE(I2CLASS/S0ALIAS) BNDSRVPGM(I2CLASS/I2CLASS) ACTGRP(*NEW) OPTION(*DUPPROC)
CALL I2CLASS/S0ALIAS
```

(Same shape as the demo program in `Rules.mk`.) `S0FEAT` needs no service program: omit `BNDSRVPGM`.

1. **Probe 1 (`S0ALIAS`).** Compile without `DEFINE(__IBMCPP_TR1__)` (not needed any more). If it fails, note
   the message (CZP code and line). Remaining fallbacks, in order: (a) drop the `static_assert(SameType...)`
   lines to see whether only those fail; (b) if the using-declaration of a class template is rejected,
   thin derived classes (record how much of the interface must be re-exported); (c) macros
   (`#define RPG_FIXED(n) ::Fixed<n>`), which the generator can emit.
2. **Probe 2 (`S0SURF`).** Before the call: `OVRPRTF FILE(QSYSPRT) ...` is *not* needed;
   `RfileOspec::open` issues its own `OVRPRTF` via `QCMDEXC`. After the call: `WRKSPLF`, copy the
   spool file to a stream file (`CPYSPLF ... TOSTMF`) and diff against `tests/CONFTYPES_EXCEPT.txt`.
   The open mode is passed through to `_Ropen`. **IBM i needs `"wr"` for a printer file; `"w"` fails**
   (found 2026-12-28; the probe now uses `"wr"`).
3. **Probe 3 (`S0FEAT`, v3).** Compile once as is: **no `DEFINE` at all** (known-failing blocks are off, and
   `<array>`, which needs `__IBMCPP_TR1__`, is no longer included). It should print `ok` for 17 blocks. If a
   default block fails, add `DEFINE('SKIP_P29')` (one per failing block) and recompile, then report it.
   `TRY_KNOWN_FAIL` re-enables the 14 blocks known to fail, only if you want to re-confirm them.

## What to send back

- Per probe: PASS / FAIL, with the first compiler error (code + text) for failures.
- For probe 3: the list of `Pn` that failed.
- For probe 2: the diff (or "identical"), and which open mode worked.
- Compiler/OS level (`DSPPTF`/`CRTCPPMOD ... ` listing header, e.g. `5770WDS V7R4M0`).

## What the result decides

| Outcome | Decision |
|---|---|
| Probe 1 passes | Surface v0 (`src/lang/RpgSurface.h`) uses using-declarations + `typedef`, as in `RpgSurfaceProbe.h`. |
| Probe 1 fails | Surface uses the fallback that works (thin classes or macros); the emitter gets a type-mapping table for it. |
| Probe 3 failures | Those constructs are added to `docs/notes/compiler-and-toolchain-notes.md` and the back end's "forbidden constructs" list (emitted code must avoid them). |
| Probe 2 differs | The printer-device mapping in the surface needs work (`RfileOspec`/`RrecordOspec` vs `RfileLPT`); record the difference as a runtime bug. |
