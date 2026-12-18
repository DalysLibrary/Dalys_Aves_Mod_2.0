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
 'folder creation without deletion': '"/Skipped AO3", "/01 To Redownload", "/02 Repaired"' in index,
 'book path/mtime at end of menu': 'Modified: ' in book and 'case 11:' in book and 'filePath + "\\n" + fileModified' in book,
 'physical FAT mtime decoded': 'modificationTime()' in book,
 'AO3-only book menu': 'BookActionMode::FULL, true' in ao3,
 'browse file highlighted': 'FileBrowserActivity::Mode::Books, filePath' in book and 'findEntry(fileName)' in files,
 'existing tombstoning remains': 'Ao3Librarian::tombstoneRecord(fullPath)' in files,
 'browser return is opt-in': 'returnAfterDeletionOf' in files,
 'AO3 avoids second deletion': '!actionRes->deletedInBrowser' in ao3,
}
for label, ok in checks.items():
 print(('PASS: ' if ok else 'FAIL: ') + label)
if not all(checks.values()): raise SystemExit(1)
