# S0: IBM i toolchain check

Roadmap step S0 (`docs/iz2class-roadmap.md` in the izclass-mef umbrella). It answers one question
before the runtime surface is designed: **does ILE C++ (`LANGLVL(*EXTENDED0X)`) accept what the
generated code will rely on?** Windows (MSVC) results are already known and recorded below; only the
IBM i column is open.

## Probes

| File | Tests | Pass criterion |
|---|---|---|
| `s0_alias_templates.cpp` | C++11 alias templates (`template<int N> using Fixed = ::Fixed<N>;`), `std::is_same`/`static_assert` on them, aliases as members and template arguments | compiles, links, prints `S0-1 PASS` |
| `s0_surface_conftypes.cpp` | `CONFTYPES` written only against `iz::lang::rpg::*` (`RpgSurfaceProbe.h`), including `PrinterFile`/`PrinterRecord` mapped to `RfileOspec`/`RrecordOspec` on IBM i | spool file QSYSPRT equals `tests/CONFTYPES_EXCEPT.txt` line for line |
| `s0_cpp11_features.cpp` | 19 independent C++11 features the emitter might use (`auto`, range-for, lambdas, `enum class`, `override/final`, `constexpr`, brace init, variadics, `unique_ptr`, `std::function`, delegating ctors, `noexcept`, raw strings, ...) and the known-bad default member initializer as a control (`TRY_P12`) | every compiled block prints `ok` |

## Windows/MSVC results (2026-12-23, VS 18, x64 Release)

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
CRTPGM PGM(I2CLASS/S0ALIAS) MODULE(I2CLASS/S0ALIAS) BNDSRVPGM(I2CLASS/I2CLASS) ACTGRP(*NEW)
CALL I2CLASS/S0ALIAS
```

(Same shape as the demo program in `Rules.mk`.) `S0FEAT` needs no service program: omit `BNDSRVPGM`.

1. **Probe 1 (`S0ALIAS`).** If the compile fails, note the message (CZP code and line). Fallback to try
   next, in this order: (a) drop only the `static_assert(std::is_same...)` lines (the type_traits header
   may be the problem, not alias templates); (b) replace the aliases in `RpgSurfaceProbe.h` with thin
   classes, e.g. `template <int N> struct Fixed : ::Fixed<N> { using ::Fixed<N>::operator=; ... }`
   (record how much of the interface needs re-exporting); (c) macros (`#define RPG_FIXED(n) ::Fixed<n>`),
   which the generator can also emit.
2. **Probe 2 (`S0SURF`).** Before the call: `OVRPRTF FILE(QSYSPRT) ...` is *not* needed;
   `RfileOspec::open` issues its own `OVRPRTF` via `QCMDEXC`. After the call: `WRKSPLF`, copy the
   spool file to a stream file (`CPYSPLF ... TOSTMF`) and diff against `tests/CONFTYPES_EXCEPT.txt`.
   The open mode is passed through to `_Ropen`; the probe uses `"w"`. If it errors, try `"wr"` and report
   which works.
3. **Probe 3 (`S0FEAT`).** Compile once as is. For every block that fails, add `DEFINE('SKIP_P7')` (one per
   failing block, space separated) and recompile until it builds; report the failing block numbers and
   messages. Optionally compile once more with `DEFINE('TRY_P12')` and confirm it fails (control).

## What to send back

- Per probe: PASS / FAIL, with the first compiler error (code + text) for failures.
- For probe 3: the list of `Pn` that failed.
- For probe 2: the diff (or "identical"), and which open mode worked.
- Compiler/OS level (`DSPPTF`/`CRTCPPMOD ... ` listing header, e.g. `5770WDS V7R4M0`).

## What the result decides

| Outcome | Decision |
|---|---|
| Probe 1 passes | Surface v0 (`src/lang/RpgSurface.h`) uses alias templates, as in `RpgSurfaceProbe.h`. |
| Probe 1 fails | Surface uses the fallback that works (thin classes or macros); the emitter gets a type-mapping table for it. |
| Probe 3 failures | Those constructs are added to `docs/notes/compiler-and-toolchain-notes.md` and the back end's "forbidden constructs" list (emitted code must avoid them). |
| Probe 2 differs | The printer-device mapping in the surface needs work (`RfileOspec`/`RrecordOspec` vs `RfileLPT`); record the difference as a runtime bug. |
