"""Controller, gain riding and pitch correction (offline, may read ahead)."""
import numpy as np

from analysis import HOP, SR

SCALES = {"major": (0, 2, 4, 5, 7, 9, 11), "minor": (0, 2, 3, 5, 7, 8, 10),
          "chromatic": tuple(range(12))}
NOTES = "C C# D D# E F F# G G# A A# B".split()


def smooth(v, seconds):
    """Zero-phase Hann smoothing of a frame-rate curve."""
    n = max(int(seconds * SR / HOP) | 1, 3)
    k = np.hanning(n + 2)[1:-1]
    return np.convolve(np.pad(v, n // 2, mode="edge"), k / k.sum(), "valid")


def to_samples(v, n):
    return np.interp(np.arange(n), np.arange(len(v)) * HOP, v)


def active(a, p):
    return a["level"] > max(p["floor"] + 12, p["quiet"] - 18)


def gain_ride(a, p, amount=0.6, limit=8.0):
    """Gain in dB per frame that pulls active frames toward the normal level."""
    on = active(a, p)
    if not on.any():
        return np.zeros_like(a["level"])
    raw = np.clip((p["normal"] - a["level"]) * amount, -limit, limit)
    idx = np.arange(len(raw))
    return smooth(np.interp(idx, idx[on], raw[on]), 0.08)


def states(a, p):
    """Weights of the close, wide and broken voice states, summing to one."""
    on = active(a, p)
    span = max(p["loud"] - p["normal"], 3.0)
    bspan = max(p["bright_hi"] - p["bright"], 200.0)
    effort = (a["level"] - p["normal"]) / span
    effort = 0.75 * effort + 0.25 * np.clip((a["bright"] - p["bright"]) / bspan, -1, 1)
    broken = np.clip((effort - 0.5) / 0.6, 0, 1) * on

    semi = 12 * np.log2(np.maximum(a["f0"], 1) / 55)
    still = np.zeros(len(semi))
    half = 24  # 120 ms each side
    for i in np.flatnonzero((a["f0"] > 0) & on):
        s = slice(max(i - half, 0), i + half + 1)
        v = semi[s][a["f0"][s] > 0]
        if len(v) > half:
            still[i] = np.clip((1.0 - np.std(v)) / 0.6, 0, 1)
    broken = smooth(broken, 0.06)
    wide = smooth(still, 0.12) * (1 - broken)
    return 1 - broken - wide, wide, broken


def drop_curve(a, p, broken, length=0.3):
    """Multiplier that falls to 0 just before a pushed line that follows a pause."""
    on = active(a, p)
    out = np.ones(len(on))
    n = int(length * SR / HOP)
    gap = int(0.25 * SR / HOP)
    last = -10 ** 6
    for i in range(gap, len(on)):
        onset = on[i] and not on[i - gap:i].any()
        if onset and broken[i:i + 100].max() > 0.5 and i - last > 400:
            out[max(i - n, 0):i] = 0
            last = i
    return smooth(out, 0.03)


def target_ratio(f0, strength, key, scale):
    """Frequency ratio per frame that moves f0 toward the nearest scale note."""
    root = NOTES.index(key)
    allowed = np.array([m for m in range(24, 96) if (m - root) % 12 in SCALES[scale]])
    ratio = np.ones(len(f0))
    v = f0 > 0
    midi = 69 + 12 * np.log2(f0[v] / 440)
    near = allowed[np.argmin(np.abs(midi[:, None] - allowed[None, :]), axis=1)]
    ratio[v] = 2 ** ((near - midi) * strength[v] / 12)
    return ratio


def psola(x, f0, ratio):
    """Time-domain pitch-synchronous overlap-add; unvoiced audio passes unchanged."""
    n = len(x)
    f = lambda t: f0[min(int(round(t / HOP)), len(f0) - 1)]
    out, norm, mask = np.zeros(n), np.zeros(n), np.zeros(n)
    voiced = f0 > 0
    edges = np.flatnonzero(np.diff(np.concatenate(([0], voiced.astype(int), [0]))))
    for start, stop in zip(edges[::2], edges[1::2]):
        lo, hi = max(start * HOP - HOP // 2, 0), min(stop * HOP - HOP // 2, n)
        if hi - lo < 4 * HOP:
            continue
        first = f0[start]
        period = SR / first
        t = lo + int(np.argmax(x[lo:lo + int(period) + 1]))
        marks = [t]
        while True:
            period = SR / (f(t) or first)
            a, b = int(t + 0.85 * period), int(t + 1.15 * period) + 1
            if b >= hi:
                break
            t = a + int(np.argmax(x[a:b]))
            marks.append(t)
        marks = np.array(marks)
        if len(marks) < 3:
            continue
        s = float(marks[0])
        while s <= marks[-1]:
            m = marks[np.argmin(np.abs(marks - s))]
            period = SR / (f(m) or first)
            r = ratio[min(int(round(s / HOP)), len(ratio) - 1)]
            half = int(round(period))
            c = int(round(s))
            left = min(half, m, c)
            right = min(half, n - m, n - c)
            w = np.hanning(2 * half + 1)[half - left:half + right]
            out[c - left:c + right] += x[m - left:m + right] * w
            norm[c - left:c + right] += w
            s += period / r
        fade = min(HOP, (marks[-1] - marks[0]) // 2)
        mask[marks[0]:marks[-1]] = 1
        mask[marks[0]:marks[0] + fade] = np.linspace(0, 1, fade)
        mask[marks[-1] - fade:marks[-1]] = np.linspace(1, 0, fade)
    mask[norm < 0.1] = 0
    wet = np.divide(out, norm, out=np.zeros(n), where=norm >= 0.1)
    return x * (1 - mask) + wet * mask
