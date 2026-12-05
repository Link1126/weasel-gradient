# 小狼毫渐变主题定制版（Weasel Gradient）

[![Download](https://img.shields.io/github/v/release/Link1126/weasel-gradient?include_prereleases&label=Download)](https://github.com/Link1126/weasel-gradient/releases)
[![Build status](https://github.com/Link1126/weasel-gradient/actions/workflows/ci.yml/badge.svg)](https://github.com/Link1126/weasel-gradient/actions/workflows/ci.yml)

**简体中文** | [English](README.en.md)

基于官方 [Rime / Weasel](https://github.com/rime/weasel) 构建的 Windows 线性渐变与质感纹理主题定制版，完整适配 **Windows 10 / Windows 11**（x64 / x86 / ARM64）。

### ✨ 核心特性

- **多色标 Direct2D 线性渐变**：支持 `back_colors` / `hilited_candidate_back_colors`（2~8 色多段渐变）及经典双色 `*_color_end` 渐变，支持 4 种方向（`top_to_bottom`、`bottom_to_top`、`left_to_right`、`right_to_left`），Win10 / Win11 渲染完全一致。
- **高 DPI 表面纹理 & 自定义 PNG 贴图**：内置 8 种程序化高清纹理（`grain` 细腻胶片颗粒、`halftone` 45° 网点半调、`scanlines` CRT 三原色荧光点阵、`dots` 错位柔和微点、`dither` 正交柔方点网格、`hatching` 细斜纹拉丝、`fluted` 长虹玻璃、`waves` 丝绸波纹），默认采用「**纯净柔和主背景 + 仅选中行质感纹理**」（`texture_target: hilited`），兼顾候选词可读性与高级材质细节；支持 `texture_target: background / both` 与 `back_texture: image` 加载透明 PNG（平铺 `tile` / 铺满 `cover`）。
- **内置 15 套渐变皮肤**：9 套多色标精选纹理主题（含暗黑旗舰「曜石银砂」`obsidian_silver`）+ 6 套经典纯净双色渐变皮肤，老用户原有纯色配置完全兼容。
- **图形化外观设置同步**：可在「输入法设定 → 外观设定」中直接选择或微调主题。
- **防官方自动覆盖**：已禁用上游 WinSparkle 更新检查，避免被官方版本覆盖丢失渐变能力。

### 🎨 主界面皮肤展示

#### 1. 精选质感纹理主题（9 套 · 纯净底色 + 选中行微纹理，统一 `12%` / `6px`）

> 本地也可直接打开 [docs/theme-preview.html](docs/theme-preview.html) 在浏览器中实时预览、调节透明度/密度与渐变方向并一键复制 YAML。

| 曜石银砂（暗黑银砂）<br>`obsidian_silver` | 靛蓝暮刻（斜纹拉丝）<br>`indigo_hour` | 深海微粒（胶片颗粒）<br>`kelp_fluted` |
| :---: | :---: | :---: |
| ![曜石银砂](docs/previews/obsidian_silver.svg) | ![靛蓝暮刻](docs/previews/indigo_hour.svg) | ![深海微粒](docs/previews/kelp_fluted.svg) |

| 月霭银绸（胶片颗粒）<br>`moon_haze` | 退潮浅浪（正交柔方点）<br>`low_tide` | 港湾微光（错位微点）<br>`harbor_dawn` |
| :---: | :---: | :---: |
| ![月霭银绸](docs/previews/moon_haze.svg) | ![退潮浅浪](docs/previews/low_tide.svg) | ![港湾微光](docs/previews/harbor_dawn.svg) |

| 朱红鸟居（CRT 三原色）<br>`shrine_gate` | 秋日山脊（45° 网点半调）<br>`autumn_ridge` | 富士晨雾（正交柔方点）<br>`fuji_morning` |
| :---: | :---: | :---: |
| ![朱红鸟居](docs/previews/shrine_gate.svg) | ![秋日山脊](docs/previews/autumn_ridge.svg) | ![富士晨雾](docs/previews/fuji_morning.svg) |

#### 2. 经典双色渐变主题（6 套 · 纯净无纹理）

| 晨曦微蓝（浅色默认）<br>`gradient_daylight` | 暮夜极光（深色默认）<br>`gradient_night` | 极光青紫<br>`gradient_aurora` |
| :---: | :---: | :---: |
| ![晨曦微蓝](docs/previews/gradient_daylight.svg) | ![暮夜极光](docs/previews/gradient_night.svg) | ![极光青紫](docs/previews/gradient_aurora.svg) |

| 樱粉晚霞<br>`gradient_sakura` | 薄荷清风<br>`gradient_mint` | 黑曜鎏金<br>`gradient_obsidian` |
| :---: | :---: | :---: |
| ![樱粉晚霞](docs/previews/gradient_sakura.svg) | ![薄荷清风](docs/previews/gradient_mint.svg) | ![黑曜鎏金](docs/previews/gradient_obsidian.svg) |

### 📥 下载、安装与切换皮肤

1. 前往 **[Releases 页面](https://github.com/Link1126/weasel-gradient/releases)** 下载最新版 `weasel-*-installer.exe` 直接安装：
   - **新用户**：自带基础输入方案与词库，安装完成即可使用。
   - **覆盖升级**：自动保留 `%AppData%\Rime` 中的个人词库与配置；升级后建议重启已打开的软件（浏览器/Office 等）以便刷新内存中的 64/32 位 TSF `weasel.dll`。
2. **切换内置皮肤**（二选一）：
   - **图形界面**：右键托盘小狼毫图标 →「输入法设定」→「外观设定」直接点选（例如 **曜石银砂**、**靛蓝暮刻** 等）。
   - **配置文件**：编辑 `%AppData%\Rime\weasel.custom.yaml`，修改后右键托盘「**重新部署**」：

```yaml
patch:
  style/color_scheme: obsidian_silver
  style/color_scheme_dark: ""   # 若系统开启了 Windows 深色模式，建议清空此项，避免强制锁定为默认深色方案
```

### 🛠 自定义渐变与纹理写法

在 `%AppData%\Rime\weasel.custom.yaml` 中编写自定义配色（支持网页常见的 `color_format: argb` 或小狼毫默认 `abgr`），保存后右键托盘「**重新部署**」即可生效：

```yaml
patch:
  style/color_scheme: my_obsidian_silver
  style/color_scheme_dark: ""

  preset_color_schemes/my_obsidian_silver:
    name: "我的曜石银砂"                       # 在「外观设定」中显示的名称
    color_format: argb                        # 颜色格式: abgr(默认) | argb | rgba
    gradient_angle: left_to_right             # 渐变方向（4 种取值见下方参数表）

    # 1) 候选窗主背景（支持 2~8 色 back_colors，也可用双色 back_color + back_color_end）
    back_colors: [0xF70E1015, 0xF7151820, 0xF71E232E]
    border_color: 0xFF363D4D
    shadow_color: 0x48000000

    # 2) 高亮候选条多色标渐变（不写 *_end / *_colors 则为纯色）
    hilited_candidate_back_colors: [0xFFC2CAD6, 0xFFE1E6EE, 0xFFF4F6FA, 0xFFCCD3DF]

    # 3) 表面纹理（默认仅叠加在选中行高亮条上，保持主背景干净易读）
    texture_target: hilited                   # hilited(仅选中行,默认) | background(全背景) | both
    back_texture: grain                       # none|grain|halftone|scanlines|dots|dither|hatching|fluted|waves|image
    back_texture_opacity: 12                  # 纹理不透明度 0~100（默认 12）
    back_texture_scale: 6                     # 纹理周期密度 4~64 px（默认 12；精细推荐 6）
    # back_texture_color: 0x00FFFFFF          # 可选：手动指定纹理着色（0 表示按底色明暗自动反差）
    # back_texture_image: textures/my.png     # 当 back_texture: image 时指定自定义透明 PNG
    # back_texture_mode: tile                 # tile(无缝平铺,默认) | cover(等比铺满)

    # 4) 文字与编码颜色
    text_color: 0xFFF2F5FA                    # 编码区文字颜色
    hilited_text_color: 0xFFDCE3EE            # 高亮编码文字颜色
    hilited_back_color: 0x00000000            # 编码底色（全透明以透出主背景）
    candidate_text_color: 0xFFF2F5FA          # 普通候选词文字颜色
    label_color: 0xFF8892A4                   # 候选序号颜色
    comment_text_color: 0xFF8892A4            # 候选注释/提示颜色
    hilited_candidate_text_color: 0xFF10131A  # 选中候选词文字颜色
    hilited_label_color: 0xFF475060           # 选中候选序号颜色
    hilited_comment_text_color: 0xFF475060    # 选中候选注释颜色
    hilited_mark_color: 0xFF10131A            # 选中标记颜色
```

#### 参数说明表

| 参数名 | 作用说明 | 可选值 / 备注 |
| --- | --- | --- |
| `back_colors` | 候选窗主背景**多色标列表** | 2~8 个颜色值 `[c1, c2, ...]`；存在时优先于双色 |
| `back_color` / `back_color_end` | 候选窗主背景**双色起止色** | 省略 `*_end` 或两色相同时退回纯色 |
| `hilited_candidate_back_colors` | 高亮候选条**多色标列表** | 2~8 个颜色值；也可继续使用 `hilited_candidate_back_color` / `*_end` |
| `gradient_angle` | 统一控制上述两处渐变的**方向** | `top_to_bottom`（默认）、`bottom_to_top`、`left_to_right`、`right_to_left` |
| `texture_target` | 表面纹理的**作用范围** | `hilited`（仅选中行，默认）、`background`（全背景）、`both` |
| `back_texture` | 叠加的**表面纹理类型** | `none`（无）、`grain`（细腻胶片颗粒）、`halftone`（45° 网点半调）、`scanlines`（CRT 三原色荧光点阵）、`dots`（错位柔和微点）、`dither`（正交柔方点网格）、`hatching`（细斜纹拉丝）、`fluted`（长虹玻璃）、`waves`（丝绸波纹）、`image`（自定义透明 PNG） |
| `back_texture_opacity` | 纹理叠加**不透明度** | `0`~`100`（默认 `12`） |
| `back_texture_scale` | 纹理**周期密度 / 缩放** | `4`~`64` px（默认 `12`，推荐 `6`） |
| `back_texture_color` | 手动指定纹理**着色** | 默认 `0`（自动按底层亮度选高反差浅色/深色；`halftone`/`scanlines`/`grain` 使用固定光学色彩） |
| `back_texture_image` | 自定义透明 PNG **贴图路径** | 相对路径依次在 `%AppData%\Rime` 与安装目录 `data\` 查找；设置非空路径且未写 `back_texture` 时自动启用 `image` |
| `back_texture_mode` | 自定义 PNG 的**适配方式** | `tile`（无缝平铺，推荐 2x 高清小图，默认）、`cover`（等比居中铺满） |
| `color_format` | 指定当前方案的**颜色字节序** | `abgr`（小狼毫默认，蓝绿红）、`argb`（网页常见红绿蓝）、`rgba` |

> 完整配置手册、8 种纹理效果对照、内置 15 套皮肤速查、深色模式避坑与实现细节见 **[docs/gradient-style.md](docs/gradient-style.md)**。

---

【小狼毫】輸入法
================

基於 中州韻輸入法引擎／Rime Input Method Engine 等開源技術

式恕堂 版權所無

[![Download](https://img.shields.io/github/v/release/rime/weasel)](https://github.com/rime/weasel/releases/latest)
[![Build status](https://github.com/rime/weasel/actions/workflows/commit-ci.yml/badge.svg)](https://github.com/rime/weasel/actions/workflows/commit-ci.yml)
[![GitHub Tag](https://img.shields.io/github/tag/rime/weasel.svg)](https://github.com/rime/weasel)

授權條款：GPLv3

項目主頁：https://rime.im

您可能還需要 RIME 用於其他操作系統的發行版：

  * ibus-rime、fcitx5-rime 或 fcitx-rime 用於 Linux
  * 【鼠鬚管】用於 macOS （64位）

安裝輸入法
----------

本品適用於 Windows 8.1 ~ Windows 11

初次安裝時，安裝程序將顯示「安裝選項」對話框。

若要將【小狼毫】註冊到繁體中文（臺灣）鍵盤佈局，請在「輸入語言」欄選擇「中文（臺灣）」，再點擊「安裝」按鈕。

安裝完成後，仍可由開始菜單打開「安裝選項」更改輸入語言。

使用輸入法
----------

選取輸入法指示器菜單裏的【中】字樣圖標，開始用小狼毫寫字。

可通過快捷鍵 <kbd>Ctrl+`</kbd> 或 <kbd>F4</kbd> 呼出方案選單、切換輸入方式。

定製輸入法
----------

通過 開始菜單 » 小狼毫輸入法 訪問設定工具及常用位置。

用戶詞庫、配置文件位於 `%AppData%\Rime`，可通過菜單中的「用戶文件夾」打開。高水平玩家調教 Rime 輸入法常會用到。

修改詞庫、配置文件後，須「重新部署」方可生效。

定製 Rime 的方法，請參考 Wiki [《定製指南》](https://github.com/rime/home/wiki/CustomizationGuide)。如需定製 Weasel 獨有的樣式和行為，請參考本倉庫 [Wiki 頁面](https://github.com/rime/weasel/wiki)。

致謝
----

### 輸入方案設計：

  * 【朙月拼音】系列及【八股文】詞典
    - 部分數據來源於 CC-CEDICT、Android 拼音、新酷音、opencc 等開源項目
    - 維護者：佛振、瑾昀
  * 【注音／地球拼音】
    - 維護者：佛振、瑾昀
  * 【倉頡五代】
    - 發明人：朱邦復先生
    - 碼表源自 www.chinesecj.com
    - 構詞碼表作者：惜緣

  【五笔】【粵拼】【上海／蘇州吳語】【中古漢語拼音】【國際音標】等衆多方案
  不再以安裝包預裝形式提供。可由 <https://github.com/rime/plum> 下載安裝。

### 程序設計：

  * [佛振](https://github.com/lotem)
  * [鄒旭](https://github.com/zouxu09)
  * [Xiangyan Sun](https://github.com/wishstudio)
  * [Prcuvu](https://github.com/Prcuvu)
  * [nameoverflow](https://github.com/nameoverflow)
  * [fxliang](https://github.com/fxliang)
  * [Azuk 443](https://github.com/determ1ne)

  查看更多 [代碼貢獻者](https://github.com/rime/weasel/graphs/contributors)

### 美術：

  * 圖標設計／[Patricivs](https://github.com/Patricivs)
  * 配色方案／Aben、P1461、Patricivs、skoj、佛振、五磅兔

### 本品引用了以下開源軟件：

  * [Boost C++ Libraries](http://www.boost.org/) (Boost Software License)
  * [curl](https://curl.haxx.se/) (MIT/X derivate license)
  * [google-glog](https://github.com/google/glog) (BSD 3-Clause License)
  * [Google Test](https://github.com/google/googletest) (BSD 3-Clause License)
  * [LevelDB](https://github.com/google/leveldb) (BSD 3-Clause License)
  * [librime](https://github.com/rime/librime) (BSD 3-Clause License)
  * [marisa-trie](https://github.com/s-yata/marisa-trie) (BSD 2-Clause License, LGPL 2.1)
  * [OpenCC / 開放中文轉換](https://github.com/BYVoid/OpenCC) (Apache License 2.0)
  * [plum](https://github.com/rime/plum) (GNU Lesser General Public License v3.0)
  * [WinSparkle](https://github.com/vslavik/winsparkle) (MIT License)
  * [yaml-cpp](https://github.com/jbeder/yaml-cpp) (MIT License)
  * [7-Zip](https://www.7-zip.org) (GNU LGPLv2.1+ with unRAR restriction)

問題與反饋
----------

發現程序有 bug，請到 GitHub 反饋
<https://github.com/rime/weasel/issues>

歡迎提交 pull request
<https://github.com/rime/weasel/pulls>

Rime 輸入法（不限於 Windows 平臺）功能、使用方法與配置相關的問題，請反饋到
<https://github.com/rime/home/issues>

聯繫方式
--------

技術交流，歡迎光臨 [Rime 代碼之家](https://github.com/rime/home)，或致信 Rime 開發者 <rimeime@gmail.com>

謝謝！
