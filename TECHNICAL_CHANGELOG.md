# Changed files — technical log

- `lib/Epub/Epub.h`, `lib/Epub/Epub.cpp`: extend the existing OPF publisher probe with an optional Print sink for every subject, no separate extraction pass or permanent Epub allocations.
- `src/Ao3TagTextSearch.h`, `src/Ao3TagTextSearch.cpp`: per-book staging, streaming buffered update of original TSV, deduplicated pending updates and recovery from interrupted write using Storage.replaceFile. Retain existing read-only search scanner.
- `src/activities/home/Ao3IndexActivity.h`, `.cpp`: invoke tag capture/flush for single and batch indexing, skip rejected books, commit one batch, create/exclude maintenance folders without deleting existing content.
- `src/activities/home/BookActionActivity.h`, `.cpp`: AO3-only final path + Modified row, FAT time decoding, browsing file open, deletion result propagation and compact font.
- `src/activities/home/FileBrowserActivity.h`, `.cpp`: optional AO3 origin path, existing target selection using FileBrowserActivity::onEnter, targeted deletion callback, non-destructive Back to parent menu for AO3 launch only.
- `src/activities/home/Ao3LibraryActivity.cpp`: AO3 entry point and avoid double deletion on browser tombstone, navigate to Main after secondary-library physical deletion.
- `src/activities/ActivityResult.h`: explicit deletedInBrowser result field; separate from pre-existing delete request.
- `scripts/validate_indexing_folder.py`: static source contract checks for consolidated work.

Compiled firmware / hardware validation: NOT performed. Static checks only.
