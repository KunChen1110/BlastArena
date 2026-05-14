#pragma once

#include "DrawingSurface.h"
#include <memory>
#include <string>

struct SDL_Surface;
class ImagePixelMapping;

// Lightweight wrapper that loads an RGBA PNG and renders with
// per-pixel alpha blending — something the framework's SimpleImage
// cannot do (it forces alpha to 0xFF on load).
class AlphaImage
{
public:
    AlphaImage();

    bool load(const std::string& path);
    bool exists() const;

    int getWidth() const;
    int getHeight() const;

    // Render a sub-rectangle of the source into a target rectangle,
    // with per-pixel alpha blending and optional overall opacity.
    void render(
        DrawingSurface* target,
        int srcX, int srcY, int srcW, int srcH,
        int dstX, int dstY, int dstW, int dstH,
        int opacityPercentage = 100) const;

    void renderWithMapping(
        DrawingSurface* target,
        int srcX, int srcY, int srcW, int srcH,
        int dstX, int dstY, int dstW, int dstH,
        ImagePixelMapping* mapping,
        int opacityPercentage = 100) const;

    void renderFiltered(
        DrawingSurface* target,
        int srcX, int srcY, int srcW, int srcH,
        int dstX, int dstY, int dstW, int dstH,
        int opacityPercentage = 100) const;

    bool hasVisiblePixelAtRenderedOffset(
        int dstOffsetX,
        int dstOffsetY,
        int dstW,
        int dstH,
        int srcX = 0,
        int srcY = 0,
        int srcW = -1,
        int srcH = -1) const;

private:
    struct SurfaceDeleter
    {
        void operator()(SDL_Surface* surface) const;
    };

    std::shared_ptr<SDL_Surface> m_surface;

    bool sourcePixelRGBA(int sx, int sy, unsigned char& r, unsigned char& g, unsigned char& b, unsigned char& a) const;
};
