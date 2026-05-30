# 微型地牢爬行者 (Mini Dungeon Crawler)

基于 C++17 与 [FTXUI](https://github.com/ArthurSonzogni/FTXUI) 构建的终端地牢探险游戏。

## 特性

- 回合制战斗系统
- 三层随机生成的地下城
- 角色升级与背包系统
- 本地存档 / 读档功能
- 色彩丰富的终端 UI

## 构建要求

- CMake 3.14 或更高版本
- 支持 C++17 的编译器（MSVC / GCC / Clang）
- 网络连接（首次构建时会自动下载 FTXUI）

## 构建步骤

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

Windows 下若使用 Visual Studio：
```bash
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release
```

## 操作说明

| 按键 | 说明 |
|------|------|
| W / ↑ | 向上移动 |
| S / ↓ | 向下移动 |
| A / ← | 向左移动 |
| D / → | 向右移动 |
| Enter | 互动（进入下一层） |
| I | 查看背包 |
| Q | 保存并返回主菜单 |

战斗中通过上下方向键选择行动，按 Enter 确认。

## 符号说明

| 符号 | 含义 |
|------|------|
| `@` | 玩家 |
| `#` | 墙壁 |
| `X` | 出口 |
| `s` | 史莱姆 |
| `k` | 骷髅兵 |
| `B` | 魔王（Boss） |
| `+` | 治疗药水 |
| `?` | 宝箱 |

## 项目结构

```
src/
├── main.cpp      # 程序入口
├── entity.h/cpp  # 实体类（玩家、敌人）
├── dungeon.h/cpp # 地图生成与管理
├── game.h/cpp    # 游戏主逻辑与状态机
└── ui.h/cpp      # FTXUI 界面层
```

## 存档

游戏会在运行目录生成 `save.txt` 文件。

## 许可证

本项目为课程大作业，代码独立实现，仅供学习参考。
