# mcbanner - cli util for drawing minecraft banners

## Usage:

```./mcbanner[options] ["<base colour>-<pattern1>-<colour1>-<pattern2>-<colour2>..."] <out_path>```

## Options:

```
-p, --print - display results in 24-bit ANSI art
-s, --shield - render in shield size, instead of banner size
-v, --verbose - print full names and colour codes of applied patterns
```

Start without arguments to see list of colours and patterns.

If multiple patterns, resulting images are saved to out_path.1.png, out_path.2.png etc.

---

This repo also contains generate-patterns.cpp, which can generate patterns.hpp. This requires banner and shield 
pattern assets [(get here or extract from your own version jar)](https://mcasset.cloud/26.3/assets/minecraft/textures/entity) 
extracted into an "assets" directory.

**Warning**: as of Minecraft 26.3 some assets are encoded as 1-bit/1-channel png and rpng.h doesn't support that,
so use something like `for file in assets/**/*.png; do magick "$file" -depth 8 "$file"; done` to fix that.
