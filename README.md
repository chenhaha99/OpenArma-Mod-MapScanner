<div align="center">

# OpenArma Mod MapScanner

**Arma Reforger 游戏内地图扫描工具**

[OpenArma 主仓库](https://github.com/chenhaha99/OpenArma) | [Main Mod](https://github.com/chenhaha99/OpenArma-Mod-Main) | [MapExporter](https://github.com/chenhaha99/OpenArma-Mod-MapExporter)

</div>

---

## 简介

OpenArma Mod MapScanner 是一个在 Arma Reforger **游戏内运行** 的地图数据扫描工具。通过游戏内聊天命令 `/oamapscan` 触发，自动扫描当前地图的地标和道路数据，导出为 JSON 文件供 OpenArma 后端导入。

与 [MapExporter](https://github.com/chenhaha99/OpenArma-Mod-MapExporter)（在 Workbench 编辑器中运行）互补：MapExporter 导出实体/地形/水体等全量数据，MapScanner 专注于游戏运行时可获取的 **地标** 和 **道路** 数据。

## 扫描内容

| 数据类型 | 说明 |
|:---|:---|
| 地标 (Landmarks) | 城镇、村庄、军事基地、机场等 POI，含名称/位置/类型 |
| 道路 (Roads) | 道路路径点序列、类型、宽度 |

## 使用方法

1. 在 Arma Reforger 中加载本模组
2. 进入任意场景
3. 打开聊天框，输入 `/oamapscan [地图名称]`
4. 扫描自动开始，进度信息显示在聊天框中
5. 完成后输出文件位于 `$profile:OA_MapScanner/`

## 模块说明

```
OA_MapScanner/
├── Scripts/Game/OAMapScanner/
│   ├── OAMapScanner_Main.c              入口：注册 /oamapscan 命令，编排扫描流程
│   ├── OAMapScanner_Landmarks.c         地标扫描：枚举 MapDescriptor 数据
│   ├── OAMapScanner_Roads.c             道路扫描：枚举道路路径点
│   ├── OAMapScanner_FileExport.c        文件导出：JSON 格式化 & 写入
│   └── OAMapScanner_GameModeComponent.c GameMode 组件注入
├── addon.gproj                          Enfusion 项目文件
└── resourceDatabase.rdb
```

## 与 MapExporter 的区别

| | MapScanner | MapExporter |
|:---|:---|:---|
| 运行环境 | 游戏内 | Workbench 编辑器 |
| 触发方式 | `/oamapscan` 聊天命令 | 编辑器工具按钮 |
| 数据范围 | 地标 + 道路 | 实体 + 地形 + 水体 + 道路 + 地标 |
| 适用场景 | 快速获取 POI 数据 | 完整地图数据导出 |

## 许可证

[MIT](LICENSE)

## 关联项目

- **[OpenArma](https://github.com/chenhaha99/OpenArma)** — 后端 + 前端（Multi-Agent 平台）
- **[OpenArma-Mod-Main](https://github.com/chenhaha99/OpenArma-Mod-Main)** — 核心 AI 指挥官模组
- **[OpenArma-Mod-MapExporter](https://github.com/chenhaha99/OpenArma-Mod-MapExporter)** — Workbench 地图数据导出工具
