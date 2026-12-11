"""Render a dry vocal through the engine.

python3 render.py take.wav --calibration lines.wav --key A --scale minor --out out/
"""
import argparse
import json
import pathlib
import subprocess
import tempfile

import numpy as np
from scipy.io import wavfile
from scipy.signal import resample_poly

import analysis
import control
from analysis import SR

HERE = pathlib.Path(__file__).parent
BUILD = HERE / "build"


def read(path):
    sr, x = wavfile.read(path)
    if x.dtype.kind == "i":
        x = x / float(np.iinfo(x.dtype).max)
    elif x.dtype.kind == "u":
        x = (x.astype(float) - 128) / 128
    x = x.astype(np.float64)
    if x.ndim > 1:
        x = x.mean(axis=1)
    if sr != SR:
        x = resample_poly(x, SR, sr)
    return x


def host():
    exe = BUILD / "chain"
    sources = [HERE / "chain.dsp", HERE / "host.cpp"]
    if not exe.exists() or exe.stat().st_mtime < max(s.stat().st_mtime for s in sources):
        BUILD.mkdir(exist_ok=True)
        subprocess.run(["faust", "-lang", "cpp", str(sources[0]), "-o", str(BUILD / "chain.hpp")], check=True)
        subprocess.run(["clang++", "-O2", "-std=c++17", "-I", str(BUILD), str(sources[1]), "-o", str(exe)],
                       check=True)
    return exe


def run_chain(channels, settings):
    """channels: (samples, 5) array. Returns (samples, 2)."""
    exe = host()
    with tempfile.TemporaryDirectory() as tmp:
        src, dst = pathlib.Path(tmp, "i.raw"), pathlib.Path(tmp, "o.raw")
        channels.astype(np.float32).tofile(src)
        subprocess.run([str(exe), str(SR), str(src), str(dst)] + [f"{k}={v}" for k, v in settings.items()],
                       check=True)
        return np.fromfile(dst, np.float32).reshape(-1, 2).astype(np.float64)


def active_rms(x, mask):
    return np.sqrt(np.mean(x[mask] ** 2))


def render(dry, profile, key="A", scale="minor", tune=1.0, mutate=1.0, dirt=0.5):
    dry = np.pad(dry, (0, SR))  # room for tails
    a = analysis.analyse(dry)
    close, wide, broken = control.states(a, profile)
    broken = broken * mutate
    wide = np.minimum(wide, 1 - broken)
    close = 1 - wide - broken
    drop = control.drop_curve(a, profile, broken)
    strength = tune * np.clip(0.35 * close + 1.0 * wide + 0.35 * broken, 0, 1)
    ratio = control.target_ratio(a["f0"], strength, key, scale)
    tuned = control.psola(dry, a["f0"], ratio)
    n = len(dry)
    ridden = tuned * 10 ** (control.to_samples(control.gain_ride(a, profile), n) / 20)
    curves = [control.to_samples(c, n) for c in (close, wide, broken, drop)]
    settings = {"dirt": dirt, "level": profile["normal"], "sib_freq": profile["sib_freq"],
                "res_freq": profile["res_freq"], "res_cut": profile["res_cut"],
                "hpf": float(np.clip(profile["f0_low"] * 0.8, 50, 150))}
    wet = run_chain(np.stack([ridden] + curves, axis=1), settings)
    mask = control.to_samples(control.active(a, profile).astype(float), n) > 0.5
    # Match the dry loudness (plain RMS on voiced stretches) for fair comparison.
    wet *= active_rms(dry, mask) / max(active_rms(wet.mean(axis=1), mask), 1e-9)
    trim = min(1.0, 0.97 / max(np.abs(wet).max(), np.abs(dry).max()))
    curves = {"close": close, "wide": wide, "broken": broken, "drop": drop, "ratio": ratio}
    return dry * trim, wet * trim, curves


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("take")
    ap.add_argument("--calibration", nargs="+", help="calibration lines; default: the take itself")
    ap.add_argument("--key", default="A", choices=control.NOTES)
    ap.add_argument("--scale", default="minor", choices=list(control.SCALES))
    ap.add_argument("--tune", type=float, default=1.0)
    ap.add_argument("--mutate", type=float, default=1.0)
    ap.add_argument("--dirt", type=float, default=0.5, help="saturation drive, 0.1 to 1")
    ap.add_argument("--out", default="out")
    args = ap.parse_args()

    take = read(args.take)
    cal = np.concatenate([read(p) for p in args.calibration]) if args.calibration else take
    profile = analysis.calibrate(cal)
    dry, wet, curves = render(take, profile, args.key, args.scale, args.tune, args.mutate, args.dirt)
    out = pathlib.Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    wavfile.write(out / "dry_matched.wav", SR, dry.astype(np.float32))
    wavfile.write(out / "processed.wav", SR, wet.astype(np.float32))
    (out / "profile.json").write_text(json.dumps(profile, indent=2))
    share = {k: round(float(curves[k].mean()), 3) for k in ("close", "wide", "broken")}
    print(json.dumps({"profile": profile, "state_share": share}, indent=2))


if __name__ == "__main__":
    main()
