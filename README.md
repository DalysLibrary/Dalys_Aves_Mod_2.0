# AvesO3 — indexing + AO3 physical file access (replacement package)

Source of truth: supplied `Dalys_Aves_Mod_2.0-DalysLibrary-merge-with-2.0 (3).txt` (a ZIP archive renamed to TXT).
This is ONE consolidated source overlay. DO NOT apply earlier indexing ZIPs first.

## Apply to GitHub

1. Back up your GitHub branch and current firmware source. Extract `replacement_files/` into the root of that EXACT version of the repository, preserving paths and overwriting only the 12 listed source files. Copy `scripts/validate_indexing_folder.py` to `scripts/`.
2. Do not delete other files and do not overwrite unrelated files from a different fork.
3. Execute `python3 scripts/validate_ao3_customization.py` and `python3 scripts/validate_indexing_folder.py`.
4. Compile every firmware target in your release-candidate matrix using the existing GitHub workflows. This ZIP is SOURCE ONLY, not flash-ready firmware.
5. Hardware-test on EEGO Read A4 or Xteink X4 Pro (all relevant navigation types) before release.

## Features

* AO3 Main/Bookmarks/Repository long-press book action has a final selectable small-font row: actual physical EPUB path followed by `Modified: YYYY-MM-DD HH:MM`. It uses the FAT filesystem date/time and says `unavailable` if missing. The path opens standard Browse Files with that book initially selected. The ordinary Browse Files interface is not redesigned.
* Existing browser deletion/tombstoning remains. Successful deletion of the book that launched Browse Files returns to the library, and returns to Main if the originating AO3 view was Bookmarks or Repository. Non-deletion Back returns to the same book menu. Ordinary Browse Files retains previous behavior.
* When indexing an EPUB, the existing publisher OPF sniff pass streams ALL dc:subject text, without constructing a RAM tag list. On successful indexing, one hash+two-tab TSV row goes to SD staging; a 10/25/50-book batch finishes with a single streaming replacement of `ao3_tag_text.tsv`, not 10/25/50 individual rewrites. Manual reindex commits immediately. The TSV search method and existing binary index format are unchanged.
* Staged TSV replacement uses `.tmp` and the existing `Storage.replaceFile` method. Pending records are retried on next indexing startup; latest complete entry for each hash wins. Incomplete trailing pending rows are discarded on commit (not library data). Existing third-party PC TSV rows are preserved except updated book hashes.
* Non-destructively creates `/Skipped AO3`, `/01 To Redownload`, `/02 Repaired` at Main indexing settings load and excludes those roots and contents. The baseline already uses `/Skipped AO3` and `<configured AO3 folder>/Download again` for existing recovery operations; that behavior is intentionally retained. Creation of the additional folders does NOT move existing files or change repair logic.

## Important scope limits and caveats

* The changes are applied to the provided exact firmware archive and passed static checks. Full PlatformIO compilation was not possible in this environment: the `freeink-sdk` submodule is empty in the supplied archive, and PlatformIO is not installed. Device interaction/performance benchmarks remain unverified.
* GitHub source was not modified directly; the overlay is ready to copy into a separate GitHub branch. The user-supplied archive remains the baseline, not the remote default branch.
* FAT modified time is the filesystem's stored timestamp; device timezone settings may not match the origin PC timezone.
* No historical sidecar backups, deletion of obsolete user files, or expanded repair processing has been added. The detailed repair work remains Windows-side only.
* The additional maintenance roots have the historical requested names; the baseline's existing `Download again` and archive operations remain unchanged to avoid damaging paths.
* Since the SDK submodule was not included, the small-font list wrapping and selected-file highlighting must be verified on actual hardware. This is a source candidate, not a successful firmware build.

## Verification included

`validation/static-checks.txt` contains both validator outputs. `changes.patch` is a unified diff against the exact uploaded ZIP, and `manifest.sha256` lists hashes of all delivered source files. Only replace files under `replacement_files/`; the patch is optional for review.
