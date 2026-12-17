# AvesO3 technical changelog — cumulative notes

This document records supplied-fork changes and the present correction iteration. It is **not** a validated diff against the latest live PinUIRestyle GitHub repository: that remote base was not available in this environment. Earlier customization history is recorded in `AVESO3_CUSTOMIZATION_MANIFEST.md` and the supplied source itself. The source comparison for this correction is against the exact uploaded firmware archive, not an assumed upstream revision.

## 17 December 2026 — corrections for supplied AvesO3 baseline

Input firmware: `Dalys_Aves_Mod_2.0-DalysLibrary-merge-with-2.0-indexing-changes.txt` (ZIP bytes under a `.txt` extension). Input patch: `AVESO3-pinned-SDK-corrections-SOURCE-NOT-FLASH-READY.txt` (ZIP bytes under a `.txt` extension; internal `AVESO3-pinned-SDK-firmware-corrections.patch`). The supplied baseline and previous patch were both validated as ZIPs and the patch applied with `git apply --check` before modification. SDK files were not changed.

Changed firmware files relative to the uploaded baseline:

- `src/activities/home/Ao3IndexActivity.cpp` — collision log/rename protection; configured maintenance folders and exclusions; deferred repair confirmation; separate secondary folder scan and Work ID handling; no index-format changes.
- `src/activities/home/Ao3IndexActivity.h` — repair state and owning-index routing for SINGLE; existing `Ao3Librarian::owningIndex` and `Ao3Paths::indexPathFor` continue to determine destination.
- `src/activities/home/Ao3LibraryActivity.cpp` — AO3 origin-aware return after browser deletion; secondary missing-record recovery as a DIRECTORY job; **restored** the separate `Reindex Selected Book` (SINGLE job) in Bookmarks/Repository management alongside recovery, with row navigation and touch handling for both actions.
- `src/activities/home/Ao3LibraryActivity.h` — comment documents the two secondary panel actions (no new persistent state).
- `src/activities/home/BookActionActivity.cpp` — path, modified timestamp, browse location and AO3-only Move-to-Read visibility; **removed the `!isBookmarked` restriction** from BOTH the FULL long-press `logicalRow` and `listCount`, retaining Reindex Book for bookmarked members as well as Main and Repository.
- `src/activities/home/BookActionActivity.h` — consistent UI method declarations.
- `scripts/validate_ao3_customization.py` and `scripts/validate_indexing_folder.py` — existing static contract assertions updated and new assertions for BOTH reindex entry points and original owning-index routing.
- `README.md` — accessible use instructions and risk disclosure.
- `TECHNICAL_CHANGELOG.md` — updated cumulative technical record.
- `AVESO3_CUSTOMIZATION_MANIFEST.md` — updated to align with current maintenance and reindex behavior.

Core safeguards: No alterations to `src/Ao3Librarian.cpp` binary index record writer, `src/Ao3CompactIndexRecord.h` layout, `src/Ao3Paths.h`, or `src/activities/Ao3ArchiveHelper.cpp` transfer defaults. For a single existing file, the target index is resolved by `owningIndex(hash)` and `Ao3Librarian::scrape` chooses the existing owner for non-batch writes. The pre-existing per-book reindex handler in `BookActionActivity::activateIndex` still launches `Ao3IndexMode::SINGLE`. The extra secondary panel action uses that same activity mode with the selected file path.

Known limitations and behavioral boundaries: Secondary recovery uses physical secondary folders only; memberships left physically in Main cannot be inferred if the secondary index is missing. Index-only transfers remain the default and are not retroactively reorganized. Collisions do not overwrite existing files. On-device repair still mutates the input EPUB in place after warning, and no original is saved under `02 REPAIRED`. SDK dependency is still the pinned submodule; no SDK replacement is provided.

Verification at packaging: `git apply --check` passed on the exact extracted archive and the patch applied. Both Python validation scripts passed, Python syntax compilation passed, and an isolated C++20 host-compiled test executed the verbatim `BookActionActivity::logicalRow` and `listCount` method bodies over all 256 boolean/mode combinations and passed. This is a **unit-level menu logic check**, not a firmware build. PlatformIO was not installed, clang-format was unavailable, a fully populated SDK checkout was not present in the firmware ZIP, GitHub access was blocked in this environment, and no device testing or independent firmware handoff reviews were completed. Build and runtime safety **remain unverified**.

## Previously supplied baseline — earlier customization features (unchanged by this correction unless noted above)

The supplied source already contains three AO3 indexes, 239-byte records, distinct Main/Bookmarks/Repository library views, path-hash and Work ID duplicate protections, index-only transfer by default, the one shared optional EPUB-movement setting, full OPF-subject capture via streaming TSV staging, reading status filters, Additional Tags search, end-of-book actions, and removal of the old EPUB refresh tool. These are baseline features, not newly introduced by the 17 December correction. For individual mechanisms inspect `src/Ao3Librarian.cpp`, `src/Ao3TagTextSearch.cpp`, `src/Ao3CompactIndexRecord.h`, `src/activities/Ao3ArchiveHelper.cpp`, and `AVESO3_CUSTOMIZATION_MANIFEST.md`.
