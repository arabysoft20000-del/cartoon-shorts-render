#!/usr/bin/env python3
"""Plan a cartoon-shorts render and print GitHub Actions outputs.

Usage: plan.py <scene.cpp> <chunks> <fps>
Prints lines of the form key=value, ready to append to $GITHUB_OUTPUT.
"""
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ENGINE = ROOT / "cartoon-shorts" / "engine"


def main():
    scene = (ROOT / sys.argv[1]).resolve()
    chunks = int(sys.argv[2])
    fps = int(sys.argv[3])
    if not scene.exists():
        sys.exit(f"scene not found: {scene}")
    binary = scene.parent / "out" / ".build" / scene.stem
    if not binary.exists():
        sys.exit(f"engine binary not built: {binary}")
    env = dict(os.environ, RK_ROOT=str(ENGINE), EGL_PLATFORM="surfaceless")
    listed = subprocess.run([str(binary), "list"], cwd=ENGINE, env=env, capture_output=True, text=True)
    if listed.returncode:
        sys.exit(listed.stderr or listed.stdout or "engine list failed")
    names = [l.strip() for l in listed.stdout.splitlines() if l.startswith("  ")]
    if not names:
        sys.exit("the scene holds no RK_SCENE")
    name = scene.stem if scene.stem in names else names[0]
    r = subprocess.run([str(binary), "shots", name], cwd=ENGINE, env=env, capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stderr or r.stdout or "engine shots failed")
    rows = [l.split() for l in r.stdout.splitlines() if l.strip()]
    if not rows:
        sys.exit("engine shots returned no shots")
    t0 = min(float(x[1]) for x in rows)
    t1 = max(float(x[2]) for x in rows)
    total_frames = int(round((t1 - t0) * fps))
    if total_frames <= 0:
        sys.exit("the film has no frames")
    chunks = max(1, min(chunks, 20))
    print(f"binary={binary.relative_to(ROOT).as_posix()}")
    print(f"scene_name={name}")
    print(f"start={t0:.6f}")
    print(f"total_frames={total_frames}")
    print(f"total_seconds={(t1 - t0):.3f}")
    for k, (n, a, b, _speed) in enumerate(rows):
        print(f"shot{k}={n}:{float(a) - t0:.3f}+{float(b) - float(a):.3f}")


if __name__ == "__main__":
    main()
