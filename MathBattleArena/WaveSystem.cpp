#include "pch.h"
#include "GameEngine.h"
#include "GameMath.h"

namespace MBA {
    void GameEngine::SpawnWave()
    {
        enemies.clear();
        bullets.clear();
        waveDelay = 0;

        if (wave == 1)
            SpawnEnemies(EnemyType::Chaser, 20, 35, 12, 58);

        if (wave == 2)
            SpawnEnemies(EnemyType::Shooter, 10, 55, 13, 55);

        if (wave == 3)
            SpawnEnemies(EnemyType::Elite, 5, 100, 17, 75);

        message = "Wave " + std::to_string(wave) + " begins!";
    }
    void GameEngine::UpdateWave(float dt)
    {
        if (state != State::Running)
            return;

        if (doorActive)
        {
            if (Math::Dist(player.pos, doorPos) <=
                (bossDoor ? 65.0f : 40.0f))
            {
                doorActive = false;

                if (bossDoor)
                {
                    // 玩家進入 Boss 關
                    bossDoor = false;

                    bossSpawned = true;

                    SpawnEnemies(
                        EnemyType::Boss,
                        1,
                        5000,
                        30,
                        48
                    );

                    message = "BOSS STAGE! Final Boss appeared!";
                }
                else
                {
                    // 一般關卡門
                    ++wave;
                    SpawnWave();
                }
            }

            return;
        }

        // 還有敵人就不做任何事情
        if (!enemies.empty())
            return;

        // 第三波的 Boss 流程維持原本設定
        if (wave == 3)
        {
            if (!bossSpawned)
            {
                // 第三波清除，出現中央 Boss 大門
                doorPos = { MapW / 2.0f, MapH / 2.0f };

                doorActive = true;
                bossDoor = true;

                message = "Wave 3 cleared! Enter the BIG DOOR to fight the Boss!";
            }
            else
            {
                // Boss 已經被打敗
                state = State::Won;
                message = "Victory! Final Boss defeated.";
            }

            return;
        }

        // 第一波或第二波敵人全部消滅
        // 出現通往下一關的門
        doorPos = { 720, 520 };
        doorActive = true;

        message = "Wave cleared! Find the door to continue.";
    }
}
