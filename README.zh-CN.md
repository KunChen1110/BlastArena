<div align="center">

# BlastArena

### 使用 C++ 与 SDL2 构建的 Bomberman 风格街机游戏

[English](README.md) | [简体中文](README.zh-CN.md)

<p>
  <img src="https://img.shields.io/badge/C++-11-00599C?style=flat-square&logo=cplusplus&logoColor=white" alt="C++ 11">
  <img src="https://img.shields.io/badge/SDL2-Game_Framework-173F5F?style=flat-square" alt="SDL2">
  <img src="https://img.shields.io/badge/CMake-Build-064F8C?style=flat-square&logo=cmake&logoColor=white" alt="CMake">
  <img src="https://img.shields.io/badge/Visual_Studio-Win32-5C2D91?style=flat-square&logo=visualstudio&logoColor=white" alt="Visual Studio Win32">
</p>

<br>

<img src="image/gameOverView.png" alt="BlastArena 总览界面" width="760">

<p><em>BlastArena 街机游戏主界面。</em></p>

</div>

---

## 项目概览

**BlastArena** 是一款基于 SDL2 实现的 Bomberman 风格桌面街机游戏。玩家需要在网格地图中移动、放置炸弹、破坏障碍、收集道具，并在生命耗尽前击败所有敌人。

项目包含完整的游戏循环、菜单流程、模式选择、暂停界面、存档与读档、高分榜、动画精灵、自定义 tile 渲染、炸弹爆炸传播，以及多种敌人行为。

---

## 功能特性

| 功能 | 说明 |
| --- | --- |
| **网格地图** | 包含墙体、石块、木栅栏、机关、门、道具格和可通行路径 |
| **炸弹系统** | 支持放置炸弹、倒计时引爆、四向爆炸传播、障碍交互和敌人伤害 |
| **敌人 AI** | 包含随机移动、追踪玩家、预测路径等不同敌人行为 |
| **游戏模式** | 支持 Easy、Hard、Extreme Fog 三种模式 |
| **迷雾模式** | 限制玩家视野，让移动、判断敌人位置和规避爆炸更有挑战 |
| **道具系统** | 提供额外炸弹数量、移动速度提升和爆炸范围增强 |
| **存档 / 继续游戏** | 可保存当前对局，并从主菜单继续 |
| **高分榜** | 胜利后输入名称，并持久化保存高分记录 |
| **自定义美术资源** | 包含菜单、HUD、角色、敌人、tile、爆炸、胜利、失败和暂停界面素材 |

---

## 游戏预览

### 模式选择

开始游戏前可以选择 Easy、Hard 或 Extreme Fog 模式。

<div align="center">
  <img src="image/modeSelection.png" alt="模式选择界面" width="820">
  <br>
  <em>图 1 - 模式选择界面</em>
</div>

### 游戏画面

主游戏界面整合了 tile 地图、玩家与敌人精灵、炸弹放置、HUD 状态和道具收集。

<div align="center">
  <img src="image/gamePlay.png" alt="主游戏界面" width="820">
  <br>
  <em>图 2 - 标准游戏画面</em>
</div>

### Extreme Fog 模式

Extreme Fog 会限制可见范围，玩家需要在信息不足的情况下判断路径、敌人移动和爆炸危险。

<div align="center">
  <img src="image/fogMode.png" alt="Extreme Fog 游戏画面" width="820">
  <br>
  <em>图 3 - Extreme Fog 模式</em>
</div>

---

## 操作方式

| 操作 | 输入 |
| --- | --- |
| 移动玩家 | 方向键 |
| 放置炸弹 | `Space` |
| 暂停游戏 | `Esc` |
| 保存当前对局 | 游戏中按 `S` |
| 从菜单开始 | `Enter` |
| 读取存档 | 菜单中按 `L` |
| 打开帮助界面 | 菜单中按 `H` |
| 选择模式 | `1`、`2`、`3` 或鼠标点击 |
| 返回菜单 | `Esc` 或界面按钮 |

---

## 实现结构

游戏基于一个轻量 SDL framework 和状态驱动的游戏层实现。`Scykc5Engine` 负责当前状态、输入、渲染、对象初始化和状态切换；核心玩法主要集中在 `PlayingState`，敌人、炸弹、道具、地图和存档逻辑则拆分到独立类中。

```mermaid
flowchart LR
    Menu["MenuState"] --> Mode["ModeSelectionState"]
    Mode --> Play["PlayingState"]
    Play --> Pause["PausedState"]
    Pause --> Play
    Play --> Win["WinState"]
    Play --> Lose["LoseState"]
    Win --> Scores["HighScoreState"]
    Lose --> Menu
    Scores --> Menu
```

| 组件 | 职责 |
| --- | --- |
| `Scykc5Engine` | 游戏主引擎、状态切换、分数管理和高层事件转发 |
| `PlayingState` | 当前关卡、对象初始化、炸弹、敌人、迷雾、存档、碰撞和胜负判断 |
| `Scykc5TileManager` | tile 数值、地图渲染、阻挡逻辑和道具格处理 |
| `Player` | 玩家移动、动画、碰撞、生命值、炸弹容量和道具效果 |
| `Enemy` classes | 共享敌人行为，以及随机、追踪、预测等敌人变体 |
| `SaveManager` | 存档文件、关卡快照、游戏快照和高分榜持久化 |

---

## 构建要求

需要安装：

- CMake 3.10 或更高版本
- 支持 C++11 的 C++ 编译器
- SDL2
- SDL2_image
- SDL2_ttf

macOS 使用 Homebrew：

```sh
brew install cmake sdl2 sdl2_image sdl2_ttf
```

Ubuntu/Debian：

```sh
sudo apt install cmake g++ libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev
```

---

## 构建与运行

```sh
cmake -S . -B build
cmake --build build
./build/BlastArena
```

CMake 构建时会将 `CourseworkBase/resources` 复制到构建目录，确保可执行文件能够加载字体、精灵、tile 和界面图片。

---

## Windows

仓库保留了 Visual Studio solution，并包含 Win32 SDL 依赖文件。

1. 打开 `CourseworkBase.sln`。
2. 构建 `BlastArena` 项目。
3. 在 Visual Studio 或输出目录中运行生成的可执行文件。

Visual Studio 工程使用：

- `SDL/include`
- `SDL/libx86`
- `SDL/SDL2_dlls_x86`

---

## 项目结构

```text
CourseworkBase/
  include/framework/   SDL framework 支持代码
  include/game/core/   游戏模式、状态接口、引擎、存档和通用逻辑
  include/game/entities/
                       玩家、敌人、炸弹、爆炸和道具
  include/game/rendering/
                       精灵、图片和像素映射辅助
  include/game/states/ 菜单、游戏、暂停、胜利、失败、帮助和高分状态
  include/game/tiles/  tile 地图渲染和碰撞数值
  src/framework/       SDL framework 实现
  src/game/            BlastArena 游戏实现，按 include/game 的结构分组
  resources/           精灵、tile、界面图片、字体和运行时存档目录

image/                 README 截图
cmake/                 CMake 的 SDL 查找模块
SDL/                   Win32 SDL 头文件、库和 DLL
```
