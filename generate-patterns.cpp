#define RPNG_IMPLEMENTATION
#define RPNG_DEFLATE_IMPLEMENTATION

#include "rpng.h"

#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <map>
#include <filesystem>
#include <sys/stat.h>

namespace fs = std::filesystem;
using std::cout, std::string, std::map, std::array, std::ofstream, fs::path, fs::directory_iterator;

unsigned char* crop_asset(path asset) {
    int width=0, height=0, channels=0, bits=0;
    int offset_x = 1, offset_y = 1, new_width = 20, new_height = 40;
    unsigned char* data = (unsigned char*)rpng_load_image(asset.c_str(), &width, &height, &channels, &bits);
    unsigned char* data2;
    if (data != NULL) {
        data2 = new unsigned char[new_width * new_height*2];
        for (int i = 0; i < new_width * new_height; i++) {
            int x = offset_x + i % new_width;
            int y = offset_y + i / new_width;
            data2[i*2] = data[(y*width+x+1)*channels-1];
            data2[i*2+1] = data[(y*width+x)*channels];
            // if (asset.stem() == "base") data2[i] = 255-data[y*width+x];
            // else data2[i] = data[(y*width+x+1)*channels-1];
        }
    }
    RPNG_FREE(data);
    return data2;
}

unsigned char* crop_asset_shield(path asset) {
    int width=0, height=0, channels=0, bits=0;
    int offset_x = 2, offset_y = 2, new_width = 10, new_height = 20;
    unsigned char* data = (unsigned char*)rpng_load_image(asset.c_str(), &width, &height, &channels, &bits);
    unsigned char* data2;
    if (data != NULL) {
        data2 = new unsigned char[new_width * new_height * 2];
        for (int i = 0; i < new_width * new_height; i++) {
            int x = offset_x + i % new_width;
            int y = offset_y + i / new_width;
            data2[i*2] = data[(y*width+x+1)*channels-1];
            data2[i*2+1] = data[(y*width+x)*channels];
        }
    }
    RPNG_FREE(data);
    return data2;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Usage: " << argv[0] << " <assets/minecraft/textures/entity> <output c++ header>\n";
        return 1;
    }
    path assets_dir(argv[1]);
    map<string, unsigned char*> patterns, patterns_shield;

    for (auto const& dir_entry : directory_iterator(assets_dir / "banner")) {
        if (dir_entry.is_regular_file() && dir_entry.path().extension() == ".png") {
            if (dir_entry.path().stem() == "banner_base") continue;
            patterns[dir_entry.path().stem()] = crop_asset(dir_entry.path());
        }
    }
    for (auto const& dir_entry : directory_iterator(assets_dir / "shield")) {
        if (dir_entry.is_regular_file() && dir_entry.path().extension() == ".png") {
            if (dir_entry.path().stem() == "shield_base" || dir_entry.path().stem() == "shield_base_nopattern") continue;
            patterns_shield[dir_entry.path().stem()] = crop_asset_shield(dir_entry.path());
        }
    }

    ofstream out;
    out.open(argv[2]);
    out << "#pragma once\n\n#include <map>\n#include <string>\n#include <array>\n\n";
    out << "const std::map<std::string, std::array<unsigned char, 20*40*2>> PATTERNS = {\n";
    for (auto it = patterns.begin(); it != patterns.end(); it++) {
        out << "    {\"" << it->first << "\", {";
        for (int i = 0; i < 20*40*2; i++)
            out << (int)it->second[i] << ", ";
        out << "}},\n";
    }
    out << "};\n\n";
        out << "const std::map<std::string, std::array<unsigned char, 10*20*2>> PATTERNS_SHIELD = {\n";
    for (auto it = patterns_shield.begin(); it != patterns_shield.end(); it++) {
        out << "    {\"" << it->first << "\", {";
        for (int i = 0; i < 10*20*2; i++)
            out << (int)it->second[i] << ", ";
        out << "}},\n";
    }
    out << "};";

    out.close();
    return 0;
}
