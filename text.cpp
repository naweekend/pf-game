// ============================================================
//  text.cpp  –  TrueType text drawing (see text.h)
//  Uses stb_truetype.h to bake the font into an OpenGL texture.
// ============================================================
#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"
#include "text.h"
#include <map>
#include <cstdio>

namespace
{
    const int FIRST_CHAR = 32; // space
    const int NUM_CHARS = 95;  // space .. '~' (printable ASCII)

    struct LoadedFont
    {
        GLuint tex = 0;
        int atlasSize = 0;
        float lineHeight = 0;
        stbtt_bakedchar chars[NUM_CHARS];
        bool ok = false;
    };

    LoadedFont &getFont(const string &path, int size)
    {
        static map<pair<string, int>, LoadedFont> cache;
        pair<string, int> key(path, size);

        auto it = cache.find(key);
        if (it != cache.end())
            return it->second;

        LoadedFont &f = cache[key];

        // read the whole font file
        FILE *fp = fopen(path.c_str(), "rb");
        if (!fp)
        {
            cout << "DrawTextFont: can't open font '" << path << "'" << endl;
            return f;
        }
        fseek(fp, 0, SEEK_END);
        long len = ftell(fp);
        fseek(fp, 0, SEEK_SET);
        vector<unsigned char> data(len);
        size_t got = fread(data.data(), 1, len, fp);
        fclose(fp);
        if ((long)got != len)
        {
            cout << "DrawTextFont: failed reading '" << path << "'" << endl;
            return f;
        }

        // bake glyphs into a bitmap; grow the atlas until everything fits
        vector<unsigned char> bitmap;
        int atlas = 256;
        int result = -1;
        while (atlas <= 4096)
        {
            bitmap.assign(atlas * atlas, 0);
            result = stbtt_BakeFontBitmap(data.data(), 0, (float)size,
                                          bitmap.data(), atlas, atlas,
                                          FIRST_CHAR, NUM_CHARS, f.chars);
            if (result > 0)
                break;
            atlas *= 2;
        }
        if (result <= 0)
        {
            cout << "DrawTextFont: couldn't bake '" << path << "' at size " << size << endl;
            return f;
        }

        stbtt_fontinfo info;
        stbtt_InitFont(&info, data.data(), 0);
        int asc, desc, gap;
        float scale = stbtt_ScaleForPixelHeight(&info, (float)size);
        stbtt_GetFontVMetrics(&info, &asc, &desc, &gap);
        f.lineHeight = (asc - desc + gap) * scale;

        glGenTextures(1, &f.tex);
        glBindTexture(GL_TEXTURE_2D, f.tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_ALPHA, atlas, atlas, 0,
                     GL_ALPHA, GL_UNSIGNED_BYTE, bitmap.data());
        glBindTexture(GL_TEXTURE_2D, 0);

        f.atlasSize = atlas;
        f.ok = true;
        return f;
    }
} // namespace

void DrawTextFont(const string &fontPath, int fontSize, const string &str,
                  float x, float y, float *color, float alpha)
{
    LoadedFont &f = getFont(fontPath, fontSize);
    if (!f.ok)
        return;

    float black[3] = {0, 0, 0};
    if (!color)
        color = black;

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBindTexture(GL_TEXTURE_2D, f.tex);
    glColor4f(color[0], color[1], color[2], alpha);

    float inv = 1.0f / f.atlasSize;
    float penX = x, penY = y;

    glBegin(GL_QUADS);
    for (size_t i = 0; i < str.size(); i++)
    {
        unsigned char c = str[i];
        if (c == '\n')
        {
            penX = x;
            penY -= f.lineHeight;
            continue;
        }
        if (c < FIRST_CHAR || c >= FIRST_CHAR + NUM_CHARS)
            c = '?';

        const stbtt_bakedchar &b = f.chars[c - FIRST_CHAR];

        // stb's yoff is measured downward from the baseline; our y goes up
        float left = penX + b.xoff;
        float right = left + (b.x1 - b.x0);
        float top = penY - b.yoff;
        float bottom = top - (b.y1 - b.y0);

        glTexCoord2f(b.x0 * inv, b.y1 * inv);
        glVertex2f(left, bottom);
        glTexCoord2f(b.x1 * inv, b.y1 * inv);
        glVertex2f(right, bottom);
        glTexCoord2f(b.x1 * inv, b.y0 * inv);
        glVertex2f(right, top);
        glTexCoord2f(b.x0 * inv, b.y0 * inv);
        glVertex2f(left, top);

        penX += b.xadvance;
    }
    glEnd();

    // restore state so other Draw* functions keep working
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

float TextWidth(const string &fontPath, int fontSize, const string &str)
{
    LoadedFont &f = getFont(fontPath, fontSize);
    if (!f.ok)
        return 0;

    float widest = 0, cur = 0;
    for (size_t i = 0; i < str.size(); i++)
    {
        unsigned char c = str[i];
        if (c == '\n')
        {
            widest = MAX(widest, cur);
            cur = 0;
            continue;
        }
        if (c < FIRST_CHAR || c >= FIRST_CHAR + NUM_CHARS)
            c = '?';
        cur += f.chars[c - FIRST_CHAR].xadvance;
    }
    return MAX(widest, cur);
}
