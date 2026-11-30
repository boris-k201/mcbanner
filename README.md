# mcbanner - cli util for drawing minecraft banners

Usage: `mcbanner "<base colour>-<pattern1>-<colour1>-<pattern2>-<colour2>..."`

Start without arguments to see list of colours and patterns.

Result is saved to `out.png` and also printed to standard output with 24-bit true colour ANSI.

To set the banner background, set `base` as the first pattern.

---

This repo also contains generate-patterns.cpp, which can generate patterns.hpp. This requires banner and shield 
pattern assets [(get here or extract from your own version jar)](https://mcasset.cloud/26.3/assets/minecraft/textures/entity) 
extracted into an "assets" directory.

**Warning**: as of Minecraft 26.3 some assets are encoded as 1-bit/1-channel png and rpng.h doesn't support that,
so use something like `for file in assets/**/*.png; do magick "$file" -depth 8 "$file"; done` to fix that.
