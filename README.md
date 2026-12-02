# 小狼毫渐变主题定制版（Weasel Gradient）

[![Download](https://img.shields.io/github/v/release/Link1126/weasel-gradient?include_prereleases&label=Download)](https://github.com/Link1126/weasel-gradient/releases)
[![Build status](https://github.com/Link1126/weasel-gradient/actions/workflows/ci.yml/badge.svg)](https://github.com/Link1126/weasel-gradient/actions/workflows/ci.yml)

基于官方 [Rime / Weasel](https://github.com/rime/weasel) 构建的 Windows 线性渐变主题定制版，完整适配 **Windows 10 / Windows 11**（x64 / x86 / ARM64）。

### ✨ 更新内容

- **Direct2D 线性渐变渲染**：支持候选窗主背景（`back_color` → `back_color_end`）与高亮候选条（`hilited_candidate_back_color` → `hilited_candidate_back_color_end`）线性渐变，支持 4 种方向（`top_to_bottom`、`bottom_to_top`、`left_to_right`、`right_to_left`）。
- **内置 6 套精选渐变皮肤**：默认仅保留渐变主题（浅色默认 `gradient_daylight`、深色默认 `gradient_night`），老用户自定义纯色主题仍完全兼容。
- **图形化外观设置同步**：在「输入法设定 → 外观设定」中可直接查看、修改并实时预览 `back_color_end` 与 `hilited_candidate_back_color_end`。
- **防官方更新覆盖**：已禁用上游 WinSparkle 自动更新检查，避免更新后丢失渐变主题功能。

### 🎨 内置渐变主题预览

| 晨曦微蓝（浅色默认）<br>`gradient_daylight` | 暮夜极光（深色默认）<br>`gradient_night` | 极光青紫<br>`gradient_aurora` |
| :---: | :---: | :---: |
| ![晨曦微蓝](docs/previews/gradient_daylight.svg) | ![暮夜极光](docs/previews/gradient_night.svg) | ![极光青紫](docs/previews/gradient_aurora.svg) |

| 樱粉晚霞<br>`gradient_sakura` | 薄荷清风<br>`gradient_mint` | 黑曜鎏金<br>`gradient_obsidian` |
| :---: | :---: | :---: |
| ![樱粉晚霞](docs/previews/gradient_sakura.svg) | ![薄荷清风](docs/previews/gradient_mint.svg) | ![黑曜鎏金](docs/previews/gradient_obsidian.svg) |

### 📥 下载与安装

前往 **[Releases 页面](https://github.com/Link1126/weasel-gradient/releases)** 下载最新版 `weasel-*-installer.exe` 直接双击安装即可：
- **新用户**：安装包自带朙月拼音等默认基础方案与词库，安装完成即可直接打字。
- **已有小狼毫用户**：覆盖安装会自动保留 `%AppData%\Rime` 中的个人词库与配置。

### 🛠 自定义渐变配色写法

在 `weasel.custom.yaml` 中为任意配色新增以下字段即可（颜色默认为 `0xAABBGGRR` ABGR 格式，不填 `*_color_end` 则保持纯色）：

```yaml
patch:
  style/color_scheme: my_gradient
  preset_color_schemes/my_gradient:
    name: 我的渐变
    back_color: 0xf42e221e
    back_color_end: 0xf448342d
    gradient_angle: top_to_bottom   # 可选: top_to_bottom | bottom_to_top | left_to_right | right_to_left
    hilited_candidate_back_color: 0xffd9904a
    hilited_candidate_back_color_end: 0xfff65c8b
```

更多细节与颜色键说明见 **[docs/gradient-style.md](docs/gradient-style.md)**。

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
