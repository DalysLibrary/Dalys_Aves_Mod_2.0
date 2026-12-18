# AvesO3 validation-script audit and correction

## Scope and source

Authoritative input: `Dalys_Aves_Mod_2.0-DalysLibrary-tag-exclu-search-recovery-warning.txt`, a ZIP archive despite its `.txt` extension. Only the two validator scripts were changed. Firmware source, headers, SDK, build configuration and workflows are unchanged.

## Confirmed findings

1. `scripts/validate_ao3_customization.py` expected `archiveRoot = "/Skipped AO3"`, but `src/activities/home/Ao3IndexActivity.cpp` defines `archiveRoot = "/AO3 Library Skipped"` in `moveToSkippedAo3()`. The latter is the approved current destination. The move helper includes a destination-collision guard and `Storage.rename`. The assertion was updated to match this behavior; no firmware path was changed.

2. `scripts/validate_indexing_folder.py` required `Reindex Selected Book` in secondary management, contrary to the later explicit approval to remove it. `Ao3LibraryActivity.cpp` retains both Recover Missing actions and a single secondary management row; `BookActionActivity.cpp` retains individual `Reindex Book` and `Ao3IndexMode::SINGLE`. The assertion now protects those approved behaviors.

3. The current archive version of `validate_ao3_customization.py` already includes the corrected long-press reindex expectations. They were retained. Earlier GitHub `SyntaxError` reports concern a different, subsequently committed script; this uploaded archive and the delivered replacements parse successfully.

## Workflow inventory

- `.github/workflows/release_candidate.yml`: `Validate AO3 customisations` invokes `python3 scripts/validate_ao3_customization.py` before PlatformIO setup and `pio run` for release-candidate environments.

- `.github/workflows/ci.yml`: runs clang-format, cppcheck and PlatformIO jobs; does not invoke either AO3 Python validator.

- Other inspected workflows: `pr-firmware-links.yml`, `pr-formatting-check.yml`, `release-fonts.yml`, `release.yml`. No invocation of the two AO3 validation scripts was found in these workflows. `validate_indexing_folder.py` is a separate manual/static check, not part of the inspected release-candidate workflow.

## Validation performed

- `python3 -m py_compile scripts/validate_ao3_customization.py`: **PASS** (exit 0). `python3 scripts/validate_ao3_customization.py`: **PASS** (exit 0; 25 PASS, 0 FAIL).

- `python3 -m py_compile scripts/validate_indexing_folder.py`: **PASS** (exit 0). `python3 scripts/validate_indexing_folder.py`: **PASS** (exit 0; 20 PASS, 0 FAIL).

These are source-text contract checks. Passing them does not establish firmware compilation, runtime correctness, screen fit or hardware performance. No PlatformIO build was run.

## Every assertion audited against current source

The table identifies the expected contract (the assertion label), the source examined, and the observed static result. All checks below passed after the two corrections. A static text match is not a behavioral test.

