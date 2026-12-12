// ============================================================
//  sprite.h  –  Pixel-perfect sprite drawing
//
//  USAGE
//    1. Load once, AFTER glutCreateWindow() (it needs an OpenGL context):
//           Sprite player = LoadSprite("player.png");
//    2. Draw every frame inside GameDisplay():
//           DrawSprite(player, x, y, rotation, scale);
//
//  Or skip step 1 and let the path load + cache itself:
//           DrawSprite("player.png", x, y, rotation, scale);
// ============================================================
#ifndef SPRITE_H_
#define SPRITE_H_

#include "util.h"

struct Sprite
{
    GLuint id = 0; // OpenGL texture handle
    int w = 0;     // image width  in pixels
    int h = 0;     // image height in pixels
};

// Loads a PNG/JPG/BMP/etc. (transparency supported) into a texture.
// Returns a Sprite with id == 0 if the file couldn't be loaded.
Sprite LoadSprite(const string &path, bool smooth = true);

// Draws a sprite centred on (x, y).
//   rotation : degrees, counter-clockwise (0 = unrotated)
//   scale    : multiplier on the image's native size.
//              Use whole numbers (1, 2, 3, 4...) to keep pixels crisp.
void DrawSprite(const Sprite &s, float x, float y,
                float rotation = 0, float scale = 1);

// Same, but you choose the exact on-screen size in pixels
// (width, height) instead of a scale factor.
void DrawSpriteSized(const Sprite &s, float x, float y,
                     float width, float height, float rotation = 0);

// Convenience: loads the file the first time it's seen, then reuses it.
void DrawSprite(const string &path, float x, float y,
                float rotation = 0, float scale = 1);

#endif