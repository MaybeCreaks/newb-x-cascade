import sys
from PIL import Image

def average(img, box):
    return img.crop(box).resize((1, 1), Image.BOX).getpixel((0, 0))[:3]

def hexed(c):
    return "#%02x%02x%02x" % c

for path in sys.argv[1:]:
    img = Image.open(path).convert("RGB")
    w, h = img.size
    print("\n" + path)
    print("  sky     ", hexed(average(img, (0, 0, w, int(h * 0.15)))))
    print("  horizon ", hexed(average(img, (0, int(h * 0.42), w, int(h * 0.58)))))
    print("  ground  ", hexed(average(img, (0, int(h * 0.85), w, h))))
    q = img.resize((128, 128)).quantize(colors=4).convert("RGB")
    for n, c in sorted(q.getcolors(), reverse=True):
        print("  dominant %4.1f%%  %s" % (n * 100 / 16384, hexed(c)))
