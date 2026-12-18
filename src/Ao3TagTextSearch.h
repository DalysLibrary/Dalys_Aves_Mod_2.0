#pragma once

#include <cstdint>
#include <string>
#include <vector>

class HalFile;

namespace Ao3TagTextSearch {

constexpr char PATH[] = "/.crosspoint/ao3_tag_text.tsv";

// Write a book's full OPF subjects during an existing publisher sniff pass;
// on success, stage its row for one batch-end merge of the original TSV.
// Failed operations leave the previous TSV untouched; pending rows are
// retried on the next indexing run.
bool beginBook(uint32_t hash, HalFile& out);
bool finishBook(HalFile& out, bool indexed);
bool commitPending();

// Streams the PC-generated TSV, plus committed on-device additions.
void collectMatches(const std::string& query, std::vector<uint32_t>& hashes);

}  // namespace Ao3TagTextSearch
