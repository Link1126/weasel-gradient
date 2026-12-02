# 候选窗线性渐变（Weasel / 小狼毫）

给候选窗口加"线性渐变背景"的最小改造。范围只覆盖两处：

| 位置 | 起始色键 | 结束色键 |
| --- | --- | --- |
| 候选窗主背景 | `back_color` | `back_color_end` |
| 高亮候选条 | `hilited_candidate_back_color` | `hilited_candidate_back_color_end` |

方向由一个全局键 `gradient_angle` 统一控制，取值：`top_to_bottom`（默认）、`bottom_to_top`、`left_to_right`、`right_to_left`。

> 不涉及亚克力 / 云母毛玻璃，纯 Direct2D 渐变，对现有主题零破坏。

## 一、行为约定（兼容性）

- **不写 `*_color_end` 就还是纯色**：解析时缺省回落到起始色，两者相等即不启用渐变，老皮肤完全不受影响。
- **两端都全透明**才跳过绘制；**只有一端透明也照常画**（渐隐到透明是合法配色），不会被上层滤掉。
- **渐变刷子按 `(起色, 止色, 角度)` 三元组各缓存一把**，上限 8 组、超限整体清空；因此主背景与高亮候选条同时开渐变时，不会每帧互相驱逐、反复重建画刷——这点在早期版本里是 bug：单刷子缓存会自逐，且 `uint64_t` 拼位 key 把 `color_begin` 的高 8 位 alpha 移位丢了，导致仅 alpha 不同的两套配色撞 key。
- **阴影永远是纯色**：`to_blur` 分支会退回 `FillGeometry`，因为给高斯模糊喂渐变只会把阴影边缘糊成一片。
- **hover 半透明高亮不启用渐变**：`HALF_ALPHA_COLOR` 的半透明叠加会偏色，故 hover 传同色作结束色。
- 预编辑区高亮（`hilited_back_color`）、页码标记（`hilited_mark_color`）不在本次范围，也传同色，保持原样。

## 二、YAML 写法

在 `weasel.yaml`（或 `*.custom.yaml`）里，任意皮肤下新增：

```yaml
patch:
  preset_color_schemes/gradient_night:
    back_color: 0xF0202020
    back_color_end: 0xF03A3F52
    gradient_angle: top_to_bottom
    hilited_candidate_back_color: 0xF04A90D9
    hilited_candidate_back_color_end: 0xF0A34AC8
```

只改一处渐变也行，例如只让主背景渐变、高亮条保持纯色：

```yaml
patch:
  preset_color_schemes/luna_pinyin:
    back_color: 0xEE1E1E1E
    back_color_end: 0xEE333333
    gradient_angle: left_to_right
```

颜色格式与原有 `*_color` 完全一致：`0xAABBGGRR`（注意是 **ABGR**，不是常用的 ARGB）。建议 alpha 保持一致，半透明窗口叠渐变时不容易出边。

## 三、改动清单（6 个文件，+179 / -14 行）

1. `include/WeaselIPCData.h`
   - 新增 `enum GradientAngle { GRADIENT_TOP_TO_BOTTOM, GRADIENT_BOTTOM_TO_TOP, GRADIENT_LEFT_TO_RIGHT, GRADIENT_RIGHT_TO_LEFT, GRADIENT_ANGLE_LAST };`
   - `UIStyle` 新增 `int back_color_end;`、`int hilited_candidate_back_color_end;`、`GradientAngle gradient_angle;`
   - 构造函数初始化、`operator!=` 比较、`boost::serialization::serialize` 三处同步补齐（**序列化这三行是关键**：样式靠 IPC 从 `WeaselServer` 传到 `weaselx64.dll`，漏了就完全看不到效果）。
2. `RimeWithWeasel/RimeWithWeasel.cpp` —— `_UpdateUIStyleColor()` 里加两条 `COLOR(...)`，缺省值取起始色；再用 `_RimeParseStringOptWithFallback` 解析 `gradient_angle`，作用域是 `preset_color_schemes/<scheme>/gradient_angle`。
3. `WeaselUI/d2d.h` —— 声明 `FillGeometryGradient(...)`；新增小缓存 `std::vector<GradientBrushCacheEntry>`（按 `(color_begin, color_end, angle)` 线性查找，`kMaxGradientBrushEntries = 8`，超限 `clear()`）。
4. `WeaselUI/d2d.cpp` ——
   - 实现 `FillGeometryGradient`：两端透明判定 → `to_blur` 退回纯色 → 按三元组查缓存，命中则复用，未命中则 `CreateGradientStopCollection`（2 stop，`D2D1_GAMMA_2_2`、`D2D1_EXTEND_MODE_CLAMP`）+ `CreateLinearGradientBrush` 入表 → 每次填充按 rect 与角度 `SetStartPoint/SetEndPoint` → `radius == 0` 走 `FillRectangle` 快路径，否则 `CreateRoundedRectanglePath` + `FillGeometry`。
   - 释放三处齐活：`ClearDeviceDependentCaches()` 内 `m_gradientBrushes.clear()`（设备丢失的唯一收口，`InitDirect2D()` 在 `dc.Reset()` 后必调它）、`InitDirect2D()` 自身不再单独持有成员、`~D2D()` 里再 `clear()` 兜底。