| Validator | Contract/assertion | Source evidence target | Static result |
|---|---|---|---|
| AO3 customization | PSRAM capacity is 2000 | `src/Ao3CompactIndexRecord.h` | PASS |
| AO3 customization | non-PSRAM upstream capacity is retained | `src/Ao3CompactIndexRecord.h` | PASS |
| AO3 customization | three independent indexes exist | `src/Ao3Paths.h` | PASS |
| AO3 customization | over-capacity is distinct from corruption | `src/Ao3Librarian.cpp` | PASS |
| AO3 customization | writer does not delete an over-capacity index | `src/Ao3Librarian.cpp` | PASS |
| AO3 customization | Main indexing loads both secondary indexes | `src/activities/home/Ao3IndexActivity.cpp` | PASS |
| AO3 customization | Work-ID duplicates are classified without deleting files | `src/Ao3Librarian.cpp` | PASS |
| AO3 customization | unsupported EPUBs move to AO3 Library Skipped | `src/activities/home/Ao3IndexActivity.cpp` | PASS |
| AO3 customization | damaged EPUB repair and download-again handling remain | `src/activities/home/Ao3IndexActivity.cpp` | PASS |
| AO3 customization | reading filter has Unread Reading Finished | `src/activities/home/Ao3FilterPanel.cpp; src/Ao3Librarian.cpp` | PASS |
| AO3 customization | Additional Tags uses streaming TSV search | `src/activities/home/Ao3FilterPanel.cpp; src/Ao3TagTextSearch.cpp` | PASS |
| AO3 customization | TSV is not rewritten or reduced to compact tags | `src/Ao3TagTextSearch.cpp` | PASS |
| AO3 customization | Bookmark and Archive transfers are index-only by default | `src/activities/Ao3ArchiveHelper.cpp` | PASS |
| AO3 customization | Finished remains a status-only end-of-book action | `src/activities/reader/Ao3EndOfBookActivity.cpp` | PASS |
| AO3 customization | Archive and Move to Read are separate end-of-book actions | `src/activities/reader/Ao3EndOfBookActivity.cpp` | PASS |
| AO3 customization | only Go Home invokes home navigation | `src/activities/reader/Ao3EndOfBookActivity.cpp` | PASS |
| AO3 customization | exact centered kudos reminder is preserved | `src/activities/reader/Ao3EndOfBookActivity.cpp` | PASS |
| AO3 customization | EPUB refresh tools and trackers have been removed | `src/activities/home/Ao3LibraryActivity.cpp; src/activities/home/Ao3LibrarySettingsActivity.cpp; src/Ao3Librarian.cpp; src/activities/network/*` | PASS |
| AO3 customization | individual book reindex remains in the long-press menu | `src/activities/home/BookActionActivity.cpp` | PASS |
| AO3 customization | secondary management retains recovery actions | `src/activities/home/Ao3LibraryActivity.cpp` | PASS |
| AO3 customization | redundant secondary management reindex is removed | `src/activities/home/Ao3LibraryActivity.cpp` | PASS |
| AO3 customization | Repository is available from Home | `src/activities/home/HomeActivity.cpp` | PASS |
| AO3 customization | auto folder indexing is Main-only | `src/activities/home/Ao3LibraryActivity.cpp` | PASS |
| AO3 customization | upstream swapNavButtons preference remains | `src/activities/home/Ao3LibraryActivity.cpp` | PASS |
| AO3 customization | filter left-edge/back handling remains | `src/activities/home/Ao3FilterPanel.cpp` | PASS |
| Indexing/folder | full OPF subject tags streamed | `lib/Epub/Epub.cpp` | PASS |
| Indexing/folder | per-batch TSV commit + single reindex | `src/activities/home/Ao3IndexActivity.cpp` | PASS |
| Indexing/folder | bounded TSV streaming | `src/Ao3TagTextSearch.cpp` | PASS |
| Indexing/folder | consistent TSV hash column | `src/Ao3TagTextSearch.cpp` | PASS |
| Indexing/folder | folder creation without deletion | `src/activities/home/Ao3IndexActivity.cpp` | PASS |
| Indexing/folder | book path/mtime at end of menu | `src/activities/home/BookActionActivity.cpp` | PASS |
| Indexing/folder | physical FAT mtime decoded | `src/activities/home/BookActionActivity.cpp` | PASS |
| Indexing/folder | AO3-only book menu | `src/activities/home/Ao3LibraryActivity.cpp` | PASS |
| Indexing/folder | browse file highlighted | `src/activities/home/BookActionActivity.cpp; src/activities/home/FileBrowserActivity.cpp` | PASS |
| Indexing/folder | existing tombstoning remains | `src/activities/home/FileBrowserActivity.cpp` | PASS |
| Indexing/folder | browser return is opt-in | `src/activities/home/FileBrowserActivity.cpp` | PASS |
| Indexing/folder | AO3 avoids second deletion | `src/activities/home/Ao3LibraryActivity.cpp` | PASS |
| Indexing/folder | repair is explicitly consented | `src/activities/home/Ao3IndexActivity.cpp` | PASS |
| Indexing/folder | secondary missing-entry recovery | `src/activities/home/Ao3LibraryActivity.cpp` | PASS |
| Indexing/folder | secondary management retains recovery, not selected-book reindex | `src/activities/home/Ao3LibraryActivity.cpp; src/activities/home/BookActionActivity.cpp` | PASS |
| Indexing/folder | collision checks never rename duplicates | `src/activities/home/Ao3IndexActivity.cpp` | PASS |
| Indexing/folder | return to originating library | `src/activities/home/Ao3LibraryActivity.cpp` | PASS |
| Indexing/folder | move to read remains in regular browse | `src/activities/home/BookActionActivity.cpp` | PASS |
| Indexing/folder | manual reindex shown in Main/Bookmarks/Repository | `src/activities/home/BookActionActivity.cpp` | PASS |
| Indexing/folder | single reindex writes into existing owner | `src/activities/home/Ao3IndexActivity.h; src/Ao3Librarian.cpp` | PASS |

