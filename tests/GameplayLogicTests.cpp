#include "header.h"
#include "GameplayLogic.h"
#include "GameMode.h"
#include "Player.h"
#include "GlowMapping.h"
#include "HighScoreLayout.h"
#include "RedTintMapping.h"
#include "SaveManager.h"
#include "ScoreZoomFilter.h"

#include <cstdlib>
#include <cstdio>
#include <iostream>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

namespace
{
    void expect(bool condition, const char* message)
    {
        if (!condition)
        {
            std::cerr << "FAIL: " << message << std::endl;
            std::exit(1);
        }
    }

    void testNearestTileUsesMovementBias()
    {
        GridPos centred = GameplayLogic::nearestTileForCentre(125.0f, 205.0f, 20, 100, 70, 18, 10);
        GridPos left = GameplayLogic::nearestTileForCentre(160.0f, 205.0f, 20, 100, 70, 18, 10, {-1, 0});
        GridPos right = GameplayLogic::nearestTileForCentre(160.0f, 205.0f, 20, 100, 70, 18, 10, {1, 0});
        expect(centred.x == 1 && centred.y == 1, "tile centre should map back to its own tile");
        expect(left.x == 1 && left.y == 1, "equal-distance point should bias to previous tile");
        expect(right.x == 2 && right.y == 1, "equal-distance point should bias to movement direction");
    }

    void testOccupiedTilesIncludePartialOverlap()
    {
        PixelRect rect = {80.0f, 100.0f, 70.0f, 70.0f};
        std::vector<GridPos> occupied = GameplayLogic::occupiedTiles(rect, 20, 100, 70, 18, 10);
        expect(occupied.size() == 2, "rect crossing a vertical seam should occupy both tiles");
        expect(occupied[0] == GridPos{0, 0}, "first occupied tile mismatch");
        expect(occupied[1] == GridPos{1, 0}, "second occupied tile mismatch");
    }

    void testBlastHitsAnyOccupiedTile()
    {
        PixelRect rect = {80.0f, 100.0f, 70.0f, 70.0f};
        std::vector<GridPos> blastTiles;
        blastTiles.push_back(GridPos{1, 0});
        expect(GameplayLogic::blastHitsRect(blastTiles, rect, 20, 100, 70, 18, 10),
               "blast should hit rect when any occupied tile overlaps");
    }

    void testInsetRectAndOverlapForPowerUpPickup()
    {
        PixelRect tileRect = {100.0f, 200.0f, 70.0f, 70.0f};
        PixelRect inset = GameplayLogic::insetRect(tileRect, 16.0f);
        expect(inset.x == 116.0f && inset.y == 216.0f, "inset rect should move inward from top-left");
        expect(inset.w == 38.0f && inset.h == 38.0f, "inset rect should shrink both dimensions");

        PixelRect playerNearEdge = GameplayLogic::insetRect(PixelRect{30.0f, 200.0f, 70.0f, 70.0f}, 14.0f);
        expect(!GameplayLogic::rectsOverlap(playerNearEdge, inset),
               "pickup should not trigger when only the full tile boxes touch visually empty margins");

        PixelRect playerOnItem = GameplayLogic::insetRect(PixelRect{70.0f, 200.0f, 70.0f, 70.0f}, 14.0f);
        expect(GameplayLogic::rectsOverlap(playerOnItem, inset),
               "pickup should trigger once the player's body overlaps the power-up body");
    }

    void testActorFootCollisionUsesSpriteFeet()
    {
        PixelRect sprite = {100.0f, 200.0f, 70.0f, 70.0f};
        PixelRect feet = GameplayLogic::actorFootCollisionRect(sprite);
        expect(feet.x == 114.0f && feet.y == 238.0f, "actor collision should sit around the sprite feet");
        expect(feet.w == 42.0f && feet.h == 24.0f, "actor collision should be smaller than the visual sprite");
    }

    void testFootCollisionAvoidsHeadClippingWalls()
    {
        PixelRect sprite = {90.0f, 136.0f, 70.0f, 70.0f};
        PixelRect oldBody = GameplayLogic::insetRect(sprite, 10.0f);
        PixelRect feet = GameplayLogic::actorFootCollisionRect(sprite);

        std::vector<GridPos> oldTiles = GameplayLogic::occupiedTiles(oldBody, 20, 100, 70, 18, 10);
        std::vector<GridPos> footTiles = GameplayLogic::occupiedTiles(feet, 20, 100, 70, 18, 10);

        bool oldTouchesUpperRow = false;
        for (std::size_t i = 0; i < oldTiles.size(); ++i)
            if (oldTiles[i].y == 0)
                oldTouchesUpperRow = true;

        expect(oldTouchesUpperRow, "old body collision reproduces the visual head-clipping block");
        expect(footTiles.size() == 1 && footTiles[0] == GridPos{1, 1},
               "foot collision should remain in the visible walking tile");
    }

