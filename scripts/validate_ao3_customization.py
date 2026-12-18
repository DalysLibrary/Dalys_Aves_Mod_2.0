#!/usr/bin/env python3
"""Static contract checks for the AvesO3 PinUIRestyle customization."""

from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]


def text(path: str) -> str:
    return (ROOT / path).read_text(encoding="utf-8")


def require(name: str, condition: bool) -> None:
    if not condition:
        print(f"FAIL: {name}")
        raise SystemExit(1)
    print(f"PASS: {name}")


compact = text("src/Ao3CompactIndexRecord.h")
paths = text("src/Ao3Paths.h")
librarian = text("src/Ao3Librarian.cpp")
indexer = text("src/activities/home/Ao3IndexActivity.cpp")
filter_cpp = text("src/activities/home/Ao3FilterPanel.cpp")
filter_h = text("src/activities/home/Ao3FilterPanel.h")
library = text("src/activities/home/Ao3LibraryActivity.cpp")
settings = text("src/activities/home/Ao3LibrarySettingsActivity.cpp")
archive = text("src/activities/Ao3ArchiveHelper.cpp")
end = text("src/activities/reader/Ao3EndOfBookActivity.cpp")
home = text("src/activities/home/HomeActivity.cpp")
tag_search = text("src/Ao3TagTextSearch.cpp")
receive = text("src/activities/network/Ao3ReceiveActivity.cpp")
sync = text("src/activities/network/AO3SyncActivity.cpp")
book_action = text("src/activities/home/BookActionActivity.cpp")

require("PSRAM capacity is 2000",
        "MAX_LIBRARY_BOOKS = 2000" in compact)

require("non-PSRAM upstream capacity is retained",
        "MAX_LIBRARY_BOOKS = 1000" in compact)

require("three independent indexes exist", all(token in paths for token in (
    "MAIN_INDEX", "BOOKMARKS_INDEX", "REPOSITORY_INDEX")))

require("over-capacity is distinct from corruption",
        "IndexHealth::OVER_CAPACITY" in librarian and
        "Refusing to replace invalid index" in librarian)

require("writer does not delete an over-capacity index",
        "Storage.remove(indexPath)" not in librarian)

require("Main indexing loads both secondary indexes", all(token in indexer for token in (
    "Ao3Paths::BOOKMARKS_INDEX",
    "Ao3Paths::REPOSITORY_INDEX",
    "collectWorkIdHashes")))

require("Work-ID duplicates are classified without deleting files",
        all(token in librarian for token in (
            "same-path-replacement",
            "updated-version",
            "second-physical-copy",
            "recordDuplicateCandidate")))

# Preserve the current approved destination for unsupported EPUBs.
require("unsupported EPUBs move to AO3 Library Skipped",
        'archiveRoot = "/AO3 Library Skipped"' in indexer and
        "moveToSkippedAo3(" in indexer and
        "Storage.rename(src.c_str(), dst.c_str())" in indexer)

require("damaged EPUB repair and download-again handling remain",
        all(token in indexer for token in (
            "patchZipHeaders",
            "salvageDamaged",
            "moveToDownloadAgain",
            "DIR_REPAIR")))

require("reading filter has Unread Reading Finished",
        all(token in filter_cpp for token in (
            '"Unread"', '"Reading"', '"Finished"')) and
        all(token in librarian for token in (
            "WAITING_FOR_CHAPTER",
            "NEW_CHAPTER_AVAILABLE")))

require("Additional Tags uses streaming TSV search",
        "Ao3TagTextSearch::collectMatches" in filter_cpp and
        "while (file.available())" in tag_search)

require("TSV is not rewritten or reduced to compact tags",
        "openFileForWrite" not in tag_search)

require("Bookmark and Archive transfers are index-only by default",
        "moveEpubOnTransfer" in archive and
        "transferRecord" in archive)

require("Finished remains a status-only end-of-book 
