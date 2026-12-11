"""Frame analysis and per-performer calibration."""
import numpy as np

SR = 48000
HOP = 240  # 5 ms
WIN = 2048
F0_MIN, F0_MAX = 65.0, 600.0


def frames(x):
    """Centred frames of x, one per HOP samples."""
    pad = np.pad(x, (WIN // 2, WIN))
    n = len(x) // HOP + 1
    return np.lib.stride_tricks.sliding_window_view(pad, WIN)[::HOP][:n]


def yin(f, threshold=0.15):
    """Pitch in Hz of one frame, 0 when aperiodic (de Cheveigne and Kawahara 2002)."""
    tmax = int(SR / F0_MIN)
    w = len(f) - tmax
    size = 2 * len(f)
    cross = np.fft.irfft(np.fft.rfft(f, size) * np.conj(np.fft.rfft(f[:w], size)), size)[:tmax]
    energy = np.concatenate(([0.0], np.cumsum(f * f)))
    d = energy[w] + energy[w:w + tmax] - energy[:tmax] - 2 * cross
    d = np.maximum(d, 0)
    norm = d * np.arange(tmax) / np.maximum(np.cumsum(d), 1e-12)
    norm[0] = 1
    tmin = int(SR / F0_MAX)
    below = np.flatnonzero(norm[tmin:] < threshold)
    if not len(below):
        return 0.0
    t = below[0] + tmin
    while t + 1 < tmax and norm[t + 1] < norm[t]:
        t += 1
    if 0 < t < tmax - 1:
        a, b, c = norm[t - 1], norm[t], norm[t + 1]
        t = t + 0.5 * (a - c) / max(a - 2 * b + c, 1e-12)
    return SR / t


def analyse(x):
    """Per-frame level (dB), pitch (Hz), brightness (Hz) and sibilance ratio."""
    f = frames(x)
    short = f[:, WIN // 2 - HOP * 2:WIN // 2 + HOP * 2]
    level = 10 * np.log10(np.mean(short ** 2, axis=1) + 1e-12)
    mid = f[:, WIN // 2 - 512:WIN // 2 + 512] * np.hanning(1024)
    power = np.abs(np.fft.rfft(mid, axis=1)) ** 2
    freq = np.fft.rfftfreq(1024, 1 / SR)
    total = power.sum(axis=1) + 1e-12
    bright = (power * freq).sum(axis=1) / total
    sib = power[:, freq > 4500].sum(axis=1) / total
    f0 = np.array([yin(fr) if lv > -60 else 0.0 for fr, lv in zip(f, level)])
    return {"level": level, "f0": f0, "bright": bright, "sib": sib}


def calibrate(x):
    """Voice profile from one or more concatenated calibration lines."""
    a = analyse(x)
    level, f0 = a["level"], a["f0"]
    floor = np.percentile(level, 5)
    active = level > max(floor + 12, np.max(level) - 45)
    voiced = active & (f0 > 0) & (a["sib"] < 0.3)
    if voiced.sum() < 100:
        raise ValueError("calibration needs at least 0.5 s of voiced sound")
    sibilant = active & (a["sib"] > 0.5)

    f = frames(x)[:, WIN // 2 - 1024:WIN // 2 + 1024]
    freq = np.fft.rfftfreq(2048, 1 / SR)
    spec = lambda m: np.mean(np.abs(np.fft.rfft(f[m] * np.hanning(2048), axis=1)) ** 2, axis=0)

    sib_freq = 6500.0
    if sibilant.sum() >= 10:
        s = spec(sibilant)
        band = (freq > 3500) & (freq < 12000)
        sib_freq = float((s[band] * freq[band]).sum() / s[band].sum())

    # Resonance: largest excess of 1/6-octave smoothing over 1-octave smoothing.
    grid = 200 * 2 ** (np.arange(0, np.log2(5000 / 200), 1 / 24))
    db = 10 * np.log10(spec(voiced) + 1e-12)
    def smooth(octaves):
        return np.array([db[(freq >= g * 2 ** (-octaves / 2)) & (freq <= g * 2 ** (octaves / 2))].mean()
                         for g in grid])
    excess = smooth(1 / 6) - smooth(1.0)
    i = int(np.argmax(excess))

    return {
        "floor": float(floor),
        "quiet": float(np.percentile(level[voiced], 20)),
        "normal": float(np.percentile(level[voiced], 50)),
        "loud": float(np.percentile(level[voiced], 90)),
        "bright": float(np.percentile(a["bright"][voiced], 50)),
        "bright_hi": float(np.percentile(a["bright"][voiced], 90)),
        "f0_low": float(np.percentile(f0[voiced], 5)),
        "f0_high": float(np.percentile(f0[voiced], 95)),
        "sib_freq": sib_freq,
        "res_freq": float(grid[i]),
        "res_cut": float(np.clip(excess[i] * 0.5, 0, 4)),
    }
