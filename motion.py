from study import cuts, run
from PIL import Image

for shape, p in cuts().items():
    run(
        shape,
        "render",
        [p],
        ["frames/" + shape, 360, 1, 10, 30],
        shape + "-render.log",
        6,
    )
    for k in "sd":
        strip = Image.new("RGBA", (360 * 21, 360))
        for i in range(21):
            strip.paste(
                Image.open("frames/" + shape + "-" + k + str(10 + i) + ".webp"),
                (i * 360, 0),
            )
        strip.save("frames/" + shape + "-" + k + ".webp", quality=90, method=5)
