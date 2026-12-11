"""Each mechanism is given an input known to trigger it. Run: python3 test_engine.py"""
import numpy as np

import analysis
import control
import render
from analysis import SR


def tone(f, seconds, amp):
    t = np.arange(int(seconds * SR)) / SR
    return amp * sum(np.sin(2 * np.pi * f * k * t) / k for k in range(1, 12)) / 2


def noise_band(lo, hi, seconds, amp, seed=1):
    n = int(seconds * SR)
    s = np.fft.rfft(np.random.default_rng(seed).standard_normal(n))
    f = np.fft.rfftfreq(n, 1 / SR)
    s[(f < lo) | (f > hi)] = 0
    y = np.fft.irfft(s, n)
    return amp * y / np.sqrt(np.mean(y ** 2))


def db(x):
    return 10 * np.log10(np.mean(np.square(x)) + 1e-20)


def pitch(x):
    f0 = analysis.analyse(x)["f0"]
    return float(np.median(f0[f0 > 0]))


GAP = np.zeros(SR // 2)
CAL = np.concatenate([GAP, tone(150, 1, 0.05), GAP, tone(170, 1, 0.12), GAP, tone(200, 1, 0.3),
                      GAP, noise_band(5000, 9000, 0.5, 0.05), GAP])


def neutral(x, **settings):
    n = len(x)
    ch = np.stack([x, np.ones(n), np.zeros(n), np.zeros(n), np.ones(n)], axis=1)
    return render.run_chain(ch, {"space": 0, **settings})


def main():
    p = analysis.calibrate(CAL)
    results = []

    def check(name, ok, detail):
        results.append(ok)
        print(("pass " if ok else "FAIL ") + name + ": " + detail)

    for f in (80, 220, 440):
        got = pitch(tone(f, 0.5, 0.2))
        check(f"pitch {f} Hz", abs(got / f - 1) < 0.005, f"{got:.2f}")

    x = tone(230, 1.0, 0.2)
    a = analysis.analyse(x)
    ratio = control.target_ratio(a["f0"], np.ones(len(a["f0"])), "A", "minor")
    got = pitch(control.psola(x, a["f0"], ratio))
    check("tuning 230 Hz to A3", abs(1200 * np.log2(got / 220)) < 10, f"{got:.2f} Hz")
    same = control.psola(x, a["f0"], np.ones(len(a["f0"])))
    err = db(same[4800:-4800] - x[4800:-4800]) - db(x)
    check("tuning at ratio 1 is transparent", err < -25, f"residual {err:.1f} dB")

    x = np.concatenate([tone(170, 1, 0.04), tone(170, 1, 0.3)])
    a = analysis.analyse(x)
    y = x * 10 ** (control.to_samples(control.gain_ride(a, p), len(x)) / 20)
    before = db(x[SR + 9600:-9600]) - db(x[9600:SR - 9600])
    after = db(y[SR + 9600:-9600]) - db(y[9600:SR - 9600])
    check("gain ride narrows level spread", after < before - 5, f"{before:.1f} to {after:.1f} dB")

    def share(sig):
        w = control.states(analysis.analyse(sig), p)
        return [float(np.mean(v[40:-40])) for v in w]

    soft = share(tone(170, 1, 0.12))
    hard = share(tone(200, 1, 0.5))
    check("held note selects wide", soft[1] > 0.9, f"close/wide/broken {np.round(soft, 2)}")
    check("pushed note selects broken", hard[2] > 0.9, f"close/wide/broken {np.round(hard, 2)}")

    hiss = noise_band(6000, 9000, 1, 10 ** (p["normal"] / 20))
    low = tone(170, 1, 10 ** (p["normal"] / 20))
    for name, sig, test in (("de-esser reduces sibilance", hiss, lambda d: d < -3),
                            ("de-esser leaves low tone", low, lambda d: abs(d) < 0.5)):
        on = neutral(sig, level=p["normal"], crush=0)[9600:, 0]
        off = neutral(sig, level=p["normal"], crush=0, deess=0)[9600:, 0]
        d = db(on) - db(off)
        check(name, test(d), f"{d:.2f} dB")

    dry, wet, curves = render.render(CAL, p)
    total = curves["close"] + curves["wide"] + curves["broken"]
    check("state weights sum to one", np.allclose(total, 1), f"range {total.min():.3f}..{total.max():.3f}")
    check("render is finite and unclipped", bool(np.isfinite(wet).all() and np.abs(wet).max() <= 0.98),
          f"peak {np.abs(wet).max():.2f}")

    print(f"{sum(results)}/{len(results)} passed")
    raise SystemExit(0 if all(results) else 1)


if __name__ == "__main__":
    main()
