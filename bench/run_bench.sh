#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
AM="$ROOT/build/arcamotion"
BM="$HOME/.local/bin/bloodmotion"
BM_REAL="$(readlink -f "$BM" 2>/dev/null || python3 -c "import os; print(os.path.realpath('$BM'))")"
HF="$ROOT/bench/hf-runner/node_modules/.bin/hyperframes"
OUT="$ROOT/bench/out"
mkdir -p "$OUT"

export HYPERFRAMES_NO_TELEMETRY=1

echo "=================================================================="
echo "  3-WAY BENCHMARK: HyperFrames vs BloodMotion vs ArcaMotion"
echo "=================================================================="
echo "Machine: $(sysctl -n machdep.cpu.brand_string) ($(sysctl -n hw.ncpu) cores, $(( $(sysctl -n hw.memsize) / 1073741824 )) GB RAM)"
echo "OS:      macOS $(sw_vers -productVersion) ($(uname -m))"
echo "Engines:"
echo "  ArcaMotion:  $($AM --version) | bin=$(ls -lh "$AM" | awk '{print $5}')"
echo "  BloodMotion: $($BM --version) | bin=$(ls -lh "$BM_REAL" | awk '{print $5}') | dir=$(du -sh "$HOME/.local/share/bloodmotion" | awk '{print $1}')"
echo "  HyperFrames: $($HF --version) | node_modules=$(du -sh "$ROOT/bench/hf-runner/node_modules" | awk '{print $1}')"
echo ""

# Helper: measure wall seconds and peak RSS (MB) using /usr/bin/time -l
# Usage: measure_cmd <label> <out_log> <cmd...>
measure_cmd() {
    local label="$1"; shift
    local logfile="$1"; shift
    local tlog="$OUT/time.tmp"
    local t0 t1 real_ms rss_bytes rss_mb
    t0=$(python3 -c 'import time; print(int(time.monotonic()*1000))')
    if /usr/bin/time -l "$@" >"$logfile" 2>"$tlog"; then
        t1=$(python3 -c 'import time; print(int(time.monotonic()*1000))')
        real_ms=$(( t1 - t0 ))
        rss_bytes=$(awk '/maximum resident set size/ {print $1}' "$tlog" | tail -n 1)
        rss_bytes=${rss_bytes:-0}
        rss_mb=$(python3 -c "print(f'{$rss_bytes / 1048576.0:.1f}')")
        echo "$label | ${real_ms} ms | ${rss_mb} MB"
    else
        t1=$(python3 -c 'import time; print(int(time.monotonic()*1000))')
        real_ms=$(( t1 - t0 ))
        echo "$label | FAILED (${real_ms} ms) — see $logfile / $tlog"
        tail -n 6 "$tlog" "$logfile" 2>/dev/null || true
    fi
}

echo "------------------------------------------------------------------"
echo "SCENE 1: hello-keyframes (1280x720 @ 30fps, 5s = 150 frames, COLD)"
echo "------------------------------------------------------------------"
for r in 1 2 3; do
    rm -rf "$ROOT/examples/hello-keyframes/.arcamotion-cache" "$OUT/s1_am_$r.mp4" "$OUT/s1_bm_$r.mp4" "$OUT/s1_hf_$r.mp4"
    measure_cmd "S1 R$r ArcaMotion " "$OUT/s1_am_$r.log" "$AM" render "$ROOT/examples/hello-keyframes/index.html" -o "$OUT/s1_am_$r.mp4" -q standard --no-cache --quiet
    measure_cmd "S1 R$r BloodMotion" "$OUT/s1_bm_$r.log" "$BM" render "$ROOT/examples/hello-keyframes/index.html" -o "$OUT/s1_bm_$r.mp4" -q standard --no-cache --quiet
    measure_cmd "S1 R$r HyperFrames" "$OUT/s1_hf_$r.log" "$HF" render "$ROOT/examples/hello-keyframes" -o "$OUT/s1_hf_$r.mp4" -q standard --quiet
done

echo ""
echo "------------------------------------------------------------------"
echo "SCENE 2: motion-cards (1920x1080 @ 60fps, 10s = 600 frames, GSAP+Canvas2D, COLD)"
echo "------------------------------------------------------------------"
for r in 1 2 3; do
    rm -rf "$ROOT/examples/motion-cards/.arcamotion-cache" "$OUT/s2_am_$r.mp4" "$OUT/s2_bm_$r.mp4" "$OUT/s2_hf_$r.mp4"
    measure_cmd "S2 R$r ArcaMotion " "$OUT/s2_am_$r.log" "$AM" render "$ROOT/examples/motion-cards/index.html" -o "$OUT/s2_am_$r.mp4" -q standard --no-cache --quiet
    measure_cmd "S2 R$r BloodMotion" "$OUT/s2_bm_$r.log" "$BM" render "$ROOT/examples/motion-cards/index.html" -o "$OUT/s2_bm_$r.mp4" -q standard --no-cache --quiet
    if [ "$r" -eq 1 ]; then
        measure_cmd "S2 R$r HyperFrames" "$OUT/s2_hf_$r.log" "$HF" render "$ROOT/examples/motion-cards" -o "$OUT/s2_hf_$r.mp4" -q standard --quiet
    fi
