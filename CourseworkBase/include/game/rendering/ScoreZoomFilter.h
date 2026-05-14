#pragma once

#include "DrawingSurface.h"
#include "FilterPoints.h"

class ScoreZoomFilter : public FilterPoints
{
public:
    ScoreZoomFilter()
        : m_scrollX(0)
        , m_scrollY(0)
        , m_zoom(1)
    {
    }

    void setView(int scrollX, int scrollY, int zoom)
    {
        setViewPercent(scrollX, scrollY, zoom * 100);
    }

    void setViewPercent(int scrollX, int scrollY, int zoomPercent)
    {
        m_scrollX = scrollX;
        m_scrollY = scrollY;
        m_zoom = zoomPercent < 25 ? 25 : zoomPercent;
        if (m_zoom > 300) m_zoom = 300;
    }

    int getScrollX() const { return m_scrollX; }
    int getScrollY() const { return m_scrollY; }
    int getZoom() const { return m_zoom; }

    bool filter(DrawingSurface* surface, int& x, int& y, unsigned int& uiColour, bool setting) override
    {
        int realX = filterConvertVirtualToRealXPosition(x);
        int realY = filterConvertVirtualToRealYPosition(y);
        if (m_zoom <= 100 || !setting)
        {
            x = realX;
            y = realY;
            return realX >= 0 && realX < surface->getSurfaceWidth()
                && realY >= 0 && realY < surface->getSurfaceHeight();
        }

        int block = (m_zoom + 99) / 100;
        for (int yy = 0; yy < block; ++yy)
        {
            for (int xx = 0; xx < block; ++xx)
            {
                int px = realX + xx;
                int py = realY + yy;
                if (px >= 0 && px < surface->getSurfaceWidth()
                    && py >= 0 && py < surface->getSurfaceHeight())
                {
                    surface->rawSetPixel(px, py, uiColour);
                }
            }
        }
        return false;
    }

    int filterConvertRealToVirtualXPosition(int x) override
    {
        return x * 100 / m_zoom + m_scrollX;
    }

    int filterConvertRealToVirtualYPosition(int y) override
    {
        return y * 100 / m_zoom + m_scrollY;
    }

    int filterConvertVirtualToRealXPosition(int x) override
    {
        return (x - m_scrollX) * m_zoom / 100;
    }

    int filterConvertVirtualToRealYPosition(int y) override
    {
        return (y - m_scrollY) * m_zoom / 100;
    }

private:
    int m_scrollX;
    int m_scrollY;
    int m_zoom;
};
