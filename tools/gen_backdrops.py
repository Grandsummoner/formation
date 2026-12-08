#!/usr/bin/env python3
# Draws the three scene backdrops of the performance screens (a soft painted look: gradients, haze, glow, layered hills) and packs them
# as 4-bit tone images into firmware/gen/backdrops.h. The firmware maps the 16 tones through the theme's colours, so one picture follows every theme and tints with
# the A-B crossfade. Needs numpy and scipy; the header is committed, so a build does not run this.   python3 tools/gen_backdrops.py [--preview out.png]
import sys
import numpy as np
from scipy.ndimage import gaussian_filter, gaussian_filter1d

W = H = 240
yy, xx = np.mgrid[0:H, 0:W].astype(float)


def norm(a):
    return (a - a.min()) / (a.max() - a.min() + 1e-9)


def fbm(rng, scales, weights, shape=(H, W)):
    out = np.zeros(shape)
    for s, w in zip(scales, weights):
        out += w * norm(gaussian_filter(rng.standard_normal(shape), s))
    return norm(out)


def ridge(rng, base, amp, scale):
    n = gaussian_filter1d(rng.standard_normal(W * 3), scale)[W:2 * W]
    n = (n - n.mean()) / (n.std() + 1e-9)
    return base + amp * n


def layer(tone, y, crest, body, haze):
    """a hill layer below the line y(x): lighter at its crest, darker lower, a little haze"""
    d = yy - y[None, :]
    mask = np.clip(d + 1.5, 0, 3) / 3.0
    k = np.clip(d / 60.0, 0, 1)
    t = crest * (1 - k) + body * k
    t = t + haze * np.exp(-np.clip(d, 0, None) / 14.0)
    return tone * (1 - mask) + t * mask


def vignette(t, ax=0.30, ay=0.22):
    v = 1 - ax * ((xx - 120) / 120) ** 2 - ay * ((yy - 110) / 130) ** 2
    return t * np.clip(v, 0.3, 1)


def form():                      # FORMATION: a night sky with a nebula, hills at the horizon, a still ground
    rng = np.random.default_rng(11)
    tone = 0.05 + 0.40 * np.clip(yy / 192.0, 0, 1) ** 2.4
    neb = np.clip((fbm(rng, [20, 42, 9], [1, 1, 0.35]) - 0.42) * 2.3, 0, 1)
    neb *= np.clip(1 - yy / 190.0, 0, 1) ** 0.6
    tone = tone + 0.24 * neb
    tone += 0.07 * np.exp(-((xx - 120) ** 2) / (2 * 70 ** 2)) * np.exp(-((yy - 175) ** 2) / (2 * 30 ** 2))
    tone = layer(tone, ridge(rng, 168, 7, 14), 0.20, 0.10, 0.05)
    tone = layer(tone, ridge(rng, 180, 5, 9), 0.13, 0.07, 0.02)
    g = yy > 192
    ground = 0.07 + 0.05 * np.clip(1 - (yy - 192) / 48, 0, 1)
    tone = np.where(g, ground, tone)
    return vignette(tone)


def lanes():                     # LANES: slow aurora ribbons across a dark ground, silky streaks
    rng = np.random.default_rng(23)
    tone = 0.05 + 0.06 * (1 - yy / H)
    bands = np.zeros((H, W))
    for k in range(6):
        y0 = 42 + k * 27 + rng.uniform(-6, 6)
        a = rng.uniform(8, 16)
        f = rng.uniform(0.012, 0.03)
        ph = rng.uniform(0, 6.28)
        cy = y0 + a * np.sin(xx * f * 2 * np.pi + ph) + 4 * np.sin(xx * f * 5 + ph * 2)
        bands += rng.uniform(0.7, 1.2) * np.exp(-((yy - cy) ** 2) / (2 * 6.5 ** 2))
    streak = gaussian_filter(rng.standard_normal((H, W)), (1.2, 34))
    streak = norm(streak)
    tone = tone + 0.17 * gaussian_filter(bands, 1.5) * (0.55 + 0.7 * streak) + 0.02 * streak
    tone += 0.05 * np.exp(-((xx - 120) ** 2 + (yy - 20) ** 2) / (2 * 80 ** 2))
    return vignette(tone, 0.45, 0.3)