    void testTileTopLeftUsesRequestedTile()
    {
        GridPos pos = GameplayLogic::tileTopLeft(4, 3, 20, 100, 70);
        expect(pos.x == 300 && pos.y == 310, "tile top-left should use the requested tile coordinate");
    }

    void testClockFormatting()
    {
        expect(GameplayLogic::formatClock(0) == "00:00", "zero seconds should format as 00:00");
        expect(GameplayLogic::formatClock(165) == "02:45", "165 seconds should format as 02:45");
        expect(GameplayLogic::formatClock(-12) == "00:00", "negative seconds should clamp to 00:00");
    }

    void testVisibleHeartCountClamps()
    {
        expect(GameplayLogic::visibleHeartCount(-2, 3) == 0, "negative HP should draw no hearts");
        expect(GameplayLogic::visibleHeartCount(2, 3) == 2, "current HP should draw matching hearts");
        expect(GameplayLogic::visibleHeartCount(9, 3) == 3, "HP above max should cap at max hearts");
        expect(Player::DEFAULT_MAX_HEALTH == 3, "player default max health should be three hearts");
    }

    void testDamageAndFlashHelpers()
    {
        expect(GameplayLogic::healthAfterDamage(3, 1) == 2, "one damage should remove one health");
        expect(GameplayLogic::healthAfterDamage(1, 2) == 0, "damage should not make health negative");
        expect(GameplayLogic::loseCauseForBombOwner(BombOwner::Player) == LoseCause::Self,
               "player-owned bomb should count as killed by yourself");
        expect(GameplayLogic::loseCauseForBombOwner(BombOwner::Enemy) == LoseCause::Enemy,
               "enemy-owned bomb should count as killed by enemy");
        expect(GameplayLogic::shouldDrawDuringHitFlash(1000, 1600, 120),
               "actor should draw on the first flash interval");
        expect(!GameplayLogic::shouldDrawDuringHitFlash(1120, 1600, 120),
               "actor should hide on the second flash interval");
        expect(GameplayLogic::shouldDrawDuringHitFlash(1700, 1600, 120),
               "actor should draw after flash window ends");
    }

    void testPixelMasksOnlyCollideWhenVisiblePixelsOverlap()
    {
        std::vector<unsigned char> playerMask(4 * 4, 0);
        std::vector<unsigned char> blastMask(4 * 4, 0);
        playerMask[1 * 4 + 1] = 255;
        blastMask[1 * 4 + 1] = 255;
        expect(GameplayLogic::alphaMasksOverlap(playerMask, 4, 4, blastMask, 4, 4),
               "pixel mask overlap should hit when both alpha masks share a visible pixel");

        blastMask[1 * 4 + 1] = 0;
        blastMask[2 * 4 + 2] = 255;
        expect(!GameplayLogic::alphaMasksOverlap(playerMask, 4, 4, blastMask, 4, 4),
               "pixel mask overlap should miss when visible pixels are only near each other");
    }

    void testImagePixelMappingsChangeColour()
    {
        RedTintMapping redTint(70);
        int colour = 0x204060;
        expect(redTint.changePixelColour(0, 0, colour, nullptr),
               "red tint mapping should allow drawing");
        expect(((colour >> 16) & 0xff) > 0x20,
               "red tint mapping should increase the red channel");
        expect(((colour >> 8) & 0xff) < 0x40,
               "red tint mapping should slightly reduce green for a visible damage flash");

        GlowMapping glow(35);
        colour = 0x204060;
        expect(glow.changePixelColour(1, 1, colour, nullptr),
               "glow mapping should allow drawing");
        expect(((colour >> 16) & 0xff) > 0x20 && ((colour >> 8) & 0xff) > 0x40,
               "glow mapping should warm both red and green channels");
    }

