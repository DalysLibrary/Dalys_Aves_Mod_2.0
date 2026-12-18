# AvesO3 — Batch 2 complete-source replacement package (18 December 2026)

**For a separate GitHub TEST branch only. NOT validated for release or physical device use.** This ZIP contains complete replacement firmware source files under `replacement_files/`, not a patch. Copy each file from that folder to its matching path in a backup/test clone of the customized GitHub repository. The other files in the ZIP are documentation, not firmware replacements.

## Included changes

- Preserves the accepted Batch 1 menu, file-location button, and independent filter-clear buttons. The standalone `Reindex Book` in all three library long-press menus remains in the accepted Batch 1 BookAction file. Bookmarks/Repository management each still contains the single `Recover Missing` row; Main AO3 management retains its own actions.
- **Tags search only:** `Harry Potter -Voldemort` requires the continuous positive phrase `Harry Potter` in the TSV and excludes books whose indexed tag text contains `Voldemort`. `-Voldemort` alone is valid and includes books without that term. Multiple `-term` exclusions are evaluated together; hyphens inside a term are not modifiers. The existing positive Tags phrase matcher is reused when no exclusion is present. Saved searches retain their query and scope. **All, Title, Author and Series retain their original query semantics.** This does not add quotation-mark syntax or a new term-length limit. Original UI query-storage limits are unchanged.
- Both secondary **Recover Missing** actions first show separate grey-framed confirmation warnings with Cancel and Proceed buttons. The exact previously approved warning paragraphs are preserved. Cancel returns to the originating library; Proceed enters the existing directory recovery flow. The warning text is wrapped at the current width, not deliberately truncated.
- Secondary recovery progress now reports processed items against the **whole discovered unindexed count** across 10/25/50 batches, rather than resetting the counter to each batch. The Bookmarks and Repository progress titles are distinct. Main AO3 batch progress remains unchanged. The existing rendering/redraw path was retained: **actual visibility and physical UI fit are not yet proven on hardware.**

## Existing behavior intentionally preserved

- Three independent indexes, reading status/progress sidecars, source-path hashes, AO3 Work IDs and cross-index duplicate prevention.
- Existing `/.crosspoint/ao3_tag_text.tsv` layout, 512-byte buffered reading, update/merge/commit operation, and search cache keyed by query and TSV size/mtime. For an exclusion query the matching runs within one buffered TSV pass rather than reopening the file for each exclusion. No extra freshness scan, new persistent file, or global cache was added.
- Index-only transfers with `Move EPUBs on Bookmark/Archive` OFF, physical transfers with it ON, and the currently configured physical recovery folders. Bookmarks and Repository scans use their existing secondary folders; file-transfer path preservation and directory-creation changes are **out of scope**.
- The original Browse Files, `Reindex Book` long-press action, 10/25/50 batch choices, finished/WIP flags, cleanup and repair behavior.

## Recovery warnings and limitations

Recovery scans physically present EPUBs in the Bookmarks or Repository folder, without rebuilding existing valid entries. If books were bookmarked/archived with physical movement OFF, their EPUBs can still be in Main AO3. Missing secondary membership then cannot be inferred from location; recovery may require reindexing in Main AO3 and manually bookmarking or moving to Repository again. Reading progress/status that was not backed up may be unrecoverable.

**Back up the repository, SD card and especially `.crosspoint` index files, status sidecars and `progress.bin`, before any test.** Do not run recovery on the only copy of an SD card. Existing folder conventions include `/read/AO3 Bookmarks`, `/read/AO3 Repository`, and configurable Main AO3 root. Some cleanup/repair operations elsewhere in the existing firmware may modify original EPUBs; those behaviors were not changed in this batch.

## Honest validation

Successful: all source ZIP CRC checks; nine complete replacement files checked for source identity; focused static source-preservation checks; host C++ tests of Tags query parsing and buffered positive/negative TSV matching (including exclusion-only, overlap and block-boundary cases); output ZIP integrity. See `docs/VALIDATION.md` and `docs/TECHNICAL_CHANGELOG.md`.

**Not run:** complete PlatformIO firmware build for any board; exact linked SDK/device compilation; EEGO A4 or X4 Pro touch/button tests; warning visual-fit/legibility tests; actual recovery progress visibility on device; real SD performance, slow-card and power-loss tests. Source-level changes do not establish those results. Do not merge to release based on this package alone.

Known limitation: The recovery progress counter now has a consistent full-discovery denominator, but the reported absence of progress on device could still have an unobserved renderer/framebuffer cause. Inspect on hardware before treating the defect as closed.
