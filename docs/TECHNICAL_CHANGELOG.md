# Developer changelog — AvesO3 Batch 2 (18 Dec 2026)

## Exact provenance

- Baseline repository: uploaded `Dalys_Aves_Mod_2.0-DalysLibrary-indexing-2ndary-indexes-rework.txt`, a valid ZIP with root `Dalys_Aves_Mod_2.0-DalysLibrary-indexing-2ndary-indexes-rework/`. Branch/commit was not embedded or independently confirmed.
- Accepted Batch 1 overlay: uploaded `AvesO3-Batch1-GitHub-Replacements-2026-12-18.txt`; layered its four complete source replacements on the uploaded customized repository before Batch 2 edits. These four are included intact or with only the narrowly approved Batch 2 additions.
- Review-only reference: `AvesO3-Batch2-Recovery-Confirmation-REVIEW-ONLY-2026-12-18.zip`; its two authentic source replacements were compared to Batch 1, then used for the agreed recovery confirmation UI, retaining the approved long wording. Quotation marks around the settings name were corrected to the exact approved text.
- Older exclusion reference: `bookmarks-adv-filter-integration-main (2).txt`, inspected for the positive/negative decision principle. The old OR-search behavior, quote parsing, six-term limit, index layout and data files were not copied.
- Upstream source reference: `AvesO3-PinUIRestyle (2).txt`, extracted and available. The modified files have corresponding upstream files where applicable, but these edits are layered on the customized baseline, not a full merge or reset to upstream.

## Complete GitHub-relative file map

1. `src/Ao3Search.h` — `SearchFilter::from` recognizes standalone leading `-` terms only under `SEARCH_TAGS`, retains the positive phrase, stores excluded terms; `active()` admits exclusion-only Tags searches. Non-Tags parsing remains on its original `library::fold` branch. No saved-search representation or TSV format changed. Added a per-query vector (memory proportional to existing query length).
2. `src/Ao3TagTextSearch.h` — declares optional `collectMatchesWithExclusions()` interface. Original `collectMatches()` signature retained.
3. `src/Ao3TagTextSearch.cpp` — adds the opt-in buffered single-pass Tags exclusion matcher, using the same Storage stream and 512-byte chunk size. The new matcher checks the continuous positive phrase and multiple negative substrings in the TSV row; emits separately sorted/deduplicated hashes and supports an incomplete last-row newline. Small prefix tables preserve overlapping substring matches. Existing positive search, TSV commit/merge/update, and reader remain unmodified.
4. `src/activities/home/Ao3FilterPanel.h` — adds per-query positive/excluded hash results for Tags queries with modifiers. These remain instance members, not globals, and are freed alongside existing cached lists.
5. `src/activities/home/Ao3FilterPanel.cpp` — cache keys now include any Tags exclusions; only Tags exclusion queries call the new matcher. Unmodified Tags and All calls use the original `collectMatches`. `matchesSearch` applies positive AND NOT-excluded with existing OR-across-same-scope saved-search handling. Original sort/filter, input UI, saved-search persistence, TSV size/mtime invalidation, and Batch 1 clear actions retained. No TSV refresh or extra scan on status/sort changes added.
6. `src/activities/home/Ao3LibraryActivity.h` — adds `RECOVERY_CONFIRM`, Cancel/Proceed focus and two helper declarations; preserves original fields/actions.
7. `src/activities/home/Ao3LibraryActivity.cpp` — adds recovery confirmation state, wrapped approved library-specific warnings, framed grey panel and Cancel/Proceed; existing directory-index launch/callback moved without changing its mode or flags. Main management and Batch 1 secondary single-row management retained. No changes to indexing or membership logic here.
8. `src/activities/home/Ao3IndexActivity.cpp` — in the existing `DIR_INDEXING` renderer, distinguishes secondary progress labels and uses existing cumulative success/failure/skipped counts and `unindexedCount` for progress bar and display. Aligns the secondary batch-finished/completion counts with the same total. Main progress path retains its former per-batch processed count and labels. Existing `currentBookIndex++`, `requestUpdate(true)`, scanning, index writes, TSV commits, cross-index checks, 10/25/50 batches, callback and file paths remain untouched. Actual device progress visibility is still unverified.
9. `src/activities/home/BookActionActivity.cpp` — **unchanged byte-for-byte from accepted Batch 1**, included so this is one complete upload package preserving that change: framed file-location button/Browse Files and individual Reindex Book actions for all three libraries.

No other firmware source, SDK, index schema, saved-search storage schema or PlatformIO config was changed. No individual actions were removed/renamed, and no extra persistent files were introduced.

## Upstream-merge considerations

The original customized baseline already diverges from the uploaded official PinUIRestyle reference in the AO3 library, filtering and indexing flows. The additions in files 1-8 use customized APIs already present in the submitted baseline (`Ao3TagTextSearch`, `Ao3Librarian`, `Ao3IndexActivity` and the existing UI drawing API); file 9 belongs to Batch 1. `Ao3TagTextSearch.cpp/.h` do not exist in the supplied upstream snapshot; they are customized TSV files, not direct upstream replacements. There has been **no complete function-by-function upstream merge compatibility audit**; automatic upstream cherry-picking is not claimed safe.

## Compatibility, runtime and data safety

- New Tags exclusion work adds a prefix table per term and two result hash vectors per exclusion-bearing query. The vectors are instance-owned and cleared on cache invalidation and freeMemory. Cost grows with query and matched hash counts, not total TSV text length; the 512-byte input buffer remains bounded. No performance benchmark was run.
- Exclusion-only search applies NOT-tags to all index entries, including entries with no matching TSV row. These are correctly treated as not containing the excluded term within the available TSV, **not** as evidence that an EPUB's actual metadata is complete. A stale TSV can produce stale search results, same as before.
- The confirmation warning explicitly describes secondary-membership recovery limits; Cancel does not start indexing. The physical contents of the SD card are unchanged by this source package itself.
- Recovery progress counts depend on discovery's existing `unindexedCount` and incremental result counters. The already-existing error/discovery/headless renderer path is not redesigned or claimed repaired beyond the demonstrated denominator/label correction.
- Fixed UI layout and text-wrap are based on existing renderer methods. Visual fit has not been demonstrated on physical devices or every theme; no warning copy was shortened. A device issue should be presented for user decision, not silently fixed by shortening approved wording.

## Validation and deployment verdict

Static preservation checks: PASS. Host C++ focused matcher and parser tests: PASS. ZIP CRC/file completeness: PASS. Full PlatformIO build, device visual fit, actual secondary progress visibility, SD/runtime semantics and performance: NOT VERIFIED. **TEST branch only, not RELEASE.**
