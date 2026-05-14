#include "header.h"
#include "AlphaImage.h"
#include "ImagePixelMapping.h"

#include <SDL_image.h>

AlphaImage::AlphaImage()
{
}

void AlphaImage::SurfaceDeleter::operator()(SDL_Surface* surface) const
{
    if (surface != nullptr)
        SDL_FreeSurface(surface);
}

bool AlphaImage::load(const std::string& path)
{
    SDL_Surface* loaded = IMG_Load(path.c_str());
    if (loaded == nullptr)
    {
        m_surface.reset();
        return false;
    }

    SDL_Surface* converted = SDL_ConvertSurfaceFormat(loaded, SDL_PIXELFORMAT_RGBA32, 0);
    SDL_FreeSurface(loaded);
    if (converted == nullptr)
    {
        m_surface.reset();
        return false;
    }

    m_surface.reset(converted, SurfaceDeleter());
    return true;
}

bool AlphaImage::exists() const
{
    return m_surface != nullptr;
}

int AlphaImage::getWidth() const
{
    return exists() ? m_surface->w : 0;
}

int AlphaImage::getHeight() const
{
    return exists() ? m_surface->h : 0;
}

bool AlphaImage::sourcePixelRGBA(int sx, int sy, unsigned char& r, unsigned char& g, unsigned char& b, unsigned char& a) const
{
    if (!exists())
        return false;
    SDL_Surface* surface = m_surface.get();
    if (sx < 0 || sx >= surface->w || sy < 0 || sy >= surface->h)
        return false;
    Uint32* pixels = (Uint32*)surface->pixels;
    int pitch = surface->pitch / 4;
    SDL_GetRGBA(pixels[sy * pitch + sx], surface->format, &r, &g, &b, &a);
    return true;
}

void AlphaImage::render(
    DrawingSurface* target,
    int srcX, int srcY, int srcW, int srcH,
    int dstX, int dstY, int dstW, int dstH,
    int opacityPercentage) const
{
    if (!exists() || target == nullptr || srcW <= 0 || srcH <= 0 || dstW <= 0 || dstH <= 0)
        return;

    SDL_Surface* surface = m_surface.get();
    Uint32* pixels = (Uint32*)surface->pixels;
    int pitch = surface->pitch / 4;

    for (int dy = 0; dy < dstH; ++dy)
    {
        int ty = dstY + dy;
        if (ty < 0 || ty >= target->getSurfaceHeight()) continue;

        int sy = srcY + (dy * srcH) / dstH;
        if (sy < 0 || sy >= surface->h) continue;

        for (int dx = 0; dx < dstW; ++dx)
        {
            int tx = dstX + dx;
            if (tx < 0 || tx >= target->getSurfaceWidth()) continue;

            int sx = srcX + (dx * srcW) / dstW;
            if (sx < 0 || sx >= surface->w) continue;

            Uint8 r = 0, g = 0, b = 0, a = 0;
            SDL_GetRGBA(pixels[sy * pitch + sx], surface->format, &r, &g, &b, &a);
            if (a == 0) continue;

            int alpha = (int)a * opacityPercentage / 100;
            if (alpha <= 0) continue;

            unsigned int bg = target->rawGetPixel(tx, ty);
            int bgR = (bg >> 16) & 0xff;
            int bgG = (bg >> 8) & 0xff;
            int bgB = bg & 0xff;

            int outR = (r * alpha + bgR * (255 - alpha)) / 255;
            int outG = (g * alpha + bgG * (255 - alpha)) / 255;
            int outB = (b * alpha + bgB * (255 - alpha)) / 255;
            target->rawSetPixel(tx, ty, (unsigned int)((outR << 16) | (outG << 8) | outB));
        }
    }
}

