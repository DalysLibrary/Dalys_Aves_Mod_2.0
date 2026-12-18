#!/usr/bin/env python3
"""Focused source assertions for indexing + AO3 folder access. No firmware build."""
from pathlib import Path
base = Path(__file__).resolve().parents[1]
def source(name): return (base / name).read_text()
index = source('src/activities/home/Ao3IndexActivity.cpp')
book = source('src/activities/home/BookActionActivity.cpp')
files = source('src/activities/home/FileBrowserActivity.cpp')
ao3 = source('src/activities/home/Ao3LibraryActivity.cpp')
opf = source('lib/Epub/Epub.cpp')
tsv = source('src/Ao3TagTextSearch.cpp')
checks = {
 'full OPF subject tags streamed': 'subjectSink->write' in opf and 'IN_DC_SUBJECT' in opf,
 'per-batch TSV commit + single reindex': index.count('Ao3TagTextSearch::commitPending()') >= 3,
 'bounded TSV streaming': 'uint8_t buffer[512]' in tsv and 'replaceFile(STAGING, PATH)' in tsv,
 'consistent TSV hash column': '%08lx\\t\\t' in tsv,
 'folder creation without deletion': all(key in index for key in ('"/AO3 Library Skipped"', 'root + "/01 REDOWNLOAD"', 'root + "/02 REPAIRED"', 'ensureMaintenanceFolders()')),
 'book path/mtime at end of menu': all(key in book for key in ('Modified: ', 'case 11:', 'uiScreen.takeBottom', 'filePath.c_str()', 'drawChrome()')),
 'physical FAT mtime decoded': 'modificationTime()' in book,
 'AO3-only book menu': 'BookActionMode::FULL, true' in ao3,
 'browse file highlighted': 'FileBrowserActivity::Mode::Books, filePath' in book and 'findEntry(fileName)' in files,
 'existing tombstoning remains': 'Ao3Librarian::tombstoneRecord(fullPath)' in files,
 'browser return is opt-in': 'returnAfterDeletionOf' in files,
 'AO3 avoids second deletion': '!actionRes->deletedInBrowser' in ao3,
 'repair is explicitly consented': all(k in index for k in ('DIR_REPAIR_CONFIRM', 'SINGLE_REPAIR_CONFIRM', 'No untouched copy is saved.', 'Skip leaves damaged EPUBs untouched.')),
 'secondary missing-entry recovery': all(k in ao3 for k in ('Recover Missing Bookmarks', 'Recover Missing Repository', 'Ao3IndexMode::DIRECTORY')),
 'secondary management retains recovery, not selected-book reindex': all(k in ao3 for k in ('Recover Missing Bookmarks', 'Recover Missing Repository', 'Ao3IndexMode::DIRECTORY', 'availableRows = mode_ == Ao3LibraryMode::REGULAR ? 2 : 1')) and 'Reindex Selected Book' not in ao3 and 'Ao3IndexMode::SINGLE, filePath' in book,
 'collision checks never rename duplicates': 'reportCollision("REDOWNLOAD"' in index and 'reportCollision("SKIPPED"' in index and ' (" + std::to_string(suffix)' not in index,
 'return to originating library': 'activityManager.goToAo3Library(0, Ao3LibraryMode::REGULAR)' not in ao3,
 'move to read remains in regular browse': 'case 10: rowTitles[i] = "Move to Read Folder"' in book and '!fromAo3Library' in book,
 'manual reindex shown in Main/Bookmarks/Repository': book.count('if (isEpub && !isAlreadyArchived)') == 2 and 'Ao3IndexMode::SINGLE, filePath' in book and 'if (isEpub && !isAlreadyArchived && !isBookmarked)' not in book,
 'single reindex writes into existing owner': 'Ao3Librarian::owningIndex(hash)' in source('src/activities/home/Ao3IndexActivity.h') and 'const char* owner = batchState ? nullptr : owningIndex(rec.cacheHash);' in source('src/Ao3Librarian.cpp'),
}
for label, ok in checks.items():
 print(('PASS: ' if ok else 'FAIL: ') + label)
if not all(checks.values()): raise SystemExit(1)
