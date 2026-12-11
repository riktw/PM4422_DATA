#!/bin/bash
# Merge disks that contain a multivolume cpio or tar archive together
# usage: mergedisks.sh OUT VOL.img...      e.g. mergedisks.sh dunno.cpio disk_dunno_[123].img
set -eo pipefail; trap '[ $? = 0 ] || rm -f "$out"' EXIT
out=$1; shift
for f in "$@"; do
  read -r vol magic set < <(od -An -N12 -tu4 --endian=big "$f")
  [ "$magic" = 12345 ] || { echo "$f: not a multivol volume" >&2; exit 1; }
  echo "$vol $set $f"
done | sort -n | while read -r vol set f; do
  [ "$vol" = $((++n)) ] || { echo "volume $n missing or duplicated" >&2; exit 1; }
  [ -z "$s0" ] || [ "$set" = "$s0" ] || { echo "$f: from another set" >&2; exit 1; }; s0=$set
  dd if="$f" bs=512 skip=1 count=629 status=none                # blocks 1-629: archive data
done > "$out"
[ "$(od -An -N2 -tx1 "$out" | tr -d ' ')" = 71c7 ] && echo "$out: binary cpio (cpio -idmv < $out)" || echo "$out: tar (tar -xvf $out)"