void AlphaImage::renderWithMapping(
    DrawingSurface* target,
    int srcX, int srcY, int srcW, int srcH,
    int dstX, int dstY, int dstW, int dstH,
    ImagePixelMapping* mapping,
    int opacityPercentage) const
{
    if (!exists() || mapping == nullptr)
    {
        render(target, srcX, srcY, srcW, srcH, dstX, dstY, dstW, dstH, opacityPercentage);
        return;
    }
    if (target == nullptr || srcW <= 0 || srcH <= 0 || dstW <= 0 || dstH <= 0)
        return;

    SDL_Surface* surface = m_surface.get();
    for (int dy = 0; dy < dstH; ++dy)
    {
        int ty = dstY + dy;
        if (ty < 0 || ty >= target->getSurfaceHeight()) continue;

        int sy = srcY + (dy * srcH) / dstH;
        if (sy < 0 || sy >= surface->h) continue;

        for (int dx = 0; dx < dstW; ++dx)
        {
            int tx = dstX + dx;
            if (tx < 0 || tx >= target->getSurfaceWidth()) continue;

            int sx = srcX + (dx * srcW) / dstW;
            if (sx < 0 || sx >= surface->w) continue;

            unsigned char r = 0, g = 0, b = 0, a = 0;
            if (!sourcePixelRGBA(sx, sy, r, g, b, a) || a == 0) continue;

            int alpha = (int)a * opacityPercentage / 100;
            if (alpha <= 0) continue;

            int mappedColour = ((int)r << 16) | ((int)g << 8) | (int)b;
            if (!mapping->changePixelColour(tx, ty, mappedColour, target))
                continue;

            int mr = (mappedColour >> 16) & 0xff;
            int mg = (mappedColour >> 8) & 0xff;
            int mb = mappedColour & 0xff;

            unsigned int bg = target->rawGetPixel(tx, ty);
            int bgR = (bg >> 16) & 0xff;
            int bgG = (bg >> 8) & 0xff;
            int bgB = bg & 0xff;

            int outR = (mr * alpha + bgR * (255 - alpha)) / 255;
            int outG = (mg * alpha + bgG * (255 - alpha)) / 255;
            int outB = (mb * alpha + bgB * (255 - alpha)) / 255;
            target->rawSetPixel(tx, ty, (unsigned int)((outR << 16) | (outG << 8) | outB));
        }
    }
}

void AlphaImage::renderFiltered(
    DrawingSurface* target,
    int srcX, int srcY, int srcW, int srcH,
    int dstX, int dstY, int dstW, int dstH,
    int opacityPercentage) const
{
    if (!exists() || target == nullptr || srcW <= 0 || srcH <= 0 || dstW <= 0 || dstH <= 0)
        return;

    SDL_Surface* surface = m_surface.get();
    for (int dy = 0; dy < dstH; ++dy)
    {
        int sy = srcY + (dy * srcH) / dstH;
        if (sy < 0 || sy >= surface->h) continue;

        for (int dx = 0; dx < dstW; ++dx)
        {
            int sx = srcX + (dx * srcW) / dstW;
            if (sx < 0 || sx >= surface->w) continue;

            unsigned char r = 0, g = 0, b = 0, a = 0;
            if (!sourcePixelRGBA(sx, sy, r, g, b, a) || a == 0) continue;

            int alpha = (int)a * opacityPercentage / 100;
            if (alpha <= 0) continue;

            unsigned int bg = target->getPixel(dstX + dx, dstY + dy);
            int bgR = (bg >> 16) & 0xff;
            int bgG = (bg >> 8) & 0xff;
            int bgB = bg & 0xff;

            int outR = (r * alpha + bgR * (255 - alpha)) / 255;
            int outG = (g * alpha + bgG * (255 - alpha)) / 255;
            int outB = (b * alpha + bgB * (255 - alpha)) / 255;
            target->setPixel(dstX + dx, dstY + dy, (unsigned int)((outR << 16) | (outG << 8) | outB));
        }
    }
}

bool AlphaImage::hasVisiblePixelAtRenderedOffset(
    int dstOffsetX,
    int dstOffsetY,
    int dstW,
    int dstH,
    int srcX,
    int srcY,
    int srcW,
    int srcH) const
{
    if (!exists() || dstW <= 0 || dstH <= 0)
        return false;
    if (srcW < 0) srcW = getWidth();
    if (srcH < 0) srcH = getHeight();
    if (srcW <= 0 || srcH <= 0)
        return false;
    if (dstOffsetX < 0 || dstOffsetX >= dstW || dstOffsetY < 0 || dstOffsetY >= dstH)
        return false;

    int sx = srcX + (dstOffsetX * srcW) / dstW;
    int sy = srcY + (dstOffsetY * srcH) / dstH;
    unsigned char r = 0, g = 0, b = 0, a = 0;
    (void)r;
    (void)g;
    (void)b;
    return sourcePixelRGBA(sx, sy, r, g, b, a) && a > 24;
}
