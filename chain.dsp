// Inputs: gain-ridden and tuned vocal, close, wide, broken, drop. Outputs: stereo.
import("stdfaust.lib");
aa = library("aanl.lib");

// Calibrated settings, set by the host from the voice profile.
hpf      = nentry("hpf", 80, 20, 300, 1);
res_freq = nentry("res_freq", 400, 100, 8000, 1);
res_cut  = nentry("res_cut", 0, 0, 6, 0.1);
sib_freq = nentry("sib_freq", 6500, 3000, 12000, 1);
level    = nentry("level", -20, -70, 0, 0.1);   // normal voiced level, dB
dirt     = nentry("dirt", 0.5, 0.1, 1, 0.05);   // saturation drive, 1 is heaviest
// Stage switches for comparison and tests.
crush_on = nentry("crush", 1, 0, 1, 1);
space_on = nentry("space", 1, 0, 1, 1);
deess_on = nentry("deess", 1, 0, 1, 1);

cleanup = fi.highpass(2, hpf) : fi.peak_eq_cq(0 - res_cut, res_freq, 3);

// Dynamic high shelf. The shelf's own band split sums to an all-pass at unity gain.
deess(x) = x : fi.highshelf(3, red * deess_on, sib_freq * 0.75)
with {
    high = x : fi.highpass(3, sib_freq * 0.75);
    red = max(-10, high : co.peak_compression_gain_mono_db(0.75, level - 12, 0.001, 0.06, 6, 1));
};

peaks = co.compressor_mono(4, level + 4, 0.003, 0.06);
body  = co.compressor_mono(2.5, level - 3, 0.025, 0.2);
tone  = fi.peak_eq_cq(-2, 300, 1) : fi.highshelf(1, 3, 8000);
drive(g, x) = aa.tanh1(x * g) / g;
series = cleanup : deess : peaks : body : tone : drive(0.8 + dirt);

crush = co.compressor_mono(10, level - 14, 0.002, 0.08)
      : fi.peak_eq_cq(4, 120, 1) : fi.lowpass(1, 5000) : *(0.35 * crush_on);
base = series <: _, crush :> _;

// Voice states. Each returns a stereo pair at a comparable level.
close = _ <: _, _;
wide = fi.highshelf(1, 3, 6000) <: side(0.011), side(0.017)
with { side(t, x) = 0.8 * x + 0.45 * de.delay(4096, int(t * ma.SR), x); };
broken(x) = y, y
with {
    g = 3.0 * dirt / ba.db2linear(level + 6);
    y = aa.tanh1(x * g) * ba.db2linear(level + 6) * 0.9 : fi.lowpass(2, 7000) : fi.peak_eq_cq(4, 1800, 1);
};

states(x, wc, ww, wb) =
    (x : close : par(i, 2, *(wc))),
    (x : wide : par(i, 2, *(ww))),
    (x : broken : par(i, 2, *(wb))) :> _, _;

// Sends. The delay ducks while the voice is present; the drop mutes all returns.
room = par(i, 2, *(0.2)) : re.zita_rev1_stereo(20, 200, 6000, 1.0, 0.8, 192000) : par(i, 2, *(0.35));
echo(x) = x : fi.highpass(1, 300) : fi.lowpass(1, 4000) : + ~ (de.delay(131072, int(0.375 * ma.SR)) : *(0.35));
duck(x) = 1 - min(0.85, (x : an.amp_follower_ar(0.005, 0.25)) / ba.db2linear(level));

process(x, wc, ww, wb, drop) = l + sl, r + sr
with {
    v = x : base;
    l = states(v, wc, ww, wb) : _, !;
    r = states(v, wc, ww, wb) : !, _;
    send = space_on * drop;
    rl = (l, r) : room : _, !;
    rr = (l, r) : room : !, _;
    d = echo(v) * duck(v) * (0.08 + 0.17 * ww);
    sl = (rl + d) * send;
    sr = (rr + d) * send;
};
