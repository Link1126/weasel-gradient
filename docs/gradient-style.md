# 小狼毫渐变与纹理主题使用手册（Weasel Gradient Handbook）

基于官方 [Rime / Weasel](https://github.com/rime/weasel) 的纯 Direct2D 多色标线性渐变与高 DPI 表面纹理扩展，兼容 **Windows 10 / Windows 11**（x64 / x86 / ARM64），不依赖系统亚克力 / 云母模糊 API，保证所有系统版本下圆角、阴影与帧率完全稳定。

---

## 一、快速上手与重要约定

### 1.1 切换内置皮肤

- **图形界面**：右键托盘小狼毫图标 →「输入法设定」→「外观设定」，直接点选内置的 15 套渐变 / 纹理主题之一（或与现有双色/纯色主题混用）。
- **配置文件**：编辑用户目录（默认为 `%AppData%\Rime`，便携版见安装设置中的 UserDir）下的 `weasel.custom.yaml`，保存后右键托盘「**重新部署**」。

> **Windows 10 / 11 深色模式避坑提示**：系统开启深色主题后，Weasel 默认会读取 `style/color_scheme_dark`（原生配置为 `win11_dark`），导致你在「外观设定」或 `style/color_scheme` 里切换皮肤看起来“没有生效”。建议在 `weasel.custom.yaml` 中显式清空：
>
> ```yaml
> patch:
>   style/color_scheme: obsidian_silver
>   style/color_scheme_dark: ""
> ```

### 1.2 兼容与渲染边界

- **向后兼容**：不写 `*_color_end`、`back_colors` 与 `back_texture` 时，所有原生及第三方纯色皮肤渲染行为保持 100% 不变。
- **多色标优先于双色**：同时配置 `back_colors`（至少 2 个有效颜色）与 `back_color` / `back_color_end` 时，优先使用 `back_colors`，并自动将首尾色同步回 `back_color` / `back_color_end` 以兼容旧配置接口。
- **IPC 安全上限**：受限于 `WEASEL_IPC_BUFFER_SIZE`（4 KB），多色标列表最多读取 **8 个色标**，自定义 PNG 路径长度限制 **260 字符**，图片尺寸限制 **2048×2048 px**。
- **阴影与局部保留纯色**：阴影模糊通道始终走纯色；鼠标 `hover` 半透明高亮、编码区背景（`hilited_back_color`）保持单色或纯渐变逻辑，不额外叠纹理以防阅读干扰。

---

## 二、YAML 配色与纹理详细说明

### 2.1 颜色格式（`color_format`）

支持三种字节序，未指定时默认使用小狼毫传统 `abgr`：

| 取值 | 格式顺序 | 示例（纯红不透明） | 说明 |
| --- | --- | --- | --- |
| `abgr`（默认） | `0xAABBGGRR` | `0xFF0000FF` | 小狼毫传统配置文件格式 |
| `argb` | `0xAARRGGBB` | `0xFFFF0000` | 与网页 CSS `#RRGGBB` 一致（最直观，推荐） |
| `rgba` | `0xRRGGBBAA` | `0xFF0000FF` | 末尾两位为透明度 |

### 2.2 线性渐变配置

- **候选窗主背景**：`back_colors: [c1, c2, ..., c8]`（2~8 色）或双色 `back_color` + `back_color_end`。
- **高亮候选条**：`hilited_candidate_back_colors: [c1, c2, ..., c8]`（2~8 色）或双色 `hilited_candidate_back_color` + `hilited_candidate_back_color_end`。
- **渐变方向（`gradient_angle`）**：统一控制上述两处，支持：
  - `top_to_bottom`（默认，上 → 下）
  - `bottom_to_top`（下 → 上）
  - `left_to_right`（左 → 右）
  - `right_to_left`（右 → 左）

### 2.3 表面纹理与作用范围（`texture_target` / `back_texture`）

为了兼顾候选文字清晰度与触感材质细节，本版默认启用 **「方案 A：干净渐变底色 + 仅选中行质感纹理」**：

| 键名 | 默认值 | 说明 |
| --- | --- | --- |
| `texture_target` | `hilited` | `hilited`（仅选中行高亮条，默认）、`background`（仅主背景）、`both`（两者同时叠加） |
| `back_texture` | `none` | 纹理类型，见下表 |
| `back_texture_opacity` | `12` | 叠加不透明度 `0`~`100`；推荐 `12`（细腻耐看不过于抢眼） |
| `back_texture_scale` | `6` | 周期密度 `4`~`64` px（源码默认缺省 `12`，内置 9 套主题统一设为 `6`）；自动按屏幕 DPI 缩放 |
| `back_texture_color` | `0` | `0` 表示按底层参考色明暗自动反差选色；也可手动指定固定颜色 |

> 提示：当 `texture_target` 包含 `hilited` 且当前方案未设置 `hilited_candidate_border_color`（透明）时，系统会自动为选中行高亮条绘制 `1px` `0x2EFFFFFF` 柔和内高光描边，提升立体质感。

#### 内置 8 种程序化高清纹理对照

| `back_texture` 值 | 视觉效果描述 | 适用场景建议 |
| --- | --- | --- |
| `grain` | 128×128 无缝随机微粒（柔和黑白高光/暗粒，阳极氧化/胶片质感） | 深海墨绿、炭黑曜石银、雾灰等高质感素雅皮肤 |
| `halftone` | 45° 网点半调印花（深色抗锯齿网点阵） | 暖橙、红枫、复古印刷感选中条 |
| `scanlines` | CRT RGB 三原色荧光点阵与错位暗扫描线 | 朱红、赛博黑红等暗调高对比主题 |
| `dots` | 错位柔和光晕微点阵 | 午夜蓝、港湾暮紫等冷暖过渡色 |
| `dither` | 正交圆角小方点像素网格 | 清新青碧、浅色富士蓝紫等透亮主题 |
| `hatching` | 45° 细斜纹拉丝织感 | 靛蓝暮紫、织物/金属拉丝风格 |
| `fluted` | 竖向长虹玻璃光学棱纹（左侧高光带 + 右侧折射暗槽） | 大面积或长条状玻璃感叠加（`texture_target: both` / `hilited`） |
| `waves` | 横向正弦丝绸波纹 | 水波、浅雾风格 |

### 2.4 使用自定义 PNG 纹理（`back_texture: image`）

任意支持透明通道的 PNG 均可直接作为纹理或背景图叠加：

```yaml
patch:
  preset_color_schemes/my_png_theme:
    name: "自定义 PNG 纹理"
    color_format: argb
    back_colors: [0xF5121622, 0xF51D2335]
    hilited_candidate_back_colors: [0xFF3A4B78, 0xFF6B7BA4]
    texture_target: hilited           # 或 background / both
    back_texture: image
    back_texture_image: textures/brushed.png
    back_texture_mode: tile           # tile(无缝平铺,默认) | cover(等比铺满)
    back_texture_opacity: 16
    back_texture_scale: 12            # 12 为 1:1 基准缩放（按 2x 高清素材缩放适配 4K DPI）
```

- **路径查找顺序**：若 `back_texture_image` 为相对路径，依次在 `用户文件夹\`（`WeaselUserDataPath`）和 `安装目录\data\`（`WeaselSharedDataPath`）中查找；也支持绝对路径。
- 当配置了非空 `back_texture_image` 且未显式写 `back_texture` 时，自动切换为 `back_texture: image`。

### 2.5 仅向现有皮肤追加局部渐变

不想重写整套配色时，可以直接在 `weasel.custom.yaml` 里只覆盖几个键（例如给旧皮肤加双色渐变）：

```yaml
patch:
  preset_color_schemes/luna_pinyin:
    back_color: 0xEE1E1E1E
    back_color_end: 0xEE333333
    gradient_angle: left_to_right
```

---

## 三、内置 15 套皮肤速查表

> 所有预设方案源码位于 [`output/data/weasel.yaml`](../output/data/weasel.yaml)，实时预览可打开 [`docs/theme-preview.html`](theme-preview.html)。

### 3.1 精选多色标纹理皮肤（9 套 · 统一 `hilited` / `12%` / `6px`）

| 方案 ID | 中文名称 | 基调 | 纹理 | 主背景色标 | 选中条风格 |
| --- | --- | --- | --- | --- | --- |
| `obsidian_silver` | 曜石银砂 | 深色 | `grain` | 深曜石炭黑 3 色 | 磨砂钛银 4 色（暗黑旗舰） |
| `indigo_hour` | 靛蓝暮刻 | 深色 | `hatching` | 暮夜深靛 4 色 | 紫罗兰 → 落日珊瑚 4 色 |
| `kelp_grain` | 深海微粒 | 深色 | `grain` | 深渊墨绿 4 色 | 孔雀翡翠 → 暖金 4 色 |
| `moon_haze` | 月霭雾砂 | 浅色 | `grain` | 珍珠暖雾 → 银蓝 4 色 | 枪灰阳极银灰 4 色 |
| `low_tide` | 退潮碧格 | 深色 | `dither` | 深海湛蓝 4 色 | 荧光青碧 → 海沫绿 4 色 |
| `harbor_dawn` | 港湾微光 | 深色 | `dots` | 午夜港湾蓝 4 色 | 蓝宝石 → 霞粉 4 色 |
| `shrine_gate` | 朱红鸟居 | 深色 | `scanlines` | 漆器玄黑 4 色 | 朱红鸟居 → 绯橙 4 色 |
| `autumn_ridge` | 秋日山脊 | 深色 | `halftone` | 深焙胡桃 4 色 | 京都红枫 → 暖琥珀 4 色 |
| `fuji_morning` | 富士晨雾 | 浅色 | `dither` | 樱桃朝雾 → 淡紫 4 色 | 富士蓝紫 4 色 |

### 3.2 经典纯净双色渐变皮肤（6 套 · 无纹理）

| 方案 ID | 中文名称 | 基调 | 渐变方向 | 色彩风格 |
| --- | --- | --- | --- | --- |
| `gradient_daylight` | 晨曦微蓝 | 浅色 | `top_to_bottom` | 浅冰蓝白底 + 天蓝靛青选中条 |
| `gradient_night` | 暮夜极光 | 深色 | `top_to_bottom` | 深靛夜空底 + 极光蓝紫选中条 |
| `gradient_aurora` | 极光青紫 | 深色 | `left_to_right` | 深青暗紫底 + 青蓝翡翠选中条 |
| `gradient_sakura` | 樱粉晚霞 | 浅色 | `left_to_right` | 淡樱粉白底 + 玫红晚霞选中条 |
| `gradient_mint` | 薄荷清风 | 浅色 | `top_to_bottom` | 浅薄荷白底 + 青碧翠绿选中条 |
| `gradient_obsidian` | 黑曜鎏金 | 深色 | `bottom_to_top` | 黑曜深灰底 + 琥珀鎏金选中条 |

---

## 四、常见问题排查（FAQ）

1. **在「外观设定」或 `weasel.custom.yaml` 选了主题，候选项还是旧颜色？**
   - 检查系统是否开启了 Windows 深色模式；确保 `weasel.custom.yaml` 中包含 `"style/color_scheme_dark": ""`，修改后重新部署。
2. **覆盖安装新版本后，个别已打开的软件（例如浏览器、WPS）里候选窗错位或无纹理？**
   - Weasel 通过 TSF 客户端 DLL（64 位 `System32\weasel.dll`、32 位 `SysWOW64\weasel.dll`）直接注入宿主进程渲染；已运行的程序在关闭重启前会继续保留旧版 DLL 映射。关闭并重开对应程序，或打开新记事本测试即可恢复正常。
3. **主背景设半透明渐变时四周有隐约暗边？**
   - 这是分层窗口 per-pixel alpha 的固有边缘现象，建议将背景颜色的 alpha 保持在 `0xE5`～`0xF7` 之间（如内置方案使用的 `0xF5` / `0xF7`）。

---

## 五、C++ 核心实现与构建架构

1. [`include/WeaselIPCData.h`](../include/WeaselIPCData.h)：扩展 `UIStyle`（`GradientAngle`、`TextureType`、`TextureMode`、`TextureTarget`、`back_colors`、`hilited_candidate_back_colors`、`back_texture*`、`texture_target`），同步更新构造初始化、`operator!=` 与 `boost::serialization::serialize`（服务端与 64/32 位 TSF DLL 共用）。
2. [`RimeWithWeasel/RimeWithWeasel.cpp`](../RimeWithWeasel/RimeWithWeasel.cpp)：新增 `_RimeGetColorList`（上限 8 色）与所有新配置键解析，`back_colors` / `hilited_candidate_back_colors` 自动回写首尾色至双色字段；路径长度与数值区间均做边界钳制。
3. [`WeaselUI/d2d.h`](../WeaselUI/d2d.h) / [`WeaselUI/d2d.cpp`](../WeaselUI/d2d.cpp)：实现 `FillGeometryMultiGradient`（最多 8 组画刷缓存）与 `FillGeometryTexture`（程序化纹理位图 & WIC PNG 解码与缩放/平铺缓存）；`ClearDeviceDependentCaches()` 与 `~D2D()` 在释放 `dc` / `d2Device` 前先行清空缓存，防止设备重建或析构时崩溃。
4. [`WeaselUI/WeaselPanel.h`](../WeaselUI/WeaselPanel.h) / [`WeaselUI/WeaselPanel.cpp`](../WeaselUI/WeaselPanel.cpp)：根据 `texture_target` 控制主背景或高亮候选条（`_DrawCandidates`）的渐变与纹理叠加。
5. **CI 与发布**：推送 `master` 及 `v*` 标签后，[`.github/workflows/ci.yml`](../.github/workflows/ci.yml) 会自动执行 `clang-format` 校验、`msbuild`（x64 / ARM64 / x86）全量编译与安装包打包，并将产物上传至 GitHub Releases。
