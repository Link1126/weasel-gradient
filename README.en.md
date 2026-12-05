# Weasel Gradient (Rime for Windows)

[![Download](https://img.shields.io/github/v/release/Link1126/weasel-gradient?include_prereleases&label=Download)](https://github.com/Link1126/weasel-gradient/releases)
[![Build status](https://github.com/Link1126/weasel-gradient/actions/workflows/ci.yml/badge.svg)](https://github.com/Link1126/weasel-gradient/actions/workflows/ci.yml)

[简体中文](README.md) | **English**

A custom Direct2D multi-stop linear gradient and high-DPI surface texture edition of [Rime / Weasel](https://github.com/rime/weasel) for Windows, supporting **Windows 10 / Windows 11** (x64 / x86 / ARM64).

### ✨ Highlights

- **Multi-Stop Direct2D Linear Gradients**: Supports 2–8 color stops via `back_colors` / `hilited_candidate_back_colors` as well as classic 2-color `*_color_end` gradients across 4 directions (`top_to_bottom`, `bottom_to_top`, `left_to_right`, `right_to_left`), rendering identically on Windows 10 and Windows 11.
- **High-DPI Procedural Textures & Custom PNG Overlays**: Built-in 8 procedural textures (`grain`, `halftone`, `scanlines`, `dots`, `dither`, `hatching`, `fluted`, `waves`). Defaults to **clean smooth background + textured highlighted row** (`texture_target: hilited`) for crisp readability and tactile depth, with optional `background` / `both` modes and transparent PNG loading via `back_texture: image` (`tile` or `cover`).
- **15 Built-In Gradient Themes**: 9 multi-stop textured presets (including the dark-mode flagship `obsidian_silver`) + 6 smooth 2-color gradient presets. Existing solid-color user schemes remain 100% compatible.
- **GUI Appearance Settings Sync**: Preview and tweak gradient colors directly in Weasel Settings → Appearance.
- **No Unwanted Upstream Overwrites**: WinSparkle auto-update checks are disabled so official Weasel installers never overwrite this customized build.

### 🎨 Theme Showcase

#### 1. Textured Multi-Stop Themes (9 Presets · Clean Background + Highlighted-Row Texture, Unified `12%` / `6px`)

> You can also open [docs/theme-preview.html](docs/theme-preview.html) locally in a browser to preview live, adjust opacity/scale/angle, and copy YAML snippets.

| Obsidian Silver (`grain`)<br>`obsidian_silver` | Indigo Hour (`hatching`)<br>`indigo_hour` | Kelp Grain (`grain`)<br>`kelp_fluted` |
| :---: | :---: | :---: |
| ![Obsidian Silver](docs/previews/obsidian_silver.svg) | ![Indigo Hour](docs/previews/indigo_hour.svg) | ![Kelp Grain](docs/previews/kelp_fluted.svg) |

| Moon Haze (`grain`)<br>`moon_haze` | Low Tide (`dither`)<br>`low_tide` | Harbor Dawn (`dots`)<br>`harbor_dawn` |
| :---: | :---: | :---: |
| ![Moon Haze](docs/previews/moon_haze.svg) | ![Low Tide](docs/previews/low_tide.svg) | ![Harbor Dawn](docs/previews/harbor_dawn.svg) |

| Shrine Gate (`scanlines`)<br>`shrine_gate` | Autumn Ridge (`halftone`)<br>`autumn_ridge` | Fuji Morning (`dither`)<br>`fuji_morning` |
| :---: | :---: | :---: |
| ![Shrine Gate](docs/previews/shrine_gate.svg) | ![Autumn Ridge](docs/previews/autumn_ridge.svg) | ![Fuji Morning](docs/previews/fuji_morning.svg) |

#### 2. Classic 2-Color Gradient Themes (6 Smooth Presets)

| Gradient Daylight (Light Default)<br>`gradient_daylight` | Gradient Night (Dark Default)<br>`gradient_night` | Gradient Aurora<br>`gradient_aurora` |
| :---: | :---: | :---: |
| ![Gradient Daylight](docs/previews/gradient_daylight.svg) | ![Gradient Night](docs/previews/gradient_night.svg) | ![Gradient Aurora](docs/previews/gradient_aurora.svg) |

| Gradient Sakura<br>`gradient_sakura` | Gradient Mint<br>`gradient_mint` | Gradient Obsidian<br>`gradient_obsidian` |
| :---: | :---: | :---: |
| ![Gradient Sakura](docs/previews/gradient_sakura.svg) | ![Gradient Mint](docs/previews/gradient_mint.svg) | ![Gradient Obsidian](docs/previews/gradient_obsidian.svg) |

### 📥 Download, Install & Quick Start

1. Download the latest `weasel-*-installer.exe` from **[Releases](https://github.com/Link1126/weasel-gradient/releases)** and run it:
   - **Fresh Install**: Includes default Rime input schemas and dictionaries ready out of the box.
   - **In-Place Upgrade**: Automatically preserves your user configs and dictionaries in `%AppData%\Rime`. Restart any already-open applications (browsers, Office, editors) after upgrading so Windows reloads the updated 64-bit / 32-bit TSF `weasel.dll`.
2. **Switch Built-In Themes** (either way):
   - **GUI**: Right-click the Weasel tray icon → *Input Method Settings* → *Appearance* and select any preset (e.g., **Obsidian Silver** / **Indigo Hour**).
   - **Config File**: Edit `%AppData%\Rime\weasel.custom.yaml`, then right-click the tray icon → **Deploy**:

```yaml
patch:
  style/color_scheme: obsidian_silver
  style/color_scheme_dark: ""   # Recommended if Windows Dark Mode is enabled, so it won't force win11_dark
```

### 🛠 Custom Theme Configuration

Add your custom scheme in `%AppData%\Rime\weasel.custom.yaml` (supports `color_format: argb` as well as Weasel's default `abgr`), save, and run **Deploy** from the tray menu:

```yaml
patch:
  style/color_scheme: my_obsidian_silver
  style/color_scheme_dark: ""

  preset_color_schemes/my_obsidian_silver:
    name: "My Obsidian Silver"                # Display name in Appearance Settings
    color_format: argb                        # abgr (default) | argb | rgba
    gradient_angle: left_to_right             # See parameter table below

    # 1) Main window background (2-8 stops via back_colors, or 2-color back_color + back_color_end)
    back_colors: [0xF70E1015, 0xF7151820, 0xF71E232E]
    border_color: 0xFF363D4D
    shadow_color: 0x48000000

    # 2) Highlighted candidate bar multi-stop gradient
    hilited_candidate_back_colors: [0xFFC2CAD6, 0xFFE1E6EE, 0xFFF4F6FA, 0xFFCCD3DF]

    # 3) Surface texture (defaults to highlighted row only, keeping main background clean)
    texture_target: hilited                   # hilited (default) | background | both
    back_texture: grain                       # none|grain|halftone|scanlines|dots|dither|hatching|fluted|waves|image
    back_texture_opacity: 12                  # 0~100 (default 12)
    back_texture_scale: 6                     # 4~64 px (default 12; 6 recommended for crisp detail)
    # back_texture_color: 0x00FFFFFF          # Optional fixed tint (0 = auto-contrast from base brightness)
    # back_texture_image: textures/my.png     # Custom transparent PNG when back_texture: image
    # back_texture_mode: tile                 # tile (seamless, default) | cover (aspect-fill)

    # 4) Text & label colors
    text_color: 0xFFF2F5FA
    hilited_text_color: 0xFFDCE3EE
    hilited_back_color: 0x00000000
    candidate_text_color: 0xFFF2F5FA
    label_color: 0xFF8892A4
    comment_text_color: 0xFF8892A4
    hilited_candidate_text_color: 0xFF10131A
    hilited_label_color: 0xFF475060
    hilited_comment_text_color: 0xFF475060
    hilited_mark_color: 0xFF10131A
```

#### Parameter Reference

| Key | Description | Values / Notes |
| --- | --- | --- |
| `back_colors` | Main background **multi-stop list** | 2–8 color values `[c1, c2, ...]`; takes precedence over 2-color keys |
| `back_color` / `back_color_end` | Main background **2-color endpoints** | Falls back to solid fill if `*_end` is omitted or equal |
| `hilited_candidate_back_colors` | Highlighted bar **multi-stop list** | 2–8 color values; also supports `hilited_candidate_back_color` / `*_end` |
| `gradient_angle` | Shared **gradient direction** | `top_to_bottom` (default), `bottom_to_top`, `left_to_right`, `right_to_left` |
| `texture_target` | Surface texture **target scope** | `hilited` (highlighted row only, default), `background`, `both` |
| `back_texture` | **Surface texture type** | `none`, `grain` (film grain), `halftone` (45° halftone dots), `scanlines` (CRT RGB phosphor triad), `dots` (staggered soft dots), `dither` (rounded-square pixel grid), `hatching` (45° fine diagonal), `fluted` (reeded glass), `waves` (silk waves), `image` (custom transparent PNG) |
| `back_texture_opacity` | Texture overlay **opacity** | `0`–`100` (default `12`) |
| `back_texture_scale` | Texture **pattern period / scale** | `4`–`64` px (default `12`; `6` recommended) |
| `back_texture_color` | Manual texture **tint color** | `0` auto-picks high-contrast tint (`halftone`/`scanlines`/`grain` use fixed optical tones) |
| `back_texture_image` | Custom transparent **PNG path** | Relative paths resolve in `%AppData%\Rime` then `<install>\data\`; auto-selects `image` when set |
| `back_texture_mode` | Custom PNG **sizing mode** | `tile` (seamless tile, 2x asset recommended, default), `cover` (centered aspect-fill) |
| `color_format` | Hex color **byte order** | `abgr` (Weasel default), `argb` (standard hex RGB), `rgba` |

> For the full configuration handbook, texture comparison, Dark Mode troubleshooting, and C++ architecture notes, see **[docs/gradient-style.md](docs/gradient-style.md)** (Simplified Chinese).

---

### Upstream Project

Based on **[Rime / Weasel](https://github.com/rime/weasel)** — Rime Input Method Engine for Windows, licensed under **GPLv3**.
Homepage: https://rime.im