5. `WeaselUI/WeaselPanel.h` —— `_HighlightRect` 增加 `uint32_t back_color_end` 形参。
6. `WeaselUI/WeaselPanel.cpp` —— `_HighlightRect` 改为 `COLORNOTTRANSPARENT(back_color) || COLORNOTTRANSPARENT(back_color_end)` 才进入绘制：两色不等走 `FillGeometryGradient`，相等走 `FillGeometry`；更新全部 4 个调用点（主背景、预编辑区、页码标记、`hilitefunc` lambda 及其 3 处调用）。

完整 diff 见同目录 `gradient-style.patch`（`git apply` 可直接打）。

## 四、编译与验证

一键编译（x64 Release，内部已封装 v143 工具集与 ATL 借用）：

```bat
D:\VSProject\rime\build-weasel-x64.bat
```

实测：0 错误 / 25 警告（全是既有的 C4244、C4267 隐式转换，属项目历史风格），耗时约 27 秒增量。产物：

- `output\WeaselServer.exe`（2,327,040 字节）
- `output\weaselx64.dll`（1,095,680 字节）
- `output\weasel.dll`（950,272 字节，32 位）

### 部署路径陷阱（踩过，务必记住）

**安装目录里的 `weaselx64.dll` 不是真正的生效点。** TSF 组件是按 `%SystemRoot%\system32\weasel.dll` 注册的（CLSID `{A3F4CDED-B1E9-41EE-9CA6-7B4D0DE6CB0A}`），安装脚本把 x64 版 dll **改名**放进 system32，32 位版放进 `%SystemRoot%\SysWOW64\weasel.dll`。exe 却留在安装目录（`C:\App\Rime\weasel-0.17.4\WeaselServer.exe`）。

所以正确替换清单是：

| 编译产物 | 目标 |
| --- | --- |
| `output\WeaselServer.exe` | `<安装目录>\WeaselServer.exe` |
| `output\weaselx64.dll` | `C:\Windows\system32\weasel.dll`（**改名**，需管理员） |
| `output\weasel.dll` | `C:\Windows\SysWOW64\weasel.dll`（**改名**，需管理员） |

只换安装目录的 `weaselx64.dll` 是无效功。此时新 server 按新结构（多 3 个字段）序列化 `UIStyle`，旧 system32 客户端读越界，输入法启动瞬间弹 `IPC exception`：`boost::archive::archive_exception: input stream error`（抛点在 `WeaselIPC\Deserializer.h` 的 `TryDeserialize`）。

dll 被 `explorer.exe` 及所有 TSF 感知进程映射，运行中无法覆盖；可行做法是写入 `HKLM\SYSTEM\CurrentControlSet\Control\Session Manager\PendingFileRenameOperations`（一对 `\??\源` / `\??\目标` 条目，MultiString），重启后由 smss 完成替换。仓库内 `fix-system32-dll.ps1` 就是干这个的（提权运行，能直接换就换、换不掉自动排队）。

替换生效后，重启 `WeaselServer.exe` 并「重新部署」（右键托盘 → 重新部署），然后：

1. 老皮肤逐项复查，确认没写 `*_color_end` 时画面与改动前一致（重点看圆角、阴影、hover 半透明）。
2. 换成上面的 `gradient_night` 示例，检查主背景与高亮条是否都出渐变、四个方向是否都对。
3. 拖到副屏（不同 DPI）来回移动，确认渐变不抖、不闪黑——验证设备丢失重建路径。

## 五、已知边界

- 只支持线性渐变（两色）；多色 stop、径向、角度数值（如 37°）都不在本次实现里。角度枚举若要扩展，在 `GradientAngle` 加值 + `_gradientAngleArr` 加一项即可。
- 半透明窗口叠渐变时，若 alpha 取太小会出现边缘暗带，这是窗口 per-pixel alpha 的固有表现，与渐变无关；把 alpha 提到 0xE0 以上即可。
- 渐变刷子按"设备相关资源"处理，跟着 `dc` 走，不做跨窗口共享；候选窗数量少，这点开销可忽略。
