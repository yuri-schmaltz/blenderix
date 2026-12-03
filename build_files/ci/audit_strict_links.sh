#!/usr/bin/env bash
# Reconfigure an already built Ninja tree for strict links and archive both results.
set -euo pipefail

build_dir=$1
audit_dir=$2
mkdir -p "$audit_dir"
cmake -S . -B "$build_dir" -DWITH_STRICT_BLENDER_LINK=ON > "$audit_dir/configure.log"

summary="$audit_dir/summary.txt"
git rev-parse HEAD > "$summary"
for target in bin/blender bin/tests/blender_test; do
    name=${target##*/}
    log="$audit_dir/$name.log"
    out="$audit_dir/$name.tsv"
    if ninja -C "$build_dir" "$target" > "$log" 2>&1; then
        : > "$out"
    else
        python3 build_files/ci/collect_undefined_symbols.py "$log" \
            --ninja-target "$target" --output "$out" || {
                tail -n 100 "$log" >&2
                exit 1
            }
    fi
    refs=$(grep -c 'undefined reference to' "$log" || true)
    pairs=$(wc -l < "$out")
    files=$(cut -f1 "$out" | sort -u | grep -c . || true)
    echo "$target: $refs references, $pairs object/symbol pairs, $files objects" | tee -a "$summary"
done
files=$(cut -f1 "$audit_dir/blender.tsv" "$audit_dir/blender_test.tsv" | sort -u | grep -c . || true)
echo "Objects across both targets: $files" | tee -a "$summary"
if [[ -n ${GITHUB_STEP_SUMMARY:-} ]]; then
    cat "$summary" >> "$GITHUB_STEP_SUMMARY"
fi
