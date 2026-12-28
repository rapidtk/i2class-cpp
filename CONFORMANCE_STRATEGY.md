# RPG/C++ Conformance Strategy

## Goal

Build a second test bed whose RPGLE and C++ programs express the same RPG
source behavior and produce the same fixed-format output.

The RPGLE program is the behavioral oracle on IBM i. The C++ program is the
translation target and must use the i2class runtime types and classes rather
than merely printing precomputed strings.

The same comparison artifacts should work for:

- RPGLE running on IBM i and writing a spool file.
- C++ running on IBM i and writing equivalent printer output.
- C++ running on Windows and writing an equivalent text file.

This is an additional conformance bed. It does not replace the existing unit,
smoke, regression, or compatibility tests.

## Repository Layout

```text
 i2class-cpp/
   CONFORMANCE_STRATEGY.md
   tests/
    CONFTYPES.RPGLE
    CONFTYPES.CPP
     conformance_types-output.txt
     conformance_records.rpgle
     conformance_records.cpp
     conformance_records-output.txt
   tests/oracles/
     RPGVERIFY*.rpgle
     RPGVERIFY*_EXCEPT.txt
   legacy/
     old C++ headers and reference material (no tests)
```

`tests/` contains valid, runnable cross-language conformance tests.

`tests/oracles/` contains the empirical probes, compiler experiments,
intentionally invalid RPGLE, and captured IBM i compiler/spool listings. An
oracle probe may become a conformance test after its behavior is understood and
its source is made valid and portable. (Moved from `legacy/` in the MEF reorg.)

## Rules of Engagement

1. Write the RPGLE oracle first.
2. Keep mixed-form RPGLE source within columns 1-80.
3. Free-form statements in mixed-form source start in column 8, with seven
   leading spaces.
4. Fixed-form spec letters are in their required columns, especially `O` in
   column 6.
5. Every character literal must open and close on the same physical line.
6. O-spec constants and edit words must fit the columns 53-80 field.
7. Capture the IBM i compile listing as well as the runtime spool output.
8. Translate the RPG operations into C++ using i2class types and abstractions.
9. Compare meaningful blanks, signs, overpunch bytes, field widths, and line
   order. Do not trim away behavior that is being tested.
10. Treat IBM i runtime output as authoritative when the documentation and
    implementation disagree. Record the discrepancy and the evidence.
11. Keep volatile values deterministic. Use fixed values for type and layout
    tests; isolate dates, time, and job-dependent values in dedicated tests.
12. Do not change existing tests merely to make a conformance comparison pass.
    Add a focused regression test when the oracle exposes a defect.
13. Run the narrowest test immediately after each implementation change, then
    run the full available suite.

## Output Comparison

Each test should generate a report with stable labels and visible boundaries.
For example:

```text
Type conversion: Zoned<5,2>(-42.00) >-42.00<
```

Use `>` and `<` around fields when leading or trailing blanks matter. The
comparison must preserve those boundaries.

Expected-output files are committed under `tests/`. A C++ test may write an
actual output file in its working directory and compare it with the committed
baseline. Date or job-dependent portions must be normalized explicitly and
only where required.

When IBM i and Windows use different line endings, normalize line endings.
Do not otherwise normalize whitespace unless the test explicitly says that
whitespace is not significant.

## Stage Plan

### Stage 1: Base Type Conversion

Start here. No records, overlays, files, data areas, printer abstractions, or
BIF coverage should be required for the first test.

- [x] Create a small valid `CONFTYPES.RPGLE` oracle.
- [ ] Add exact `Fixed<N>` character cases: default blanks, assignment,
      truncation, padding, comparison, and fixed byte length.
- [ ] Add zoned decimal cases: positive, negative, zero, integer conversion,
      implied decimal positions, character conversion, and sign overpunch.
- [ ] Add packed decimal cases: positive, negative, zero, scale, and layout.
- [ ] Add exact output for raw bytes where IBM i encoding is observable.
- [ ] Deferred: replace the Windows Packed fallback with a byte-level packed
  decimal representation. This is intentionally separate from the first
  value-conformance pass and should begin only after an IBM i byte oracle
  is added.
- [x] Create `CONFTYPES.CPP` with the corresponding `Fixed`, `Zoned`,
      and `Packed` operations.
- [x] Generate the C++ output on Windows.
- [ ] Compile the C++ version on IBM i when the C++ toolchain is available.
- [ ] Capture the IBM i RPGLE output as the committed baseline.
- [x] Add a CTest target for the C++ conformance program.

### Stage 2: Records and Overlays

- [ ] RPG data structures and subfields.
- [ ] Exact field offsets and sizes.
- [ ] Overlay views and shared storage.
- [ ] `Rrecord` layout and record-format behavior.
- [ ] Indicators and special fields.
- [ ] Cross-check mutation through every alias.

