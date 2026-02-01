This is a 3D Maze exploration and survival prototype developed in one day using a hybrid C++/Blueprint architecture.

🎮 Game Premise
The player is trapped in a mysterious desert maze. To escape, you must navigate through complex corridors, manage your limited resources, and reach the designated extraction point before time runs out.

🕹️ Core Gameplay
Objective: Find the Yellow Tower (Exit) and enter the trigger zone to win.

Time Pressure: You have exactly 120 seconds to solve the maze. Failure to reach the tower in time results in a "Mission Failed" state.

Resource Management: Ammo is scarce. You must look for Floating Ammo Crates scattered throughout the maze to replenish your supplies.

Controls: Standard First-Person / Top-Down navigation (WASD) with Mouse steering for precise movement.

🚀 Technical Implementation (C++)
AmmoPickup System:

Developed a custom AAmmoPickup actor class with USphereComponent for proximity interaction.

Implemented FMath::Clamp logic to prevent ammo overflow beyond MaxAmmo capacity.

X-Ray UI: Custom World-Space Widget materials with Disabled Depth Testing, allowing players to see ammo pickup labels through maze walls.

GameMode & Timer:

Centralized game logic in AInkSightGameMode using FTimerHandle for a high-performance countdown system.

Automatic game state switching (Pause/Input Mode) upon victory or timeout.

Extraction Logic:

AExitZone class utilizes UBoxComponent to detect the player.

Uses a C++ Interface (UIInterface) to communicate mission results ("SUCCESS" or "FAILED") to the UMG Menu.

🎨 Level Design & UI
Visual Cues: Integrated 3D Text Renders within the environment to guide the player: "THE YELLOW TOWER IS THE EXIT."

Environmental Guidance: Strategically placed landmarks and "Don't Go" warnings to influence player pathfinding.

Dynamic HUD: Real-time ammo count and countdown timer bound directly to C++ variables for zero-latency updates.


本项目是一个在一天内开发的 3D 迷宫探索与生存原型，采用了 C++ 与蓝图（Blueprint）混合的架构体系。

🎮 游戏背景
玩家被困在一个神秘的沙漠迷宫中。为了逃出生天，你必须在复杂的走廊中穿行，管理有限的资源，并在时间耗尽前到达指定的撤离点。

🕹️ 核心玩法
目标：寻找**黄色高塔（出口）**并进入触发区域以获得胜利。

时间压力：你只有 120 秒 的时间来解开迷宫。若未能准时到达高塔，将导致“任务失败”状态。

资源管理：子弹资源稀缺。你必须寻找散落在迷宫各处的漂浮弹药箱来补充补给。

控制方式：标准的键盘（WASD）移动与鼠标转向，支持第一人称或顶视角导航，实现精准操作。

🚀 技术实现 (C++)
弹药拾取系统 (AmmoPickup System)：

开发了自定义的 AAmmoPickup Actor 类，利用 USphereComponent 实现近距离交互逻辑。

应用 FMath::Clamp 逻辑，确保弹药增加时不会超过设定的 MaxAmmo（最大弹药量）上限。

透视 UI (X-Ray UI)：自定义世界空间组件（World-Space Widget）材质，并禁用深度测试（Disabled Depth Testing），使玩家能够穿过迷宫墙壁看到弹药拾取标签。

游戏模式与计时器 (GameMode & Timer)：

在 AInkSightGameMode 中集中处理游戏逻辑，利用 FTimerHandle 实现高性能的倒计时系统。

在胜利或超时后，自动切换游戏状态（暂停/输入模式切换）。

撤离逻辑 (Extraction Logic)：

AExitZone 类利用 UBoxComponent 检测玩家进入。

使用 C++ 接口 (UIInterface) 向 UMG 菜单传递任务结果（“成功”或“失败”）。

🎨 关卡设计与 UI
视觉引导：在场景中集成 3D 文本渲染器，引导玩家：“黄色高塔即是出口”。

环境诱导：策略性地布置地标建筑与“禁止通行”警告，以影响玩家的寻路决策。

动态 HUD：实时弹药计数与倒计时显示，直接绑定至 C++ 变量，确保零延迟的数据更新。
