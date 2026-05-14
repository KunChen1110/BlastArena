#pragma once
#include "AlphaImage.h"
#include "ImagePixelMapping.h"
#include <string>

// Header-only template: manages a sprite sheet with DIRS rows (directions)
// and FRAMES columns (animation frames per direction).
// Row layout: DOWN=0, LEFT=1, RIGHT=2, UP=3 (matching typical RPG sprite sheets).
// Uses AlphaImage for proper per-pixel alpha transparency.
template<int FRAMES, int DIRS>
class SpriteSheet
{
public:
    enum Direction { DOWN = 0, LEFT = 1, RIGHT = 2, UP = 3 };

    explicit SpriteSheet(int frameMs)
        : m_iFrameMs(frameMs)
        , m_iFrame(0)
        , m_iDir(DOWN)
        , m_iLastFrameTime(0)
        , m_iFrameW(0)
        , m_iFrameH(0)
    {
    }

    void load(const std::string& path)
    {
        if (m_image.load(path))
        {
            m_iFrameW = m_image.getWidth()  / FRAMES;
            m_iFrameH = m_image.getHeight() / DIRS;
        }
    }

    bool isLoaded() const { return m_image.exists(); }

    void setDirection(Direction d) { m_iDir = (int)d; }
    Direction getDirection() const { return (Direction)m_iDir; }

    // Advance the frame counter. Returns true if frame changed.
    bool update(int iCurrentTime)
    {
        if (iCurrentTime - m_iLastFrameTime >= m_iFrameMs)
        {
            m_iFrame = (m_iFrame + 1) % FRAMES;
            m_iLastFrameTime = iCurrentTime;
            return true;
        }
        return false;
    }

    void resetFrame() { m_iFrame = 0; }
    int currentIndex() const { return m_iFrame; }

    // Render current direction+frame at target position with alpha blending.
    void render(DrawingSurface* pSurface,
                int iXTarget, int iYTarget,
                int iWidth, int iHeight) const
    {
        if (!m_image.exists()) return;
        int srcX = m_iFrame * m_iFrameW;
        int srcY = m_iDir   * m_iFrameH;
        m_image.render(pSurface, srcX, srcY, m_iFrameW, m_iFrameH,
                       iXTarget, iYTarget, iWidth, iHeight);
    }

    void renderWithMapping(DrawingSurface* pSurface,
                           int iXTarget, int iYTarget,
                           int iWidth, int iHeight,
                           ImagePixelMapping* mapping) const
    {
        if (!m_image.exists()) return;
        int srcX = m_iFrame * m_iFrameW;
        int srcY = m_iDir   * m_iFrameH;
        m_image.renderWithMapping(pSurface, srcX, srcY, m_iFrameW, m_iFrameH,
                                  iXTarget, iYTarget, iWidth, iHeight, mapping);
    }

    bool hasVisiblePixelAtRenderedOffset(int offsetX, int offsetY, int width, int height) const
    {
        if (!m_image.exists()) return false;
        int srcX = m_iFrame * m_iFrameW;
        int srcY = m_iDir   * m_iFrameH;
        return m_image.hasVisiblePixelAtRenderedOffset(
            offsetX, offsetY, width, height, srcX, srcY, m_iFrameW, m_iFrameH);
    }

private:
    AlphaImage m_image;
    int m_iFrameMs;
    int m_iFrame;
    int m_iDir;
    int m_iLastFrameTime;
    int m_iFrameW;
    int m_iFrameH;
};
