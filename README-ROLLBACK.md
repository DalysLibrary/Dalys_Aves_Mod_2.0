# AvesO3 EPUB refresh rollback — 16 December 2026

## What this rollback applies to

Use a branch based on the last successfully flashed firmware assembled from `Dalys_Aves_Mod_2.0-DalysLibrary-merge-with-2.0` and **the complete** `AvesO3-Filtering-Refresh-Corrected-2026-12-15.zip` overlay. The earlier, uncorrected EPUB/filter optimisation ZIP is *not* the base for this patch. If your repository has subsequently changed, use Git's review/merge flow and check conflicts before applying.

This is **source code for GitHub**, not a flashable firmware image. Applying the overlay does not build or flash anything.

## Apply in GitHub

Recommended: apply `aveso3-remove-epub-refresh.patch` on the matching baseline via `git apply --check aveso3-remove-epub-refresh.patch` followed by `git apply aveso3-remove-epub-refresh.patch`. Then inspect `git diff`, commit on a feature branch, and build/test.

Alternative when working through the GitHub web UI: upload the source files in the `src/`, `scripts/`, and repository-root paths from this ZIP, then **delete the four paths in `DELETE_FILES.txt` yourself** and commit. Do not apply the patch *and* upload the same overlay; those are alternatives.

## Exact scope

- Removed Refresh Updated EPUBs from AO3 Library Settings, removed its action and two activity source files, and removed the snapshot tracker (`Ao3UpdateTracker`). This also stops creating per-book `ao3_refresh.bin` snapshot files and marking changed books in `ao3_refresh_pending.tsv` during network updates.
- Removed refresh-only options from `Ao3Librarian::scrape`. Regular indexing no longer writes a refresh snapshot for each book, making it lighter. The native single-book `Reindex Book` and the existing Main `Index New Books` batch workflow remain.
- Preserved Work-ID hashing and duplicate candidate TSV logging by moving their small shared routines into `Ao3Librarian.cpp` (instead of deleting them with the refresh tracker). The `ao3_duplicate_candidates.tsv` file remains supported.
- In Bookmarks and Repository Manage panels, replaced the now-removed refresh action with **Reindex Selected Book**, routed through the existing single-book indexing activity, not a new batch engine. Adjusted the librarian’s archived-/read-folder guard so the Repository folder is recognized as a live index owner rather than mistaken for a fully archived book (Bookmarks was already recognized). This requires a selected book; an empty secondary library simply returns to the library view.
- Kept index-only filtering and the PinUIRestyle panel untouched. No edits to `Ao3FilterPanel.*`, `Ao3TagTextSearch.cpp`, `Ao3IndexActivity.cpp`, or reading progress handling. The `Library Cleanup` explicit legacy-status resolution remains available. Kept native 10/25/50 batch options and the existing non-AO3 skip/move, damaged-EPUB repair, Work-ID duplicate checks, tag search, WIP/NEW_CHAPTER status updates, and index membership workflows.
- `AO3SyncActivity.cpp` and `Ao3ReceiveActivity.cpp` still update `progress.bin` and `Ao3Librarian::setRecordStatus` after downloading new chapters. Only the now-unused refresh pending marker write and include have gone.

## Files

Updated source:
- `src/Ao3Librarian.cpp`
- `src/Ao3Librarian.h`
- `src/activities/home/Ao3LibraryActivity.cpp`
- `src/activities/home/Ao3LibrarySettingsActivity.cpp`
- `src/activities/home/Ao3LibrarySettingsActivity.h`
- `src/activities/network/AO3SyncActivity.cpp`
- `src/activities/network/Ao3ReceiveActivity.cpp`

Delete:
- `src/Ao3UpdateTracker.cpp`
- `src/Ao3UpdateTracker.h`
- `src/activities/home/Ao3RefreshActivity.cpp`
- `src/activities/home/Ao3RefreshActivity.h`

Repository support updates:
- `scripts/validate_ao3_customization.py` (replaces obsolete refresh checks with rollback checks)
- `AVESO3_CUSTOMIZATION_MANIFEST.md` (updates description to match removed feature)

## Verification already completed

- Reconstructed the last delivered source using the supplied Dalys 2.0 source and corrected 15 December overlay.
- The AvesO3 static customization contract checker passed, including reading filters, three independent library indexes, full tag TSV read-only search, non-AO3 skipping, damaged EPUB handling, index-only membership transfer, duplicate classification, and the new rollback checks.
- Confirmed no remaining C++ reference to `Ao3RefreshActivity` / `Ao3UpdateTracker`, no refresh option in the Settings or Manage panels, no refresh snapshot writes, and a clean `git diff --check`.
- Git patch applicability is validated against the reconstructed baseline.

**Not verified:** complete PlatformIO firmware compilation, on-device memory/latency tests, SD card interactions, or flashing. Do not treat the static checks as proof of a working device build.

## After applying

1. Run `python3 scripts/validate_ao3_customization.py`.
2. Compile both relevant PlatformIO firmware targets using your existing project toolchain (see `platformio.ini`; the customized repository's manifest mentions `pio run -e default` and `pio run -e x4pro`).
3. With a backup of SD card indexes, status sidecars and EPUB files, verify Main indexing with 10, 25 and 50-book options; WIP-filtered single-book reindex; Bookmarks and Repository selected-book reindex; Unread/Reading/Finished/Completed/WIP filtering; tags TSV search; non-AO3 files skipped; and AO3 update sync/receive status transitions.
4. If old `ao3_refresh.bin` snapshots and `/.crosspoint/ao3_refresh_pending.tsv` remain on SD, they are inert in this firmware and need **not** be erased. Avoid deleting any other `/.crosspoint` or `progress.bin` files: they contain active metadata, reading progress and library state.

## Important behavior detail

The WIP filter controls which titles appear in the library. Selecting a book for `Reindex Book` is still a manual, individual action. This rollback does **not** create a new "reindex all filtered books" batch job. This keeps the firmware light and avoids introducing the very duplicate batch system being removed.
