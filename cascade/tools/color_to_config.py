import argparse
import math

white_scale = 0.063

def invert(c, gamma):
    y = min(max(c, 0.0), 0.999) ** gamma
    return (-(1 - y) + math.sqrt((1 - y) ** 2 + 4 * white_scale * y)) / (2 * white_scale)

parser = argparse.ArgumentParser()
parser.add_argument("name")
parser.add_argument("hex")
parser.add_argument("--gamma", type=float, default=1.33)
parser.add_argument("--gain", type=float, default=1.0)
args = parser.parse_args()

h = args.hex.lstrip("#")
rgb = [int(h[i:i + 2], 16) / 255 for i in (0, 2, 4)]
v = [invert(c, args.gamma) * args.gain for c in rgb]
print("#define %s vec3(%.3f,%.3f,%.3f)" % (args.name, v[0], v[1], v[2]))
