// ============================================================
//  sprite.cpp  –  Sprite drawing (smooth or pixel-perfect)
//  Uses FreeImage (already linked in the Makefile) to read files
//  and OpenGL textures to draw them.
// ============================================================
#include "sprite.h"
#include <FreeImage.h>
#include <map>

// smooth = true  -> linear filtering + mipmaps (vector art, shrinking)
// smooth = false -> nearest filtering (crisp pixel art)
Sprite LoadSprite(const string &path, bool smooth)
{
    Sprite s;

    FREE_IMAGE_FORMAT fmt = FreeImage_GetFileType(path.c_str(), 0);
    if (fmt == FIF_UNKNOWN)
        fmt = FreeImage_GetFIFFromFilename(path.c_str());
    if (fmt == FIF_UNKNOWN || !FreeImage_FIFSupportsReading(fmt))
    {
        cout << "LoadSprite: can't read '" << path << "'" << endl;
        return s;
    }

    FIBITMAP *raw = FreeImage_Load(fmt, path.c_str());
    if (!raw)
    {
        cout << "LoadSprite: failed to load '" << path << "'" << endl;
        return s;
    }
    FIBITMAP *bmp = FreeImage_ConvertTo32Bits(raw); // always BGRA, 8 bits each
    FreeImage_Unload(raw);

    s.w = FreeImage_GetWidth(bmp);
    s.h = FreeImage_GetHeight(bmp);

    glGenTextures(1, &s.id);
    glBindTexture(GL_TEXTURE_2D, s.id);

    if (smooth)
    {
        // Smooth: mipmaps + linear blending (good for vector art / scaling down)
        glTexParameteri(GL_TEXTURE_2D, GL_GENERATE_MIPMAP, GL_TRUE); // auto-build shrunk copies
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    }
    else
    {
        // Pixel art: no smoothing, ever
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    }
    // Don't bleed from the opposite edge when rotated.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    // FreeImage stores rows bottom-to-top, which is exactly what OpenGL wants.
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, s.w, s.h, 0,
                 GL_BGRA, GL_UNSIGNED_BYTE, FreeImage_GetBits(bmp));

    FreeImage_Unload(bmp);
    glBindTexture(GL_TEXTURE_2D, 0);
    return s;
}

void DrawSpriteSized(const Sprite &s, float x, float y,
                     float width, float height, float rotation)
{
    if (s.id == 0)
        return;

    // Snap the position to whole pixels so the sprite doesn't shimmer
    // when it moves. If a dimension is odd, its centre sits on a half
    // pixel, so nudge by 0.5 to keep the edges on pixel boundaries.
    // (Delete these four lines if you want sub-pixel movement.)
    float px = floorf(x + 0.5f);
    float py = floorf(y + 0.5f);
    if (((int)width & 1) && rotation == 0)
        px += 0.5f;
    if (((int)height & 1) && rotation == 0)
        py += 0.5f;

    float hw = width / 2.0f;
    float hh = height / 2.0f;

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBindTexture(GL_TEXTURE_2D, s.id);
    glColor4f(1, 1, 1, 1); // white = show the texture unchanged

    glPushMatrix();
    glTranslatef(px, py, 0);
    glRotatef(rotation, 0, 0, 1);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0);
    glVertex2f(-hw, -hh);
    glTexCoord2f(1, 0);
    glVertex2f(hw, -hh);
    glTexCoord2f(1, 1);
    glVertex2f(hw, hh);
    glTexCoord2f(0, 1);
    glVertex2f(-hw, hh);
    glEnd();
    glPopMatrix();

    // Restore state so DrawSquare/DrawCircle etc. keep working.
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

void DrawSprite(const Sprite &s, float x, float y, float rotation, float scale)
{
    DrawSpriteSized(s, x, y, s.w * scale, s.h * scale, rotation);
}

// Loads on first use (smooth), then reuses the cached texture.
void DrawSprite(const string &path, float x, float y, float rotation, float scale)
{
    static map<string, Sprite> cache;
    auto it = cache.find(path);
    if (it == cache.end())
        it = cache.insert({path, LoadSprite(path)}).first;
    DrawSprite(it->second, x, y, rotation, scale);
}