    void testScoreZoomFilterScrollAndZoomConversion()
    {
        ScoreZoomFilter filter;
        filter.setView(80, 40, 2);

        expect(filter.filterConvertVirtualToRealXPosition(100) == 40,
               "zoom filter should subtract scroll and multiply virtual x");
        expect(filter.filterConvertVirtualToRealYPosition(70) == 60,
               "zoom filter should subtract scroll and multiply virtual y");
        expect(filter.filterConvertRealToVirtualXPosition(40) == 100,
               "zoom filter should invert real x back to virtual x");
        expect(filter.filterConvertRealToVirtualYPosition(60) == 70,
               "zoom filter should invert real y back to virtual y");

        filter.setViewPercent(100, 50, 80);
        expect(filter.filterConvertVirtualToRealXPosition(200) == 80,
               "percent zoom should support zooming out below native scale");
        expect(filter.filterConvertRealToVirtualXPosition(80) == 200,
               "percent zoom should invert zoomed-out x positions");
    }

    void testHighScoreViewportMapsToMiniMap()
    {
        expect(HighScoreLayout::coverZoomPercent(1300, 800, 1599, 984) == 82,
               "minimum high-score zoom should cover the whole window and avoid black borders");
        HighScoreViewportRect rect = HighScoreLayout::viewportRectForMiniMap(
            160, 90, 130, 1300, 800, 1599, 984, 1030, 25, 230, 140);
        expect(rect.w > 0 && rect.h > 0, "mini-map viewport rectangle should have visible size");
        expect(rect.x > 1030 && rect.y > 25, "scrolled camera should move the mini-map rectangle inside the inset");
        expect(rect.x + rect.w <= 1260 && rect.y + rect.h <= 165,
               "mini-map viewport rectangle should stay inside the thumbnail");
    }

    void testHighScoresPersistSortedAndCreateDirectory()
    {
        const char* dir = "/private/tmp/bombit_highscore_test";
        const char* path = "/private/tmp/bombit_highscore_test/highscores.txt";
        std::remove(path);
        rmdir(dir);

        SaveManager::addHighScore(path, "KUN", 1200);
        SaveManager::addHighScore(path, "BOB", 3000);
        SaveManager::addHighScore(path, "AAA", 2200);

        std::vector<ScoreEntry> scores = SaveManager::loadHighScores(path);
        expect(scores.size() == 3, "high scores should persist to a newly-created directory");
        expect(scores[0].name == "BOB" && scores[0].score == 3000,
               "high scores should reload sorted highest score first");
        expect(scores[1].name == "AAA" && scores[1].score == 2200,
               "middle high score should be preserved after reload");
        expect(scores[2].name == "KUN" && scores[2].score == 1200,
               "lowest high score should be preserved after reload");

        for (int i = 0; i < 12; ++i)
        {
            char name[8];
            std::snprintf(name, sizeof(name), "P%02d", i);
            SaveManager::addHighScore(path, name, 100 + i);
        }
        scores = SaveManager::loadHighScores(path);
        expect(scores.size() == 10, "high score table should keep only the best ten persistent entries");

        std::remove(path);
        rmdir(dir);
    }

    void testVictoryScoreRewardsFastHealthyDestructivePlay()
    {
        expect(GameplayLogic::timeScoreForVictory(45) > GameplayLogic::timeScoreForVictory(180),
               "fast victories should receive a larger time bonus");
        expect(GameplayLogic::timeScoreForVictory(999) == 200,
               "slow victories should still receive a minimum time bonus");

        int base = GameplayLogic::victoryScore(180, 1, 3, 4, 3);
        int healthier = GameplayLogic::victoryScore(180, 3, 3, 4, 3);
        int moreCrates = GameplayLogic::victoryScore(180, 1, 3, 9, 3);
        int faster = GameplayLogic::victoryScore(60, 1, 3, 4, 3);

        expect(healthier > base, "remaining health should increase victory score");
        expect(moreCrates > base, "player-destroyed crates should increase victory score");
        expect(faster > base, "shorter clear time should increase victory score");
    }

    void testManhattanDistance()
    {
        expect(GameplayLogic::manhattanDistance(GridPos{1, 2}, GridPos{5, 0}) == 6,
               "manhattan distance should add horizontal and vertical distance");
    }

