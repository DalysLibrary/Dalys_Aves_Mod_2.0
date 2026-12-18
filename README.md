# AvesO3 — GitHub replacement source package (17 December 2026)

This is a collection of **complete replacement source files**, not a Git patch and not firmware to flash. The paths inside `replacement_files/` correspond to the existing directories in the supplied AvesO3 repository. The package is based on the exact uploaded `Dalys_Aves_Mod_2.0-DalysLibrary-merge-with-2.0-indexing-changes.txt` archive plus the uploaded `AVESO3-pinned-SDK-corrections-SOURCE-NOT-FLASH-READY.txt` corrections, with two focused single-book reindex corrections. The original firmware archive is not changed in your OneDrive or GitHub.

## Before using the files

Back up the GitHub branch and SD card. Upload the contents of `replacement_files/` to **matching repository paths** on a new GitHub branch, preserving each full filename and folder. Replace only the files included here. Do not upload `replacement_files` as an extra folder inside the repository. Do not apply an earlier corrections ZIP or patch on top of these files. Do not replace the `freeink-sdk` submodule; it is deliberately not included. Run your normal firmware builds and test on an actual device before merging into your release branch.

**Status: source candidate only.** The source-specific assertions passed, including a native host-compiled check of the book menu's 256 flag combinations. PlatformIO firmware compilation, SDK-dependent linking, every target's build, and device/UI tests were not possible in this environment. The package is suitable for a **trial branch upload for GitHub Actions validation**, not yet certified safe to merge into a live release or flash. Source assertions are not proof of device behavior.

## Changes users will see

- A book's long-press menu in Main AO3, Bookmarks, or Repository preserves **Reindex Book**, including already-bookmarked EPUBs. A second path, **Reindex Selected Book**, remains in the management panel for Bookmarks and Repository when a book is selected. Neither action is replaced by recovery.
- The same secondary management panel also offers **Recover Missing Bookmarks** or **Recover Missing Repository**. Recovery scans the corresponding physical `/read/AO3 Bookmarks` or `/read/AO3 Repository` folder; it adds books missing from the selected index without intentionally deleting healthy index entries. Recovery does **not** infer lost membership from EPUBs left in the original AO3 folder. If you previously used index-only Bookmark/Repository transfers and lost their index, those memberships may not be recoverable through this command.
- The single existing **Move EPUBs on Bookmark/Archive** option is OFF by default. OFF changes only index membership; ON optionally moves EPUBs to the established `/read/` folders. Ordinary `Move to Read Folder` stays available outside AO3 library menus. The separate reorganisation of older secondary EPUBs has **not** been added.
- Main indexing creates `/AO3 Library Skipped/` at SD root and `01 REDOWNLOAD/` and `02 REPAIRED/` inside your configured AO3 folder, while excluding those locations and the previous maintenance locations from new scans. Moved problematic files retain their author/subfolder paths. Existing maintenance files are not automatically deleted or migrated. `02 REPAIRED` is reserved for original files saved by external repair tools; the reader's lightweight repair does not save an original copy.
- After normal indexing batches, the reader can offer an optional repair attempt for damaged EPUBs. **Continue** permits modification of the original EPUB without a saved untouched backup; **Skip** leaves it alone. If repair fails, it can move the EPUB into `01 REDOWNLOAD`. Existing filenames are not overwritten: collisions are logged, and both original and destination are left intact.
- AO3 long-press menus display the physical EPUB path in a small footer and the modified date beneath the title. **Browse file location** opens that EPUB in the normal file browser. Deleting the selected file from that AO3-launched browser returns to the originating library (Main, Bookmarks or Repository); normal Browse Files navigation is unchanged.
- The existing Additional Tags TSV streaming behavior and compact binary index format are intended to remain unchanged. Work ID duplicate prevention, existing reading status, and stored progress use the existing code paths; they still require real-device verification.

## Known limitations

- Recovery from the secondary `/read/` directory cannot reconstruct which EPUBs belonged to Bookmarks or Repository if their files never moved out of the Main AO3 directory and the secondary index is lost.
- Repair is basic ZIP-header repair, not general EPUB conversion or deep repair. The device can modify the original file; maintain an SD backup before using it.
- An occupied redownload or skipped-book path means no overwrite and no automatic renamed copy. Examine the on-device failure report and `/.crosspoint/ao3_collisions.log`.
- Firmware compilation and physical-device tests remain outstanding; touch and hardware-button navigation, different orientations, full/corrupt indexes and SD card interruption cases need checking before release.
- No Windows converter/indexer, plugin functionality, SDK edits, or mass movement of already-bookmarked/repository EPUBs is included.

## Included files and verification

`replacement_files/` contains full GitHub-relative `.cpp`, `.h`, `.py` and updated documentation files. `verification/` contains actual static validation outputs, the menu-logic host test result, a SHA-256 file manifest, and the implementation/validation checklist. Do not copy the verification folder into the firmware repository. See `TECHNICAL_CHANGELOG.md` for file-level details.
