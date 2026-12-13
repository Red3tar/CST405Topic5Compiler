#!/bin/bash
# ============================================================================
# run_bench.sh — Topic 6 performance measurements
#
#   cd bench && bash run_bench.sh            (run inside WSL / Linux)
#
# Produces, in bench/results/:
#   raw.csv        every single measurement, one row per compile/run
#   scaling.csv    compile-time scaling runs of the arithmetic benchmark
#   summary.md     tables with mean / min / max / spread over the repetitions
#
# What is measured
#   * Compilation time per phase  — from the compiler's METRICS line
#                                   (compiled WITHOUT -count, so timing and
#                                   static sizes are those of a normal build)
#   * Code size                   — TAC before / after optimization, and the
#                                   static MIPS instruction count, optimized
#                                   and -O0
#   * Work done                   — instructions executed in SPIM, from a
#                                   -count build, optimized and -O0
# ============================================================================
set -u
cd "$(dirname "$0")" || exit 1

# The statement list is a left-recursive chain and every phase walks it
# recursively, so stack depth grows with program LENGTH.  With the default
# 8 MB stack the compiler segfaults somewhere between 32K and 48K statements.
# Raise the limit so the 5x/10x scaling programs can be measured at all.
ulimit -s unlimited 2>/dev/null || ulimit -s 1048576

REPS=${REPS:-3}
ARITH_N=${ARITH_N:-4000}          # 1x size of the straight-line benchmark
SCALES="1 5 10"                   # multiples of ARITH_N for the scaling study
SPIM_TEXT=33554432                # 32 MB text segment; SPIM's default is 64 KB
SPIM_TIMEOUT=120                  # seconds; a runaway program is killed
C=../minicompiler
OUT=results
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

mkdir -p "$OUT"
( cd .. && make -s minicompiler ) || { echo "build failed"; exit 1; }

# --- inputs ------------------------------------------------------------------
for s in $SCALES; do bash gen_arith.sh $((ARITH_N * s)) > "$TMP/arith_${s}x.cm"; done
cp "$TMP/arith_1x.cm" arith.cm            # keep the 1x benchmark visible
BENCHES="arith nested_loop recursion"

# compile <src> <out.s> [flags]  -> prints the METRICS fields
compile() {
    local src=$1 dst=$2; shift 2
    timeout 600 $C "$src" "$dst" -q "$@" | awk '/^METRICS/ { $1=""; print substr($0,2) }'
}
# execute <file.s> -> prints "<program output on one line>|<instructions executed>"
execute() {
    local outp
    outp=$(timeout $SPIM_TIMEOUT spim -stext $SPIM_TEXT -file "$1" </dev/null 2>&1 \
           | tail -n +6 | head -c 4000)
    local count=$(echo "$outp" | awk '/instructions executed:/ { print $NF }')
    local prog=$(echo "$outp" | grep -v 'instructions executed' | tr '\n' ' ' | sed 's/ *$//')
    echo "${prog}|${count:-FAILED}"
}

HDR="bench,variant,rep,tac_before,tac_after,mips_static,lexparse_ms,ast_ms,semantic_ms,tac_ms,opt_ms,codegen_ms,total_ms,executed,output"
echo "$HDR" > "$OUT/raw.csv"
echo "scale,statements,rep,tac_before,tac_after,mips_static,lexparse_ms,ast_ms,semantic_ms,tac_ms,opt_ms,codegen_ms,total_ms" > "$OUT/scaling.csv"

# --- main measurements -------------------------------------------------------
for rep in $(seq 1 $REPS); do
  for b in $BENCHES; do
    src=$b.cm; [ "$b" = arith ] && src="$TMP/arith_1x.cm"
    echo "rep $rep: $b"

    # 1. normal optimized build: compile time + static size
    m=$(compile "$src" "$TMP/$b.s")
    echo "$b,O1-plain,$rep,$(echo $m | tr ' ' ','),," >> "$OUT/raw.csv"

    # 2. optimized, instrumented: instructions executed
    m=$(compile "$src" "$TMP/$b.cnt.s" -count)
    r=$(execute "$TMP/$b.cnt.s")
    echo "$b,O1-count,$rep,$(echo $m | tr ' ' ','),${r#*|},\"${r%|*}\"" >> "$OUT/raw.csv"

    # 3. unoptimized, instrumented: static size of -O0 code + instructions executed
    m=$(compile "$src" "$TMP/$b.o0.s" -O0 -count)
    r=$(execute "$TMP/$b.o0.s")
    echo "$b,O0-count,$rep,$(echo $m | tr ' ' ','),${r#*|},\"${r%|*}\"" >> "$OUT/raw.csv"
  done

  # --- compile-time scaling of the arithmetic benchmark ---
  for s in $SCALES; do
    echo "rep $rep: scaling ${s}x"
    m=$(compile "$TMP/arith_${s}x.cm" "$TMP/scale.s")
    echo "$s,$((ARITH_N * s * 4)),$rep,$(echo $m | tr ' ' ',')" >> "$OUT/scaling.csv"
  done
