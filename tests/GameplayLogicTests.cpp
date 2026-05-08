#include "GameplayLogic.h"

#include <cstdlib>
#include <iostream>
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
    testVictoryScoreRewardsFastHealthyDestructivePlay();
    testManhattanDistance();
    testTacticalHoldOnlyWhenSafeAndStill();
    testDenseLevelShapeAndSpawnSafety();
    std::cout << "GameplayLogicTests passed" << std::endl;
    return 0;
}
