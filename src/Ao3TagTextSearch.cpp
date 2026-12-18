#include "Ao3TagTextSearch.h"

#include <Arduino.h>
#include <HalStorage.h>

#include <algorithm>
#include <cstdio>
#include <functional>
#include <cctype>

namespace {

int hexDigit(char value) {
  if (value >= '0' && value <= '9') return value - '0';
  if (value >= 'a' && value <= 'f') return value - 'a' + 10;
  if (value >= 'A' && value <= 'F') return value - 'A' + 10;
  return -1;
}

char foldByte(char value) {
  const unsigned char byte = static_cast<unsigned char>(value);
  return byte < 0x80 ? static_cast<char>(std::tolower(byte)) : value;
}

}  // namespace

namespace Ao3TagTextSearch {
namespace {
constexpr char BOOK[] = "/.crosspoint/ao3_tag_book.tmp";
constexpr char PENDING[] = "/.crosspoint/ao3_tag_pending.tsv";
constexpr char STAGING[] = "/.crosspoint/ao3_tag_text.tmp";

// Copy existing and pending TSV bytes without keeping tag strings in RAM.
bool copy(HalFile& from, HalFile& to, uint64_t bytes = UINT64_MAX) {
  const bool unlimited = bytes == UINT64_MAX;
  uint8_t buffer[512];
  while (from.available() && bytes) {
    const size_t requested = bytes < sizeof(buffer) ? static_cast<size_t>(bytes) : sizeof(buffer);
    const int count = from.read(buffer, requested);
    if (count <= 0 || to.write(buffer, count) != static_cast<size_t>(count)) return false;
    if (!unlimited) bytes -= static_cast<uint64_t>(count);
    yield();
  }
  return unlimited ? !from.available() : bytes == 0;
}

uint32_t parseHash(const uint8_t* text) {
  uint32_t hash = 0;
  for (int i = 0; i < 8; ++i) {
    const int digit = hexDigit(static_cast<char>(text[i]));
    if (digit < 0) return UINT32_MAX;
    hash = (hash << 4) | static_cast<uint32_t>(digit);
  }
  return hash;
}

struct PendingRow {
  uint32_t hash;
  uint64_t start;
  uint64_t length;
};

// Only complete pending rows are trusted after power loss. Newer rows of the
// same book supersede older ones; partial tail cannot be appended to later.
bool inspectPending(HalFile& pending, std::vector<PendingRow>& rows) {
  uint8_t buffer[512];
  uint8_t prefix[10] = {};
  uint64_t offset = 0;
  uint64_t start = 0;
  uint8_t prefixCount = 0;
  while (pending.available()) {
    const int count = pending.read(buffer, sizeof(buffer));
    if (count <= 0) return false;
    for (int i = 0; i < count; ++i) {
      const uint8_t c = buffer[i];
      if (prefixCount < sizeof(prefix)) prefix[prefixCount++] = c;
      ++offset;
      if (c != '\n') continue;
      if (prefixCount >= 10 && prefix[8] == '\t' && prefix[9] == '\t') {
        const uint32_t hash = parseHash(prefix);
        if (hash != UINT32_MAX) {
          auto it = std::find_if(rows.begin(), rows.end(),
                                 [hash](const PendingRow& r) { return r.hash == hash; });
          if (it == rows.end()) rows.push_back({hash, start, offset - start});
          else { it->start = start; it->length = offset - start; }
        }
      }
      start = offset;
      prefixCount = 0;
    }
    yield();
  }
  if (start != offset) {
    // Truncate incomplete trailing data before new rows can be appended.
    // This does not remove any committed full row or touch the primary TSV.
    pending.close();
    HalFile fix = Storage.open(PENDING, O_RDWR);
    const bool ok = fix && fix.truncate(start);
    if (fix) fix.close();
    if (!ok) return false;
    pending = Storage.open(PENDING);
    return static_cast<bool>(pending);
  }
  return true;
}
}  // namespace

bool beginBook(uint32_t hash, HalFile& out) {
  out = Storage.open(BOOK, O_WRONLY | O_CREAT | O_TRUNC);
  if (!out) return false;
  char prefix[12];
  const int count = snprintf(prefix, sizeof(prefix), "%08lx\t\t", static_cast<unsigned long>(hash));
  if (count == 10 && out.write(prefix, count) == static_cast<size_t>(count)) return true;
  out.close();
  Storage.remove(BOOK);
  return false;
}

bool finishBook(HalFile& out, bool indexed) {
  if (!out) return false;
  const bool ended = out.write("\n", 1) == 1;
  out.close();
  if (!indexed || !ended) { Storage.remove(BOOK); return false; }
  HalFile in;
  if (!Storage.openFileForRead("AO3T", BOOK, in)) return false;
  // A partial tail from interrupted writes must not corrupt the next row.
  // Normal complete rows need no scan or rewrite between books.
  if (Storage.exists(PENDING)) {
    HalFile tail;
    if (Storage.openFileForRead("AO3T", PENDING, tail)) {
      const uint64_t size = tail.fileSize64();
      uint8_t last = 0;
      const bool intact = size == 0 || (tail.seek64(size - 1) && tail.read(&last, 1) == 1 && last == '\n');
      tail.close();
      if (!intact) return false; // recovery happens at the next batch commit
    }
  }
  HalFile pending = Storage.open(PENDING, O_RDWR | O_CREAT | O_AT_END);
  const uint64_t oldSize = pending ? pending.fileSize64() : 0;
  bool saved = pending && copy(in, pending);
  if (pending && !saved) pending.truncate(oldSize);
  if (pending) pending.close();
  in.close();
  if (saved) Storage.remove(BOOK);
  return saved;
}

bool commitPending() {
  HalFile pending;
  if (!Storage.openFileForRead("AO3T", PENDING, pending)) return !Storage.exists(PENDING);
  std::vector<PendingRow> rows;
  const bool valid = inspectPending(pending, rows);
  if (!valid) { if (pending) pending.close(); return false; }
  if (rows.empty()) { pending.close(); return false; }
  std::vector<uint32_t> updated;
  updated.reserve(rows.size());
  for (const auto& row : rows) updated.push_back(row.hash);
  std::sort(updated.begin(), updated.end());

  HalFile output = Storage.open(STAGING, O_WRONLY | O_CREAT | O_TRUNC);
  if (!output) { pending.close(); return false; }
  bool ok = true;
  bool endedOnNewline = true;
  if (Storage.exists(PATH)) {
    HalFile original;
    if (!Storage.openFileForRead("AO3T", PATH, original)) { output.close(); pending.close(); return false; }
    // Filter obsolete records using an 8-char prefix and a buffered writer,
    // never materializing an original TSV row even when its tag text is huge.
    uint8_t input[512], scratch[512], prefix[9];
    size_t used = 0;
    size_t prefixLen = 0;
    bool drop = false;
    bool deciding = true;
    auto emit = [&](uint8_t c) {
      scratch[used++] = c;
      if (used == sizeof(scratch)) {
        if (output.write(scratch, used) != used) ok = false;
        used = 0;
      }
    };
    while (ok && original.available()) {
      const int count = original.read(input, sizeof(input));
      if (count <= 0) { ok = false; break; }
      for (int i = 0; i < count && ok; ++i) {
        const uint8_t c = input[i];
        endedOnNewline = c == '\n';
        if (deciding) {
          prefix[prefixLen++] = c;
          if (prefixLen == sizeof(prefix)) {
            const uint32_t hash = c == '\t' ? parseHash(prefix) : UINT32_MAX;
            drop = hash != UINT32_MAX && std::binary_search(updated.begin(), updated.end(), hash);
            if (!drop) for (size_t n = 0; n < prefixLen; ++n) emit(prefix[n]);
            deciding = false;
          } else if (c == '\n') {
            for (size_t n = 0; n < prefixLen; ++n) emit(prefix[n]);
          }
        } else if (!drop) {
          emit(c);
        }
        if (c == '\n') { deciding = true; prefixLen = 0; drop = false; }
      }
      yield();
    }
    if (ok && deciding && prefixLen) for (size_t n = 0; n < prefixLen; ++n) emit(prefix[n]);
    if (ok && used && output.write(scratch, used) != used) ok = false;
    original.close();
  }
  // Separate old non-newline-terminated TSV from new rows.
  if (ok && !endedOnNewline) ok = output.write("\n", 1) == 1;
  // Append ONLY the most recent fully written row per hash.
  for (const auto& row : rows) {
    if (!ok || !pending.seek64(row.start)) { ok = false; break; }
    ok = copy(pending, output, row.length);
  }
  output.close();
  pending.close();
  if (!ok || !Storage.replaceFile(STAGING, PATH)) { Storage.remove(STAGING); return false; }
  Storage.remove(PENDING);
  return true;
}

void collectMatches(const std::string& query, std::vector<uint32_t>& hashes) {
  if (query.empty() || !Storage.exists(PATH)) return;
  std::string needle;
  needle.reserve(query.size());
  for (const char value : query) needle.push_back(foldByte(value));
  if (needle.empty()) return;

  HalFile file;
  if (!Storage.openFileForRead("AO3T", PATH, file)) return;
  uint32_t hash = 0;
  int hexCount = 0;
  int tabCount = 0;
  size_t matched = 0;
  bool invalidHash = false;
  bool lineMatched = false;
  // SD per-byte reads are extremely costly on ESP32; match within a bounded
  // buffer, preserving state across block and TSV row boundaries.
  uint8_t buffer[512];
  while (file.available()) {
    const int n = file.read(buffer, sizeof(buffer));
    if (n <= 0) break;
    for (int pos = 0; pos < n; ++pos) {
      const char value = static_cast<char>(buffer[pos]);
      if (value == '\r') continue;
      if (value == '\n') {
        if (lineMatched && !invalidHash && hexCount == 8) hashes.push_back(hash);
        hash = 0;
        hexCount = 0;
        tabCount = 0;
        matched = 0;
        invalidHash = false;
        lineMatched = false;
        continue;
      }
      if (hexCount < 8) {
        const int digit = hexDigit(value);
        if (digit < 0) invalidHash = true;
        else hash = (hash << 4) | static_cast<uint32_t>(digit);
        hexCount++;
        continue;
      }
      if (value == '\t') {
        tabCount++;
        matched = 0;
        continue;
      }
      if (tabCount < 2 || lineMatched || invalidHash) continue;
      const char folded = foldByte(value);
      if (folded == needle[matched]) {
        matched++;
        if (matched == needle.size()) lineMatched = true;
      } else {
        matched = (folded == needle[0]) ? 1 : 0;
      }
    }
    yield();
  }
  if (lineMatched && !invalidHash && hexCount == 8) hashes.push_back(hash);
  file.close();
  std::sort(hashes.begin(), hashes.end());
  hashes.erase(std::unique(hashes.begin(), hashes.end()), hashes.end());
}

void collectMatchesWithExclusions(const std::string& positive,
                                  const std::vector<std::string>& excluded,
                                  std::vector<uint32_t>& positiveHashes,
                                  std::vector<uint32_t>& excludedHashes) {
  if (!Storage.exists(PATH) || excluded.empty()) return;
  std::string needle;
  needle.reserve(positive.size());
  for (char c : positive) needle.push_back(foldByte(c));
  std::vector<std::string> negatives = excluded;
  for (auto& term : negatives) {
    for (char& c : term) c = foldByte(c);
  }
  // Prefix tables prevent overlapping matches from being missed, without
  // additional SD reads or fixed query/term limits.
  auto prefixTable = [](const std::string& term) {
    std::vector<size_t> prefix(term.size(), 0);
    for (size_t i = 1, j = 0; i < term.size(); ++i) {
      while (j && term[i] != term[j]) j = prefix[j - 1];
      if (term[i] == term[j]) ++j;
      prefix[i] = j;
    }
    return prefix;
  };
  const auto positivePrefix = prefixTable(needle);
  std::vector<std::vector<size_t>> negativePrefixes;
  negativePrefixes.reserve(negatives.size());
  for (const auto& term : negatives) negativePrefixes.push_back(prefixTable(term));
  std::vector<size_t> negativePositions(negatives.size(), 0);
  HalFile file;
  if (!Storage.openFileForRead("AO3T", PATH, file)) return;
  uint32_t hash = 0;
  int hexCount = 0, tabCount = 0;
  size_t matched = 0;
  bool invalidHash = false, lineMatched = needle.empty(), lineExcluded = false;
  auto finishLine = [&]() {
    if (!invalidHash && hexCount == 8) {
      if (lineMatched && !needle.empty()) positiveHashes.push_back(hash);
      if (lineExcluded) excludedHashes.push_back(hash);
    }
    hash = 0;
    hexCount = tabCount = 0;
    matched = 0;
    std::fill(negativePositions.begin(), negativePositions.end(), 0);
    invalidHash = lineExcluded = false;
    lineMatched = needle.empty();
  };
  uint8_t buffer[512];
  while (file.available()) {
    const int n = file.read(buffer, sizeof(buffer));
    if (n <= 0) break;
    for (int pos = 0; pos < n; ++pos) {
      const char value = static_cast<char>(buffer[pos]);
      if (value == '\r') continue;
      if (value == '\n') { finishLine(); continue; }
      if (hexCount < 8) {
        const int digit = hexDigit(value);
        if (digit < 0) invalidHash = true;
        else hash = (hash << 4) | static_cast<uint32_t>(digit);
        ++hexCount;
        continue;
      }
      if (value == '\t') {
        ++tabCount;
        matched = 0;
        std::fill(negativePositions.begin(), negativePositions.end(), 0);
        continue;
      }
      if (tabCount < 2 || invalidHash) continue;
      const char folded = foldByte(value);
      // Use the same sequential matching rule as collectMatches() for
      // the positive phrase; preserve its established semantics.
      if (!lineMatched && !needle.empty()) {
        while (matched && folded != needle[matched]) matched = positivePrefix[matched - 1];
        if (folded == needle[matched] && ++matched == needle.size()) lineMatched = true;
      }
      if (lineExcluded) continue;
      for (size_t i = 0; i < negatives.size(); ++i) {
        const auto& term = negatives[i];
        if (term.empty()) continue;
        size_t& at = negativePositions[i];
        while (at && folded != term[at]) at = negativePrefixes[i][at - 1];
        if (folded == term[at] && ++at == term.size()) { lineExcluded = true; break; }
      }
    }
    yield();
  }
  // Preserve the original reader's support for a final row without newline.
  if (hexCount == 8) finishLine();
  file.close();
  auto deduplicate = [](std::vector<uint32_t>& hashes) {
    std::sort(hashes.begin(), hashes.end());
    hashes.erase(std::unique(hashes.begin(), hashes.end()), hashes.end());
  };
  deduplicate(positiveHashes);
  deduplicate(excludedHashes);
}

}  // namespace Ao3TagTextSearch
