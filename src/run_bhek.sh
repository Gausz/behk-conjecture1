#!/usr/bin/env bash
# run_bhek.sh N [CHUNKS]  - checks every connected graph on N vertices, in parallel chunks.
# Example: ./run_bhek.sh 11 32
# Needs nauty's geng (called "geng" or "nauty-geng") and ./bhek compiled in this folder.
# Resumable: finished chunks are skipped.
set -euo pipefail
N=${1:?usage: ./run_bhek.sh N [CHUNKS]}
MOD=${2:-32}
GENG=$(command -v geng || command -v nauty-geng) || { echo "geng not found (apt install nauty)"; exit 1; }
CORES=$(nproc)
OUT="res_n$N"; mkdir -p "$OUT"
echo "n=$N, $MOD chunks, $CORES cores. Start: $(date)"
seq 0 $((MOD-1)) | xargs -P "$CORES" -I{} sh -c \
  "[ -f $OUT/done_{} ] || { $GENG -c $N -q {}/$MOD | ./bhek > $OUT/cand_{}.txt 2> $OUT/summary_{}.txt && touch $OUT/done_{}; }"
echo "End: $(date)"
awk '{for(i=1;i<=NF;i++){split($i,a,"=");
  if(a[1]=="leidos")L+=a[2]; if(a[1]=="comprobados")C+=a[2];
  if(a[1]=="casi-igualdad(<1e-9)")E+=a[2]; if(a[1]=="VIOLACIONES(<-1e-7)")V+=a[2]}}
  END {print "graphs:",L," diameter 3-4:",C," equality cases:",E," VIOLATIONS:",V}' $OUT/summary_*.txt
