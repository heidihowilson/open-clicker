#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
home="$root/local/xiao-button"
[[ $(uname -sm) == 'Linux x86_64' ]] || { echo 'Use Linux x86_64 for this pinned build.' >&2; exit 1; }
mkdir -p "$home/downloads" "$home/data" "$home/sketchbook"
df -h "$home"
[[ $(df -Pk "$home" | awk 'NR==2 {print $4}') -ge 3145728 ]] || {
  echo 'Keep at least 3 GiB free before setup.' >&2; exit 1;
}
while read -r sha url destination strip; do
  [[ -z "$sha" || "$sha" == \#* ]] && continue
  archive="$home/downloads/${url##*/}"
  if [[ ! -f "$archive" ]]; then
    curl --fail --location --retry 3 "$url" -o "$archive.part"
    mv "$archive.part" "$archive"
  fi
  echo "$sha  $archive" | sha256sum --check
  target="$home/$destination"
  if [[ ! -f "$target/.archive-sha256" ]] || [[ $(cat "$target/.archive-sha256") != "$sha" ]]; then
    mkdir -p "$target"
    tar -xf "$archive" --strip-components="$strip" -C "$target"
    printf '%s\n' "$sha" > "$target/.archive-sha256"
  fi
done < "$here/downloads.lock"
# Empty local indexes prevent mutable package resolution. All tools are above.
printf '{"packages":[]}\n' > "$home/data/package_index.json"
printf '{"libraries":[]}\n' > "$home/data/library_index.json"
cat > "$home/arduino-cli.yaml" <<EOF
directories:
  data: $home/data
  downloads: $home/downloads
  user: $home/sketchbook
board_manager:
  additional_urls: []
metrics:
  enabled: false
updater:
  enable_notification: false
EOF
"$home/bin/arduino-cli" version
"$home/tools/gcc/bin/arm-none-eabi-gcc" --version | head -1
