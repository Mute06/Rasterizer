#include "PPMWriter.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>

static int ClampAndTruncate(double value) {
    return static_cast<int>(std::clamp(value, 0.0, 255.0));
}

void WritePPM(const std::string& filename, int width, int height, const std::vector<Color>& framebuffer) {
    std::ofstream out(filename);
    if (!out.is_open()) {
        throw std::runtime_error("Could not open output file: " + filename);
    }

    out << "P3\n";
    out << "# " << filename << "\n";
    out << width << " " << height << "\n";
    out << "255\n";

    // (0, 0) is bottom-left; PPM rows are written from top (height - 1) down to bottom (0)
    for (int y = height - 1; y >= 0; --y) {
        for (int x = 0; x < width; ++x) {
            const Color& c = framebuffer[y * width + x];
            out << ClampAndTruncate(c.r) << ' '
                << ClampAndTruncate(c.g) << ' '
                << ClampAndTruncate(c.b);
            if (x + 1 < width) {
                out << ' ';
            }
        }
        out << '\n';
    }
}