def drift():                     # DRIFT: dusk, a halo where the sun is, mist, hills fading into haze
    rng = np.random.default_rng(37)
    tone = 0.06 + 0.52 * np.clip(yy / 196.0, 0, 1) ** 1.6
    r2 = (xx - 120) ** 2 + ((yy - 100) * 1.25) ** 2
    tone += 0.42 * np.exp(-r2 / (2 * 62 ** 2))
    cloud = gaussian_filter(rng.standard_normal((H, W)), (2.0, 26))
    cloud = np.clip((norm(cloud) - 0.5) * 2.4, 0, 1) * np.clip(1 - np.abs(yy - 95) / 80, 0, 1)
    tone += 0.12 * cloud
    tone = layer(tone, ridge(rng, 150, 9, 16), 0.46, 0.22, 0.10)
    tone = layer(tone, ridge(rng, 166, 8, 12), 0.34, 0.15, 0.07)
    tone = layer(tone, ridge(rng, 182, 6, 9), 0.22, 0.09, 0.03)
    ground = 0.06 + 0.06 * np.clip(1 - (yy - 196) / 44, 0, 1)
    k = np.clip((yy - 190) / 12.0, 0, 1)
    tone = tone * (1 - k) + ground * k
    return vignette(tone, 0.32, 0.2)


def bayer(n):
    m = np.array([[0]])
    while m.shape[0] < n:
        m = np.block([[4 * m, 4 * m + 2], [4 * m + 3, 4 * m + 1]])
    return m


def quant(tone, seed):
    rng = np.random.default_rng(seed)
    tone = np.clip(tone * 1.3, 0, 1) ** 0.82                 # (a little lift: the lower tones are most of the picture)
    tone = np.clip(tone + rng.normal(0, 0.010, tone.shape), 0, 1)
    b = (np.tile(bayer(8), (H // 8, W // 8)) + 0.5) / 64.0
    return np.clip(np.floor(tone * 15 + b), 0, 15).astype(np.uint8)


def pack(idx):
    hi, lo = idx[:, 0::2], idx[:, 1::2]
    return ((hi << 4) | lo).astype(np.uint8).ravel()


def c_array(name, data, what):
    lines = [f"/* {what} */", f"static const uint8_t {name}[{len(data)}] = {{"]
    for i in range(0, len(data), 24):
        lines.append("    " + ", ".join(f"0x{b:02x}" for b in data[i:i + 24]) + ",")
    lines.append("};")
    return "\n".join(lines)


def main():
    imgs = [("BD_FORM", form(), 1, "FORMATION: night sky, nebula, hills"), ("BD_LANES", lanes(), 2, "LANES: aurora ribbons"),
            ("BD_DRIFT", drift(), 3, "DRIFT: dusk, halo, misty hills")]
    out = ["/* generated by tools/gen_backdrops.py: the scene backdrops, 240 x 240, 4 bits a pixel (two pixels a byte, the left one in the high nibble), a tone 0 .. 15 that the firmware maps through the theme */",
           "#pragma once", "#include <stdint.h>", ""]
    pre = []
    for name, tone, seed, what in imgs:
        idx = quant(tone, seed)
        out.append(c_array(name, pack(idx), what))
        out.append("")
        pre.append(idx)
    open("firmware/gen/backdrops.h", "w").write("\n".join(out) + "\n")
    if "--preview" in sys.argv:
        from PIL import Image
        stops = [(0, (3, 4, 12)), (5, (22, 34, 80)), (10, (110, 90, 140)), (15, (255, 226, 190))]
        lut = np.zeros((16, 3))
        for k in range(16):
            for (a, ca), (b, cb) in zip(stops, stops[1:]):
                if a <= k <= b:
                    t = (k - a) / (b - a)
                    lut[k] = np.array(ca) * (1 - t) + np.array(cb) * t
        w = Image.new("RGB", (W * 3 + 20, H), (30, 30, 30))
        for i, idx in enumerate(pre):
            w.paste(Image.fromarray(lut[idx].astype(np.uint8)), (i * (W + 10), 0))
        w.resize((w.width * 2, w.height * 2), Image.NEAREST).save(sys.argv[sys.argv.index("--preview") + 1])


main()
