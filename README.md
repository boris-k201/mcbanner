# mcbanner - cli util for drawing minecraft banners

Usage: `mcbanner <pattern1> <colour1> <patter2> <colour2> ...`

Start without arguments to see list of colours and patterns.

Result is saved to `out.png` and also printed to standard output with 24-bit true colour ANSI.

To set the banner background, set `base` as the first pattern.

---

This repo also contains generate-patterns.cpp, which can generate patterns.hpp. This requires banner pattern assets [(get here or extract from your own version jar)](https://mcasset.cloud/26.3/assets/minecraft/textures/entity/banner) extracted into an "assets" directory.

Pattern names are image file names without the .png.

**Warning**: as of Minecraft 26.3 piglin.png is encoded as 1-bit 1-channel png and rpng.h doesn't support that, so use something like `magick assets/piglin.png --depth 8 assets/piglin.png` to fix that.
