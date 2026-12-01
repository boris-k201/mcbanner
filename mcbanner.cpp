#define RPNG_IMPLEMENTATION
#define RPNG_DEFLATE_IMPLEMENTATION

#include "rpng.h"
#include "patterns.hpp"

#include <iostream>
#include <utility>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <filesystem>
#include <sys/stat.h>

namespace fs = std::filesystem;
using std::cout, std::string, std::map, std::array, std::vector, std::ofstream, std::pair, std::all_of, std::next, std::to_string, fs::path, fs::directory_iterator;

const map<string, string> PATTERN_PSEUDONYMS = {
    {"bo", "border"},            {"bri", "bricks"},                 {"mc", "circle"},              {"cre", "creeper"},
    {"cr", "cross"},             {"cbo", "curly_border"},           {"ld", "diagonal_left"},       {"rud", "diagonal_right"},
    {"lud", "diagonal_up_left"}, {"rd", "diagonal_up_right"},       {"flw", "flow"},               {"flo", "flower"},
    {"glb", "globe"},            {"gra", "gradient"},               {"gru", "gradient_up"},        {"gus", "guster"},
    {"hh", "half_horizontal"},   {"hhb", "half_horizontal_bottom"}, {"vh", "half_vertical"},       {"vhr", "half_vertical_right"},
    {"moj", "mojang"},           {"pig", "piglin"},                 {"mr", "rhombus"},             {"sku", "skull"},
    {"ss", "small_stripes"},     {"bl", "square_bottom_left"},      {"br", "square_bottom_right"}, {"tl", "square_top_left"},
    {"tr", "square_top_right"},  {"sc", "straight_cross"},          {"bs", "stripe_bottom"},       {"cs", "stripe_center"},
    {"dls", "stripe_downleft"},  {"drs", "stripe_downright"},       {"ls", "stripe_left"},         {"ms", "stripe_middle"},
    {"rs", "stripe_right"},      {"ts", "stripe_top"},              {"bt", "triangle_bottom"},     {"tt", "triangle_top"},
    {"bts", "triangles_bottom"}, {"tts", "triangles_top"},
};

const array<int, 16> COLOURS = {
    0xF9FFFE, 0x9d9d97, 0x474f52, 0x1d1d21, // white, light_gray, gray, black
    0x835432, 0xb02e26, 0xf9801d, 0xFED83D, // brown, red, orange, yellow
    0x80C71F, 0x5E7C16, 0x169C9C, 0x3AB3DA, // lime, green, cyan, light_blue
    0x3C44AA, 0x8932B8, 0xC74EBD, 0xF38BAA  // blue, purple, magenta, pink
};

void print_help(string executable) {
    cout << "Usage:\n\t" << executable << " [options] [\"<base colour>-<pattern1>-<colour1>-<pattern2>-<colour2>...\"] <out_path>\n";
    cout << "Options:\n" 
        << "\t-p, --print - display results in 24-bit ANSI art\n" 
        << "\t-s, --shield - render in shield size, instead of banner size\n"
        << "\t-v, --verbose - print full names and colour codes of applied patterns\n";
    cout << "Patterns:\n\t";
    int i = 0;
    for (auto it = PATTERN_PSEUDONYMS.begin(); it != PATTERN_PSEUDONYMS.end(); it++) {
        cout << it->first << " (" << it->second << ")";
        if (next(it) != PATTERN_PSEUDONYMS.end()) {
            cout << ", ";
            if (i++ % 4 == 3) {
                cout << "\n\t";
            }
        }
    }
    cout << "\n";
    cout << "Colours:\n\t";
    for (size_t i = 0; i < COLOURS.size(); i++) {
        int r = COLOURS[i] >> 16 & 0xff;
        int g = COLOURS[i] >> 8 & 0xff;
        int b = COLOURS[i] >> 0 & 0xff;
        cout << "\033[38;2;"<<r<<";"<<g<<";"<<b<<"m";
        if (r + g + b < 100)
            cout << "\033[1;34;47m";
        cout << i;
        cout << "\033[0m";
        if (i != COLOURS.size() - 1) cout << ", ";
    }
    cout << "\n";
}

double blendColours(double colourA, double colourB, double alpha) {
    return colourA * (1 - alpha) + colourB * alpha;
}