## Exact modifications

### `scripts/validate_ao3_customization.py`

```diff
--- original
+++ replacement
@@ -59,8 +59,10 @@
             "second-physical-copy",
             "recordDuplicateCandidate")))
 
-require("unsupported EPUBs move to Skipped AO3",
-        'archiveRoot = "/Skipped AO3"' in indexer)
+require("unsupported EPUBs move to AO3 Library Skipped",
+        'archiveRoot = "/AO3 Library Skipped"' in indexer and
+        "moveToSkippedAo3(" in indexer and
+        "Storage.rename(src.c_str(), dst.c_str())" in indexer)
 
 require("damaged EPUB repair and download-again handling remain",
         all(token in indexer for token in (
```

### `scripts/validate_indexing_folder.py`

```diff
--- original
+++ replacement
@@ -24,7 +24,7 @@
  'AO3 avoids second deletion': '!actionRes->deletedInBrowser' in ao3,
  'repair is explicitly consented': all(k in index for k in ('DIR_REPAIR_CONFIRM', 'SINGLE_REPAIR_CONFIRM', 'No untouched copy is saved.', 'Skip leaves damaged EPUBs untouched.')),
  'secondary missing-entry recovery': all(k in ao3 for k in ('Recover Missing Bookmarks', 'Recover Missing Repository', 'Ao3IndexMode::DIRECTORY')),
- 'secondary selected-book reindex coexists with recovery': all(k in ao3 for k in ('Reindex Selected Book', 'Ao3IndexMode::SINGLE, bookPath', 'managePanelRowIndex == 1 && mode_ != Ao3LibraryMode::REGULAR')),
+ 'secondary management retains recovery, not selected-book reindex': all(k in ao3 for k in ('Recover Missing Bookmarks', 'Recover Missing Repository', 'Ao3IndexMode::DIRECTORY', 'availableRows = mode_ == Ao3LibraryMode::REGULAR ? 2 : 1')) and 'Reindex Selected Book' not in ao3 and 'Ao3IndexMode::SINGLE, filePath' in book,
  'collision checks never rename duplicates': 'reportCollision("REDOWNLOAD"' in index and 'reportCollision("SKIPPED"' in index and ' (" + std::to_string(suffix)' not in index,
  'return to originating library': 'activityManager.goToAo3Library(0, Ao3LibraryMode::REGULAR)' not in ao3,
  'move to read remains in regular browse': 'case 10: rowTitles[i] = "Move to Read Folder"' in book and '!fromAo3Library' in book,
```

## Limitations and approval boundaries

- No genuine firmware defect was demonstrated by the two failing static assertions. Other checks passed their source-string conditions, but these checks can miss behavioral regressions. No source changes were made.

- No full PlatformIO compilation or SDK compatibility test was performed. The ZIP archive does not include populated `freeink-sdk` submodule contents, and this execution environment lacks `pio`. GitHub Actions checks out submodules recursively.

- The original validators contain brittle literal-string checks (e.g., specific variable spellings, exact UI text, and absence of `openFileForWrite`). These were retained because changing them without a demonstrated failure would expand scope or weaken safeguards. A future separate validator-hardening review may be useful, but is not part of this correction.

- If GitHub reports a Python syntax error after replacing these files, inspect the exact committed GitHub file: it differs from the tested package. The package itself was syntax-checked and executed.

## Installation

Upload only `scripts/validate_ao3_customization.py` and `scripts/validate_indexing_folder.py` from this ZIP to the same relative paths in the TEST branch. Do not upload this report as firmware source. Then run the Release Candidate workflow.

