#!/usr/bin/env python3
"""Generate ring-buffer throughput and latency benchmark plot from compiled C++ binary."""
import csv
import io
import subprocess
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parents[1]
BIN = ROOT / "build" / "aim_template_app"
ASSETS = ROOT / "docs" / "assets"
ASSETS.mkdir(parents=True, exist_ok=True)


def main() -> None:
    plt.rcParams["font.family"] = "DejaVu Sans"

    out = subprocess.check_output([str(BIN), "--bench"], text=True)
    rows = list(csv.DictReader(io.StringIO(out)))

    wcs = [int(r["word_count"]) for r in rows]
    mfps = [float(r["mframes_per_sec"]) for r in rows]
    lats = [float(r["latency_ns"]) for r in rows]

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11.0, 4.4), dpi=160)

    bars1 = ax1.bar([f"{w}w" for w in wcs], mfps, color="#4c78a8", width=0.52)
    for b, v in zip(bars1, mfps):
        ax1.text(b.get_x() + b.get_width() / 2.0, v + max(mfps) * 0.02, f"{v:.1f}", ha="center", va="bottom", fontsize=9)
    ax1.set_xlabel("MIL-STD-1553B Frame Payload Size (16-bit Words)")
    ax1.set_ylabel("Throughput (Million Frames / s)")
    ax1.set_title("Zero-Allocation RingBuffer Push+Pop Throughput\n(200,000 Frames per Point, -O3 Release)")
    ax1.set_ylim(0, max(mfps) * 1.2)
    ax1.grid(axis="y", linestyle="--", alpha=0.45)

    bars2 = ax2.bar([f"{w}w" for w in wcs], lats, color="#54a24b", width=0.52)
    for b, v in zip(bars2, lats):
        ax2.text(b.get_x() + b.get_width() / 2.0, v + max(lats) * 0.02, f"{v:.1f} ns", ha="center", va="bottom", fontsize=9)
    ax2.set_xlabel("MIL-STD-1553B Frame Payload Size (16-bit Words)")
    ax2.set_ylabel("Mean Roundtrip Latency (ns / frame)")
    ax2.set_title("Per-Frame Enqueue + Dequeue Latency")
    ax2.set_ylim(0, max(lats) * 1.2)
    ax2.grid(axis="y", linestyle="--", alpha=0.45)

    fig.tight_layout()
    fig.savefig(ASSETS / "ring-buffer-benchmark.png", bbox_inches="tight")
    plt.close(fig)


if __name__ == "__main__":
    main()
