#pragma once

#include "ImagePixelMapping.h"

class RedTintMapping : public ImagePixelMapping
{
public:
    explicit RedTintMapping(int strengthPercent = 65)
        : m_strengthPercent(strengthPercent)
    {
        if (m_strengthPercent < 0) m_strengthPercent = 0;
        if (m_strengthPercent > 100) m_strengthPercent = 100;
    }

    bool mapCoordinates(double& x, double& y, const SimpleImage& image) override
    {
        return x >= 0.0 && y >= 0.0
            && x < (double)image.getWidth() - 0.5
            && y < (double)image.getHeight() - 0.5;
    }

    bool changePixelColour(int x, int y, int& colour, DrawingSurface* pTarget) override
    {
        (void)x;
        (void)y;
        (void)pTarget;
        int r = (colour >> 16) & 0xff;
        int g = (colour >> 8) & 0xff;
        int b = colour & 0xff;
        r = mix(r, 255, m_strengthPercent);
        g = mix(g, 24, m_strengthPercent / 2);
        b = mix(b, 24, m_strengthPercent / 2);
        colour = (r << 16) | (g << 8) | b;
        return true;
    }

private:
    int m_strengthPercent;

    static int mix(int base, int target, int percent)
    {
        return (base * (100 - percent) + target * percent) / 100;
    }
};
