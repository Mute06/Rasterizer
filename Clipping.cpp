#include "Clipping.h"

bool visible(double den, double num, double &tEnter, double &tLeave) {
    if (den > 0) { // potentially entering
        double t = num / den;
        if (t > tLeave) {
            return false;
        }
        if (t > tEnter) {
            tEnter = t;
        }
    }
    else if (den < 0) { // Potentially leaving
        double t = num / den;
        if (t < tEnter) {
            return false;
        }
        if (t < tLeave) {
            tLeave = t;
        }
    }
    else if (num > 0) { // Line parallel to edge
        return false;
    }
    return true;
}

bool clipLine(Vec4 &p0, Vec4 &p1, Color &c0, Color &c1) {
    double tE = 0.0;
    double tL = 1.0;

    double dx = p1.x - p0.x;
    double dy = p1.y - p0.y;
    double dz = p1.z - p0.z;
    double dw = p1.w - p0.w;

    double dr = c1.r - c0.r;
    double dg = c1.g - c0.g;
    double db = c1.b - c0.b;


    bool visibleLine = false;

    // Left: x + w >= 0
    if (visible(dx + dw, -(p0.x + p0.w), tE, tL))

        // Right: w - x >= 0
            if (visible(dw - dx, -(p0.w - p0.x), tE, tL))

                // Bottom: y + w >= 0
                    if (visible(dy + dw, -(p0.y + p0.w), tE, tL))

                        // Top: w - y >= 0
                            if (visible(dw - dy, -(p0.w - p0.y), tE, tL))

                                // Near: z + w >= 0
                                    if (visible(dz + dw, -(p0.z + p0.w), tE, tL))

                                        // Far: w - z >= 0
                                            if (visible(dw - dz, -(p0.w - p0.z), tE, tL))

                                                visibleLine = true;

    if (!visibleLine)
        return false;

    // Update the leaving endpoint
    if (tL < 1) {
        p1.x = p0.x + dx * tL;
        p1.y = p0.y + dy * tL;
        p1.z = p0.z + dz * tL;
        p1.w = p0.w + dw * tL;

        c1.r = c0.r + dr * tL;
        c1.g = c0.g + dg * tL;
        c1.b = c0.b + db * tL;
    }

    // Update the entering endpoint
    if (tE > 0) {
        p0.x = p0.x + dx * tE;
        p0.y = p0.y + dy * tE;
        p0.z = p0.z + dz * tE;
        p0.w = p0.w + dw * tE;

        c0.r = c0.r + dr * tE;
        c0.g = c0.g + dg * tE;
        c0.b = c0.b + db * tE;
    }

    return true;
}
