# Verification / acceptance matrix — 18 December 2026

| Requirement | Source status | Evidence / limitation |
| --- | --- | --- |
| Main AO3 index action preserved | Implemented (source) | Batch 1 management branch remains; action routing inspected. |
| Bookmarks & Repository Recover Missing rows | Implemented (source) | Exactly one row per secondary management panel, DIRECTORY launch preserved. |
| Standalone Reindex Book in each of 3 long-press menus | Preserved (source) | Accepted Batch 1 BookAction replacement included byte-for-byte; actual device visibility not verified. |
| Tags `-term` exclusion and exclusion-only | Implemented (source) | Host-compiled parser and stream-matcher tests passed. |
| Tags positive continuous matching | Preserved | Legacy reader unchanged for positive-only, new single-pass branch checks contiguous phrase. |
| All/Title/Author/Series modifiers absent | Preserved | Host-compiled scope test; non-Tags branch remains legacy. |
| TSV file format, commit and caching | Preserved (source) | Original update/merge functions retained; existing size/mtime cache conditions retained. |
| Both recovery confirmation warnings and Cancel/Proceed | Implemented (source) | Source wording and action handlers; real screen fit NOT VERIFIED. |
| 10/25/50 recovery progress total and per-item updates | Implemented (source) | Existing `currentBookIndex++`/redraw per processed file; renderer now uses cumulative processed/discovered secondary values. Physical progress visibility NOT VERIFIED. |
| Existing valid entries / reading status / cross-index duplicate checks | Preserved (source) | Indexing code not changed except progress labels/counters; no new schema or status writes. Actual SD outcomes NOT VERIFIED. |
| Original Browse Files and Batch 1 buttons | Preserved | Batch 1 byte-for-byte BookAction; filter clear UI unchanged outside search pipeline. Device navigation NOT VERIFIED. |
| No new index format or extra persistent files | Preserved | Only nine complete replacement files, no SDK/index schema/persistence changes. |

## Checks actually run

- ZIP CRC and extraction: PASS for authentic custom source, Batch 1, older source, upstream, and review-only recovery ZIP.
- Layered authentic customized baseline + four accepted Batch 1 replacement files: PASS.
- `validate.py` static preservation assertions: PASS (feature/action assertions, complete package file equality, no broken source dependency inferred from static inspection).
- `g++ -std=c++17 -Wall -Wextra` focused host parser test: PASS; Tags versus other search scopes, exclusion-only, internal hyphen.
- `g++ -std=c++17 -Wall -Wextra` focused host matcher test: PASS; positive/excluded match, exclusion-only match, 512-byte crossing, overlapping pattern, no trailing newline. Host harness uses narrow storage and fold stubs, **not a full firmware compiler**.
- Package paths + byte checks + CRC + SHA256SUMS: PASS.

## Explicit NOT RUN / remaining risk

Full PlatformIO build on any of eight intended boards; complete source linkage with pinned SDK; SD indexed-data compatibility at runtime; progress repaint/visibility on EEGO A4/X4 Pro; touch and physical-button interactions; device screenshot verifying the approved full warnings fit without text spilling; power-loss and recovery data-safety tests; memory/CPU/SD performance benchmarks.

**Verdict:** No known unapproved feature replacement found in inspected source; suitable only as a **TEST-BRANCH candidate**. Not established safe for release, and the reported missing recovery progress on actual device is not closed by a host/static check.
