#pragma once
#include <SDL3/SDL.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

using std::clamp;
using std::string;
using std::to_string;
namespace fs = std::filesystem;
using Byte = std::uint8_t;
constexpr int W = 960, H = 540, CW = 646, CH = 379;
constexpr int gold = 21, ivory = 14, green = 29, cyan = 44, red = 36, muted = 10;
inline string pc(int i) {
    return to_string(i) + "%";
}
inline string num(int i) {
    return (i < 10 ? "0" : "") + to_string(i);
}
struct Box {
    int x, y, w, h;
    bool has(int u, int v) const { return u >= x && v >= y && u < x + w && v < y + h; }
};
struct Glyph {
    Byte width, rows[26][4];
};
static_assert(sizeof(Glyph) == 105);
struct Pixels {
    std::array<Byte, W * H> buf{};
    Byte palette[256][3];
    Glyph glyphs[5][256];
    Byte atlas[CW * CH], sky[3][278 * 70], portraits[3][34 * 38], views[26][278 * 70];
    std::array<Uint32, 256> rgba;
    void open(const fs::path &path) {
        auto read = [&](string name, auto &a) {
            std::ifstream in(path / name, std::ios::binary);
            if (!in.read(reinterpret_cast<char *>(&a), sizeof(a)))
                throw std::runtime_error((path / name).string());
        };
        read("palette.rgb", palette);
        read("tipi.bin", glyphs);
        read("carta.idx", atlas);
        for (int i = 0; i < 3; i++) {
            read("vista" + to_string(i) + ".idx", sky[i]);
            read("ritratto" + to_string(i) + ".idx", portraits[i]);
        }
        // Le vedute sono opzionali. Una tavola incompleta o di misura errata
        // lascia visibile il panorama standard della classe della località.
        for (int i = 0; i < 26; i++) {
            std::ifstream in(path / ("luogo" + to_string(i) + ".idx"), std::ios::binary);
            auto &view = views[i];
            if (!in.read(reinterpret_cast<char *>(view), sizeof(view)) ||
                in.peek() != std::char_traits<char>::eof())
                std::copy_n(sky[i < 2 ? 0 : i < 10 ? 1 : 2], sizeof(view), view);
        }
        for (int i = 0; i < 256; i++) {
            auto c = palette[i];
            rgba[i] = 0xff000000u | (c[0] << 16) | (c[1] << 8) | c[2];
        }
    }
    bool capture(const fs::path &p) {
        auto s = SDL_CreateSurfaceFrom(W, H, SDL_PIXELFORMAT_INDEX8, buf.data(), W);
        if (!s)
            return false;
        auto pal = SDL_CreateSurfacePalette(s);
        SDL_Color colors[256];
        for (int i = 0; i < 256; i++) {
            auto c = palette[i];
            colors[i] = {c[0], c[1], c[2], 255};
        }
        bool ok = pal && SDL_SetPaletteColors(pal, colors, 0, 256) && SDL_SaveBMP(s, p.string().c_str());
        SDL_DestroySurface(s);
        return ok;
    }
    void dot(int x, int y, int c) {
        if (unsigned(x) < W && unsigned(y) < H)
            buf[x + y * W] = c;
    }
    void rect(int x, int y, int w, int h, int c) {
        int l = std::max(x, 0), r = std::min(x + w, W);
        if (l >= r)
            return;
        for (int j = std::max(0, y); j < std::min(y + h, H); j++)
            std::fill_n(buf.begin() + j * W + l, r - l, c);
    }
    void copy(int x, int y, int w, int h, const Byte *src) {
        for (int i = 0; i < h; i++)
            std::copy_n(src + i * w, w, buf.begin() + (y + i) * W + x);
    }
    void line(int x, int y, int u, int v, int c) {
        int n = std::max({std::abs(u - x), std::abs(v - y), 1});
        for (int i = 0; i <= n; i++)
            dot(x + (u - x) * i / n, y + (v - y) * i / n, c);
    }
    void frame(int x, int y, int w, int h, int c) {
        rect(x, y, w, 1, c);
        rect(x, y + h - 1, w, 1, c);
        rect(x, y, 1, h, c);
        rect(x + w - 1, y, 1, h, c);
    }
    void bevel(int x, int y, int w, int h, int middle, int hi, int lo) {
        rect(x, y, w, h, middle);
        rect(x, y, w, 1, hi);
        rect(x, y, 1, h, hi);
        rect(x + w - 1, y, 1, h, lo);
        rect(x, y + h - 1, w, 1, lo);
    }
    void ring(int x, int y, int r, int c) {
        for (int i = -r; i <= r; i++) {
            int j = std::lround(std::sqrt(r * r - i * i));
            dot(x + i, y + j, c);
            dot(x + i, y - j, c);
            dot(x + j, y + i, c);
            dot(x - j, y + i, c);
        }
    }
    static int next(const string &s, size_t &i) {
        Byte c = s[i++];
        if (c < 128)
            return c;
        if (c >= 192 && c <= 195 && i < s.size())
            return (c & 3) * 64 + (s[i++] & 63);
        if (c == 226 && i + 1 < s.size() && Byte(s[i]) == 128) {
            i += 2;
            return Byte(s[i - 1]) == 153 ? '\'' : '-';
        }
        while (i < s.size() && (s[i] & 192) == 128)
            ++i;
        return '?';
    }
    int width(const string &s, int f = 1, int tracking = 0) const {
        int w = 0;
        for (size_t i = 0; i < s.size();)
            w += glyphs[f][next(s, i)].width + tracking;
        return w;
    }
    void text(int x, int y, const string &s, int c = ivory, int f = 1, int maxWidth = W, int tracking = 0) {
        int end = x + maxWidth;
        for (size_t i = 0; i < s.size();) {
            auto &g = glyphs[f][next(s, i)];
            if (x + g.width > end)
                break;
            for (int j = 0; j < 26; j++)
                for (int k = 0; k < g.width && k < 26; k++)
                    if (g.rows[j][k >> 3] & (128 >> (k % 8)))
                        dot(x + k, y + j, c);
            x += g.width + tracking;
        }
    }
    void right(int x, int y, const string &s, int c = ivory, int f = 1) { text(x - width(s, f), y, s, c, f); }
    void center(int x, int y, const string &s, int c = ivory, int f = 1) {
        text(x - width(s, f) / 2, y, s, c, f);
    }
    int paragraph(int x, int y, int w, const string &s, int c = ivory, int f = 1, int leading = 17) {
        string row;
        for (size_t i = 0; i < s.size();) {
            size_t j = s.find_first_of(" \n", i);
            string word = s.substr(i, j - i);
            string joint = row.empty() ? word : row + " " + word;
            if (width(joint, f) > w && !row.empty()) {
                text(x, y, row, c, f, w);
                y += leading;
                row = word;
            } else
                row = joint;
            if (j == string::npos)
                break;
            if (s[j] == '\n') {
                text(x, y, row, c, f, w);
                row.clear();
                y += leading;
            }
            i = j + 1;
        }
        if (!row.empty()) {
            text(x, y, row, c, f, w);
            y += leading;
        }
        return y;
    }
};
