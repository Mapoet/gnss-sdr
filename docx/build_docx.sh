#!/usr/bin/env sh
# Merge library technical Markdown chapters into a single Word document.
# Requires: pandoc >= 2.x
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
OUT="docx/GNSS-SDR-Library-Technical-Reference.docx"
if ! command -v pandoc >/dev/null 2>&1; then
  echo "pandoc not found. Install pandoc or read docx/*.md directly." >&2
  exit 1
fi

pandoc \
  -o "$OUT" \
  --metadata title="GNSS-SDR Library Technical Reference" \
  --metadata lang=zh-CN \
  "docx/01_introduction.md" \
  "docx/02_build_cmake.md" \
  "docx/03_source_tree.md" \
  "docx/04_control_plane.md" \
  "docx/05_signal_processing_interfaces.md" \
  "docx/06_data_and_message_flow.md" \
  "docx/07_algorithms_by_domain.md" \
  "docx/08_core_support.md" \
  "docx/09_tests_and_conf.md" \
  "docx/10_appendix_factory_implementations.md"

echo "Wrote $OUT"
