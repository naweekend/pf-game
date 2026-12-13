// ============================================================
//  text.h  –  TrueType text drawing
//
//  USAGE
//    #include "text.h"
//
//    // inside GameDisplay():
//    DrawTextFont("assets/fonts/Roboto-Bold.ttf", 32, "Score: 10", 980, 800);
//    DrawTextFont("assets/fonts/Roboto-Bold.ttf", 24, "Red text", 980, 700, colors[RED]);
//
//  Fonts are loaded and turned into a texture the FIRST time a
//  (font file, size) pair is used, then cached - so calling it
//  every frame is cheap.
//
//  Needs stb_truetype.h in the same folder (header-only, no
//  extra libraries to install).
// ============================================================
#ifndef TEXT_H_
#define TEXT_H_

#include "util.h"

// Draws `str` using the TrueType (.ttf / .otf) font at `fontPath`.
//   fontPath -> path to the font file, e.g. "assets/fonts/Roboto.ttf"
//   fontSize -> height in pixels
//   str      -> text to draw ('\n' starts a new line)
//   x, y     -> bottom-left of the text, on the baseline (same
//               coordinate system as DrawString: (0,0) bottom-left)
//   color    -> colors[RED] etc. (default: black)
//   alpha    -> 0.0 transparent .. 1.0 solid (default: 1)
void DrawTextFont(const string &fontPath, int fontSize, const string &str,
                  float x, float y, float *color = NULL, float alpha = 1.0f);

// Width in pixels that `str` would take up (widest line).
// Handy for centering:  x = centerX - TextWidth(font, size, s) / 2
float TextWidth(const string &fontPath, int fontSize, const string &str);

#endif
