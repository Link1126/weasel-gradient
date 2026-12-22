#pragma once
#ifndef D2D_H
#define D2D_H

#include <atltypes.h>
#include <WeaselIPCData.h>
#include <cstdint>
#include <d2d1.h>
#include <d2d1_2.h>
#include <d2d1_2helper.h>
#include <d3d11_2.h>
#include <dcomp.h>
#include <dwrite.h>
#include <dwrite_2.h>
#include <dxgi1_3.h>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <utility>
#include <vector>
#include <WeaselUtility.h>

namespace weasel {

bool IsLoaderLockHeld();

typedef ComPtr<IDWriteTextFormat1> PtTextFormat;

template <typename T>
void SafeRelease(ComPtr<T>& t) {
  if (t) {
    t.Reset();
    t = nullptr;
  }
}

template <typename... Ts>
void SafeReleaseAll(Ts&&... args) {
  (SafeRelease(std::forward<Ts>(args)), ...);
}

template <typename T>
T MAX(T a) {
  return a;
}
template <typename T, typename... Args>
T MAX(T a, Args... args) {
  T max_rest = MAX(args...);
  return a > max_rest ? a : max_rest;
}
template <typename T>
T MIN(T a) {
  return a;
}
template <typename T, typename... Args>
T MIN(T a, Args... args) {
  T min_rest = MIN(args...);
  return a < min_rest ? a : min_rest;
}

// Shared device resources for Direct2D/Direct3D/DComposition/DWrite
class DeviceResources {
 public:
  static DeviceResources& Get();

  HRESULT EnsureInitialized();
  // release and reinitialize device resources (used on device lost)
  void Reset();

  ComPtr<ID3D11Device> direct3dDevice;
  ComPtr<IDXGIDevice> dxgiDevice;
  ComPtr<IDXGIFactory2> dxFactory;
  ComPtr<ID2D1Factory2> d2Factory;
  ComPtr<ID2D1Device1> d2Device;
  ComPtr<IDCompositionDevice> dcompDevice;
  ComPtr<IDWriteFactory2> m_pWriteFactory;
  ComPtr<IWICImagingFactory> wicFactory;

 private:
  DeviceResources();
  bool initialized;
};

struct IsToRoundStruct {
  bool IsTopLeftNeedToRound;
  bool IsBottomLeftNeedToRound;
  bool IsTopRightNeedToRound;
  bool IsBottomRightNeedToRound;
  bool Hemispherical;
  IsToRoundStruct()
      : IsTopLeftNeedToRound(true),
        IsTopRightNeedToRound(true),
        IsBottomLeftNeedToRound(true),
        IsBottomRightNeedToRound(true),
        Hemispherical(false) {}
};

struct D2D {
  // Construct without window; call AttachWindow when HWND is ready.
  D2D(UIStyle& style);
  // No allocation or cross-thread locking while parking under the loader lock.
  static void DeferRelease(std::shared_ptr<D2D> d2d);
  static void ReleaseDeferred();
  // Allow constructing before window exists; attach window later to finish
  // init.
  void AttachWindow(HWND hwnd);
  bool IsReady() const {
    return dc && swapChain && visual && target && dcompDevice && bitmap &&
           m_pBrush;
  }
  ~D2D();
  void InitDirect2D();
  void InitDirectWriteResources();
  void InitDpiInfo();
  void InitFontFormats();
  PtTextFormat GetOrCreateTextFormat(const std::wstring& face,
                                     int point,
                                     DWRITE_WORD_WRAPPING wrap);
  void InitFontFormats(const wstring& label_font_face,
                       const int label_font_point,
                       const wstring& font_face,
                       const int font_point,
                       const wstring& comment_font_face,
                       const int comment_font_point);
  bool OnResize(UINT width, UINT height);
  void SetBrushColor(uint32_t color);
  void GetTextSize(const wstring& text,
                   size_t nCount,
                   PtTextFormat& pTextFormat,
                   LPSIZE lpSize);
  void SetFontFallback(PtTextFormat textFormat,
                       const std::vector<std::wstring>& fontVector);
  void ParseFontFace(const std::wstring& fontFaceStr,
                     DWRITE_FONT_WEIGHT& fontWeight,
                     DWRITE_FONT_STYLE& fontStyle,
                     DWRITE_FONT_STRETCH& fontStretch);
  HRESULT GetBmpFromIcon(HICON hIcon, ComPtr<ID2D1Bitmap1>& pBitmap);
  HRESULT GetCachedBmpFromIcon(HICON hIcon, ComPtr<ID2D1Bitmap1>& pBitmap);

