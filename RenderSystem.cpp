#include "pch.h"
#include "RenderSystem.h"

namespace MBA {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;

   
    

    void InitializeFloor(AssetManager^ assets)
    {
        if (assets == nullptr) return;

        Bitmap^ floorImage = assets->GetImage(
            "Assets/Tiles/floor.png"
        );

        if (floorImage == nullptr) return;

        RenderCache::floorBitmap = gcnew Bitmap(
            (int)MapW,
            (int)MapH
        );

        Graphics^ bg = Graphics::FromImage(RenderCache::floorBitmap);

        bg->SmoothingMode = SmoothingMode::None;
        bg->InterpolationMode = InterpolationMode::NearestNeighbor;

        TextureBrush^ brush =
            gcnew TextureBrush(floorImage, WrapMode::Tile);

        Matrix^ matrix = gcnew Matrix();

        matrix->Scale(
            64.0f / floorImage->Width,
            64.0f / floorImage->Height
        );

        brush->Transform = matrix;

        bg->FillRectangle(
            brush,
            Rectangle(0, 0, (int)MapW, (int)MapH)
        );

        delete matrix;
        delete brush;
        delete bg;
    }

    void ReleaseFloor()
    {
        if (RenderCache::floorBitmap != nullptr)
        {
            delete RenderCache::floorBitmap;
            RenderCache::floorBitmap = nullptr;
        }
    }
    void RenderArena(Graphics^ g, const GameEngine& engine, Font^ font, AssetManager^ assets)
    {
        if (g == nullptr) return;

        g->Clear(Color::FromArgb(36, 32, 45));
        long long t0 = System::Diagnostics::Stopwatch::GetTimestamp();
        g->SmoothingMode = SmoothingMode::None;
        g->InterpolationMode = InterpolationMode::NearestNeighbor;
        g->PixelOffsetMode = PixelOffsetMode::Half;

        if (RenderCache::floorBitmap != nullptr)
        {
            g->DrawImage(
                RenderCache::floorBitmap,
                Rectangle(0, 0, (int)MapW, (int)MapH)
            );
        }
       

        
        long long t1 = System::Diagnostics::Stopwatch::GetTimestamp();
        long long t2 = t1;
        long long t3 = t1;

        // 載入火把圖片
        Bitmap^ torchImage = nullptr;

        if (assets != nullptr)
        {
            torchImage = assets->GetImage(
                "Assets/Objects/torch.png"
            );
        }

        // 火把固定位置
        const Vec2 torchPositions[] =
        {
            { 50, 100 },
            { 50, 250 },
            { 50, 450 },

            { 750, 100 },
            { 750, 250 },
            { 750, 450 },

            { 200, 50 },
            { 600, 550 }
        };

        // 繪製火把
        if (torchImage != nullptr)
        {
            for (const auto& pos : torchPositions)
            {
                g->DrawImage(
                    torchImage,
                    RectangleF(
                        pos.x - 16,
                        pos.y - 24,
                        32.0f,
                        48.0f
                    )
                );
            }
        }

        if (engine.state != State::Ready)
        {
            // ==============================
// 關卡入口 Door
// ==============================
            if (engine.doorActive)
            {
                Bitmap^ doorImage = nullptr;

                if (assets != nullptr)
                {
                    doorImage = assets->GetImage(
                        "Assets/Tiles/door.png"
                    );
                }

                if (doorImage != nullptr)
                {
                    float doorSize = engine.bossDoor ? 120.0f : 64.0f;

                    g->DrawImage(
                        doorImage,
                        RectangleF(
                            engine.doorPos.x - doorSize / 2.0f,
                            engine.doorPos.y - doorSize / 2.0f,
                            doorSize,
                            doorSize
                        )
                    );
                }
                else
                {
                    // 圖片載入失敗時的替代門
                    g->FillRectangle(
                        Brushes::SaddleBrown,
                        engine.doorPos.x - 20,
                        engine.doorPos.y - 28,
                        40.0f,
                        56.0f
                    );

                    g->DrawRectangle(
                        Pens::Gold,
                        engine.doorPos.x - 20,
                        engine.doorPos.y - 28,
                        40.0f,
                        56.0f
                    );
                }
            }
            // Boss meteor warning circles and impact explosions
            if (!engine.meteorStrikes.empty())
            {
                Bitmap^ explosionImage = assets != nullptr
                    ? assets->GetImage("Assets/Effects/explosion.png")
                    : nullptr;

                SolidBrush^ warningFill =
                    gcnew SolidBrush(Color::FromArgb(55, 255, 20, 20));

                Pen^ warningPen =
                    gcnew Pen(Color::FromArgb(235, 255, 45, 45), 3.0f);

                Pen^ crossPen =
                    gcnew Pen(Color::FromArgb(220, 255, 210, 210), 2.0f);

                const float markerRadius = 42.0f;

                for (const auto& strike : engine.meteorStrikes)
                {
                    float x = strike.pos.x;
                    float y = strike.pos.y;

                    if (!strike.impacted)
                    {
                        // 紅色警告圈
                        g->FillEllipse(warningFill,
                            x - markerRadius, y - markerRadius,
                            markerRadius * 2.0f, markerRadius * 2.0f);

                        g->DrawEllipse(warningPen,
                            x - markerRadius, y - markerRadius,
                            markerRadius * 2.0f, markerRadius * 2.0f);

                        g->DrawLine(crossPen,
                            x - 10.0f, y, x + 10.0f, y);

                        g->DrawLine(crossPen,
                            x, y - 10.0f, x, y + 10.0f);
                    }
                    else
                    {
                        // 隕石爆炸圖片
                        const float size = 96.0f;

                        if (explosionImage != nullptr)
                        {
                            g->DrawImage(explosionImage,
                                RectangleF(
                                    x - size / 2.0f,
                                    y - size / 2.0f,
                                    size,
                                    size
                                ));
                        }
                        else
                        {
                            g->FillEllipse(Brushes::OrangeRed,
                                x - markerRadius, y - markerRadius,
                                markerRadius * 2.0f, markerRadius * 2.0f);
                        }
                    }
                }

                delete crossPen;
                delete warningPen;
                delete warningFill;
            }
            for (const auto& c : engine.coins)
                if (c.active)
                    g->FillEllipse(Brushes::Gold, c.pos.x - 7, c.pos.y - 7, 14.0f, 14.0f);

            // 載入陷阱圖片
            Bitmap^ trapImage = nullptr;

            if (assets != nullptr)
            {
                trapImage = assets->GetImage(
                    "Assets/Objects/trap.png"
                );
            }

            // 繪製陷阱
            for (const auto& t : engine.traps)
            {
                if (!t.active) continue;

                if (trapImage != nullptr)
                {
                    g->DrawImage(
                        trapImage,
                        RectangleF(
                            t.pos.x - 20,
                            t.pos.y - 20,
                            40.0f,
                            40.0f
                        )
                    );
                }
                else
                {
                    // 圖片讀取失敗時，保留原本的陷阱
                    g->FillRectangle(
                        Brushes::DimGray,
                        t.pos.x - 13,
                        t.pos.y - 13,
                        26.0f,
                        26.0f
                    );

                    g->DrawLine(
                        Pens::White,
                        t.pos.x - 10, t.pos.y - 10,
                        t.pos.x + 10, t.pos.y + 10
                    );

                    g->DrawLine(
                        Pens::White,
                        t.pos.x - 10, t.pos.y + 10,
                        t.pos.x + 10, t.pos.y - 10
                    );
                }
            }


            Bitmap^ chestImage = nullptr;

            if (assets != nullptr)
            {
                chestImage = assets->GetImage(
                    "Assets/Objects/chest.png"
                );
            }

            for (const auto& c : engine.chests)
            {
                if (!c.active) continue;

                if (chestImage != nullptr)
                {
                    g->DrawImage(
                        chestImage,
                        RectangleF(
                            c.pos.x - 20,
                            c.pos.y - 20,
                            40.0f,
                            40.0f
                        )
                    );
                }
                else
                {
                    // 圖片載入失敗時保留原本的寶箱
                    g->FillRectangle(
                        Brushes::SaddleBrown,
                        c.pos.x - 16,
                        c.pos.y - 11,
                        32.0f,
                        22.0f
                    );

                    g->DrawRectangle(
                        Pens::Gold,
                        c.pos.x - 16,
                        c.pos.y - 11,
                        32.0f,
                        22.0f
                    );
                }
            }


            g->FillRectangle(Brushes::Sienna, engine.shop.x - 29, engine.shop.y - 24, 58.0f, 48.0f);
            g->DrawRectangle(Pens::Gold, engine.shop.x - 29, engine.shop.y - 24, 58.0f, 48.0f);
            g->DrawString("SHOP", font, Brushes::White, engine.shop.x - 22, engine.shop.y - 8);

            // 載入敵人及 Boss 圖片
            Bitmap^ enemyImage = nullptr;
            Bitmap^ bossImage = nullptr;

            if (assets != nullptr)
            {
                enemyImage = assets->GetImage(
                    "Assets/Characters/enemy.png"
                );

                bossImage = assets->GetImage(
                    "Assets/Characters/boss.png"
                );
            }


            for (const auto& enemy : engine.enemies)
            {
                Brush^ brush = Brushes::IndianRed;

                if (enemy.type == EnemyType::Shooter)
                    brush = Brushes::MediumPurple;

                if (enemy.type == EnemyType::Elite)
                    brush = Brushes::DarkOrange;

                if (enemy.type == EnemyType::Boss)
                {
                    brush = Brushes::Crimson;
                }
                    
                    

                float r = enemy.radius;
                float x = enemy.pos.x;
                float y = enemy.pos.y;

                // 根據敵人種類選擇圖片
                Bitmap^ currentImage = enemyImage;

                if (enemy.type == EnemyType::Boss)
                {
                    currentImage = bossImage;
                }

                // 繪製敵人
                if (currentImage != nullptr)
                {
                    g->DrawImage(
                        currentImage,
                        RectangleF(x - r, y - r, 2 * r, 2 * r)
                    );
                }
                else
                {
                    // 圖片載入失敗時，維持圓形顯示
                    g->FillEllipse(brush, x - r, y - r, 2 * r, 2 * r);
                    g->DrawEllipse(Pens::White, x - r, y - r, 2 * r, 2 * r);
                }

                // 敵人血條（保留原本功能）
                g->FillRectangle(
                    Brushes::Black,
                    x - r, y - r - 7, 2 * r, 4.0f
                );

                if (enemy.maxHP > 0)
                {
                    g->FillRectangle(
                        Brushes::LimeGreen,
                        x - r, y - r - 7,
                        2 * r * Math::Max(0, enemy.hp) / enemy.maxHP,
                        4.0f
                    );
                }
            }

            // 載入魔法圖片
            Bitmap^ magicImage = nullptr;

            if (assets != nullptr)
            {
                magicImage = assets->GetImage(
                    "Assets/Effects/magic.png"
                );
            }

            // 繪製所有飛行物
            for (const auto& bullet : engine.bullets)
            {
                float x = bullet.pos.x;
                float y = bullet.pos.y;

                if (bullet.friendly && magicImage != nullptr)
                {
                    float size = 24.0f;

                    g->DrawImage(
                        magicImage,
                        RectangleF(
                            x - size / 2.0f,
                            y - size / 2.0f,
                            size,
                            size
                        )
                    );
                }
                else
                {
                    g->FillEllipse(
                        bullet.friendly ?
                        Brushes::Cyan : Brushes::OrangeRed,
                        x - 4,
                        y - 4,
                        8.0f,
                        8.0f
                    );
                }
            }

            t2 = System::Diagnostics::Stopwatch::GetTimestamp();
            const Player& p = engine.player;
            float px = p.pos.x, py = p.pos.y;
            if (engine.attackFlash > 0)
            {
                Bitmap^ effectImage = nullptr;

                if (assets != nullptr)
                {
                    switch (engine.attackWeapon)
                    {
                    case Weapon::Sword:

                        effectImage = assets->GetImage(
                            "Assets/Effects/slash.png"
                        );
                        break;

                    case Weapon::GreatSword:

                        effectImage = assets->GetImage(
                            "Assets/Effects/slash.png"
                        );
                        break;

                    case Weapon::MagicStaff:

                        effectImage = assets->GetImage(
                            "Assets/Effects/magic.png"
                        );
                        break;
                    }
                }

                if (effectImage != nullptr)
                {
                    float sx = engine.attackTarget.x;
                    float sy = engine.attackTarget.y;
                    float size = 64.0f;

                    // 魔法特效改在玩家位置顯示
                    if (engine.attackWeapon == Weapon::MagicStaff)
                    {
                        sx = px;
                        sy = py;
                    }

                    // 巨劍特效放大並以玩家為中心
                    if (engine.attackWeapon == Weapon::GreatSword)
                    {
                        sx = px;
                        sy = py;
                        size = 216.0f;
                    }

                    g->DrawImage(
                        effectImage,
                        RectangleF(
                            sx - size / 2.0f,
                            sy - size / 2.0f,
                            size,
                            size
                        )
                    );
                }
            }
            

            // 載入玩家圖片
            Bitmap^ playerImage = nullptr;

            if (assets != nullptr)
            {
                playerImage = assets->GetImage(
                    "Assets/Characters/player.png"
                );
            }
            
            // 如果圖片成功載入，就繪製圖片
            if (playerImage != nullptr)
            {
                g->DrawImage(
                    playerImage,
                    (float)(px - 16),
                    (float)(py - 16),
                    32.0f,
                    32.0f
                );
            }
            else
            {
                // 如果圖片載入失敗，維持原本的藍色圓形
                g->FillEllipse(
                    p.invuln > 0 ? Brushes::LightSkyBlue : Brushes::DodgerBlue,
                    px - 15, py - 15, 30.0f, 30.0f
                );

                g->DrawEllipse(
                    Pens::White,
                    px - 15, py - 15, 30.0f, 30.0f
                );
            }

            g->DrawString("Player", font, Brushes::White, px - 18, py + 17);
            g->DrawString(String::Format("WAVE {0}/3", engine.wave), font,
                Brushes::White, 10.0f, 10.0f);
            t3 = System::Diagnostics::Stopwatch::GetTimestamp();
            
        }

        String^ banner = nullptr;
        if (engine.state == State::Ready) banner = "Press Start Game";
        if (engine.state == State::Paused) banner = "PAUSED";
        if (engine.state == State::Lost) banner = "GAME OVER";
        if (engine.state == State::Won) banner = "VICTORY!";

        if (banner != nullptr)
        {
            SolidBrush^ shade = gcnew SolidBrush(Color::FromArgb(145, 0, 0, 0));
            g->FillRectangle(
                shade,
                System::Drawing::Rectangle(0, 0, (int)MapW, (int)MapH));
            delete shade;

            Font^ big = gcnew Font("Segoe UI", 26, FontStyle::Bold);
            SizeF size = g->MeasureString(banner, big);
            g->DrawString(banner, big, Brushes::White,
                (MapW - size.Width) / 2, (MapH - size.Height) / 2);
            delete big;
        }
        long long t4 = System::Diagnostics::Stopwatch::GetTimestamp();

        double floorMs = (t1 - t0) * 1000.0 /
            System::Diagnostics::Stopwatch::Frequency;

        double enemyMs = (t2 - t1) * 1000.0 /
            System::Diagnostics::Stopwatch::Frequency;

        double playerMs = (t3 - t2) * 1000.0 /
            System::Diagnostics::Stopwatch::Frequency;

        double otherMs = (t4 - t3) * 1000.0 /
            System::Diagnostics::Stopwatch::Frequency;

        System::Diagnostics::Debug::WriteLine(
            String::Format(
                "Floor: {0:F2} ms | Enemy: {1:F2} ms | Player: {2:F2} ms | Other: {3:F2} ms",
                floorMs, enemyMs, playerMs, otherMs
            )
        );
    }
}