done

echo ""
echo "------------------------------------------------------------------"
echo "SCENE 3: Incremental Cache (motion-cards 600 frames 1080p60)"
echo "------------------------------------------------------------------"
rm -rf "$ROOT/examples/motion-cards/.arcamotion-cache" "$OUT/s3_am_cold.mp4" "$OUT/s3_am_warm.mp4" "$OUT/s3_bm_cold.mp4" "$OUT/s3_bm_warm.mp4"
measure_cmd "S3 ArcaMotion  COLD" "$OUT/s3_am_cold.log" "$AM" render "$ROOT/examples/motion-cards/index.html" -o "$OUT/s3_am_cold.mp4" -q standard --json
cat "$OUT/s3_am_cold.log"
measure_cmd "S3 ArcaMotion  WARM" "$OUT/s3_am_warm.log" "$AM" render "$ROOT/examples/motion-cards/index.html" -o "$OUT/s3_am_warm.mp4" -q standard --json
cat "$OUT/s3_am_warm.log"
measure_cmd "S3 BloodMotion COLD" "$OUT/s3_bm_cold.log" "$BM" render "$ROOT/examples/motion-cards/index.html" -o "$OUT/s3_bm_cold.mp4" -q standard --quiet
measure_cmd "S3 BloodMotion WARM" "$OUT/s3_bm_warm.log" "$BM" render "$ROOT/examples/motion-cards/index.html" -o "$OUT/s3_bm_warm.mp4" -q standard --quiet

echo ""
echo "------------------------------------------------------------------"
echo "VISUAL PARITY (SSIM & PSNR via FFmpeg)"
echo "------------------------------------------------------------------"
if [ -f "$OUT/s1_am_1.mp4" ] && [ -f "$OUT/s1_bm_1.mp4" ]; then
    echo "Scene 1 ArcaMotion vs BloodMotion:"
    ffmpeg -i "$OUT/s1_am_1.mp4" -i "$OUT/s1_bm_1.mp4" -lavfi "ssim;[0:v][1:v]psnr" -f null - 2>&1 | grep -E "SSIM|PSNR" || true
fi
if [ -f "$OUT/s1_am_1.mp4" ] && [ -f "$OUT/s1_hf_1.mp4" ]; then
    echo "Scene 1 ArcaMotion vs HyperFrames:"
    ffmpeg -i "$OUT/s1_am_1.mp4" -i "$OUT/s1_hf_1.mp4" -lavfi "ssim;[0:v][1:v]psnr" -f null - 2>&1 | grep -E "SSIM|PSNR" || true
fi
if [ -f "$OUT/s2_am_1.mp4" ] && [ -f "$OUT/s2_bm_1.mp4" ]; then
    echo "Scene 2 ArcaMotion vs BloodMotion:"
    ffmpeg -i "$OUT/s2_am_1.mp4" -i "$OUT/s2_bm_1.mp4" -lavfi "ssim;[0:v][1:v]psnr" -f null - 2>&1 | grep -E "SSIM|PSNR" || true
fi
if [ -f "$OUT/s2_am_1.mp4" ] && [ -f "$OUT/s2_hf_1.mp4" ]; then
    echo "Scene 2 ArcaMotion vs HyperFrames:"
    ffmpeg -i "$OUT/s2_am_1.mp4" -i "$OUT/s2_hf_1.mp4" -lavfi "ssim;[0:v][1:v]psnr" -f null - 2>&1 | grep -E "SSIM|PSNR" || true
fi

echo ""
echo "------------------------------------------------------------------"
echo "OUTPUT FILE VERIFICATION (ffprobe)"
echo "------------------------------------------------------------------"
for f in "$OUT/s1_am_1.mp4" "$OUT/s1_bm_1.mp4" "$OUT/s1_hf_1.mp4" "$OUT/s2_am_1.mp4" "$OUT/s2_bm_1.mp4" "$OUT/s2_hf_1.mp4"; do
    if [ -f "$f" ]; then
        info=$(ffprobe -v error -select_streams v:0 -show_entries stream=codec_name,width,height,nb_frames,r_frame_rate -of csv=p=0 "$f")
        sz=$(ls -lh "$f" | awk '{print $5}')
        echo "  $(basename "$f"): $info | size=$sz"
    fi
done
