#pragma once

struct HighScoreViewportRect
{
    int x;
    int y;
    int w;
    int h;
};

namespace HighScoreLayout
{
    inline int clampInt(int value, int lo, int hi)
    {
        return value < lo ? lo : (value > hi ? hi : value);
    }

    inline int coverZoomPercent(int windowW, int windowH, int sceneW, int sceneH)
    {
        int fitX = (windowW * 100 + sceneW - 1) / sceneW;
        int fitY = (windowH * 100 + sceneH - 1) / sceneH;
        return fitX > fitY ? fitX : fitY;
    }

    inline HighScoreViewportRect viewportRectForMiniMap(
        int scrollX,
        int scrollY,
        int zoomPercent,
        int windowW,
        int windowH,
        int sceneW,
        int sceneH,
        int miniX,
        int miniY,
        int miniW,
        int miniH)
    {
        if (zoomPercent < 20) zoomPercent = 20;
        int visibleW = windowW * 100 / zoomPercent;
        int visibleH = windowH * 100 / zoomPercent;
        if (visibleW > sceneW) visibleW = sceneW;
        if (visibleH > sceneH) visibleH = sceneH;

        int x = miniX + scrollX * miniW / sceneW;
        int y = miniY + scrollY * miniH / sceneH;
        int w = visibleW * miniW / sceneW;
        int h = visibleH * miniH / sceneH;
        if (w < 8) w = 8;
        if (h < 8) h = 8;
        x = clampInt(x, miniX, miniX + miniW - w);
        y = clampInt(y, miniY, miniY + miniH - h);

        HighScoreViewportRect out = { x, y, w, h };
        return out;
    }
}