    void testTacticalHoldOnlyWhenSafeAndStill()
    {
        expect(GameplayLogic::shouldHoldPosition(1200, 2000, false, false),
               "actor should hold while safe, still, and before hold expiry");
        expect(!GameplayLogic::shouldHoldPosition(2200, 2000, false, false),
               "actor should stop holding after hold expiry");
        expect(!GameplayLogic::shouldHoldPosition(1200, 2000, true, false),
               "actor should not hold when standing in danger");
        expect(!GameplayLogic::shouldHoldPosition(1200, 2000, false, true),
               "actor should not hold while moving to a target");
    }

    void testGameModeConfigsMatchDifficultyRules()
    {
        GameModeConfig easy = getGameModeConfig(GameMode::Easy);
        GameModeConfig hard = getGameModeConfig(GameMode::Hard);
        GameModeConfig fog = getGameModeConfig(GameMode::ExtremeFog);

        expect(easy.powerUpDropPercent == 50 && hard.powerUpDropPercent == 50,
               "easy and hard modes should both use a 50 percent power-up drop rate");
        expect(easy.bombFuseMs == hard.bombFuseMs,
               "easy mode should keep the normal bomb rhythm");
        expect(easy.playerStartBombCount > hard.playerStartBombCount,
               "easy mode should start the player with more bombs");
        expect(!easy.enemyPowerUpsEnabled,
               "easy mode should stop enemies from stealing power-ups");
        expect(easy.enemyType0 == EnemyArchetype::Random
            && easy.enemyType1 == EnemyArchetype::Chaser
            && easy.enemyType2 == EnemyArchetype::Random,
               "easy mode should use two random enemies and one chaser");
        expect(easy.enemySkin0 == EnemySkin::EnemyOne
            && easy.enemySkin1 == EnemySkin::EnemyTwo
            && easy.enemySkin2 == EnemySkin::EnemyThree,
               "easy mode should keep the three distinct enemy appearances");
        expect(easy.enemySpeedPercent < hard.enemySpeedPercent,
               "easy mode should slow enemy movement");
        expect(easy.enemyBombCooldownPercent > hard.enemyBombCooldownPercent,
               "easy mode should lengthen enemy bomb cooldowns");
        expect(!hard.fogEnabled, "hard mode should keep the current full visibility");
        expect(hard.enemyType0 == EnemyArchetype::Random
            && hard.enemyType1 == EnemyArchetype::Chaser
            && hard.enemyType2 == EnemyArchetype::Predictor,
               "hard mode should keep the three-AI showcase");
        expect(hard.enemySkin0 == EnemySkin::EnemyOne
            && hard.enemySkin1 == EnemySkin::EnemyTwo
            && hard.enemySkin2 == EnemySkin::EnemyThree,
               "hard mode should keep the three distinct enemy appearances");
        expect(fog.fogEnabled, "extreme fog mode should enable fog");
        expect(fog.bombFuseMs == hard.bombFuseMs,
               "extreme fog should keep hard-mode bomb timing");
        expect(fog.powerUpDropPercent == hard.powerUpDropPercent,
               "extreme fog should keep hard-mode drop chance");
        expect(fog.enemyType0 == hard.enemyType0
            && fog.enemyType1 == hard.enemyType1
            && fog.enemyType2 == hard.enemyType2,
               "extreme fog should keep hard-mode enemy composition");
    }

    void testFogVisibilityUsesCircularRadius()
    {
        GameModeConfig fog = getGameModeConfig(GameMode::ExtremeFog);
        GridPos player = {5, 5};

        expect(isTileVisibleInFog(player, GridPos{5, 5}, fog.fogRevealRadiusTiles),
               "player tile should be visible in fog");
        expect(isTileVisibleInFog(player, GridPos{7, 5}, fog.fogRevealRadiusTiles),
               "tile two steps horizontally from player should be visible");
        expect(isTileVisibleInFog(player, GridPos{6, 6}, fog.fogRevealRadiusTiles),
               "near diagonal tile inside the circular radius should be visible");
        expect(!isTileVisibleInFog(player, GridPos{7, 7}, fog.fogRevealRadiusTiles),
               "corner tile outside the circular radius should be hidden");
        expect(!isTileVisibleInFog(player, GridPos{8, 5}, fog.fogRevealRadiusTiles),
               "tile three steps horizontally from player should be hidden");
        expect(!isTileVisibleInFog(player, GridPos{8, 8}, fog.fogRevealRadiusTiles),
               "far diagonal tile should be hidden");
    }