done

# --- summary -----------------------------------------------------------------
awk -F, -v reps=$REPS '
function stat(key, v) { n[key]++; s[key]+=v; if (!(key in mn) || v<mn[key]) mn[key]=v; if (!(key in mx) || v>mx[key]) mx[key]=v }
function fmt(key) { m = s[key]/n[key]; sp = (m > 0) ? 100*(mx[key]-mn[key])/m : 0;
                    return sprintf("%.3f (%.3f–%.3f, ±%.0f%%)", m, mn[key], mx[key], sp/2) }
FNR==1 { next }
FILENAME ~ /raw/ {
    k = $1 SUBSEP $2
    for (i = 4; i <= 13; i++) stat(k SUBSEP i, $i)
    if ($14 != "") stat(k SUBSEP 14, $14)
    out[$1] = $15; seen[$1]=1
}
FILENAME ~ /scaling/ {
    k = "S" SUBSEP $1; st[$1] = $2
    for (i = 4; i <= 13; i++) stat(k SUBSEP i, $i)
    scales[$1]=1
}
END {
    split("arith nested_loop recursion", B, " ")
    split("Lex+parse,AST,Semantic,TAC,Optimize,Codegen,TOTAL", P, ",")

    print "# Benchmark results\n"
    print "Each number is the mean of " reps " runs, followed by (min–max, ±half-spread as % of mean).\n"

    print "## 1. Compilation time per phase (ms, optimized build)\n"
    print "| Phase | arith | nested_loop | recursion |"
    print "|---|---|---|---|"
    for (p = 1; p <= 7; p++) {
        line = "| " P[p]
        for (b = 1; b <= 3; b++) line = line " | " fmt(B[b] SUBSEP "O1-plain" SUBSEP (p+6))
        print line " |"
    }

    print "\n## 2. Compile-time scaling (arithmetic benchmark)\n"
    print "| Size | Statements | Lex+parse | AST | Semantic | TAC | Optimize | Codegen | TOTAL |"
    print "|---|---|---|---|---|---|---|---|---|"
    split("1 5 10", SC, " ")
    for (i = 1; i <= 3; i++) {
        sc = SC[i]; line = "| " sc "x | " st[sc]
        for (p = 7; p <= 13; p++) line = line " | " sprintf("%.2f", s["S" SUBSEP sc SUBSEP p]/n["S" SUBSEP sc SUBSEP p])
        print line " |"
    }
    print "\nGrowth factor from 1x to 10x per phase (10.0 = linear):\n"
    line = "| Phase |"; sep = "|---|"
    for (p = 7; p <= 13; p++) { line = line " " P[p-6] " |"; sep = sep "---|" }
    print line; print sep
    line = "| 10x / 1x |"
    for (p = 7; p <= 13; p++) {
        a = s["S" SUBSEP 1 SUBSEP p]/n["S" SUBSEP 1 SUBSEP p]; z = s["S" SUBSEP 10 SUBSEP p]/n["S" SUBSEP 10 SUBSEP p]
        line = line " " (a > 0 ? sprintf("%.1f", z/a) : "n/a") " |"
    }
    print line

    print "\n## 3. Code size\n"
    print "| Benchmark | TAC before opt | TAC after opt | MIPS static (-O0) | MIPS static (optimized) |"
    print "|---|---|---|---|---|"
    for (b = 1; b <= 3; b++) {
        k = B[b]
        printf "| %s | %d | %d | %d | %d |\n", k,
            s[k SUBSEP "O1-plain" SUBSEP 4]/reps, s[k SUBSEP "O1-plain" SUBSEP 5]/reps,
            s[k SUBSEP "O0-count" SUBSEP 6]/reps, s[k SUBSEP "O1-plain" SUBSEP 6]/reps
    }

    print "\n## 4. Work done — instructions executed in SPIM\n"
    print "| Benchmark | -O0 | optimized | reduction | program output |"
    print "|---|---|---|---|---|"
    for (b = 1; b <= 3; b++) {
        k = B[b]; u = s[k SUBSEP "O0-count" SUBSEP 14]/reps; o = s[k SUBSEP "O1-count" SUBSEP 14]/reps
        printf "| %s | %d (spread %d) | %d (spread %d) | %.1f%% | %s |\n", k,
            u, mx[k SUBSEP "O0-count" SUBSEP 14]-mn[k SUBSEP "O0-count" SUBSEP 14],
            o, mx[k SUBSEP "O1-count" SUBSEP 14]-mn[k SUBSEP "O1-count" SUBSEP 14],
            (u > 0 ? 100*(u-o)/u : 0), out[k]
    }
}' "$OUT/raw.csv" "$OUT/scaling.csv" > "$OUT/summary.md"

echo
cat "$OUT/summary.md"
