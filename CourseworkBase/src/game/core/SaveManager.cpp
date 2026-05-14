#include "header.h"
#include "SaveManager.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstring>
#include <cerrno>
#include <sys/stat.h>
#if defined(_MSC_VER)
#include <direct.h>
#endif

const char* SaveManager::HIGHSCORE_PATH = "resources/saves/highscores.txt";
const char* SaveManager::SAVE_PATH      = "resources/saves/gamestate.dat";

namespace
{
    bool directoryExists(const std::string& path)
    {
        if (path.empty()) return true;
#if defined(_MSC_VER)
        struct _stat info;
        return _stat(path.c_str(), &info) == 0 && (info.st_mode & _S_IFDIR);
#else
        struct stat info;
        return stat(path.c_str(), &info) == 0 && S_ISDIR(info.st_mode);
#endif
    }

    bool createDirectory(const std::string& path)
    {
        if (path.empty() || directoryExists(path)) return true;
#if defined(_MSC_VER)
        if (_mkdir(path.c_str()) == 0) return true;
#else
        if (mkdir(path.c_str(), 0755) == 0) return true;
#endif
        return errno == EEXIST && directoryExists(path);
    }

    bool ensureParentDirectoryExists(const std::string& filePath)
    {
        std::size_t slash = filePath.find_last_of("/\\");
        if (slash == std::string::npos)
            return true;

        std::string dir = filePath.substr(0, slash);
        if (dir.empty())
            return true;

        std::size_t pos = 0;
        if (dir[0] == '/' || dir[0] == '\\')
            pos = 1;

        while (pos <= dir.size())
        {
            std::size_t next = dir.find_first_of("/\\", pos);
            std::string partial = dir.substr(0, next);
            if (!partial.empty() && !createDirectory(partial))
                return false;
            if (next == std::string::npos)
                break;
            pos = next + 1;
        }
        return true;
    }
}

// ── High Scores ───────────────────────────────────────────────────────────────

// Text format: one entry per line, "NAME SCORE"
bool SaveManager::saveHighScores(const std::string& path,
                                 const std::vector<ScoreEntry>& scores)
{
    if (!ensureParentDirectoryExists(path)) return false;
    std::ofstream f(path.c_str());
    if (!f.is_open()) return false;
    for (int i = 0; i < (int)scores.size(); i++)
        f << scores[i].name << " " << scores[i].score << "\n";
    return true;
}

std::vector<ScoreEntry> SaveManager::loadHighScores(const std::string& path)
{
    std::vector<ScoreEntry> scores;
    std::ifstream f(path.c_str());
    if (!f.is_open()) return scores;

    std::string line;
    while (std::getline(f, line))
    {
        std::istringstream ss(line);
        ScoreEntry e;
        if (ss >> e.name >> e.score)
            scores.push_back(e);
    }
    return scores;
}

void SaveManager::addHighScore(const std::string& path,
                               const std::string& name, int score)
{
    std::vector<ScoreEntry> scores = loadHighScores(path);
    ScoreEntry e;
    e.name  = name;
    e.score = score;
    scores.push_back(e);

    // Keep sorted descending, cap at the nine visible scoreboard slots.
    std::sort(scores.begin(), scores.end(),
              [](const ScoreEntry& a, const ScoreEntry& b){ return a.score > b.score; });
    if (scores.size() > 9)
        scores.resize(9);

    saveHighScores(path, scores);
}

// ── Level (text map) ─────────────────────────────────────────────────────────

// Tile values encoded as single chars: '0'=empty '1'=wall '2'=fence '3'=visited
static char tileChar(int v)
{
    if (v == 1) return '#';
    if (v == 2) return '*';
    return '.';
}

bool SaveManager::saveLevel(const std::string& path, const int tiles[18 * 10])
{
    if (!ensureParentDirectoryExists(path)) return false;
    std::ofstream f(path.c_str());
    if (!f.is_open()) return false;
    for (int y = 0; y < 10; y++)
    {
        for (int x = 0; x < 18; x++)
            f << tileChar(tiles[y * 18 + x]);
        f << "\n";
    }
    return true;
}

bool SaveManager::loadLevel(const std::string& path, int tiles[18 * 10])
{
    std::ifstream f(path.c_str());
    if (!f.is_open()) return false;

    std::string line;
    int y = 0;
    while (y < 10 && std::getline(f, line))
    {
        for (int x = 0; x < 18 && x < (int)line.size(); x++)
        {
            char c = line[(std::string::size_type)x];
            int v  = 0;
            if (c == '#') v = 1;
            else if (c == '*') v = 2;
            tiles[y * 18 + x] = v;
        }
        y++;
    }
    return (y == 10);
}

// ── Full Game State (binary) ──────────────────────────────────────────────────

bool SaveManager::saveGameState(const std::string& path, const GameSnapshot& snap)
{
    if (!ensureParentDirectoryExists(path)) return false;
    std::ofstream f(path.c_str(), std::ios::binary);
    if (!f.is_open()) return false;
    f.write(reinterpret_cast<const char*>(&snap), sizeof(GameSnapshot));
    return f.good();
}

bool SaveManager::loadGameState(const std::string& path, GameSnapshot& snap)
{
    std::ifstream f(path.c_str(), std::ios::binary);
    if (!f.is_open()) return false;
    f.read(reinterpret_cast<char*>(&snap), sizeof(GameSnapshot));
    if (!f.good()) return false;
    return snap.version == SNAPSHOT_VERSION;
}