    void testFogRadiusGrowsAfterEnemyKills()
    {
        GameModeConfig fog = getGameModeConfig(GameMode::ExtremeFog);
        GameModeConfig hard = getGameModeConfig(GameMode::Hard);

        expect(fogRadiusAfterEnemyKill(fog, 2) == 3,
               "fog mode should gain one visible tile radius after one enemy kill");
        expect(fogRadiusAfterEnemyKill(fog, 4) == 5,
               "fog mode should keep growing by one radius per enemy kill");
        expect(fogRadiusAfterEnemyKill(hard, 0) == 0,
               "non-fog modes should not gain a fog radius");
    }

    std::vector<std::string> denseLevel()
    {
        std::vector<std::string> rows;
        rows.push_back("##################");
        rows.push_back("#..**.*..*.**....#");
        rows.push_back("#.#*#*#**#*#*#...#");
        rows.push_back("#**..**..**..**..#");
        rows.push_back("#.#*#.#**#.#*#...#");
        rows.push_back("#.*..***..***..*.#");
        rows.push_back("##.#*#.#**#*#.#..#");
        rows.push_back("#.**..**..**..**.#");
        rows.push_back("#...**.*..*.**...#");
        rows.push_back("##################");
        return rows;
    }

    void testDenseLevelShapeAndSpawnSafety()
    {
        std::vector<std::string> rows = denseLevel();
        expect(GameplayLogic::levelRowsHaveWidth(rows, 18), "dense level rows should all be 18 cells wide");
        int destructible = GameplayLogic::countLevelTiles(rows, '*');
        expect(destructible >= 38, "dense level should contain enough destructible blocks");

        std::vector<GridPos> topLeftOffsets;
        topLeftOffsets.push_back(GridPos{0, 0});
        topLeftOffsets.push_back(GridPos{1, 0});
        topLeftOffsets.push_back(GridPos{0, 1});
        std::vector<GridPos> topRightOffsets;
        topRightOffsets.push_back(GridPos{0, 0});
        topRightOffsets.push_back(GridPos{-1, 0});
        topRightOffsets.push_back(GridPos{0, 1});
        std::vector<GridPos> bottomLeftOffsets;
        bottomLeftOffsets.push_back(GridPos{0, 0});
        bottomLeftOffsets.push_back(GridPos{1, 0});
        bottomLeftOffsets.push_back(GridPos{0, -1});
        std::vector<GridPos> bottomRightOffsets;
        bottomRightOffsets.push_back(GridPos{0, 0});
        bottomRightOffsets.push_back(GridPos{-1, 0});
        bottomRightOffsets.push_back(GridPos{0, -1});

        expect(GameplayLogic::spawnZoneIsClear(rows, GridPos{1, 1}, topLeftOffsets),
               "player spawn should have room to move");
        expect(GameplayLogic::spawnZoneIsClear(rows, GridPos{16, 1}, topRightOffsets),
               "top-right enemy spawn should have room to move");
        expect(GameplayLogic::spawnZoneIsClear(rows, GridPos{1, 8}, bottomLeftOffsets),
               "bottom-left enemy spawn should have room to move");
        expect(GameplayLogic::spawnZoneIsClear(rows, GridPos{16, 8}, bottomRightOffsets),
               "bottom-right enemy spawn should have room to move");
    }
}

int main()
{
    testNearestTileUsesMovementBias();
    testOccupiedTilesIncludePartialOverlap();
    testBlastHitsAnyOccupiedTile();
    testInsetRectAndOverlapForPowerUpPickup();
    testActorFootCollisionUsesSpriteFeet();
    testFootCollisionAvoidsHeadClippingWalls();
    testTileTopLeftUsesRequestedTile();
    testClockFormatting();
    testVisibleHeartCountClamps();
    testDamageAndFlashHelpers();
    testPixelMasksOnlyCollideWhenVisiblePixelsOverlap();
    testImagePixelMappingsChangeColour();
    testScoreZoomFilterScrollAndZoomConversion();
    testHighScoreViewportMapsToMiniMap();
    testHighScoresPersistSortedAndCreateDirectory();
    testVictoryScoreRewardsFastHealthyDestructivePlay();
    testManhattanDistance();
    testTacticalHoldOnlyWhenSafeAndStill();
    testGameModeConfigsMatchDifficultyRules();
    testFogVisibilityUsesCircularRadius();
    testFogRadiusGrowsAfterEnemyKills();
    testDenseLevelShapeAndSpawnSafety();
    std::cout << "GameplayLogicTests passed" << std::endl;
    return 0;
}
