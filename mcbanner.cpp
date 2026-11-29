#define RPNG_IMPLEMENTATION
#define RPNG_DEFLATE_IMPLEMENTATION

#include "rpng.h"
#include "patterns.hpp"

#include <iostream>
#include <string>
#include <map>
#include <filesystem>
#include <sys/stat.h>

namespace fs = std::filesystem;
using std::cout, std::string, std::map, std::array, fs::path, fs::directory_iterator;

const map<string, int> colours = {
    {"white", 0xF9FFFE}, {"light_gray", 0x9d9d97}, {"gray", 0x474f52},    {"black", 0x1d1d21}, 
    {"brown", 0x835432}, {"red", 0xb02e26},        {"orange", 0xf9801d},  {"yellow", 0xFED83D},
    {"lime", 0x80C71F},  {"green", 0x5E7C16},      {"cyan", 0x169C9C},    {"light_blue", 0x3AB3DA},
    {"blue", 0x3C44AA},  {"purple", 0x8932B8},     {"magenta", 0xC74EBD}, {"pink", 0xF38BAA}
};

void print_help(string executable) {
    cout << "Usage: " << executable << " <patter1> <colour1> <pattern2> <colour2> ...\n";
    cout << "Patterns are: ";
    for (auto it = patterns.begin(); it != patterns.end(); it++) cout << it->first << ", ";
    cout << "\n";
    cout << "Colours are: ";
    for (auto it = colours.begin(); it != colours.end(); it++) cout << it->first << ", ";
    cout << "\n";
}

double blendColours(double colourA, double colourB, double alpha) {
    return colourA * (1 - alpha) + colourB * alpha;
}

int main(int argc, char* argv[]) {
    if (argc == 1 || argc % 2 == 0) {
        print_help(argv[0]);
        return 0;
    }

    const int width = 20, height = 40;
    array<unsigned char, width*height*3> data;

    for (int i = 0; i < width*height*3; i++)
        data[i] = 0;

    string pattern, colour;
    for (int i = 1; i < argc; i++) {
        if (i % 2 != 0) {
            pattern = argv[i];
        } else {
            colour = argv[i];
            if (!colours.contains(colour) || !patterns.contains(pattern)) {
                cout << "Incorrect color or pattern: " << pattern << " " << colour << "\n";
                return 1;
            }
            for (int i = 0; i < width*height; i++) {
                for (int j = 0; j < 3; j++) {
                    double bg = (data[i*3+j]) / 255.0;
                    double fg = ((colours.at(colour) >> (8*(2-j))) & 0xff ) / 255.0;
                    double A = patterns.at(pattern)[i] / 255.0;
                    data[i*3+j] = (unsigned char)(blendColours(bg, fg, A) * 255);
                }
            }
        }
    }
    for (int i = 0; i < width * height / 2; i++) {
        int x = i % width, y1 = i/width*2, y2 = i/width*2+1;
        unsigned char r1 = data[(y1*width+x)*3+0], 
                      g1 = data[(y1*width+x)*3+1], 
                      b1 = data[(y1*width+x)*3+2], 
                      r2 = data[(y2*width+x)*3+0], 
                      g2 = data[(y2*width+x)*3+1], 
                      b2 = data[(y2*width+x)*3+2];
        cout << "\033[38;2;"<<(int)r1<<";"<<(int)g1<<";"<<(int)b1<<"m"
             << "\033[48;2;"<<(int)r2<<";"<<(int)g2<<";"<<(int)b2<<"m"
             << "▀" <<"\033[0m";
        if (x == width - 1) cout << "\n";
    }
    rpng_save_image("out.png", (char*)data.data(), width, height, 3, 8);
    return 0;
}