### Stage 3: File and Record Handling

- [ ] Sequential open/read/write behavior.
- [ ] Keyed access and positioning.
- [ ] Update, delete, and end-of-file behavior.
- [ ] Record formats and format switching.
- [ ] IBM i native file path.
- [ ] Windows simulation path.
- [ ] Error and status behavior.

### Stage 4: Data Areas

- [ ] Data area construction and exact storage size.
- [ ] `IN`/`OUT` behavior.
- [ ] Windows file-backed persistence.
- [ ] IBM i `QXXRTVDA`/`QXXCHGDA` behavior.
- [ ] Multiple handles and update visibility.
- [ ] Structured data area layouts.

### Stage 5: Printer Files and O-Specs

- [ ] Printer file declaration and open/close behavior.
- [ ] O-spec field positions and record formats.
- [ ] `EXCEPT`/write sequencing.
- [ ] Spacing, skipping, and page behavior.
- [ ] Edit codes and edit words.
- [ ] IBM i spool output versus Windows text output.
- [ ] Cross-language output comparison.

Existing empirical work:

- `tests/oracles/RPGVERIFY4.rpgle` covers edit codes/edit words.
- `tests/oracles/RPGVERIFY5.rpgle` confirms Y is valid in O-specs and `%EDITC`.
- W is not a valid edit code on the tested IBM i RPG compiler.

### Stage 6: RPG Built-in Functions and Operations

- [ ] Numeric built-ins.
- [ ] String built-ins.
- [ ] Date/time built-ins and special words.
- [ ] Array operations.
- [ ] MOVE/MOVEL/MOVEA semantics.
- [ ] Indicators and conditional behavior.
- [ ] Exact error behavior for invalid operations.

## Stage 1 Test Design

The first oracle should be intentionally small and deterministic. Suggested
sections:

```text
A. Fixed character assignment and padding
B. Fixed truncation and comparisons
C. Zoned positive values and scale
D. Zoned negative values and sign representation
E. Zoned zero and integer conversion
F. Packed values and scale
G. Raw field length and byte layout
```

Each section should emit labeled lines through a simple printer record. The
C++ translation should retain the same labels, operation order, and field
boundaries, while replacing RPG declarations and operations with i2class
classes.

Avoid current-date values, locale-sensitive formatting, floating-point totals,
and live files in Stage 1. Those belong to later focused stages.

## Evidence Checklist Per Stage

- [ ] RPGLE source compiles with no severity 20+ diagnostics.
- [ ] RPGLE source has no line over column 80.
- [ ] Free-form statements begin in column 8.
- [ ] Fixed-form spec letters are in the correct columns.
- [ ] All `EXCEPT` names have matching output records.
- [ ] IBM i spool output is captured.
- [ ] C++ equivalent uses the intended i2class abstraction.
- [ ] Windows C++ output matches the RPG baseline.
- [ ] IBM i C++ output matches the RPG baseline, when available.
- [ ] Any mismatch is either fixed or recorded with evidence.
- [ ] Narrow C++ test passes.
- [ ] Full available CTest suite passes.

## Current Status

- [x] Cross-language spool comparison strategy proven with RPGVERIFY4.
- [x] IBM i output captured for Y edit-code behavior in RPGVERIFY5.
- [x] C++ edit-code/edit-word implementation compared against IBM i output.
- [x] Existing Windows CTest suite passes.
- [x] Stage 1 base-type conformance test created.
- [x] Stage 1 base-type oracle compiled and run on IBM i.
- [x] Stage 1 C++ translation compared against the IBM i spool baseline.

### Deferred Packed Storage Experiment

The current Windows `Packed<Digits,Scale>` fallback uses `Zoned` as its
backing representation. A later experiment may replace that backing type with
an exact packed-decimal byte codec using `(Digits + 1) / 2` bytes and a final
sign nibble. This is not part of the current Stage 1 acceptance criteria.

Before changing the default representation, add an IBM i oracle that emits
the packed bytes for positive, negative, zero, odd-digit, and even-digit
fields. Then implement the smallest byte codec and compare bytes, values,
sizes, overlays, and existing regression behavior. Do not introduce a third-
party high-performance decimal library merely for this compatibility test.

## Known Repository Lessons

- IBM i mixed-form RPGLE has an 80-column physical line limit.
- A character literal that crosses column 80 can be silently auto-closed and
  produce cascading diagnostics.
- Free-form RPGLE statements need seven leading spaces in this source style.
- O-spec `O` belongs in column 6; moving it to column 7 changes the source
  specification.
- W is rejected both in O-spec edit-code columns and as `%EDITC` code on the
  tested IBM i compiler. Y is accepted.
- IBM i output is the oracle for ambiguous edit-code and edit-word behavior.
- `EDITC` and explicit edit-word paths must share implementation logic where
  their semantics overlap, otherwise they drift.
