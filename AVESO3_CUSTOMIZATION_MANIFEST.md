# AvesO3 PinUIRestyle customization manifest

Foundation: official `AvesO3-PinUIRestyle` source supplied by the user. The older `bookmarks-adv-filter-integration` source was used only as a feature reference.

## Implemented contracts

- Main, Bookmarks, and Repository use the unchanged 239-byte AO3 index record format.
- PSRAM builds allow 2,000 records per index. Non-PSRAM builds retain the upstream 1,000-record cap.
- Structurally valid over-capacity indexes are read-only rather than deleted, rebuilt, or truncated. A device-safe capped view can be browsed; mutations are refused.
- Repository is a third home-screen library with independent sort/filter state.
- Bookmark and Archive operations transfer index membership without moving the EPUB by default. `Move EPUBs on Bookmark/Archive` enables future physical transfers. `Move to Read` remains an explicit separate operation.
- Finished is a reading-status change only. It does not move or archive a book.
- Main indexing loads path hashes and stable AO3 Work IDs from both secondary indexes before adding records. Same-work discoveries are classified as same-path replacements, updated versions, or second physical copies and recorded under `/.crosspoint/ao3_duplicate_candidates.tsv`; files are not deleted or renamed.
- The native filter panel adds Unread, Reading, and Finished. `START` and `MARKED_FOR_LATER` map to Unread; `READING`, `WAITING_FOR_CHAPTER`, and `NEW_CHAPTER_AVAILABLE` map to Reading; `FINISHED` maps to Finished. Upstream WIP transitions are unchanged.
- Native search adds an Additional Tags scope backed by a streaming, read-only scan of `/.crosspoint/ao3_tag_text.tsv`. Full PC-generated rows are not shortened or rebuilt. Duplicate rows are deduplicated in search results and obsolete hashes cannot match a current index entry.
- Unsupported EPUBs found by Main indexing are moved without overwrite to `/AO3 Library Skipped` with relative paths preserved. Damaged EPUBs can be offered optional on-device repair after indexing, with a warning that original files may be modified without backup; unsuccessful repair can move to `<AO3 root>/01 REDOWNLOAD`. `<AO3 root>/02 REPAIRED` is created for externally preserved originals. Legacy maintenance locations are excluded and not deleted.
- `Refresh Updated EPUBs` and its snapshot/pending-marker tracking have been removed. Main, Bookmarks and Repository retain explicit single-book reindexing from book actions; secondary management also retains Reindex Selected Book alongside separate Recover Missing entries. Work-ID duplicate classification and its TSV report remain independent of refresh.
- End-of-book Bookmark, Finished, Archive, Move to Read, AO3 page, series, and update actions remain on the screen. Only Go Home performs home navigation. The centered reminder is exactly: `Remember to leave kudos and a comment on the AO3 story page. :)`
- Main-only automatic folder indexing is preserved. Bookmarks and Repository are not auto-scanned; they are changed by explicit membership actions and maintenance. Their normal browsing, filters, navigation, manual selected-book reindex and explicit physical-folder recovery remain available. Files left physically in Main with lost secondary membership cannot be classified by recovery alone.
- The upstream `swapNavButtons` preference, hardware navigation, and filter Back/left-edge behavior remain intact. Secondary-library management shows Recover Missing and, when at least one entry exists, Reindex Selected Book; Settings remains Main-only.

## Validation

Run from the repository root:

```bash
python3 scripts/validate_ao3_customization.py
./bin/clang-format-fix -g
pio run -e default
pio run -e x4pro
```

The rollback static contract validator was run in the delivery environment. Full PlatformIO builds and hardware regression tests were not run here; run them on your configured toolchain before merging.

Hardware checks remain required for Main auto-indexing, index-only transfers, optional movement, over-capacity read-only browsing, all four orientations, manual reindex, and internal/PSRAM heap headroom.
