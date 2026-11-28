# mcbanner - cli util for drawing minecraft banners

Requires banner pattern assets [(get here or extract from your own version jar)](https://mcasset.cloud/26.3/assets/minecraft/textures/entity/banner) placed into an "assets" directory in current working directory.

Usage: `mcbanner <pattern1> <colour1> <patter2> <colour2> ...`

Pattern names are image file names without the .png.

Colours: white, light_gray, gray, black, brown, red, orange, yellow, lime, green, cyan, light_blue, blue, purple, magenta, pink.

Result is saved to `out.png` and also printed to standard output with 24-bit true colour ANSI.

To set the banner background, set `base` as the first pattern.

**Warning**: as of Minecraft 26.3 piglin.png is encoded as 1-bit 1-channel png and rpng.h doesn't support that, so use something like `magick assets/piglin.png --depth 8 assets/piglin.png` to fix that.
