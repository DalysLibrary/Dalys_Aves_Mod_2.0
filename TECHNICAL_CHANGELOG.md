# Batch 1 — developer-facing changelog

## Exact baseline and integrity

Customized archive: `Dalys_Aves_Mod_2.0-DalysLibrary-indexing-2ndary-indexes-rework.txt` (binary ZIP), successfully read and integrity-checked. All four original source files extracted byte-for-byte from its `src/activities/home/` directory and edited directly. No Git commit, branch SHA or artifact incorporation history was provided, so none is assumed. An independently uploaded `AvesO3-PinUIRestyle (2).txt` (binary ZIP) was read for a limited comparison: all four customized files already diverge from upstream, and the new changes were based exclusively on the customized source. This is NOT a whole-repository upstream merge analysis.

## Approved source files (no others modified)

1. `src/activities/home/Ao3LibraryActivity.cpp`
   - `loop()` MANAGE_PANEL: one selectable recovery row in Bookmarks/Repository; wrap/navigation, hit handling and panel dimensions agree. Removed the secondary `Ao3IndexMode::SINGLE` management command **intentionally**, as later explicitly approved. The existing directory recovery dispatch remains intact; Main's `Index New Books`/`Settings` code branches are left intact.
   - `renderManagePanel()`: secondary row count one and height 156px rather than 216px; same Main 216px height, labels, and two actions. Retained progress/navigation, cache and store handling.
2. `src/activities/home/BookActionActivity.cpp`
   - `buildScreen()`: bottom physical EPUB path display has an outlined rounded rectangle and an additional tap hit area mapped to the original last `ACTION_ROW`. It uses the original logical Browse action, preserving its existing FileBrowserActivity constructor, originating-path deletion return and tombstone handling. Path text stays SMALL/REGULAR; selection visually highlights the button; the preexisting menu list, its separate Browse row, timestamp and all other actions remain.
   - No changes to `logicalRow()`, `listCount()`, `activateIndex()`, status persistence, delete or file-browser source. In FULL mode from all AO3 libraries, the path logical row is still last and `Reindex Book` still appears for non-archived EPUBs.
3. `src/activities/home/Ao3FilterPanel.cpp`
   - `clearFilterRow()`: three minimal independent pending-state reset paths; Fandom additionally resets dependent Relationship, as separately approved on 18 December, consistent with preexisting Fandom picker behavior. Folder Tree names are synchronized. No persistent index, TSV or search logic changes.
   - `setupOverlayUi()`/`onOverlayActionTrampoline()`: register and route dedicated clear-square touch actions, with distinct nonoverlapping row-hit areas. `loop()` adds keyboard Left-to-focus/Right-to-unfocus and Confirm for the clear square on the three rows. The search-bar X and Clear All logic remain.
   - `buildOverlayScreen()`: square size `rowHeight - 2` (1px top/bottom clearance), white/black+X active, grey/no X inactive, layout shifts filter-row label to the right. Original row value rendering and confirmation remain. Disabled relationship text checkerboard starts to the right of clear square to leave it visible.
4. `src/activities/home/Ao3FilterPanel.h`
   - Added one action ID, private helper and 1-bit focus state to support the above. Existing UI row definitions and filter state structures are not modified.

## Preservation / regression checklist

- Main AO3 management: retained two rows and handlers. Bookmarks/Repository: recovery retained and redundant selected-book reindex intentionally removed, one row on touch and hardware input.
- Long-press per-book Reindex Book: unchanged BookAction logical row and SINGLE dispatch, reachable from all three AO3 library modes via unchanged `BookActionMode::FULL, true` call. `!isAlreadyArchived` original visibility condition unchanged; secondary physical-folder detections continue to exclude Bookmarks/Repository as before.
- Existing directory index/progress, 10/25/50 batch options: no indexing source changes.
- Status/progress synchronization, Work IDs, cross-index duplicate protection, transfer settings, old index format, PSRAM limits: not touched; **not behaviorally device-validated**.
- Browse Files existing deletion, tombstoning, return boundary: no FileBrowserActivity changes. BookAction case 11 preserved. New tap target delegates to that existing case.
- TSV reading/update, search-bar X, sorting, saved searches, searches and current filters: no engine changes; new clear actions only update pending filter state.
- No SDK, indexing, membership tracking, storage-format or unrelated source file changed. No search exclusion feature in this batch.

## Performance, data safety, upstream compatibility

New filter clearing uses fixed-size field resets, no SD access. New clear icons use rectangle/line primitives; no icon asset or SDK change. The path button reuses an existing browser action and renders two text lines. The custom source differs from the uploaded upstream implementation and has not been rebased; these localized edits should be reviewed when merging future upstream updates. No data format changed. Existing recovery remains constrained by physical file location; do not rely on it as a lossless rebuild.

## Validation performed / NOT performed

- Performed: source ZIP integrity check; four-file exact-scope check; static assertions for primary/secondary action labels and handlers, browse routing, timestamp, button framing and filter-clear registrations; compiled/ran a standalone C++ menu mapping test (384 iterations of 128 representative flag combinations repeated for three equivalent AO3 long-press contexts); compiled/ran actual new independent clear implementation in a small C++ mock of the pending state; ZIP integrity and byte-equality verification with packaged replacements.
- NOT performed: full firmware PlatformIO compile (toolchain/SDK submodule not provisioned in the test container); firmware link; graphical screenshot / screen fit; on-device touch/button response; physical SD deletion/tombstoning; all 8 RC target builds; EEGO A4 or X4 Pro hardware tests; performance benchmark.

Verdict: all three Batch 1 feature groups are implemented at source level; full build and device behavior **not verified**. Upload only to an isolated TEST branch, not a release branch. Additional adjustments requiring new source paths or Batch 2 actions require new approval.
