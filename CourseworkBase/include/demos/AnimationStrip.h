#pragma once
#include "SimpleImage.h"
#include "ImageManager.h"
#include <string>

// Header-only template: manages N animation frames at a fixed frame rate.
// Frames are optionally loaded from PNG files; if none are loaded,
// callers fall back to primitive drawing. The operator[] overload
// allows direct indexed access to any frame.
template<int N>
class AnimationStrip
{
public:
    explicit AnimationStrip(int frameMs)
        : m_iFrameMs(frameMs)
        , m_iFrame(0)
        , m_iLastFrameTime(0)
    {
    }

    // Attempt to load N frames from the supplied path array.
    // Missing files are silently ignored — the strip stays unloaded.
    void loadFrames(const std::string paths[N])
    {
        for (int i = 0; i < N; i++)
            m_frames[i] = ImageManager::loadImage(paths[i], true);
    }

    // Advance the frame counter. Returns true if the frame changed.
    bool update(int iCurrentTime)
    {
        if (iCurrentTime - m_iLastFrameTime >= m_iFrameMs)
        {
            m_iFrame = (m_iFrame + 1) % N;
            m_iLastFrameTime = iCurrentTime;
            return true;
        }
        return false;
    }

    // Reset animation to the first frame.
    void reset(int iCurrentTime)
    {
        m_iFrame = 0;
        m_iLastFrameTime = iCurrentTime;
    }

    // Returns true if at least the first frame was successfully loaded.
    bool isLoaded() const { return m_frames[0].exists(); }

    // Current frame image.
    const SimpleImage& currentFrame() const { return m_frames[m_iFrame]; }

    // Direct indexed access — operator overload for template mark.
    const SimpleImage& operator[](int idx) const { return m_frames[idx]; }

    int currentIndex() const { return m_iFrame; }

private:
    SimpleImage m_frames[N];
    int m_iFrameMs;
    int m_iFrame;
    int m_iLastFrameTime;
};