  HRESULT CreateRoundedRectanglePath(const RECT& rc,
                                     float radius,
                                     const IsToRoundStruct& roundInfo,
                                     ComPtr<ID2D1PathGeometry>& pPathGeometry);
  HRESULT FillGeometry(const CRect& rect,
                       uint32_t color,
                       uint32_t radius,
                       IsToRoundStruct roundInfo,
                       bool to_blur = false);
  // Fill with a linear gradient between color_begin and color_end.
  // angle uses UIStyle::GradientAngle; shadows (to_blur) stay solid on purpose.
  HRESULT FillGeometryGradient(const CRect& rect,
                               uint32_t color_begin,
                               uint32_t color_end,
                               int angle,
                               uint32_t radius,
                               IsToRoundStruct roundInfo,
                               bool to_blur = false);
  // Fill with a multi-stop linear gradient (2..8 evenly spaced stops).
  HRESULT FillGeometryMultiGradient(const CRect& rect,
                                    const std::vector<int>& colors,
                                    int angle,
                                    uint32_t radius,
                                    IsToRoundStruct roundInfo,
                                    bool to_blur = false);
  // Overlay procedural or image texture onto the rounded background rect.
  HRESULT FillGeometryTexture(const CRect& rect,
                              uint32_t radius,
                              IsToRoundStruct roundInfo,
                              uint32_t ref_back_color);
  HRESULT DrawTextLayout(ComPtr<IDWriteTextLayout> pTextLayout,
                         float x,
                         float y,
                         uint32_t color);
  ComPtr<ID3D11Device> direct3dDevice;
  ComPtr<IDXGIDevice> dxgiDevice;
  ComPtr<IDXGIFactory2> dxFactory;
  ComPtr<IDXGISwapChain1> swapChain;
  ComPtr<ID2D1Factory2> d2Factory;
  ComPtr<ID2D1Device1> d2Device;
  ComPtr<ID2D1DeviceContext> dc;
  ComPtr<IDXGISurface2> surface;
  ComPtr<ID2D1Bitmap1> bitmap;
  ComPtr<IDCompositionDevice> dcompDevice;
  ComPtr<IDCompositionTarget> target;
  ComPtr<IDCompositionVisual> visual;
  PtTextFormat pPreeditFormat;
  PtTextFormat pTextFormat;
  PtTextFormat pLabelFormat;
  PtTextFormat pCommentFormat;
  ComPtr<IDWriteFactory2> m_pWriteFactory;
  ComPtr<ID2D1SolidColorBrush> m_pBrush;
  // Gradient brushes are cached per (colors,angle): a window can show
  // its own background gradient and the hilited candidate bar gradient in the
  // same frame, so every distinct palette gets its own cached brush.
  // All entries are device dependent and freed by ClearDeviceDependentCaches().
  struct GradientBrushCacheEntry {
    std::vector<int> colors;
    int angle;
    ComPtr<ID2D1GradientStopCollection> stops;
    ComPtr<ID2D1LinearGradientBrush> brush;
  };
  static constexpr size_t kMaxGradientBrushEntries = 8;
  std::vector<GradientBrushCacheEntry> m_gradientBrushes;

  struct TextureBrushCache {
    int type = 0;
    int scale = 0;
    uint32_t tint_rgb = 0;
    std::wstring image_path;
    int dpi_bucket = 0;
    bool attempted = false;
    UINT bmp_width = 0;
    UINT bmp_height = 0;
    ComPtr<ID2D1Bitmap1> bitmap;
    ComPtr<ID2D1BitmapBrush> brush;
    void Reset() {
      type = 0;
      scale = 0;
      tint_rgb = 0;
      image_path.clear();
      dpi_bucket = 0;
      attempted = false;
      bmp_width = 0;
      bmp_height = 0;
      brush.Reset();
      bitmap.Reset();
    }
  };
  TextureBrushCache m_textureCache;
  struct ShadowBlurCache {
    UINT pixel_w = 0;
    UINT pixel_h = 0;
    CRect rect{0, 0, 0, 0};
    uint32_t color = 0;
    uint32_t radius = 0;
    uint8_t round_mask = 0;
    int blur_radius_q = 0;
    int dpi_bucket = 0;
    ComPtr<ID2D1DeviceContext> shadowDc;
    ComPtr<ID2D1SolidColorBrush> brush;
    ComPtr<ID2D1Effect> blurEffect;
    ComPtr<ID2D1Bitmap1> blurred;
    void Reset() {
      pixel_w = 0;
      pixel_h = 0;
      rect.SetRectEmpty();
      color = 0;
      radius = 0;
      round_mask = 0;
      blur_radius_q = 0;
      dpi_bucket = 0;
      blurred.Reset();
      blurEffect.Reset();
      brush.Reset();
      shadowDc.Reset();
    }
  };
  ShadowBlurCache m_shadowCache;
  HICON cachedIcon = nullptr;
  ComPtr<ID2D1Bitmap1> cachedIconBitmap;
  struct CachedTextFormat {
    PtTextFormat format;
    uint64_t last_used;
  };

  static constexpr size_t kMaxTextFormatCacheEntries = 32;
  std::map<std::wstring, CachedTextFormat> textFormatCache;
  uint64_t textFormatCacheClock = 0;
  std::mutex cacheMutex;
  // clear caches that depend on device/context
  void ClearDeviceDependentCaches();
  // release per-window resources (swapchain/visual/bitmap/dc) without touching
  // shared devices if keepResourcesOnHide is true, ReleaseWindowResources will
  // be a no-op
  void ReleaseWindowResources();
  UIStyle& m_style;
  HWND m_hWnd;
  float m_dpiX;
  float m_dpiY;
  float m_dpiScaleFontPoint;
  float m_dpiScaleLayout;

 private:
  D2D* m_nextDeferred = nullptr;
  std::shared_ptr<D2D> m_deferredOwner;
};
}  // namespace weasel
#endif