void printPatternANSI(unsigned char* data, int width, int height) {
    for (int i = 0; i < width * height / 2; i++) {
        int x = i % width, y1 = i/width*2, y2 = i/width*2+1;
        // r1, g1, b1 - foreground, upper half of the symbol
        // r2, g2, b2 - background, lower half of the symbol
        int r1 = data[(y1*width+x)*3+0],
            g1 = data[(y1*width+x)*3+1],
            b1 = data[(y1*width+x)*3+2],
            r2 = data[(y2*width+x)*3+0],
            g2 = data[(y2*width+x)*3+1],
            b2 = data[(y2*width+x)*3+2];
        cout << "\033[38;2;"<<r1<<";"<<g1<<";"<<b1<<"m"
             << "\033[48;2;"<<r2<<";"<<g2<<";"<<b2<<"m"
             << "▀" <<"\033[0m";
        if (x == width - 1) cout << "\n";
    }
}

vector<pair<string, int>> parseCode(string code) {
    vector<pair<string, int>> result;
    int colour = 0;
    string pattern = "";
    int wordStart = 0;

    for (size_t i = 0; i < code.size(); i++) {
        if (!(code[i] == '-' || i + 1 == code.size()))
            continue;
        string word;
        if (code[i] == '-') word = code.substr(wordStart, i-wordStart);
        else word = code.substr(wordStart, i-wordStart + 1);
        if (all_of(word.begin(), word.end(), [](char c){ return c >= '0' && c <= '9'; })) {
            colour = COLOURS[stoi(word)];
            result.push_back(pair<string, int>(pattern, colour));
        } else if (PATTERN_PSEUDONYMS.contains(word)){
            pattern = PATTERN_PSEUDONYMS.at(word);
        }
        wordStart = i + 1;
    }

    result.push_back(pair<string, int>("base", 0));
    return result;
}

template <size_t I, size_t J>
void updateColours(array<unsigned char, I> *data, int width, int height, string pattern, int colour, const map<string, array<unsigned char, J>> *patterns) {
    for (int i = 0; i < width*height; i++) {
        for (int j = 0; j < 3; j++) {
            double bg = (data->at(i*3+j)) / 255.0;
            double fg = ((colour >> (8*(2-j))) & 0xff ) / 255.0;
            if (pattern == "")
                data->at(i*3+j) = (unsigned char)(fg * 255);
            else if (pattern == "base")
                data->at(i*3+j) = (unsigned char)(bg * (patterns->at(pattern)[i*2] / 255.0) * 255);
            else if (patterns->contains(pattern))
                data->at(i*3+j) = (unsigned char)(blendColours(bg, fg, patterns->at(pattern)[i*2] / 255.0) * 255);
        }
    }
}

int parseArgs(int argc, char* argv[], bool &isVerbose, bool &isPrint, bool &isShield, vector<string> &codes, path &outPath) {
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "-p" || arg == "--print") {
            isPrint = true;
        } else if (arg == "-v" || arg == "--verbose") {
            isVerbose = true;
        } else if (arg == "-s" || arg == "--shield") {
            isShield = true;
        } else if (i == argc - 1) {
            outPath = arg;
        } else {
            codes.push_back(arg);
        }
    }
    if (outPath.empty() || codes.size() == 0) {
        return 1;
    }
    return 0;
}

int main(int argc, char* argv[]) {
    bool isVerbose = false, isPrint = false, isShield = false;
    path outPath;
    vector<string> codes;
    if (parseArgs(argc, argv, isVerbose, isPrint, isShield, codes, outPath) != 0) {
        print_help(argv[0]);
        return 1;
    }

    array<unsigned char, 20*40*3> data  = {0};
    array<unsigned char, 10*20*3> data2 = {0};

    for (size_t i = 0; i < codes.size(); i++) {
        if (isVerbose) cout << "Code #" << i+1 << "\n\tCode: " << codes[i] << "\n";
        data = {0};
        data2 = {0};

        vector<pair<string, int>> layers = parseCode(codes[i]);
    
        for (auto it = layers.begin(); it != layers.end(); it++) {
            string pattern = it->first;
            int colour = it->second;
            if (isVerbose) cout << "\tPattern: " << pattern << ", colour: " << colour << "\n";
            updateColours(&data,  20, 40, pattern, colour, &PATTERNS);
            updateColours(&data2, 10, 20, pattern, colour, &PATTERNS_SHIELD);
        }

        path outPath2 = outPath;
        if (codes.size() > 1) {
            outPath2 = outPath.parent_path()/(outPath.stem().string()+'.'+to_string(i+1)+outPath.extension().string());
        }

        if (isShield) {
            if (isPrint) printPatternANSI((unsigned char*)data2.data(), 10, 20);
            rpng_save_image(outPath2.c_str(), (char*)data2.data(), 10, 20, 3, 8);
        } else {
            if (isPrint) printPatternANSI((unsigned char*)data.data(),  20, 40);
            rpng_save_image(outPath2.c_str(), (char*)data.data(),  20, 40, 3, 8);
        }
    }
    return 0;
}
