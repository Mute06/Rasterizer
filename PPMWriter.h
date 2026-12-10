#ifndef RASTERIZER_PPMWRITER_H
#define RASTERIZER_PPMWRITER_H

#include <string>
#include <vector>
#include "scene.h"

// Writes a bottom-left origin framebuffer (indexed as y * width + x) to an ASCII PPM (P3) file.
void WritePPM(const std::string& filename, int width, int height, const std::vector<Color>& framebuffer);

#endif // RASTERIZER_PPMWRITER_H
