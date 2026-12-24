// ==WindhawkMod==
// @id              win11-lockscreen-manager
// @name            Windows 11 Smart Lock Screen Manager
// @name:vi-VN      Quản Lý & Làm Đẹp Màn Hình Khóa Windows 11
// @description     All-in-one Windows 11 Lock Screen manager: Shuffle Bag static wallpaper rotation (JPG/PNG/BMP/WebP), Live Video & animated GIF playback (D3D11/WIC + fail-safe), real-time color grading & clock auto-dim, stylized watermark, random quotes/proverbs, Live Preview with real clock overlay, and Lock Screen cleanup tweaks.
// @description:vi-VN Quản lý toàn diện Màn hình khóa Windows 11: tự động đổi ảnh nền ngẫu nhiên (Shuffle Bag), phát Video/GIF động (D3D11/MF/WIC + Fail-safe + tối ưu pin), chỉnh màu & tự làm tối vùng đồng hồ, chữ ký cá nhân nâng cao, câu nói hay / ca dao / tục ngữ / đạo lý tiếng Việt, cửa sổ Preview trực tiếp kèm đồng hồ thật và tinh chỉnh làm sạch Lock Screen.
// @version         2.0.0
// @author          laotru
// @github          https://github.com/laotru
// @license         GPL-3.0
// @include         explorer.exe
// @include         LogonUI.exe
// @include         LockApp.exe
// @include         windhawk.exe
// @compilerOptions -lwtsapi32 -lgdiplus -lole32 -loleaut32 -lshlwapi -ladvapi32 -luser32 -lgdi32 -lshell32 -luxtheme -lruntimeobject -lmfplat -lmfreadwrite -lmfuuid -lwinmm -luuid -ld3d11
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Windows 11 Smart Lock Screen Manager (v2.0.0)

An all-in-one Windows 11 Lock Screen & Sign-in Screen customization mod combining **intelligent static wallpaper rotation**, **hardware-accelerated Live Video & animated GIF playback**, **real-time color grading & clock readability optimization**, **stylized personal watermark**, **random quotes & proverbs overlay** (80 built-in Vietnamese quotes/proverbs + custom UTF-8 `.txt` support for any language), a **desktop Live Preview window with real clock overlay**, and **Lock Screen UI cleanup tweaks**.

---

## 1. Feature Overview

| Category | Highlights |
| :--- | :--- |
| **A. Static Image Engine** | Scans a folder (optionally including subfolders) for `.jpg`, `.jpeg`, `.png`, `.bmp`, and **`.webp`** (decoded via WIC). Filters for landscape images (`width >= height`), uses a non-repeating **Shuffle Bag**, and supports time-of-day subfolders (`Morning`, `Afternoon`, `Evening`, `Night`). |
| **B. Smart Triggers** | Rotates static wallpapers on lock/unlock/logon (`WTS_SESSION_LOCK` / `UNLOCK` / `LOGON`), on a 64-bit periodic interval (**Minutes / Hours / Days**), or both. Optionally rotates immediately on Windows startup or settings reload. |
| **C. Live Video & GIF** | Plays videos (`.mp4`, `.m4v`, `.mov`, `.wmv`, `.avi`, `.mkv`) via **Media Foundation + D3D11 GPU** (with automatic software fallback) and animated **GIFs** (`.gif`) via WIC directly on the Lock Screen & Sign-in Screen. Supports WASAPI audio, 25%–400% speed, fit modes (`Cover`/`Fill`/`Fit`/`Center`), battery saver, idle pause, boot still mode, and **30s Fail-safe + Crash Guard**. |
| **D. Color Grading & Clock Auto-Dim** | Automatically measures perceived luminance (Rec. 709) in the Windows 11 clock region and applies a smooth top-down gradient scrim on bright images so white clock digits remain crisp. Real-time **Hue / Saturation / Brightness / Contrast / Gamma / Dim** filter works for both static images and live videos without darkening your watermark or quotes. |
| **E. Stylized Watermark** | Choose from 9 built-in fonts or any custom font installed on Windows, font styles (`Regular`/`Bold`/`Italic`/`Bold Italic`), resolution-aware font sizing, `#RRGGBB` Hex color, opacity, 7 anchor positions with fine X/Y margins, and **6 text effects** (`Drop Shadow`, `Frosted Glass Pill`, `Stroke Outline`, `Soft Glow`, `Neon Glow`, `None`). |
| **F. Random Quotes & Proverbs** | Ships with **80 curated Vietnamese quotes, folk verses (ca dao), proverbs (tục ngữ), and mindfulness sayings** across 4 categories, plus support for **custom UTF-8 `.txt` quote files in any language**. Uses its own Shuffle Bag and renders cleanly onto **both static images and live video/GIF frames**. |
| **G. Live Preview + Real Clock** | Desktop preview window (`Ctrl+Alt+P` or system tray icon) supporting both static images and live video/GIFs with the real Windows 11 Lock Screen clock/date overlay captured read-only from `LockApp.exe`. Updates in place whenever you save settings or press `F5`. |
| **H. Privacy & UI Tweaks** | Hides Lock Screen "Fun facts, tips, and tricks", hides Lock Screen widgets, optionally hides the Microsoft account email on the sign-in screen, and optionally skips the Lock Screen (only applied when explicitly enabled). |

---

## 2. Multi-Process Architecture & Safety

Responsibilities are strictly separated across 4 processes so `explorer.exe` never stutters and the sign-in screen can never get stuck:

1. **`explorer.exe` (Static Wallpaper & Registry Tweaks):**
   - Uses a named mutex so only the primary shell `explorer.exe` instance runs the manager.
   - All scanning, WIC/GDI+ rendering, and wallpaper application run on dedicated background threads.
   - Applies static Lock Screen images via the WinRT ABI (`Windows.System.UserProfile.LockScreen::SetImageStreamAsync`) **without requiring Administrator privileges**, with an automatic `PersonalizationCSP` registry fallback.
   - Processed images are written to alternating cache files (`lockscreen_cache_0/1.jpg`) inside the mod storage folder — **original images are never modified**.
2. **`LogonUI.exe` (Live Video/GIF Engine — active only when `liveWallpaper.enabled` is ON):**
   - When Live Wallpaper is disabled, `Wh_ModInit` returns `FALSE` immediately and does not hook `LogonUI.exe` at all.
   - When enabled, the clock scrim, watermark, and quote are pre-rendered once via GDI+ into a compact sparse pixel buffer (`SparseOverlayPixel`, containing only non-transparent pixels) and alpha-blended onto each video/GIF frame in < 0.2 ms.
   - **Dual Protection (Fail-safe + Crash Guard):**
     - If XAML elements or video frames fail to appear within 30 seconds, or ≥3 UI exceptions occur, the mod restores the original wallpaper and shuts itself down cleanly.
     - If 2 consecutive `LogonUI.exe` sessions exit before producing the first frame, the crash guard disables playback until you change the video path, render width, fit mode, or hardware decode setting.
3. **`LockApp.exe` (Read-Only Clock Overlay Capture):**
   - Active only when `preview.showOverlay` is enabled. Captures the real Windows 11 clock/date into `overlay.bgra` for the preview window without altering `LockApp.exe`.
4. **`windhawk.exe` (Tool-Mod Process for Live Preview):**
   - Hosts the preview window, global hotkey (`Ctrl+Alt+P`), and optional system tray icon in an isolated process.

---

## 3. Quick Setup Guide

### Step 1: Configure Media Folders
- Set **A. `source.imageFolder`** for static images and/or **C. `liveWallpaper.videoPath`** for a single video/GIF file or folder (environment variables like `%USERPROFILE%\Pictures\LockScreen` are supported).
- If you enable **Time-Based Folders (`source.timeBasedFolders`)**, create any of these subfolders inside your root folder:
  ```text
  LockScreen\
  ├── Morning\     (05:00 - 11:59)
  ├── Afternoon\   (12:00 - 16:59)
  ├── Evening\     (17:00 - 20:59)
  └── Night\       (21:00 - 04:59)
  ```
  *(If the subfolder for the current time slot does not exist or is empty, the mod automatically falls back to the root folder.)*

### Step 2: Customize Watermark (Group E) & Quotes (Group F)
- Ensure **D. `imageProcessing.enableImageProcessing`** is **enabled**.
- Enter your watermark in **E. `watermark.text`** (supports `\n` for line breaks, e.g. `Your Name | yoursite.com`).
- To use your own quotes in **any language** (English, Vietnamese, Japanese, etc.), set **F. `quotes.sourceMode`** to `Custom .txt file only` or `Both`, and point **`quotes.customQuotesFile`** to a **UTF-8 `.txt`** file (one quote per line; use `\n` for multi-line verses and `|` to separate the author):
  ```text
  # Lines starting with # are ignored
  Simplicity is the ultimate sophistication. | Leonardo da Vinci
  Stay hungry, stay foolish. | Steve Jobs
  ```

### Step 3: Live Preview & Testing (`Win + L`)
1. Lock your PC once (**`Win + L`**) and wait ~5 seconds (if `preview.showOverlay` is on) so `LockApp.exe` captures your real Windows 11 clock layout.
2. Unlock and press **`Ctrl + Alt + P`** (or click the system tray icon) to open the **Live Preview** window.
3. Adjust fonts, Hex colors, text effects, margins, or color grading in Windhawk and click **Save settings** — the preview updates immediately in place (press **`F5`** inside Preview to cycle to another sample image/quote).

---

## 4. Important Notes & Troubleshooting

- **Avoid mod conflicts:** If you already have the standalone `Lock Screen Live Wallpaper` mod installed, disable or uninstall it before enabling `liveWallpaper.enabled` in this mod so two mods do not hook `LogonUI.exe` simultaneously.
- **Windows 11 Registry permissions:**
  - Changing wallpapers, playing Live Video/GIFs, hiding Lock Screen fun facts (`hideLockScreenFacts`), and hiding Lock Screen widgets (`hideWidgets`) all work **without Administrator rights**.
  - The two optional policy tweaks **`hideEmailOnLogon`** and **`skipLockScreen`** write to `HKLM\SOFTWARE\Policies\...`. Because `explorer.exe` runs non-elevated, if the log reports `Access Denied`, apply them once from an **elevated PowerShell (Run as Administrator)**:
    ```powershell
    # Hide Microsoft account email on the sign-in screen:
    reg add "HKLM\SOFTWARE\Policies\Microsoft\Windows\System" /v BlockUserFromShowingAccountDetailsOnSignin /t REG_DWORD /d 1 /f

    # Only run if you want to skip the Lock Screen entirely:
    reg add "HKLM\SOFTWARE\Policies\Microsoft\Windows\Personalization" /v NoLockScreen /t REG_DWORD /d 1 /f
    ```
- **Diagnostics:** Enable `H. tweaks.debugLog` or open Windhawk's **Advanced → Show log output** to inspect detailed `[Scanner]`, `[ShuffleBag]`, `[ImageProc]`, `[Live]`, and `[Tweaks]` logs.

---

## 5. Credits & License (GPL-3.0)

This mod is licensed under the **GNU General Public License v3.0 (GPL-3.0)**.

### Attribution to **Lock Screen Live Wallpaper** by **grn15RenS**
- **Original Mod:** [Lock Screen Live Wallpaper](https://windhawk.net/mods/lock-screen-live-wallpaper) (`lock-screen-live-wallpaper` v1.1.0)
- **Author:** **grn15RenS** — GitHub: `https://github.com/grn15RenS` | Ko-fi: `https://ko-fi.com/grn15rens`
- **Original License:** GNU General Public License v3.0 (GPL-3.0)
- **Core components derived & integrated from `grn15RenS`:**
  - `LogonUI.exe` XAML hook attaching a `WriteableBitmap` via `IBufferByteAccess` to `LockLogonImage` / `SwapLockLogonImage` and `DisplayMessageUserControl`.
  - Hardware-accelerated D3D11 + Media Foundation (`IMFSourceReader`) video decoding, WIC animated GIF decoding, and WASAPI shared-mode audio playback.
  - Real-time 3×3 Hue/Saturation matrix + 256-entry LUT color grading and fit modes (`Cover`/`Fill`/`Fit`/`Center`).
  - 30-second **Fail-safe**, **Crash Guard (`pendingStarts`)**, first-frame cache (`frame_*.bgra`), **Boot Still Mode (`last.bgra`)**, idle pause, and low-battery throttling.
  - Tool-mod **Live Preview** window (`windhawk.exe`) and read-only `LockApp.exe` clock overlay capture.

### Extensions & New Features by **laotru** (Lao Tru Studio)
- Asynchronous static Lock Screen manager on `explorer.exe` (non-repeating Shuffle Bag, WIC/WebP decoding, landscape orientation filter, time-of-day folders, admin-free WinRT `LockScreen::SetImageStreamAsync` ABI with `PersonalizationCSP` fallback).
- Automatic Rec. 709 clock-region luminance analysis & adaptive top gradient scrim.
- GDI+ stylized typography engine for watermarks & quotes (custom font picker, Hex colors, 7 anchor positions + fine X/Y margins, 6 effects including Frosted Glass Pill, Neon Glow, Outline, Soft Glow, Drop Shadow).
- Built-in library of 80 curated Vietnamese quotes/proverbs + custom UTF-8 `.txt` quote loader, composited onto live video/GIF frames via a lightweight `SparseOverlayPixel` premultiplied-alpha blender.
- Lock Screen cleanup & privacy registry tweaks.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- source:
    - imageFolder: ""
      $name: Static image root folder
      $name:vi-VN: Thư mục chứa ảnh tĩnh gốc
      $description: >-
        Absolute path to the folder containing Lock Screen images (supports environment variables like %USERPROFILE%\Pictures\LockScreen).
        Supported formats: .jpg, .jpeg, .png, .bmp, .webp.
      $description:vi-VN: >-
        Đường dẫn đến thư mục ảnh Lock Screen (hỗ trợ biến môi trường như %USERPROFILE%\Pictures\LockScreen).
        Hỗ trợ: .jpg, .jpeg, .png, .bmp, .webp.
    - includeSubfolders: true
      $name: Include subfolders
      $name:vi-VN: Quét cả thư mục con
      $description: Recursively scan all subdirectories inside the root image folder.
      $description:vi-VN: Tự động tìm ảnh trong toàn bộ thư mục con bên trong thư mục gốc.
    - onlyLandscape: true
      $name: Landscape images only (width >= height)
      $name:vi-VN: Chỉ chọn ảnh ngang (Landscape)
      $description: Filter out portrait images so wallpapers always fit PC monitors cleanly.
      $description:vi-VN: Chỉ giữ lại ảnh có width >= height để không vỡ bố cục màn hình PC.
    - timeBasedFolders: false
      $name: Auto-select time-of-day subfolders
      $name:vi-VN: Tự động chọn thư mục theo khung giờ
      $description: >-
        Prefer Morning (05-11h), Afternoon (12-16h), Evening (17-20h), or Night (21-04h) subfolders when they exist and contain valid media; otherwise fall back to the root folder.
      $description:vi-VN: >-
        Ưu tiên lấy ảnh/video trong thư mục con Morning (05-11h), Afternoon (12-16h), Evening (17-20h), Night (21-04h) nếu tồn tại; nếu không sẽ quay về thư mục gốc.
  $name: A. Static Image Source & Smart Filtering
  $name:vi-VN: A. Nguồn ảnh tĩnh & Lọc thông minh
  $description: Configure static wallpaper folder and smart filters.
  $description:vi-VN: Cấu hình thư mục ảnh tĩnh và bộ lọc tự động.

- triggers:
    - triggerMode: both
      $name: Rotation trigger mode
      $name:vi-VN: Chế độ kích hoạt đổi ảnh tĩnh
      $options:
        - session_lock_unlock: On lock / unlock / logon (WTS Session)
        - interval: On a periodic interval timer
        - both: Both session events and interval timer (Recommended)
      $options:vi-VN:
        - session_lock_unlock: Khi khóa / mở khóa / đăng nhập (WTS Session)
        - interval: Định kỳ theo bộ đếm thời gian
        - both: Kết hợp cả hai (Khuyến nghị)
    - intervalValue: 30
      $name: Periodic interval value
      $name:vi-VN: Thời gian chờ định kỳ
    - intervalUnit: minutes
      $name: Interval unit
      $name:vi-VN: Đơn vị thời gian
      $options:
        - minutes: Minutes
        - hours: Hours
        - days: Days
      $options:vi-VN:
        - minutes: Phút
        - hours: Giờ
        - days: Ngày
    - changeOnStartup: true
      $name: Rotate image on startup / mod reload
      $name:vi-VN: Đổi ảnh ngay khi khởi động / tải lại Mod
  $name: B. Static Image Rotation Triggers
  $name:vi-VN: B. Điều kiện kích hoạt đổi ảnh tĩnh (Triggers)
  $description: Choose when static Lock Screen wallpapers rotate on explorer.exe.
  $description:vi-VN: Thiết lập thời điểm tự động đổi hình nền ảnh tĩnh trên explorer.exe.

- liveWallpaper:
    - enabled: false
      $name: Enable Live Video / Animated GIF (LogonUI)
      $name:vi-VN: Bật hình nền động Video / GIF (LogonUI)
      $description: >-
        When enabled, plays videos (.mp4, .m4v, .mov, .wmv, .avi, .mkv) or animated GIFs (.gif) on the Lock Screen and Sign-in Screen with watermark and quote overlays. When disabled, LogonUI.exe is never touched.
      $description:vi-VN: >-
        Khi bật, Lock Screen và màn hình đăng nhập sẽ phát Video (.mp4, .m4v, .mov, .wmv, .avi, .mkv) hoặc GIF động (.gif) mượt mà kèm lớp Chữ ký & Câu nói phủ bên trên. Khi tắt, mod hoàn toàn không can thiệp LogonUI.exe.
    - videoPath: ""
      $name: Video / GIF file or folder path
      $name:vi-VN: Đường dẫn File hoặc Thư mục Video / GIF
      $description: >-
        Path to a single video/GIF file or a folder containing multiple videos/GIFs (supports environment variables and Morning/Afternoon/Evening/Night subfolders when time-based folders are enabled).
      $description:vi-VN: >-
        Nhập đường dẫn 1 file video/GIF cụ thể hoặc 1 thư mục chứa nhiều video/GIF (hỗ trợ biến môi trường và thư mục Morning/Afternoon/Evening/Night nếu bật chọn theo khung giờ).
    - folderOrder: random
      $name: Folder playback order
      $name:vi-VN: Thứ tự chọn Video / GIF trong thư mục
      $options:
        - random: Random
        - sequential: Sequential
        - fixed: Fixed (first file)
      $options:vi-VN:
        - random: Ngẫu nhiên (Random)
        - sequential: Tuần tự từng file (Sequential)
        - fixed: Cố định file đầu tiên (Fixed)
    - fitMode: cover
      $name: Fit mode
      $name:vi-VN: Chế độ khớp màn hình (Fit Mode)
      $options:
        - cover: Cover (fill screen, preserve aspect ratio - Recommended)
        - fill: Fill (stretch to fill screen)
        - fit: Fit (show full frame with black bars)
        - center: Center (original pixel size)
      $options:vi-VN:
        - cover: Phủ kín màn hình giữ tỷ lệ (Cover - Khuyến nghị)
        - fill: Kéo giãn kín toàn màn hình (Fill)
        - fit: Hiển thị đủ khung hình có viền đen (Fit)
        - center: Giữ nguyên kích thước gốc ở giữa (Center)
    - speed: 100
      $name: Playback speed (25 - 400%)
      $name:vi-VN: Tốc độ phát Video / GIF (25 - 400%)
      $description: 100 is normal speed; 50-75 creates a subtle slow-motion look.
      $description:vi-VN: 100 là tốc độ bình thường; giảm xuống 50-75 để tạo hiệu ứng slow-motion dịu mắt.
    - audioVolume: 0
      $name: Video audio volume (0 - 100%)
      $name:vi-VN: Âm lượng Video trên màn hình khóa (0 - 100%)
      $description: Set to 0 to mute (recommended). Audio only plays at 100% speed for non-GIF videos.
      $description:vi-VN: Đặt 0 để tắt tiếng hoàn toàn (khuyến nghị). Chỉ phát âm thanh khi tốc độ = 100% và không phải file GIF.
    - renderWidth: 1280
      $name: Internal render width (320 - 1920 px)
      $name:vi-VN: Chiều rộng render nội bộ (320 - 1920 px)
      $description: 960 or 1280 offers the best balance of sharpness and CPU/RAM usage; 1920 for Full HD.
      $description:vi-VN: 960 hoặc 1280 là tối ưu giữa độ sắc nét và tiêu thụ CPU/RAM; 1920 cho chất lượng Full HD.
    - hwDecode: true
      $name: D3D11 hardware video decoding
      $name:vi-VN: Giải mã phần cứng GPU (D3D11 Hardware Decode)
      $description: Uses the GPU to reduce CPU usage; automatically falls back to software decoding if unsupported.
      $description:vi-VN: Dùng GPU để giảm tải CPU; tự động chuyển về giải mã CPU nếu driver/codec không hỗ trợ.
    - bootMode: still
      $name: Behavior right after Windows boot
      $name:vi-VN: Chế độ khi mới khởi động Windows
      $description: >-
        still: show the saved last frame during the first few minutes after boot to keep startup light. play: start video immediately.
      $description:vi-VN: >-
        still: hiển thị khung hình tĩnh đã lưu trong vài phút đầu để máy boot nhanh, không nặng CPU. play: phát video ngay khi vừa mở máy.
      $options:
        - still: Show still frame right after boot (Recommended)
        - play: Play video immediately
      $options:vi-VN:
        - still: Hiển thị khung hình tĩnh khi mới khởi động (Khuyến nghị)
        - play: Phát video ngay lập tức
    - bootStillSeconds: 180
      $name: Boot still duration (10 - 1800 seconds)
      $name:vi-VN: Thời gian giữ khung tĩnh sau khi khởi động (10 - 1800 giây)
    - playOnPasswordScreen: true
      $name: Keep playing on the PIN / Password screen
      $name:vi-VN: Tiếp tục phát trên màn hình nhập PIN / Mật khẩu
      $description: Disable to pause video while entering your PIN or password.
      $description:vi-VN: Tắt nếu bạn muốn tạm dừng video khi màn hình đăng nhập/nhập PIN hiện ra.
    - showOnShutdown: false
      $name: Show video on Shutdown / Restart status screen
      $name:vi-VN: Hiển thị Video cả trên màn hình Tắt máy / Khởi động lại
    - idlePauseSeconds: 0
      $name: Pause playback after idle (seconds, 0 = disabled)
      $name:vi-VN: Tạm dừng phát nếu không thao tác sau (giây, 0 = không tắt)
    - lowBatteryPercent: 20
      $name: Low battery threshold (0 - 100%, 0 = disabled)
      $name:vi-VN: Ngưỡng pin yếu để tiết kiệm năng lượng (0 - 100%, 0 = tắt)
    - lowBatteryLevel: balanced
      $name: Low battery power-saving level
      $name:vi-VN: Mức tiết kiệm pin khi pin yếu
      $options:
        - off: Off (no throttling)
        - light: Light (~33 fps cap)
        - balanced: Balanced (~16 fps cap & max 960px width)
        - maximum: Maximum (pause video on still frame)
      $options:vi-VN:
        - off: Không giới hạn
        - light: Nhẹ (giới hạn ~33 fps)
        - balanced: Cân bằng (~16 fps & giảm chiều rộng tối đa 960px)
        - maximum: Tối đa (tạm dừng video thành khung tĩnh)
    - lowBatteryOnAC: false
      $name: Apply low-battery mode even on AC power (for testing)
      $name:vi-VN: Áp dụng chế độ pin yếu ngay cả khi đang cắm sạc (để test)
    - paused: false
      $name: Pause video (show first frame only)
      $name:vi-VN: Tạm dừng Video (chỉ hiện khung hình đầu tiên)
  $name: C. Live Video & Animated GIF Wallpaper
  $name:vi-VN: C. Hình nền động Video & GIF (Live Wallpaper)
  $description: Play MP4/MKV/MOV/WMV/AVI videos and animated GIFs on the Windows 11 Lock Screen.
  $description:vi-VN: Phát video MP4/MKV/MOV/WMV/AVI và ảnh GIF động trên màn hình khóa Windows 11.

- imageProcessing:
    - enableImageProcessing: true
      $name: Enable visual processing, Watermark & Quotes
      $name:vi-VN: Bật xử lý làm đẹp & Chữ ký / Câu nói
      $description: >-
        Master switch for clock auto-dim, color grading, watermark, and quotes (applies to both static images and live videos/GIFs). Static images are rendered to cache files so originals are never touched.
      $description:vi-VN: >-
        Công tắc tổng cho làm tối vùng đồng hồ, chỉnh màu, chữ ký và câu nói hay (áp dụng cho cả Ảnh tĩnh lẫn Video/GIF động). Ảnh tĩnh sẽ được xuất ra cache tạm để không làm hỏng ảnh gốc.
    - autoDimClockArea: true
      $name: Auto-dim clock area
      $name:vi-VN: Tự động làm tối vùng đồng hồ
      $description: Applies a smooth top-down dark gradient scrim when the clock region is bright so white clock digits stay readable.
      $description:vi-VN: Phủ dải gradient tối mượt từ trên xuống giúp chữ đồng hồ trắng luôn sắc nét, dễ đọc.
    - globalDimPercent: 0
      $name: Background dim overlay (0 - 90%)
      $name:vi-VN: Độ tối phủ toàn nền (0 - 90%)
      $description: Darkens the background image/video without darkening your watermark or quotes.
      $description:vi-VN: Làm dịu độ sáng hình nền/video mà không làm tối dòng chữ ký và câu nói.
    - hue: 0
      $name: Hue shift (-180 to 180)
      $name:vi-VN: Sắc độ màu - Hue (-180 đến 180)
    - saturation: 100
      $name: Saturation (0 - 300%, 0 = grayscale)
      $name:vi-VN: Độ bão hòa màu - Saturation (0 - 300%, 0 = trắng đen)
    - brightness: 0
      $name: Brightness (-100 to 100)
      $name:vi-VN: Độ sáng - Brightness (-100 đến 100)
    - contrast: 100
      $name: Contrast (25 - 300%)
      $name:vi-VN: Độ tương phản - Contrast (25 - 300%)
    - gamma: 100
      $name: Gamma (20 - 300%)
      $name:vi-VN: Gamma (20 - 300%)
  $name: D. Color Grading & Clock Readability (Images & Video)
  $name:vi-VN: D. Chỉnh màu & Tối ưu độ sáng nền (Ảnh & Video)
  $description: Adjust color tone, contrast, and clock-region brightness for your Lock Screen background.
  $description:vi-VN: Tinh chỉnh màu sắc, độ tương phản và độ sáng vùng đồng hồ cho nền Lock Screen.

- watermark:
    - text: ""
      $name: Watermark / contact text
      $name:vi-VN: Nội dung chữ ký / thông tin liên hệ
      $description: >-
        Text rendered on the Lock Screen (leave blank to disable; supports \n for line breaks). Example: Your Name | yoursite.com
      $description:vi-VN: >-
        Văn bản hiển thị trên Lock Screen (để trống nếu không dùng, hỗ trợ \n để xuống dòng). Ví dụ: Tên Của Bạn | yoursite.com
    - fontFamily: Cascadia Code
      $name: Watermark font
      $name:vi-VN: Font chữ ký
      $options:
        - Cascadia Code: Cascadia Code (Modern, monospace)
        - Segoe UI: Segoe UI (Windows 11 standard)
        - Segoe UI Variable Display: Segoe UI Variable Display (Smooth Win 11)
        - Georgia: Georgia (Classic serif)
        - Cambria: Cambria (Elegant serif)
        - Times New Roman: Times New Roman (Traditional)
        - Consolas: Consolas (Crisp monospace)
        - Tahoma: Tahoma (Clean & compact)
        - Calibri: Calibri (Light sans-serif)
        - custom: Custom font (enter below)
      $options:vi-VN:
        - Cascadia Code: Cascadia Code (Hiện đại, kỹ thuật)
        - Segoe UI: Segoe UI (Chuẩn Windows 11)
        - Segoe UI Variable Display: Segoe UI Variable Display (Mềm mại Win 11)
        - Georgia: Georgia (Có chân, cổ điển)
        - Cambria: Cambria (Thanh lịch, tiếng Việt đẹp)
        - Times New Roman: Times New Roman (Truyền thống)
        - Consolas: Consolas (Monospace sắc nét)
        - Tahoma: Tahoma (Gọn gàng, dễ đọc)
        - Calibri: Calibri (Nhẹ nhàng)
        - custom: Font tùy chỉnh (Nhập ở ô bên dưới)
    - customFont: ""
      $name: Custom font name (when Custom font is selected)
      $name:vi-VN: Tên font tùy chỉnh (khi chọn Font tùy chỉnh)
      $description: >-
        Exact name of any font installed on Windows (e.g., Inter, Montserrat, JetBrains Mono, Be Vietnam Pro).
      $description:vi-VN: >-
        Nhập chính xác tên font đã cài trên Windows (ví dụ: Be Vietnam Pro, Montserrat, Inter, JetBrains Mono).
    - fontStyle: regular
      $name: Font style
      $name:vi-VN: Kiểu chữ
      $options:
        - regular: Regular
        - bold: Bold
        - italic: Italic
        - bold_italic: Bold Italic
      $options:vi-VN:
        - regular: Thường (Regular)
        - bold: In đậm (Bold)
        - italic: In nghiêng (Italic)
        - bold_italic: Đậm + Nghiêng (Bold Italic)
    - fontSize: 22
      $name: Font size (8 - 120)
      $name:vi-VN: Cỡ chữ ký (8 - 120)
      $description: Reference size at 1080p (automatically scales proportionally for 720p/1440p/4K).
      $description:vi-VN: Cỡ chữ chuẩn trên 1080p (tự co giãn tỷ lệ cho 720p/2K/4K).
    - color: "#FFFFFF"
      $name: Text color (Hex)
      $name:vi-VN: Màu chữ ký (Mã Hex)
      $description: >-
        Hex color code in #RRGGBB format (e.g., #FFFFFF white, #F5E6C8 warm cream, #FFD166 amber, #A8E6CF mint).
      $description:vi-VN: >-
        Mã màu Hex dạng #RRGGBB (ví dụ: #FFFFFF trắng, #F5E6C8 vàng kem, #FFD166 vàng ấm, #A8E6CF xanh ngọc).
    - opacityPercent: 88
      $name: Opacity (20 - 100%)
      $name:vi-VN: Độ rõ / Độ mờ chữ (20 - 100%)
    - effect: drop_shadow
      $name: Text effect
      $name:vi-VN: Hiệu ứng chữ ký
      $options:
        - drop_shadow: Drop Shadow
        - glass_pill: Frosted Glass Pill
        - outline: Stroke Outline
        - glow: Soft Dark Glow
        - neon_glow: Neon Glow
        - none: None (plain text)
      $options:vi-VN:
        - drop_shadow: Bóng đổ mềm (Drop Shadow)
        - glass_pill: Khung kính mờ bo góc (Frosted Pill)
        - outline: Viền chữ sắc nét (Stroke Outline)
        - glow: Hào quang nền tối dịu (Soft Glow)
        - neon_glow: Phát sáng Neon theo màu chữ (Neon Glow)
        - none: Không hiệu ứng (Chữ trơn)
    - position: bottom_right
      $name: Watermark position
      $name:vi-VN: Vị trí đặt chữ ký
      $options:
        - bottom_right: Bottom Right
        - bottom_left: Bottom Left
        - bottom_center: Bottom Center
        - top_left: Top Left
        - top_right: Top Right
        - middle_left: Middle Left
        - middle_right: Middle Right
      $options:vi-VN:
        - bottom_right: Góc dưới bên phải
        - bottom_left: Góc dưới bên trái
        - bottom_center: Chính giữa phía dưới
        - top_left: Góc trên bên trái
        - top_right: Góc trên bên phải
        - middle_left: Giữa mép bên trái
        - middle_right: Giữa mép bên phải
    - marginXPercent: 3
      $name: Horizontal margin X (1 - 45%)
      $name:vi-VN: Khoảng cách lề ngang X (1 - 45%)
    - marginYPercent: 3
      $name: Vertical margin Y (1 - 45%)
      $name:vi-VN: Khoảng cách lề dọc Y (1 - 45%)
  $name: E. Personal Watermark / Signature
  $name:vi-VN: E. Dòng chữ ký / Thông tin liên hệ (Watermark)
  $description: Rendered on both static images and live videos/GIFs with customizable typography and effects.
  $description:vi-VN: Hiển thị trên cả Ảnh tĩnh lẫn Video/GIF động với đầy đủ hiệu ứng chữ.

- quotes:
    - enableQuotes: true
      $name: Enable random Quotes / Proverbs overlay
      $name:vi-VN: Bật hiển thị Câu nói hay / Ca dao / Tục ngữ
      $description: Automatically picks a non-repeating quote to overlay on both static images and live videos/GIFs.
      $description:vi-VN: Tự động chọn ngẫu nhiên câu nói tiếng Việt ý nghĩa vẽ lên cả Ảnh tĩnh lẫn Video/GIF động.
    - sourceMode: builtin
      $name: Quote source
      $name:vi-VN: Nguồn câu nói
      $options:
        - builtin: Built-in Vietnamese quotes & proverbs (80 items)
        - custom_file: Custom UTF-8 .txt file only (any language)
        - both: Combine built-in library and custom .txt file
      $options:vi-VN:
        - builtin: Kho câu nói tiếng Việt tích hợp sẵn (80 câu)
        - custom_file: Chỉ dùng file .txt cá nhân bên dưới
        - both: Kết hợp cả kho tích hợp sẵn và file .txt
    - category: all
      $name: Built-in quote category
      $name:vi-VN: Chủ đề câu nói
      $options:
        - all: All categories (Random mix)
        - ca_dao_tuc_ngu: Vietnamese Folk Verses & Proverbs (Ca dao & Tục ngữ)
        - dao_ly_song: Mindfulness & Life Philosophy (Đạo lý sống)
        - dong_luc: Motivation & Discipline (Động lực & Kỷ luật)
        - danh_ngon: Famous Quotes (Danh ngôn bất hủ)
      $options:vi-VN:
        - all: Tất cả chủ đề (Tổng hợp ngẫu nhiên)
        - ca_dao_tuc_ngu: Ca dao & Tục ngữ Việt Nam
        - dao_ly_song: Đạo lý sống & Tĩnh tâm
        - dong_luc: Động lực, Kỷ luật & Trưởng thành
        - danh_ngon: Danh ngôn bất hủ (Bản tiếng Việt)
    - customQuotesFile: ""
      $name: Custom UTF-8 .txt quotes file (Optional)
      $name:vi-VN: File .txt chứa câu nói riêng (Tùy chọn)
      $description: >-
        Path to a UTF-8 .txt file (one quote per line). Use \n for line breaks and | to separate the author name.
      $description:vi-VN: >-
        File .txt UTF-8 (mỗi dòng 1 câu). Dùng \n để xuống dòng lục bát và dấu | để tách tên tác giả.
    - showAuthor: true
      $name: Show author / source line
      $name:vi-VN: Hiển thị tên tác giả / nguồn
    - fontFamily: Georgia
      $name: Quote font
      $name:vi-VN: Font câu nói
      $options:
        - Georgia: Georgia (Poetic serif - Recommended)
        - Cambria: Cambria (Elegant serif)
        - Times New Roman: Times New Roman (Traditional)
        - Segoe UI: Segoe UI (Clean modern)
        - Segoe UI Variable Display: Segoe UI Variable Display (Win 11 style)
        - Cascadia Code: Cascadia Code (Monospace)
        - Tahoma: Tahoma (Compact)
        - Calibri: Calibri (Light sans-serif)
        - custom: Custom font (enter below)
      $options:vi-VN:
        - Georgia: Georgia (Chất thơ, cổ điển - Khuyến nghị)
        - Cambria: Cambria (Serif thanh lịch, tiếng Việt đẹp)
        - Times New Roman: Times New Roman (Truyền thống)
        - Segoe UI: Segoe UI (Hiện đại, rõ ràng)
        - Segoe UI Variable Display: Segoe UI Variable Display (Chuẩn Win 11)
        - Cascadia Code: Cascadia Code (Phong cách lập trình)
        - Tahoma: Tahoma (Gọn gàng)
        - Calibri: Calibri (Nhẹ nhàng)
        - custom: Font tùy chỉnh (Nhập ở ô bên dưới)
    - customFont: ""
      $name: Custom quote font name
      $name:vi-VN: Tên font tùy chỉnh cho câu nói
    - fontStyle: italic
      $name: Quote font style
      $name:vi-VN: Kiểu chữ câu nói
      $options:
        - italic: Italic (Recommended)
        - regular: Regular
        - bold: Bold
        - bold_italic: Bold Italic
      $options:vi-VN:
        - italic: In nghiêng (Italic - Thanh lịch)
        - regular: Thường (Regular)
        - bold: In đậm (Bold)
        - bold_italic: Đậm + Nghiêng (Bold Italic)
    - fontSize: 28
      $name: Quote font size (10 - 120)
      $name:vi-VN: Cỡ chữ câu nói (10 - 120)
    - color: "#F8F4EC"
      $name: Quote color (Hex)
      $name:vi-VN: Màu chữ câu nói (Mã Hex)
    - opacityPercent: 92
      $name: Quote opacity (20 - 100%)
      $name:vi-VN: Độ rõ / Độ mờ câu nói (20 - 100%)
    - effect: drop_shadow
      $name: Quote text effect
      $name:vi-VN: Hiệu ứng chữ câu nói
      $options:
        - drop_shadow: Drop Shadow
        - glass_pill: Frosted Glass Card
        - outline: Stroke Outline
        - glow: Soft Dark Glow
        - neon_glow: Neon Glow
        - none: None (plain text)
      $options:vi-VN:
        - drop_shadow: Bóng đổ mềm (Drop Shadow)
        - glass_pill: Khung kính mờ bo góc (Frosted Glass Card)
        - outline: Viền chữ sắc nét (Stroke Outline)
        - glow: Hào quang nền tối dịu (Soft Glow)
        - neon_glow: Phát sáng Neon theo màu chữ (Neon Glow)
        - none: Không hiệu ứng (Chữ trơn)
    - position: bottom_center
      $name: Quote position
      $name:vi-VN: Vị trí hiển thị câu nói
      $options:
        - bottom_center: Bottom Center (balanced below clock)
        - below_clock: Directly below the clock
        - center: Center of screen
        - bottom_left: Bottom Left
        - bottom_right: Bottom Right
        - top_left: Top Left
        - top_right: Top Right
      $options:vi-VN:
        - bottom_center: Chính giữa phía dưới (Cân đối với đồng hồ)
        - below_clock: Ngay phía dưới đồng hồ
        - center: Chính giữa màn hình
        - bottom_left: Góc dưới bên trái
        - bottom_right: Góc dưới bên phải
        - top_left: Góc trên bên trái
        - top_right: Góc trên bên phải
    - marginXPercent: 8
      $name: Horizontal margin X (2 - 40%)
      $name:vi-VN: Lề ngang X (2 - 40%)
    - marginYPercent: 10
      $name: Vertical margin Y (2 - 45%)
      $name:vi-VN: Lề dọc Y (2 - 45%)
    - maxWidthPercent: 70
      $name: Maximum text block width (30 - 95%)
      $name:vi-VN: Độ rộng tối đa vùng câu nói (30 - 95%)
  $name: F. Random Quotes & Proverbs
  $name:vi-VN: F. Câu nói hay, Ca dao, Tục ngữ & Đạo lý tiếng Việt
  $description: Curated Vietnamese quotes & proverbs plus custom UTF-8 .txt support with Shuffle Bag rotation.
  $description:vi-VN: Kho câu nói ý nghĩa tự động thay đổi không lặp lại.

- preview:
    - enabled: false
      $name: Open Live Preview window automatically
      $name:vi-VN: Tự động mở cửa sổ Xem trước (Preview)
      $description: Shows a live desktop preview of your static image or live video/GIF with watermark, quote, and real Lock Screen clock overlay.
      $description:vi-VN: Hiển thị cửa sổ xem trước trực tiếp Ảnh tĩnh hoặc Video/GIF kèm Chữ ký, Câu nói và Đồng hồ Lock Screen ngay trên Desktop.
    - trayIcon: true
      $name: Show Preview icon in System Tray
      $name:vi-VN: Hiện biểu tượng Preview ở khay hệ thống (System Tray)
      $description: Left-click the tray icon to quickly toggle the Preview window.
      $description:vi-VN: Bấm chuột trái vào icon dưới khay hệ thống để bật/tắt cửa sổ Preview nhanh.
    - hotkey: "Ctrl+Alt+P"
      $name: Preview toggle hotkey
      $name:vi-VN: Phím tắt bật/tắt cửa sổ Preview
      $description: Example Ctrl+Alt+P or Ctrl+Shift+L (leave blank to disable).
      $description:vi-VN: Ví dụ Ctrl+Alt+P, Ctrl+Shift+L (để trống nếu không dùng phím tắt).
    - alwaysOnTop: true
      $name: Keep Preview window always on top
      $name:vi-VN: Luôn nổi trên cùng (Always on top)
    - showOverlay: true
      $name: Overlay real Lock Screen clock (captured from LockApp.exe)
      $name:vi-VN: Phủ mẫu đồng hồ Lock Screen thật (từ LockApp.exe)
      $description: Lock your PC once (Win+L) and wait ~5 s to capture your real Windows 11 clock layout for accurate positioning.
      $description:vi-VN: Khóa máy 1 lần (Win+L) và đợi ~5 giây để chụp đồng hồ Windows 11 thật phủ lên cửa sổ Preview giúp căn vị trí chữ cực chuẩn.
  $name: G. Live Preview Window
  $name:vi-VN: G. Cửa sổ Xem trước trực tiếp (Live Preview)
  $description: Visually tune fonts, colors, positions, and effects without locking your PC repeatedly.
  $description:vi-VN: Tinh chỉnh font, màu, vị trí chữ và hiệu ứng trực quan không cần khóa máy liên tục.

- tweaks:
    - hideLockScreenFacts: true
      $name: Hide Lock Screen fun facts, tips & suggestions (HKCU)
      $name:vi-VN: Ẩn Fun facts, tips & gợi ý quảng cáo (HKCU)
    - hideWidgets: false
      $name: Hide Lock Screen widgets (HKCU)
      $name:vi-VN: Ẩn các thẻ Widget trên màn hình khóa (HKCU)
    - hideEmailOnLogon: false
      $name: Hide Microsoft account email on sign-in screen (requires HKLM policy access)
      $name:vi-VN: Ẩn địa chỉ Email trên màn hình đăng nhập (cần quyền HKLM)
    - skipLockScreen: false
      $name: Skip Lock Screen entirely (only applied when enabled; requires HKLM policy access)
      $name:vi-VN: Bỏ qua màn hình khóa (Chỉ áp dụng khi bật, cần quyền HKLM)
    - debugLog: false
      $name: Write detailed debug.log in mod storage folder
      $name:vi-VN: Ghi file debug.log chi tiết trong thư mục lưu trữ Mod
  $name: H. Lock Screen Cleanup, Privacy & Debug
  $name:vi-VN: H. Làm sạch giao diện, Quyền riêng tư & Debug
  $description: Registry tweaks for a cleaner Windows 11 Lock Screen and optional debug logging.
  $description:vi-VN: Tinh chỉnh Registry Lock Screen và tùy chọn ghi nhật ký lỗi.
*/
// ==/WindhawkModSettings==

#define NOMINMAX

#include <algorithm>
using std::max;
using std::min;

#include <windows.h>
#include <objidl.h>
#include <unknwn.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <shlwapi.h>
#include <uxtheme.h>
#include <wtsapi32.h>

#undef GetCurrentTime
#include <timeapi.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mmreg.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <wincodec.h>
#include <d3d11_4.h>

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cwchar>
#include <cwctype>
#include <memory>
#include <mutex>
#include <random>
#include <string>
#include <vector>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>

namespace Xaml = winrt::Windows::UI::Xaml;

// ============================================================================
// Minimal RAII COM Pointer & Shared Helpers
// ============================================================================
template <typename T>
class ComPtr {
public:
    ComPtr() noexcept : ptr_(nullptr) {}
    explicit ComPtr(T* p) noexcept : ptr_(p) {}
    ~ComPtr() { Reset(); }

    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;

    ComPtr(ComPtr&& other) noexcept : ptr_(other.ptr_) { other.ptr_ = nullptr; }
    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) {
            Reset();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    void Reset() noexcept {
        if (ptr_) {
            ptr_->Release();
            ptr_ = nullptr;
        }
    }

    T* Get() const noexcept { return ptr_; }
    T* operator->() const noexcept { return ptr_; }
    T** Put() noexcept { Reset(); return &ptr_; }
    void** PutVoid() noexcept { Reset(); return reinterpret_cast<void**>(&ptr_); }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }

private:
    T* ptr_;
};

template <class T>
static void SafeRelease(T*& p) {
    if (p) {
        p->Release();
        p = nullptr;
    }
}

struct IBufferByteAccess : ::IUnknown {
    virtual HRESULT __stdcall Buffer(uint8_t** value) = 0;
};

static const GUID kIidBufferByteAccess = {
    0x905a0fef, 0xbc53, 0x11df, {0x8c, 0x49, 0x00, 0x1e, 0x4f, 0xc6, 0x86, 0xda}
};
static const GUID kGuidNull = {0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0}};
static const GUID kCLSID_WICImagingFactory = {
    0xCACAF262, 0x9370, 0x4615, {0xA1, 0x3B, 0x9F, 0x55, 0x39, 0xDA, 0x4C, 0x0A}
};
static const GUID kIID_IWICImagingFactory = {
    0xEC5EC8A9, 0xC395, 0x4314, {0x9C, 0x77, 0x54, 0xD7, 0xA9, 0x35, 0xFF, 0x70}
};
static const GUID kGUID_WICPixelFormat32bppBGRA = {
    0x6FDDC324, 0x4E03, 0x4BFE, {0xB1, 0x85, 0x3D, 0x77, 0x76, 0x8D, 0xC9, 0x0F}
};
static const GUID kGUID_WICPixelFormat32bppPBGRA = {
    0x6FDDC324, 0x4E03, 0x4BFE, {0xB1, 0x85, 0x3D, 0x77, 0x76, 0x8D, 0xC9, 0x10}
};
static const GUID kEncoderQualityGuid = {
    0x1D5BE4B5, 0xFA4A, 0x452D, {0x9C, 0xDD, 0x5D, 0xB3, 0x51, 0x05, 0xE7, 0xEB}
};
static const CLSID kClsidMMDeviceEnumerator = {
    0xBCDE0395, 0xE52F, 0x467C, {0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E}
};

// ============================================================================
// Self-contained WinRT LockScreen ABI (for explorer.exe static image setting)
// ============================================================================
namespace WinRtLockAbi {

using HSTRING_HANDLE = void*;

enum AsyncStatus : int32_t { Started = 0, Completed = 1, Canceled = 2, Error = 3 };
enum RoInitType : int32_t { RO_INIT_ST = 0, RO_INIT_MT = 1 };
enum BsosOptions : int32_t { BSOS_DEFAULT_VAL = 0 };

struct IInspectableAbi : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetIids(ULONG*, GUID**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING_HANDLE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetTrustLevel(int32_t*) = 0;
};

struct IAsyncInfoAbi : public IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE get_Id(uint32_t*) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Status(AsyncStatus*) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ErrorCode(HRESULT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Cancel() = 0;
    virtual HRESULT STDMETHODCALLTYPE Close() = 0;
};

struct IAsyncActionAbi : public IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE put_Completed(IUnknown*) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Completed(IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetResults() = 0;
};

struct ILockScreenStaticsAbi : public IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE get_OriginalImageFile(IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetImageStream(IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetImageFileAsync(IUnknown*, IAsyncActionAbi**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetImageStreamAsync(IUnknown*, IAsyncActionAbi**) = 0;
};

static const GUID IID_ILockScreenStatics = {
    0x3EE9D3AD, 0xB607, 0x40AE, {0xB4, 0x26, 0x76, 0x31, 0xD9, 0x82, 0x12, 0x69}
};
static const GUID IID_IAsyncInfo = {
    0x00000036, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}
};
static const GUID IID_IRandomAccessStream = {
    0x905A0FE1, 0xBC53, 0x11DF, {0x8C, 0x49, 0x00, 0x1E, 0x4F, 0xC6, 0x86, 0xDA}
};

using PfnRoInitialize = HRESULT(WINAPI*)(RoInitType);
using PfnRoUninitialize = void(WINAPI*)();
using PfnRoGetActivationFactory = HRESULT(WINAPI*)(HSTRING_HANDLE, REFIID, void**);
using PfnWindowsCreateString = HRESULT(WINAPI*)(LPCWSTR, UINT32, HSTRING_HANDLE*);
using PfnWindowsDeleteString = HRESULT(WINAPI*)(HSTRING_HANDLE);
using PfnCreateRandomAccessStreamOverStream =
    HRESULT(STDAPICALLTYPE*)(IStream*, BsosOptions, REFIID, void**);

}  // namespace WinRtLockAbi

// ============================================================================
// Process Roles, Storage Paths & Unified Logging
// ============================================================================
enum class ProcessRole {
    Unknown,
    Explorer,
    LogonUI,
    LockApp,
    PreviewTool,
    ToolLauncher,
};

static ProcessRole g_role = ProcessRole::Unknown;
static bool g_debugLog = false;
static SRWLOCK g_logLock = SRWLOCK_INIT;
static wchar_t g_storageDir[MAX_PATH] = L"";
static wchar_t g_logPath[MAX_PATH] = L"";
static wchar_t g_lastFrameFile[MAX_PATH] = L"";
static wchar_t g_lastFrameTmp[MAX_PATH] = L"";
static wchar_t g_overlayFile[MAX_PATH] = L"";
static wchar_t g_overlayTmp[MAX_PATH] = L"";

static bool InitStoragePaths() {
    if (Wh_GetModStoragePath(g_storageDir, MAX_PATH) == 0 || !g_storageDir[0]) {
        wchar_t tempDir[MAX_PATH] = {};
        DWORD len = GetTempPathW(MAX_PATH, tempDir);
        if (len > 0 && len < MAX_PATH - 24) {
            _snwprintf(g_storageDir, MAX_PATH - 1, L"%lsLaoTruLockscreen", tempDir);
        } else {
            lstrcpynW(g_storageDir, L"C:\\Windows\\Temp\\LaoTruLockscreen", MAX_PATH);
        }
    }
    size_t n = wcslen(g_storageDir);
    while (n > 3 && g_storageDir[n - 1] == L'\\') {
        g_storageDir[--n] = 0;
    }
    CreateDirectoryW(g_storageDir, nullptr);
    _snwprintf(g_logPath, MAX_PATH - 1, L"%ls\\debug.log", g_storageDir);
    _snwprintf(g_lastFrameFile, MAX_PATH - 1, L"%ls\\last.bgra", g_storageDir);
    _snwprintf(g_lastFrameTmp, MAX_PATH - 1, L"%ls\\last.tmp", g_storageDir);
    _snwprintf(g_overlayFile, MAX_PATH - 1, L"%ls\\overlay.bgra", g_storageDir);
    _snwprintf(g_overlayTmp, MAX_PATH - 1, L"%ls\\overlay.tmp", g_storageDir);
    return g_storageDir[0] != 0;
}

static void FileLog(const wchar_t* fmt, ...) {
    wchar_t msg[1024];
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf(msg, 1023, fmt, ap);
    va_end(ap);
    msg[1023] = 0;

    Wh_Log(L"%ls", msg);
    if (!g_debugLog || !g_logPath[0]) return;

    SYSTEMTIME st{};
    GetLocalTime(&st);
    wchar_t line[1200];
    _snwprintf(line, 1199, L"%02d:%02d:%02d.%03d up=%llus pid=%lu %ls\r\n",
               st.wHour, st.wMinute, st.wSecond, st.wMilliseconds,
               GetTickCount64() / 1000, GetCurrentProcessId(), msg);
    line[1199] = 0;

    char u8[3000];
    int n = WideCharToMultiByte(CP_UTF8, 0, line, -1, u8, sizeof(u8), nullptr, nullptr);
    if (n <= 1) return;

    AcquireSRWLockExclusive(&g_logLock);
    CreateDirectoryW(g_storageDir, nullptr);
    WIN32_FILE_ATTRIBUTE_DATA fa{};
    if (GetFileAttributesExW(g_logPath, GetFileExInfoStandard, &fa) &&
        (fa.nFileSizeHigh || fa.nFileSizeLow > 2 * 1024 * 1024)) {
        DeleteFileW(g_logPath);
    }
    HANDLE f = CreateFileW(g_logPath, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f != INVALID_HANDLE_VALUE) {
        DWORD w = 0;
        WriteFile(f, u8, static_cast<DWORD>(n - 1), &w, nullptr);
        CloseHandle(f);
    }
    ReleaseSRWLockExclusive(&g_logLock);
}

static double NowMs() {
    static LARGE_INTEGER f = {};
    if (!f.QuadPart) QueryPerformanceFrequency(&f);
    LARGE_INTEGER c{};
    QueryPerformanceCounter(&c);
    return static_cast<double>(c.QuadPart) * 1000.0 / static_cast<double>(f.QuadPart);
}

// ============================================================================
// Enums & Unified Settings Structures
// ============================================================================
enum class TriggerMode { SessionLockUnlock, Interval, Both };
enum class IntervalUnit { Minutes, Hours, Days };
enum FitMode { kFitCover = 0, kFitFill, kFitFit, kFitCenter };
enum class TextPosition {
    TopLeft, TopRight, BelowClock, Center, MiddleLeft, MiddleRight,
    BottomLeft, BottomCenter, BottomRight,
};
enum class TextEffect { None, DropShadow, Outline, Glow, NeonGlow, GlassPill };
enum class QuoteSourceMode { Builtin, CustomFile, Both };
enum class QuoteCategory { All, CaDaoTucNgu, DaoLySong, DongLuc, DanhNgon };

struct RgbColor {
    BYTE r = 255, g = 255, b = 255;
    bool operator==(const RgbColor& o) const noexcept { return r == o.r && g == o.g && b == o.b; }
    bool operator!=(const RgbColor& o) const noexcept { return !(*this == o); }
};

struct ColorGradingSettings {
    int dim = 0;         // 0..90
    int hue = 0;         // -180..180
    int saturation = 100;// 0..300
    int brightness = 0;  // -100..100
    int contrast = 100;  // 25..300
    int gamma = 100;     // 20..300

    bool operator==(const ColorGradingSettings& o) const noexcept {
        return dim == o.dim && hue == o.hue && saturation == o.saturation &&
               brightness == o.brightness && contrast == o.contrast && gamma == o.gamma;
    }
    bool operator!=(const ColorGradingSettings& o) const noexcept { return !(*this == o); }
};

struct ColorFilterRuntime {
    int m[9] = {};
    uint8_t lut[256] = {};
    bool identity = true;
    bool lutOnly = true;

    void Build(const ColorGradingSettings& cg) {
        lutOnly = (cg.hue == 0 && cg.saturation == 100);
        identity = (cg.hue == 0 && cg.saturation == 100 && cg.brightness == 0 &&
                    cg.contrast == 100 && cg.gamma == 100 && cg.dim == 0);

        double a = cg.hue * 3.14159265358979323846 / 180.0;
        double c = std::cos(a), s = std::sin(a);
        double H[3][3] = {
            {0.213 + c * 0.787 - s * 0.213, 0.715 - c * 0.715 - s * 0.715, 0.072 - c * 0.072 + s * 0.928},
            {0.213 - c * 0.213 + s * 0.143, 0.715 + c * 0.285 + s * 0.140, 0.072 - c * 0.072 - s * 0.283},
            {0.213 - c * 0.213 - s * 0.787, 0.715 - c * 0.715 + s * 0.715, 0.072 + c * 0.928 + s * 0.072}
        };
        double lum[3] = {0.213, 0.715, 0.072};
        double sv = cg.saturation / 100.0;
        double S[3][3];
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                S[i][j] = (1.0 - sv) * lum[j] + (i == j ? sv : 0.0);

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                double v = 0.0;
                for (int k = 0; k < 3; k++) v += S[i][k] * H[k][j];
                m[i * 3 + j] = static_cast<int>(std::lround(v * 256.0));
            }
        }

        double contrast = cg.contrast / 100.0;
        double bright = cg.brightness / 100.0;
        double gamma = cg.gamma / 100.0;
        double dimScale = 1.0 - cg.dim / 100.0;
        for (int i = 0; i < 256; i++) {
            double x = i / 255.0;
            x = (x - 0.5) * contrast + 0.5 + bright;
            x = std::clamp(x, 0.0, 1.0);
            x = std::pow(x, 1.0 / gamma) * dimScale;
            lut[i] = static_cast<uint8_t>(std::clamp(static_cast<int>(std::lround(x * 255.0)), 0, 255));
        }
    }

    inline uint32_t FxMatrix(uint32_t p) const noexcept {
        int r = (p >> 16) & 255, g = (p >> 8) & 255, b = p & 255;
        int nr = std::clamp((m[0] * r + m[1] * g + m[2] * b) >> 8, 0, 255);
        int ng = std::clamp((m[3] * r + m[4] * g + m[5] * b) >> 8, 0, 255);
        int nb = std::clamp((m[6] * r + m[7] * g + m[8] * b) >> 8, 0, 255);
        return 0xFF000000u | (static_cast<uint32_t>(lut[nr]) << 16) |
               (static_cast<uint32_t>(lut[ng]) << 8) | lut[nb];
    }

    inline uint32_t FxLut(uint32_t p) const noexcept {
        return 0xFF000000u | (static_cast<uint32_t>(lut[(p >> 16) & 255]) << 16) |
               (static_cast<uint32_t>(lut[(p >> 8) & 255]) << 8) | lut[p & 255];
    }

    void ApplyInPlace(uint32_t* px, size_t n, bool keepPureBlack) const noexcept {
        if (identity) return;
        for (size_t i = 0; i < n; i++) {
            uint32_t p = px[i];
            if (keepPureBlack && p == 0xFF000000u) continue;
            px[i] = lutOnly ? FxLut(p) : FxMatrix(p);
        }
    }
};

struct TextStyleSettings {
    std::wstring fontFamily = L"Segoe UI";
    std::wstring customFont;
    INT gdiFontStyle = Gdiplus::FontStyleRegular;
    int fontSize = 22;
    RgbColor color{255, 255, 255};
    int opacityPercent = 90;
    TextEffect effect = TextEffect::DropShadow;
    TextPosition position = TextPosition::BottomRight;
    int marginXPercent = 3;
    int marginYPercent = 3;
    int maxWidthPercent = 70;

    bool operator==(const TextStyleSettings& o) const noexcept {
        return fontFamily == o.fontFamily && customFont == o.customFont &&
               gdiFontStyle == o.gdiFontStyle && fontSize == o.fontSize && color == o.color &&
               opacityPercent == o.opacityPercent && effect == o.effect && position == o.position &&
               marginXPercent == o.marginXPercent && marginYPercent == o.marginYPercent &&
               maxWidthPercent == o.maxWidthPercent;
    }
    bool operator!=(const TextStyleSettings& o) const noexcept { return !(*this == o); }
};

struct LiveSettings {
    bool enabled = false;
    std::wstring videoPath;
    int folderOrder = 0; // 0 random, 1 sequential, 2 fixed
    int fitMode = kFitCover;
    int speed = 100;
    int audioVolume = 0;
    int renderWidth = 1280;
    bool hwDecode = true;
    bool bootStillMode = true;
    DWORD bootStillMs = 180000;
    bool playOnPasswordScreen = true;
    bool showOnShutdown = false;
    DWORD idlePauseMs = 0;
    int lowBatteryPercent = 20;
    int lowBatteryLevel = 2; // 0 off, 1 light, 2 balanced, 3 maximum
    bool lowBatteryOnAC = false;
    bool paused = false;
};

struct PreviewSettings {
    bool enabled = false;
    bool trayIcon = true;
    std::wstring hotkey = L"Ctrl+Alt+P";
    bool alwaysOnTop = true;
    bool showOverlay = true;
};

struct ModSettings {
    // A. Static source
    std::wstring imageFolder;
    bool includeSubfolders = true;
    bool onlyLandscape = true;
    bool timeBasedFolders = false;

    // B. Static triggers
    TriggerMode triggerMode = TriggerMode::Both;
    int intervalValue = 30;
    IntervalUnit intervalUnit = IntervalUnit::Minutes;
    bool changeOnStartup = true;

    // C. Live video/GIF
    LiveSettings live;

    // D. Processing & Color Grading
    bool enableImageProcessing = true;
    bool autoDimClockArea = true;
    ColorGradingSettings color;

    // E. Watermark
    std::wstring watermarkText;
    TextStyleSettings watermarkStyle;

    // F. Quotes
    bool enableQuotes = true;
    QuoteSourceMode quoteSourceMode = QuoteSourceMode::Builtin;
    QuoteCategory quoteCategory = QuoteCategory::All;
    std::wstring customQuotesFile;
    bool showQuoteAuthor = true;
    TextStyleSettings quoteStyle;

    // G. Preview
    PreviewSettings preview;

    // H. Tweaks & Debug
    bool hideLockScreenFacts = true;
    bool hideWidgets = false;
    bool hideEmailOnLogon = false;
    bool skipLockScreen = false;
    bool debugLog = false;
};

// ============================================================================
// Built-in Vietnamese Quotes Library (80 curated items across 4 categories)
// ============================================================================
struct QuoteEntry {
    QuoteCategory category;
    std::wstring text;
    std::wstring author;
};

struct BuiltinQuoteLiteral {
    QuoteCategory category;
    const wchar_t* text;
    const wchar_t* author;
};

static const BuiltinQuoteLiteral kBuiltinQuotes[] = {
    // --- Ca dao & Tục ngữ Việt Nam ---
    {QuoteCategory::CaDaoTucNgu, L"Có công mài sắt, có ngày nên kim.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Uống nước nhớ nguồn, ăn quả nhớ kẻ trồng cây.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Lửa thử vàng, gian nan thử sức.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Đi một ngày đàng, học một sàng khôn.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Một cây làm chẳng nên non,\nBa cây chụm lại nên hòn núi cao.", L"Ca dao Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Nhiễu điều phủ lấy giá gương,\nNgười trong một nước phải thương nhau cùng.", L"Ca dao Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Công cha như núi Thái Sơn,\nNghĩa mẹ như nước trong nguồn chảy ra.", L"Ca dao Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Lời nói chẳng mất tiền mua,\nLựa lời mà nói cho vừa lòng nhau.", L"Ca dao Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Thất bại là mẹ thành công.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Chớ thấy sóng cả mà ngã tay chèo.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Tốt gỗ hơn tốt nước sơn,\nXấu người đẹp nết còn hơn đẹp người.", L"Ca dao Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Đói cho sạch, rách cho thơm.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Kiến tha lâu cũng đầy tổ.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Học thầy không tày học bạn.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Gần mực thì đen, gần đèn thì rạng.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Ở hiền gặp lành, gieo nhân nào gặt quả nấy.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Lá lành đùm lá rách.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Trăm hay không bằng tay quen.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Bầu ơi thương lấy bí cùng,\nTuy rằng khác giống nhưng chung một giàn.", L"Ca dao Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Trong đầm gì đẹp bằng sen,\nLá xanh bông trắng lại chen nhị vàng.", L"Ca dao Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Cần cù bù thông minh.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Một nụ cười bằng mười thang thuốc bổ.", L"Tục ngữ Việt Nam"},
    {QuoteCategory::CaDaoTucNgu, L"Biết người biết ta, trăm trận trăm thắng.", L"Tục ngữ"},
    {QuoteCategory::CaDaoTucNgu, L"Đường đi khó, không khó vì ngăn sông cách núi,\nMà khó vì lòng người ngại núi e sông.", L"Nguyễn Bá Học"},

    // --- Đạo lý sống & Tĩnh tâm ---
    {QuoteCategory::DaoLySong, L"Tâm tĩnh thì trí sáng, lòng an thì vạn sự hanh thông.", L"Đạo lý sống"},
    {QuoteCategory::DaoLySong, L"Biết đủ là giàu, biết dừng là khôn, biết buông là nhẹ.", L"Đạo lý sống"},
    {QuoteCategory::DaoLySong, L"Nước sâu chảy chậm, người sâu nói ít.", L"Triết lý sống"},
    {QuoteCategory::DaoLySong, L"Bông lúa chín là bông lúa cúi đầu.", L"Đạo lý sống"},
    {QuoteCategory::DaoLySong, L"Sống chậm lại, nghĩ khác đi và yêu thương nhiều hơn.", L"Tĩnh tâm"},
    {QuoteCategory::DaoLySong, L"Khi tâm không loạn, gió thổi qua cũng hóa thành nhạc.", L"Tĩnh tâm"},
    {QuoteCategory::DaoLySong, L"Đừng so sánh hành trình của mình với đích đến của người khác.", L"Triết lý sống"},
    {QuoteCategory::DaoLySong, L"Tha thứ cho người khác cũng là cách trả lại bình yên cho chính mình.", L"Đạo lý sống"},
    {QuoteCategory::DaoLySong, L"Càng trưởng thành, người ta càng thích sự bình yên hơn là đúng sai.", L"Triết lý sống"},
    {QuoteCategory::DaoLySong, L"Hạnh phúc không phải là có tất cả, mà là trân trọng những gì đang có.", L"Tĩnh tâm"},
    {QuoteCategory::DaoLySong, L"Nóng giận là bản năng, tĩnh lặng mới là bản lĩnh.", L"Đạo lý sống"},
    {QuoteCategory::DaoLySong, L"Giữ lòng thiện lương, tự khắc gặp được người tử tế.", L"Đạo lý sống"},
    {QuoteCategory::DaoLySong, L"Đừng để những chuyện không đáng làm lu mờ cả một ngày đẹp trời.", L"Tĩnh tâm"},
    {QuoteCategory::DaoLySong, L"Người mạnh mẽ nhất là người làm chủ được chính cảm xúc của mình.", L"Triết lý sống"},
    {QuoteCategory::DaoLySong, L"Cây muốn vững phải cắm rễ sâu, người muốn bền phải tu dưỡng tâm tính.", L"Đạo lý sống"},
    {QuoteCategory::DaoLySong, L"Mỗi ngày thức dậy khỏe mạnh đã là một đặc ân của cuộc đời.", L"Tĩnh tâm"},
    {QuoteCategory::DaoLySong, L"Nhẫn một chút sóng yên gió lặng,\nLùi một bước biển rộng trời cao.", L"Đạo lý sống"},
    {QuoteCategory::DaoLySong, L"Chân thành là con đường ngắn nhất chạm đến trái tim người khác.", L"Đạo lý sống"},
    {QuoteCategory::DaoLySong, L"Quá khứ để học, hiện tại để sống, tương lai để hy vọng.", L"Triết lý sống"},
    {QuoteCategory::DaoLySong, L"Muốn đi nhanh hãy đi một mình, muốn đi xa hãy đi cùng nhau.", L"Triết lý sống"},

    // --- Động lực, Kỷ luật & Trưởng thành ---
    {QuoteCategory::DongLuc, L"Kỷ luật là cây cầu nối giữa mục tiêu và thành tựu.", L"Động lực"},
    {QuoteCategory::DongLuc, L"Không cần quá nhanh, chỉ cần mỗi ngày đều tiến thêm một bước.", L"Động lực"},
    {QuoteCategory::DongLuc, L"Hôm nay cố gắng thêm một chút, ngày mai sẽ bớt đi một phần hối tiếc.", L"Động lực"},
    {QuoteCategory::DongLuc, L"Cách tốt nhất để dự đoán tương lai là tự tay kiến tạo nó.", L"Động lực"},
    {QuoteCategory::DongLuc, L"Áp lực tạo nên kim cương, thử thách tạo nên bản lĩnh.", L"Động lực"},
    {QuoteCategory::DongLuc, L"Đừng chờ có cảm hứng mới làm, hãy làm rồi cảm hứng sẽ đến.", L"Kỷ luật"},
    {QuoteCategory::DongLuc, L"Thói quen nhỏ lặp lại mỗi ngày sẽ tạo nên kỳ tích lớn.", L"Kỷ luật"},
    {QuoteCategory::DongLuc, L"Thời điểm tốt nhất để trồng cây là 20 năm trước;\nthời điểm tốt thứ hai là ngay lúc này.", L"Ngạn ngữ"},
    {QuoteCategory::DongLuc, L"Bạn không cần phải xuất sắc để bắt đầu,\nnhưng phải bắt đầu để trở nên xuất sắc.", L"Động lực"},
    {QuoteCategory::DongLuc, L"Khi muốn bỏ cuộc, hãy nhớ lại lý do khiến bạn bắt đầu.", L"Động lực"},
    {QuoteCategory::DongLuc, L"Sự tập trung là siêu năng lực trong một thế giới đầy xao nhãng.", L"Kỷ luật"},
    {QuoteCategory::DongLuc, L"Người thành công làm những việc đúng đắn ngay cả khi không có tâm trạng.", L"Kỷ luật"},
    {QuoteCategory::DongLuc, L"Mọi chuyên gia đều từng là người mới bắt đầu.", L"Trưởng thành"},
    {QuoteCategory::DongLuc, L"Thay vì than phiền bóng tối, hãy tự thắp lên một ngọn nến.", L"Động lực"},
    {QuoteCategory::DongLuc, L"Kết quả không tự đến từ ước muốn, mà đến từ hành động bền bỉ.", L"Kỷ luật"},
    {QuoteCategory::DongLuc, L"Giới hạn lớn nhất của con người thường nằm ở chính suy nghĩ của họ.", L"Trưởng thành"},
    {QuoteCategory::DongLuc, L"Đầu tư vào tri thức luôn mang lại lợi nhuận cao nhất.", L"Benjamin Franklin"},
    {QuoteCategory::DongLuc, L"Hãy làm việc trong thầm lặng và để thành quả tự lên tiếng.", L"Kỷ luật"},

    // --- Danh ngôn bất hủ ---
    {QuoteCategory::DanhNgon, L"Việc nhân nghĩa cốt ở yên dân.", L"Nguyễn Trãi"},
    {QuoteCategory::DanhNgon, L"Không có việc gì khó, chỉ sợ lòng không bền.", L"Hồ Chí Minh"},
    {QuoteCategory::DanhNgon, L"Chữ tâm kia mới bằng ba chữ tài.", L"Nguyễn Du"},
    {QuoteCategory::DanhNgon, L"Hành trình vạn dặm bắt đầu từ một bước chân.", L"Lão Tử"},
    {QuoteCategory::DanhNgon, L"Học mà không suy nghĩ thì uổng công,\nsuy nghĩ mà không học thì nguy hiểm.", L"Khổng Tử"},
    {QuoteCategory::DanhNgon, L"Chất lượng cuộc sống của bạn phụ thuộc vào chất lượng những suy nghĩ của bạn.", L"Marcus Aurelius"},
    {QuoteCategory::DanhNgon, L"Không phải vì việc khó mà ta không dám làm,\nmà vì ta không dám làm nên việc mới khó.", L"Seneca"},
    {QuoteCategory::DanhNgon, L"Giữa mùa đông giá lạnh, tôi nhận ra trong mình có một mùa hạ bất diệt.", L"Albert Camus"},
    {QuoteCategory::DanhNgon, L"Sự giản đơn là đỉnh cao của sự tinh tế.", L"Leonardo da Vinci"},
    {QuoteCategory::DanhNgon, L"Tri thức là sức mạnh, nhưng nhân cách mới là thước đo giá trị con người.", L"Danh ngôn"},
    {QuoteCategory::DanhNgon, L"Hãy sống như thể ngày mai bạn sẽ chết,\nvà học như thể bạn sẽ sống mãi mãi.", L"Mahatma Gandhi"},
    {QuoteCategory::DanhNgon, L"Trong khó khăn luôn ẩn chứa cơ hội.", L"Albert Einstein"},
    {QuoteCategory::DanhNgon, L"Biết mình không biết gì, đó mới là sự khởi đầu của trí tuệ.", L"Socrates"},
    {QuoteCategory::DanhNgon, L"Đừng đếm những ngày đã qua, hãy làm cho mỗi ngày đều đáng sống.", L"Muhammad Ali"},
    {QuoteCategory::DanhNgon, L"Một cuốn sách hay là người bạn trung thành nhất suốt cuộc đời.", L"Danh ngôn"},
    {QuoteCategory::DanhNgon, L"Thời gian là tài sản quý giá nhất, một khi đã mất đi sẽ không thể lấy lại.", L"Danh ngôn"},
    {QuoteCategory::DanhNgon, L"Thay đổi bản thân là bước đầu tiên để thay đổi thế giới.", L"Danh ngôn"},
    {QuoteCategory::DanhNgon, L"Người giàu có thực sự là người có tâm hồn thanh thản.", L"Danh ngôn"},
};

// ============================================================================
// String, Path, Color & Settings Parsing Utilities
// ============================================================================
static std::wstring ReadStringSetting(PCWSTR name) {
    PCWSTR raw = Wh_GetStringSetting(name);
    std::wstring value = raw ? raw : L"";
    Wh_FreeStringSetting(raw);
    return value;
}

static std::wstring TrimWhitespace(const std::wstring& s) {
    size_t start = 0;
    while (start < s.size() && std::iswspace(s[start])) ++start;
    size_t end = s.size();
    while (end > start && std::iswspace(s[end - 1])) --end;
    return s.substr(start, end - start);
}

static std::wstring UnescapeNewlines(const std::wstring& s) {
    std::wstring out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == L'\\' && i + 1 < s.size() && s[i + 1] == L'n') {
            out.push_back(L'\n');
            ++i;
        } else {
            out.push_back(s[i]);
        }
    }
    return out;
}

static std::wstring NormalizePath(const std::wstring& rawPath, bool stripTrailingSlash) {
    std::wstring p = TrimWhitespace(rawPath);
    if (p.size() >= 2 && p.front() == L'"' && p.back() == L'"') {
        p = TrimWhitespace(p.substr(1, p.size() - 2));
    }
    if (p.empty()) return p;

    DWORD needed = ExpandEnvironmentStringsW(p.c_str(), nullptr, 0);
    if (needed > 1 && needed < 32768) {
        std::wstring expanded(needed, L'\0');
        DWORD written = ExpandEnvironmentStringsW(p.c_str(), expanded.data(), needed);
        if (written > 0 && written <= needed) {
            expanded.resize(written - 1);
            p = std::move(expanded);
        }
    }

    std::replace(p.begin(), p.end(), L'/', L'\\');
    if (stripTrailingSlash) {
        while (p.size() > 3 && p.back() == L'\\') p.pop_back();
    }
    return p;
}

static std::wstring ToLowerW(std::wstring s) {
    for (wchar_t& ch : s) ch = static_cast<wchar_t>(std::towlower(ch));
    return s;
}

static int HexCharToInt(wchar_t c) {
    if (c >= L'0' && c <= L'9') return c - L'0';
    if (c >= L'a' && c <= L'f') return 10 + (c - L'a');
    if (c >= L'A' && c <= L'F') return 10 + (c - L'A');
    return -1;
}

static RgbColor ParseHexColor(const std::wstring& raw, RgbColor fallback) {
    std::wstring s = TrimWhitespace(raw);
    if (!s.empty() && s.front() == L'#') s.erase(s.begin());
    if (s.size() == 3) {
        int r = HexCharToInt(s[0]), g = HexCharToInt(s[1]), b = HexCharToInt(s[2]);
        if (r >= 0 && g >= 0 && b >= 0) {
            return {static_cast<BYTE>(r * 17), static_cast<BYTE>(g * 17), static_cast<BYTE>(b * 17)};
        }
        return fallback;
    }
    if (s.size() == 6) {
        int r1 = HexCharToInt(s[0]), r2 = HexCharToInt(s[1]);
        int g1 = HexCharToInt(s[2]), g2 = HexCharToInt(s[3]);
        int b1 = HexCharToInt(s[4]), b2 = HexCharToInt(s[5]);
        if (r1 >= 0 && r2 >= 0 && g1 >= 0 && g2 >= 0 && b1 >= 0 && b2 >= 0) {
            return {static_cast<BYTE>((r1 << 4) | r2),
                    static_cast<BYTE>((g1 << 4) | g2),
                    static_cast<BYTE>((b1 << 4) | b2)};
        }
    }
    return fallback;
}

static std::wstring GetFileExtensionLower(const std::wstring& path) {
    size_t dot = path.find_last_of(L'.');
    size_t sep = path.find_last_of(L"\\/");
    if (dot == std::wstring::npos || (sep != std::wstring::npos && dot < sep)) return L"";
    return ToLowerW(path.substr(dot));
}

static bool IsSupportedImageExtension(const std::wstring& extLower) {
    return extLower == L".jpg" || extLower == L".jpeg" || extLower == L".png" ||
           extLower == L".bmp" || extLower == L".webp";
}

static bool IsSupportedVideoExtension(const std::wstring& extLower) {
    return extLower == L".mp4" || extLower == L".m4v" || extLower == L".mov" ||
           extLower == L".wmv" || extLower == L".avi" || extLower == L".mkv" ||
           extLower == L".gif";
}

static bool DirectoryExists(const std::wstring& path) {
    if (path.empty()) return false;
    DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

static bool FileExists(const std::wstring& path) {
    if (path.empty()) return false;
    DWORD attrs = GetFileAttributesW(path.c_str());
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

static uint64_t GetFileLastWriteTime(const std::wstring& path) {
    WIN32_FILE_ATTRIBUTE_DATA fad{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fad)) return 0;
    ULARGE_INTEGER uli{};
    uli.LowPart = fad.ftLastWriteTime.dwLowDateTime;
    uli.HighPart = fad.ftLastWriteTime.dwHighDateTime;
    return uli.QuadPart;
}

static std::wstring JoinPath(const std::wstring& base, const std::wstring& child) {
    if (base.empty()) return child;
    if (base.back() == L'\\') return base + child;
    return base + L"\\" + child;
}

static uint64_t Fnv1a64(const std::wstring& s) {
    uint64_t h = 1469598103934665603ULL;
    for (wchar_t c : s) {
        h ^= static_cast<uint64_t>(c);
        h *= 1099511628211ULL;
    }
    return h;
}

static uint64_t ComputeIntervalMs(const ModSettings& s) {
    uint64_t val = static_cast<uint64_t>(std::max(1, s.intervalValue));
    switch (s.intervalUnit) {
        case IntervalUnit::Minutes: return val * 60ULL * 1000ULL;
        case IntervalUnit::Hours:   return val * 60ULL * 60ULL * 1000ULL;
        case IntervalUnit::Days:    return val * 24ULL * 60ULL * 60ULL * 1000ULL;
    }
    return 30ULL * 60ULL * 1000ULL;
}

static std::wstring GetCurrentTimeBucketFolderName() {
    SYSTEMTIME st{};
    GetLocalTime(&st);
    if (st.wHour >= 5 && st.wHour < 12) return L"Morning";
    if (st.wHour >= 12 && st.wHour < 17) return L"Afternoon";
    if (st.wHour >= 17 && st.wHour < 21) return L"Evening";
    return L"Night";
}

static INT ParseFontStyle(const std::wstring& raw) {
    std::wstring s = ToLowerW(TrimWhitespace(raw));
    if (s == L"bold") return Gdiplus::FontStyleBold;
    if (s == L"italic") return Gdiplus::FontStyleItalic;
    if (s == L"bold_italic") return Gdiplus::FontStyleBoldItalic;
    return Gdiplus::FontStyleRegular;
}

static TextEffect ParseTextEffect(const std::wstring& raw) {
    std::wstring s = ToLowerW(TrimWhitespace(raw));
    if (s == L"none") return TextEffect::None;
    if (s == L"outline") return TextEffect::Outline;
    if (s == L"glow") return TextEffect::Glow;
    if (s == L"neon_glow") return TextEffect::NeonGlow;
    if (s == L"glass_pill") return TextEffect::GlassPill;
    return TextEffect::DropShadow;
}

static TextPosition ParseTextPosition(const std::wstring& raw, TextPosition fallback) {
    std::wstring s = ToLowerW(TrimWhitespace(raw));
    if (s == L"top_left") return TextPosition::TopLeft;
    if (s == L"top_right") return TextPosition::TopRight;
    if (s == L"below_clock") return TextPosition::BelowClock;
    if (s == L"center") return TextPosition::Center;
    if (s == L"middle_left") return TextPosition::MiddleLeft;
    if (s == L"middle_right") return TextPosition::MiddleRight;
    if (s == L"bottom_left") return TextPosition::BottomLeft;
    if (s == L"bottom_center") return TextPosition::BottomCenter;
    if (s == L"bottom_right") return TextPosition::BottomRight;
    return fallback;
}

static ModSettings LoadModSettings() {
    ModSettings s;

    // A. Static Source
    s.imageFolder = NormalizePath(ReadStringSetting(L"source.imageFolder"), true);
    s.includeSubfolders = Wh_GetIntSetting(L"source.includeSubfolders") != 0;
    s.onlyLandscape = Wh_GetIntSetting(L"source.onlyLandscape") != 0;
    s.timeBasedFolders = Wh_GetIntSetting(L"source.timeBasedFolders") != 0;

    // B. Triggers
    std::wstring triggerStr = ToLowerW(ReadStringSetting(L"triggers.triggerMode"));
    if (triggerStr == L"session_lock_unlock") s.triggerMode = TriggerMode::SessionLockUnlock;
    else if (triggerStr == L"interval") s.triggerMode = TriggerMode::Interval;
    else s.triggerMode = TriggerMode::Both;

    s.intervalValue = std::max(1, Wh_GetIntSetting(L"triggers.intervalValue"));
    std::wstring unitStr = ToLowerW(ReadStringSetting(L"triggers.intervalUnit"));
    if (unitStr == L"hours") s.intervalUnit = IntervalUnit::Hours;
    else if (unitStr == L"days") s.intervalUnit = IntervalUnit::Days;
    else s.intervalUnit = IntervalUnit::Minutes;
    s.changeOnStartup = Wh_GetIntSetting(L"triggers.changeOnStartup") != 0;

    // C. Live Video/GIF
    s.live.enabled = Wh_GetIntSetting(L"liveWallpaper.enabled") != 0;
    s.live.videoPath = NormalizePath(ReadStringSetting(L"liveWallpaper.videoPath"), true);

    std::wstring fo = ToLowerW(ReadStringSetting(L"liveWallpaper.folderOrder"));
    if (fo == L"sequential") s.live.folderOrder = 1;
    else if (fo == L"fixed") s.live.folderOrder = 2;
    else s.live.folderOrder = 0;

    std::wstring fm = ToLowerW(ReadStringSetting(L"liveWallpaper.fitMode"));
    if (fm == L"fill") s.live.fitMode = kFitFill;
    else if (fm == L"fit") s.live.fitMode = kFitFit;
    else if (fm == L"center") s.live.fitMode = kFitCenter;
    else s.live.fitMode = kFitCover;

    int spd = Wh_GetIntSetting(L"liveWallpaper.speed");
    s.live.speed = std::clamp(spd > 0 ? spd : 100, 25, 400);
    s.live.audioVolume = std::clamp(Wh_GetIntSetting(L"liveWallpaper.audioVolume"), 0, 100);
    int rw = Wh_GetIntSetting(L"liveWallpaper.renderWidth");
    s.live.renderWidth = std::clamp(rw > 0 ? rw : 1280, 320, 1920);
    s.live.hwDecode = Wh_GetIntSetting(L"liveWallpaper.hwDecode") != 0;

    std::wstring bm = ToLowerW(ReadStringSetting(L"liveWallpaper.bootMode"));
    s.live.bootStillMode = (bm != L"play");
    int bs = Wh_GetIntSetting(L"liveWallpaper.bootStillSeconds");
    s.live.bootStillMs = static_cast<DWORD>(std::clamp(bs > 0 ? bs : 180, 10, 1800)) * 1000u;

    s.live.playOnPasswordScreen = Wh_GetIntSetting(L"liveWallpaper.playOnPasswordScreen") != 0;
    s.live.showOnShutdown = Wh_GetIntSetting(L"liveWallpaper.showOnShutdown") != 0;
    s.live.idlePauseMs =
        static_cast<DWORD>(std::clamp(Wh_GetIntSetting(L"liveWallpaper.idlePauseSeconds"), 0, 86400)) * 1000u;
    s.live.lowBatteryPercent = std::clamp(Wh_GetIntSetting(L"liveWallpaper.lowBatteryPercent"), 0, 100);

    std::wstring ll = ToLowerW(ReadStringSetting(L"liveWallpaper.lowBatteryLevel"));
    if (ll == L"off") s.live.lowBatteryLevel = 0;
    else if (ll == L"light") s.live.lowBatteryLevel = 1;
    else if (ll == L"maximum") s.live.lowBatteryLevel = 3;
    else s.live.lowBatteryLevel = 2;

    s.live.lowBatteryOnAC = Wh_GetIntSetting(L"liveWallpaper.lowBatteryOnAC") != 0;
    s.live.paused = Wh_GetIntSetting(L"liveWallpaper.paused") != 0;

    // D. Processing & Color Grading
    s.enableImageProcessing = Wh_GetIntSetting(L"imageProcessing.enableImageProcessing") != 0;
    s.autoDimClockArea = Wh_GetIntSetting(L"imageProcessing.autoDimClockArea") != 0;
    s.color.dim = std::clamp(Wh_GetIntSetting(L"imageProcessing.globalDimPercent"), 0, 90);
    s.color.hue = std::clamp(Wh_GetIntSetting(L"imageProcessing.hue"), -180, 180);
    int sat = Wh_GetIntSetting(L"imageProcessing.saturation");
    s.color.saturation = std::clamp(sat >= 0 ? sat : 100, 0, 300);
    s.color.brightness = std::clamp(Wh_GetIntSetting(L"imageProcessing.brightness"), -100, 100);
    int con = Wh_GetIntSetting(L"imageProcessing.contrast");
    s.color.contrast = std::clamp(con > 0 ? con : 100, 25, 300);
    int gam = Wh_GetIntSetting(L"imageProcessing.gamma");
    s.color.gamma = std::clamp(gam > 0 ? gam : 100, 20, 300);

    // E. Watermark
    s.watermarkText = UnescapeNewlines(TrimWhitespace(ReadStringSetting(L"watermark.text")));
    s.watermarkStyle.fontFamily = TrimWhitespace(ReadStringSetting(L"watermark.fontFamily"));
    if (s.watermarkStyle.fontFamily.empty()) s.watermarkStyle.fontFamily = L"Cascadia Code";
    s.watermarkStyle.customFont = TrimWhitespace(ReadStringSetting(L"watermark.customFont"));
    s.watermarkStyle.gdiFontStyle = ParseFontStyle(ReadStringSetting(L"watermark.fontStyle"));
    int wmSize = Wh_GetIntSetting(L"watermark.fontSize");
    s.watermarkStyle.fontSize = std::clamp(wmSize > 0 ? wmSize : 22, 8, 120);
    s.watermarkStyle.color = ParseHexColor(ReadStringSetting(L"watermark.color"), {255, 255, 255});
    int wmOpacity = Wh_GetIntSetting(L"watermark.opacityPercent");
    s.watermarkStyle.opacityPercent = std::clamp(wmOpacity > 0 ? wmOpacity : 88, 20, 100);
    s.watermarkStyle.effect = ParseTextEffect(ReadStringSetting(L"watermark.effect"));
    s.watermarkStyle.position =
        ParseTextPosition(ReadStringSetting(L"watermark.position"), TextPosition::BottomRight);
    s.watermarkStyle.marginXPercent = std::clamp(Wh_GetIntSetting(L"watermark.marginXPercent"), 1, 45);
    s.watermarkStyle.marginYPercent = std::clamp(Wh_GetIntSetting(L"watermark.marginYPercent"), 1, 45);
    s.watermarkStyle.maxWidthPercent = 85;

    // F. Quotes
    s.enableQuotes = Wh_GetIntSetting(L"quotes.enableQuotes") != 0;
    std::wstring qSrc = ToLowerW(ReadStringSetting(L"quotes.sourceMode"));
    if (qSrc == L"custom_file") s.quoteSourceMode = QuoteSourceMode::CustomFile;
    else if (qSrc == L"both") s.quoteSourceMode = QuoteSourceMode::Both;
    else s.quoteSourceMode = QuoteSourceMode::Builtin;

    std::wstring qCat = ToLowerW(ReadStringSetting(L"quotes.category"));
    if (qCat == L"ca_dao_tuc_ngu") s.quoteCategory = QuoteCategory::CaDaoTucNgu;
    else if (qCat == L"dao_ly_song") s.quoteCategory = QuoteCategory::DaoLySong;
    else if (qCat == L"dong_luc") s.quoteCategory = QuoteCategory::DongLuc;
    else if (qCat == L"danh_ngon") s.quoteCategory = QuoteCategory::DanhNgon;
    else s.quoteCategory = QuoteCategory::All;

    s.customQuotesFile = NormalizePath(ReadStringSetting(L"quotes.customQuotesFile"), false);
    s.showQuoteAuthor = Wh_GetIntSetting(L"quotes.showAuthor") != 0;

    s.quoteStyle.fontFamily = TrimWhitespace(ReadStringSetting(L"quotes.fontFamily"));
    if (s.quoteStyle.fontFamily.empty()) s.quoteStyle.fontFamily = L"Georgia";
    s.quoteStyle.customFont = TrimWhitespace(ReadStringSetting(L"quotes.customFont"));
    s.quoteStyle.gdiFontStyle = ParseFontStyle(ReadStringSetting(L"quotes.fontStyle"));
    int qSize = Wh_GetIntSetting(L"quotes.fontSize");
    s.quoteStyle.fontSize = std::clamp(qSize > 0 ? qSize : 28, 10, 120);
    s.quoteStyle.color = ParseHexColor(ReadStringSetting(L"quotes.color"), {248, 244, 236});
    int qOpacity = Wh_GetIntSetting(L"quotes.opacityPercent");
    s.quoteStyle.opacityPercent = std::clamp(qOpacity > 0 ? qOpacity : 92, 20, 100);
    s.quoteStyle.effect = ParseTextEffect(ReadStringSetting(L"quotes.effect"));
    s.quoteStyle.position =
        ParseTextPosition(ReadStringSetting(L"quotes.position"), TextPosition::BottomCenter);
    s.quoteStyle.marginXPercent = std::clamp(Wh_GetIntSetting(L"quotes.marginXPercent"), 2, 40);
    s.quoteStyle.marginYPercent = std::clamp(Wh_GetIntSetting(L"quotes.marginYPercent"), 2, 45);
    int qMaxW = Wh_GetIntSetting(L"quotes.maxWidthPercent");
    s.quoteStyle.maxWidthPercent = std::clamp(qMaxW > 0 ? qMaxW : 70, 30, 95);

    // G. Preview
    s.preview.enabled = Wh_GetIntSetting(L"preview.enabled") != 0;
    s.preview.trayIcon = Wh_GetIntSetting(L"preview.trayIcon") != 0;
    s.preview.hotkey = TrimWhitespace(ReadStringSetting(L"preview.hotkey"));
    s.preview.alwaysOnTop = Wh_GetIntSetting(L"preview.alwaysOnTop") != 0;
    s.preview.showOverlay = Wh_GetIntSetting(L"preview.showOverlay") != 0;

    // H. Tweaks & Debug
    s.hideLockScreenFacts = Wh_GetIntSetting(L"tweaks.hideLockScreenFacts") != 0;
    s.hideWidgets = Wh_GetIntSetting(L"tweaks.hideWidgets") != 0;
    s.hideEmailOnLogon = Wh_GetIntSetting(L"tweaks.hideEmailOnLogon") != 0;
    s.skipLockScreen = Wh_GetIntSetting(L"tweaks.skipLockScreen") != 0;
    s.debugLog = Wh_GetIntSetting(L"tweaks.debugLog") != 0;

    return s;
}

// ============================================================================
// Shared GDI+ Lifetime Guard (Used by Explorer, LogonUI, and Preview roles)
// ============================================================================
static ULONG_PTR g_gdiplusToken = 0;
static bool g_gdiplusInitialized = false;

static bool EnsureGdiPlusStarted() {
    if (g_gdiplusInitialized) return true;
    Gdiplus::GdiplusStartupInput input;
    Gdiplus::Status st = Gdiplus::GdiplusStartup(&g_gdiplusToken, &input, nullptr);
    if (st != Gdiplus::Ok) {
        FileLog(L"[GDI+] GdiplusStartup failed (status=%d).", static_cast<int>(st));
        return false;
    }
    g_gdiplusInitialized = true;
    return true;
}

static void ShutdownGdiPlus() {
    if (g_gdiplusInitialized) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
        g_gdiplusInitialized = false;
    }
}

// ============================================================================
// Shared Quote Loader & Shuffle Bag
// ============================================================================
struct QuoteBagState {
    std::vector<QuoteEntry> bag;
    std::wstring lastShownText;
    QuoteSourceMode lastSource = QuoteSourceMode::Builtin;
    QuoteCategory lastCategory = QuoteCategory::All;
    std::wstring lastFile;
    uint64_t lastMtime = 0;
    std::mt19937_64 rng;

    QuoteBagState() {
        std::random_device rd;
        uint64_t seed = static_cast<uint64_t>(rd()) ^
                        (static_cast<uint64_t>(GetTickCount64()) << 17) ^
                        static_cast<uint64_t>(GetCurrentProcessId() * 2654435761ULL) ^
                        static_cast<uint64_t>(
                            std::chrono::high_resolution_clock::now().time_since_epoch().count());
        rng.seed(seed);
    }
};

static std::vector<QuoteEntry> LoadCustomQuotesFromFile(const std::wstring& filePath) {
    std::vector<QuoteEntry> result;
    if (filePath.empty() || !FileExists(filePath)) {
        if (!filePath.empty()) FileLog(L"[Quotes] Custom file not found: %ls", filePath.c_str());
        return result;
    }

    HANDLE hFile = CreateFileW(
        filePath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return result;

    LARGE_INTEGER fileSize{};
    if (!GetFileSizeEx(hFile, &fileSize) || fileSize.QuadPart <= 0 ||
        fileSize.QuadPart > 4LL * 1024LL * 1024LL) {
        CloseHandle(hFile);
        return result;
    }

    std::string rawBytes(static_cast<size_t>(fileSize.QuadPart), '\0');
    DWORD bytesRead = 0;
    BOOL ok = ReadFile(hFile, rawBytes.data(), static_cast<DWORD>(rawBytes.size()), &bytesRead, nullptr);
    CloseHandle(hFile);
    if (!ok || bytesRead == 0) return result;
    rawBytes.resize(bytesRead);

    size_t offset = 0;
    if (rawBytes.size() >= 3 && static_cast<unsigned char>(rawBytes[0]) == 0xEF &&
        static_cast<unsigned char>(rawBytes[1]) == 0xBB &&
        static_cast<unsigned char>(rawBytes[2]) == 0xBF) {
        offset = 3;
    }

    int wlen = MultiByteToWideChar(
        CP_UTF8, 0, rawBytes.data() + offset, static_cast<int>(rawBytes.size() - offset), nullptr, 0);
    if (wlen <= 0) return result;

    std::wstring content(static_cast<size_t>(wlen), L'\0');
    MultiByteToWideChar(
        CP_UTF8, 0, rawBytes.data() + offset, static_cast<int>(rawBytes.size() - offset),
        content.data(), wlen);

    size_t pos = 0;
    while (pos < content.size()) {
        size_t eol = content.find(L'\n', pos);
        std::wstring line = (eol == std::wstring::npos) ? content.substr(pos)
                                                        : content.substr(pos, eol - pos);
        pos = (eol == std::wstring::npos) ? content.size() : (eol + 1);
        if (!line.empty() && line.back() == L'\r') line.pop_back();
        line = TrimWhitespace(line);
        if (line.empty() || line.front() == L'#') continue;

        std::wstring textPart = line;
        std::wstring authorPart;
        size_t pipePos = line.rfind(L'|');
        if (pipePos != std::wstring::npos && pipePos > 0) {
            textPart = TrimWhitespace(line.substr(0, pipePos));
            authorPart = TrimWhitespace(line.substr(pipePos + 1));
        }
        textPart = UnescapeNewlines(textPart);
        if (!textPart.empty()) {
            result.push_back({QuoteCategory::All, std::move(textPart), std::move(authorPart)});
        }
    }
    return result;
}

static bool PickNextQuoteFromBag(const ModSettings& s, QuoteBagState& state, QuoteEntry& outQuote) {
    if (!s.enableQuotes) return false;

    uint64_t fileMtime =
        (s.quoteSourceMode != QuoteSourceMode::Builtin && !s.customQuotesFile.empty())
            ? GetFileLastWriteTime(s.customQuotesFile)
            : 0;

    bool configChanged = (s.quoteSourceMode != state.lastSource) ||
                         (s.quoteCategory != state.lastCategory) ||
                         (s.customQuotesFile != state.lastFile) ||
                         (fileMtime != state.lastMtime);

    if (configChanged || state.bag.empty()) {
        state.bag.clear();
        state.lastSource = s.quoteSourceMode;
        state.lastCategory = s.quoteCategory;
        state.lastFile = s.customQuotesFile;
        state.lastMtime = fileMtime;

        if (s.quoteSourceMode == QuoteSourceMode::CustomFile ||
            s.quoteSourceMode == QuoteSourceMode::Both) {
            auto custom = LoadCustomQuotesFromFile(s.customQuotesFile);
            for (auto& q : custom) state.bag.push_back(std::move(q));
        }

        bool includeBuiltin = (s.quoteSourceMode == QuoteSourceMode::Builtin) ||
                              (s.quoteSourceMode == QuoteSourceMode::Both) ||
                              (s.quoteSourceMode == QuoteSourceMode::CustomFile && state.bag.empty());
        if (includeBuiltin) {
            for (const auto& item : kBuiltinQuotes) {
                if (s.quoteCategory == QuoteCategory::All || item.category == s.quoteCategory) {
                    state.bag.push_back({item.category, item.text, item.author});
                }
            }
        }

        if (state.bag.empty()) return false;

        std::shuffle(state.bag.begin(), state.bag.end(), state.rng);
        if (state.bag.size() > 1 && state.bag.back().text == state.lastShownText) {
            std::swap(state.bag.back(), state.bag.front());
        }
    }

    outQuote = std::move(state.bag.back());
    state.bag.pop_back();
    state.lastShownText = outQuote.text;
    return true;
}

// ============================================================================
// Shared Typography, Effects & Transparent Overlay Engine (GDI+)
// Works identically for Static Images, Live Videos/GIFs, and Preview Window
// ============================================================================
static std::unique_ptr<Gdiplus::FontFamily> ResolveFontFamily(const TextStyleSettings& style,
                                                              const wchar_t* logTag) {
    std::vector<std::wstring> candidates;
    if (ToLowerW(style.fontFamily) == L"custom") {
        if (!style.customFont.empty()) candidates.push_back(style.customFont);
    } else if (!style.fontFamily.empty()) {
        candidates.push_back(style.fontFamily);
    }
    candidates.push_back(L"Segoe UI");
    candidates.push_back(L"Tahoma");

    for (size_t i = 0; i < candidates.size(); ++i) {
        auto candidate = std::make_unique<Gdiplus::FontFamily>(candidates[i].c_str());
        if (candidate && candidate->IsAvailable()) {
            if (i > 0 && !candidates.empty()) {
                FileLog(L"[%ls] Font '%ls' not installed; using fallback '%ls'.",
                        logTag, candidates[0].c_str(), candidates[i].c_str());
            }
            return candidate;
        }
    }
    const Gdiplus::FontFamily* generic = Gdiplus::FontFamily::GenericSansSerif();
    return generic ? std::unique_ptr<Gdiplus::FontFamily>(generic->Clone()) : nullptr;
}

static void AddRoundedRectPath(Gdiplus::GraphicsPath& path, const Gdiplus::RectF& rect, float radius) {
    float r = std::min(radius, std::min(rect.Width, rect.Height) * 0.5f);
    if (r <= 1.0f) {
        path.AddRectangle(rect);
        return;
    }
    float d = r * 2.0f;
    path.AddArc(rect.X, rect.Y, d, d, 180.0f, 90.0f);
    path.AddArc(rect.X + rect.Width - d, rect.Y, d, d, 270.0f, 90.0f);
    path.AddArc(rect.X + rect.Width - d, rect.Y + rect.Height - d, d, d, 0.0f, 90.0f);
    path.AddArc(rect.X, rect.Y + rect.Height - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

static void DrawTextRunWithEffect(Gdiplus::Graphics& graphics,
                                  const std::wstring& text,
                                  const Gdiplus::FontFamily* family,
                                  INT fontStyle,
                                  float fontPx,
                                  const Gdiplus::RectF& rect,
                                  const Gdiplus::StringFormat& fmt,
                                  const RgbColor& color,
                                  BYTE alpha,
                                  TextEffect effect) {
    Gdiplus::Font font(family, fontPx, fontStyle, Gdiplus::UnitPixel);
    Gdiplus::SolidBrush mainBrush(Gdiplus::Color(alpha, color.r, color.g, color.b));

    switch (effect) {
        case TextEffect::None:
            graphics.DrawString(text.c_str(), -1, &font, rect, &fmt, &mainBrush);
            break;

        case TextEffect::GlassPill:
        case TextEffect::DropShadow: {
            float off = std::max(1.2f, fontPx * 0.075f);
            BYTE a1 = (effect == TextEffect::GlassPill)
                          ? static_cast<BYTE>(std::min<int>(100, alpha * 0.45))
                          : static_cast<BYTE>(std::min<int>(165, alpha * 0.72));
            BYTE a2 = static_cast<BYTE>(a1 * 0.60);

            Gdiplus::RectF r1 = rect;
            r1.X += off;
            r1.Y += off;
            Gdiplus::SolidBrush s1(Gdiplus::Color(a1, 0, 0, 0));
            graphics.DrawString(text.c_str(), -1, &font, r1, &fmt, &s1);

            Gdiplus::RectF r2 = rect;
            r2.X += off * 0.5f;
            r2.Y += off * 0.5f;
            Gdiplus::SolidBrush s2(Gdiplus::Color(a2, 0, 0, 0));
            graphics.DrawString(text.c_str(), -1, &font, r2, &fmt, &s2);

            graphics.DrawString(text.c_str(), -1, &font, rect, &fmt, &mainBrush);
            break;
        }

        case TextEffect::Outline: {
            Gdiplus::GraphicsPath path;
            if (path.AddString(text.c_str(), -1, family, fontStyle, fontPx, rect, &fmt) == Gdiplus::Ok &&
                path.GetPointCount() > 0) {
                float strokeW = std::max(1.8f, fontPx * 0.12f);
                BYTE sa = static_cast<BYTE>(std::min<int>(230, alpha * 0.92));
                Gdiplus::Pen pen(Gdiplus::Color(sa, 0, 0, 0), strokeW);
                pen.SetLineJoin(Gdiplus::LineJoinRound);
                graphics.DrawPath(&pen, &path);
                graphics.FillPath(&mainBrush, &path);
            } else {
                graphics.DrawString(text.c_str(), -1, &font, rect, &fmt, &mainBrush);
            }
            break;
        }

        case TextEffect::Glow: {
            Gdiplus::GraphicsPath path;
            if (path.AddString(text.c_str(), -1, family, fontStyle, fontPx, rect, &fmt) == Gdiplus::Ok &&
                path.GetPointCount() > 0) {
                const float scales[3] = {0.34f, 0.21f, 0.11f};
                const int alphas[3] = {28, 48, 78};
                for (int i = 0; i < 3; ++i) {
                    Gdiplus::Pen p(Gdiplus::Color(static_cast<BYTE>(alphas[i]), 0, 0, 0),
                                   std::max(1.8f, fontPx * scales[i]));
                    p.SetLineJoin(Gdiplus::LineJoinRound);
                    graphics.DrawPath(&p, &path);
                }
                graphics.FillPath(&mainBrush, &path);
            } else {
                graphics.DrawString(text.c_str(), -1, &font, rect, &fmt, &mainBrush);
            }
            break;
        }

        case TextEffect::NeonGlow: {
            Gdiplus::GraphicsPath path;
            if (path.AddString(text.c_str(), -1, family, fontStyle, fontPx, rect, &fmt) == Gdiplus::Ok &&
                path.GetPointCount() > 0) {
                Gdiplus::Pen backPen(Gdiplus::Color(45, 0, 0, 0), std::max(2.5f, fontPx * 0.36f));
                backPen.SetLineJoin(Gdiplus::LineJoinRound);
                graphics.DrawPath(&backPen, &path);

                const float scales[3] = {0.28f, 0.16f, 0.08f};
                const int alphas[3] = {45, 80, 130};
                for (int i = 0; i < 3; ++i) {
                    BYTE ga = static_cast<BYTE>(std::min<int>(255, alphas[i] * alpha / 255));
                    Gdiplus::Pen neonPen(Gdiplus::Color(ga, color.r, color.g, color.b),
                                         std::max(1.8f, fontPx * scales[i]));
                    neonPen.SetLineJoin(Gdiplus::LineJoinRound);
                    graphics.DrawPath(&neonPen, &path);
                }

                BYTE cr = static_cast<BYTE>(std::min(255, (static_cast<int>(color.r) + 255) / 2));
                BYTE cg = static_cast<BYTE>(std::min(255, (static_cast<int>(color.g) + 255) / 2));
                BYTE cb = static_cast<BYTE>(std::min(255, (static_cast<int>(color.b) + 255) / 2));
                Gdiplus::SolidBrush coreBrush(Gdiplus::Color(alpha, cr, cg, cb));
                graphics.FillPath(&coreBrush, &path);
            } else {
                graphics.DrawString(text.c_str(), -1, &font, rect, &fmt, &mainBrush);
            }
            break;
        }
    }
}

static void DrawStyledTextBlock(Gdiplus::Graphics& graphics,
                                INT imgWidth,
                                INT imgHeight,
                                const std::wstring& primaryText,
                                const std::wstring& secondaryText,
                                const TextStyleSettings& style,
                                const wchar_t* logTag) {
    if (primaryText.empty() || imgWidth < 64 || imgHeight < 64) return;

    auto family = ResolveFontFamily(style, logTag);
    if (!family) return;

    const float scaleFactor = std::clamp(static_cast<float>(imgHeight) / 1080.0f, 0.35f, 3.0f);
    const float mainFontPx = std::max(8.0f, static_cast<float>(style.fontSize) * scaleFactor);
    const float subFontPx = std::max(7.0f, mainFontPx * 0.72f);

    const float marginX = static_cast<float>(imgWidth) * (style.marginXPercent / 100.0f);
    const float marginY = static_cast<float>(imgHeight) * (style.marginYPercent / 100.0f);
    const float maxAllowedW =
        std::min(static_cast<float>(imgWidth) * (style.maxWidthPercent / 100.0f),
                 std::max(80.0f, static_cast<float>(imgWidth) - 2.0f * marginX));

    Gdiplus::StringFormat fmt;
    fmt.SetLineAlignment(Gdiplus::StringAlignmentNear);
    switch (style.position) {
        case TextPosition::TopLeft:
        case TextPosition::MiddleLeft:
        case TextPosition::BottomLeft:
            fmt.SetAlignment(Gdiplus::StringAlignmentNear);
            break;
        case TextPosition::TopRight:
        case TextPosition::MiddleRight:
        case TextPosition::BottomRight:
            fmt.SetAlignment(Gdiplus::StringAlignmentFar);
            break;
        default:
            fmt.SetAlignment(Gdiplus::StringAlignmentCenter);
            break;
    }

    Gdiplus::Font mainFont(family.get(), mainFontPx, style.gdiFontStyle, Gdiplus::UnitPixel);
    Gdiplus::RectF measureArea(0.0f, 0.0f, maxAllowedW, static_cast<float>(imgHeight) * 0.65f);
    Gdiplus::RectF mainBounds{};
    graphics.MeasureString(primaryText.c_str(), -1, &mainFont, measureArea, &fmt, &mainBounds);

    Gdiplus::RectF subBounds{};
    float subGap = 0.0f;
    std::wstring formattedSub;
    if (!secondaryText.empty()) {
        formattedSub = L"— " + secondaryText;
        Gdiplus::Font subFont(family.get(), subFontPx, Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        graphics.MeasureString(formattedSub.c_str(), -1, &subFont, measureArea, &fmt, &subBounds);
        subGap = mainFontPx * 0.28f;
    }

    const float overhangPad = mainFontPx * 0.22f;
    const float blockW =
        std::min(maxAllowedW, std::max(mainBounds.Width, subBounds.Width) + overhangPad * 2.0f);
    const float mainH = mainBounds.Height + mainFontPx * 0.14f;
    const float subH = formattedSub.empty() ? 0.0f : (subBounds.Height + subFontPx * 0.14f);
    const float blockH = mainH + subGap + subH;

    float originX = 0.0f;
    switch (style.position) {
        case TextPosition::TopLeft:
        case TextPosition::MiddleLeft:
        case TextPosition::BottomLeft:
            originX = marginX;
            break;
        case TextPosition::TopRight:
        case TextPosition::MiddleRight:
        case TextPosition::BottomRight:
            originX = static_cast<float>(imgWidth) - marginX - blockW;
            break;
        default:
            originX = (static_cast<float>(imgWidth) - blockW) * 0.5f;
            break;
    }

    float originY = 0.0f;
    switch (style.position) {
        case TextPosition::TopLeft:
        case TextPosition::TopRight:
            originY = marginY;
            break;
        case TextPosition::BelowClock:
            originY = static_cast<float>(imgHeight) * 0.26f + marginY;
            break;
        case TextPosition::Center:
        case TextPosition::MiddleLeft:
        case TextPosition::MiddleRight:
            originY = (static_cast<float>(imgHeight) - blockH) * 0.5f;
            break;
        default:
            originY = static_cast<float>(imgHeight) - marginY - blockH;
            break;
    }

    originX = std::clamp(originX, 6.0f, std::max(6.0f, static_cast<float>(imgWidth) - blockW - 6.0f));
    originY = std::clamp(originY, 6.0f, std::max(6.0f, static_cast<float>(imgHeight) - blockH - 6.0f));

    const BYTE mainAlpha = static_cast<BYTE>(
        std::clamp(static_cast<int>(std::lround(style.opacityPercent * 255.0 / 100.0)), 40, 255));
    const BYTE subAlpha = static_cast<BYTE>(std::clamp(static_cast<int>(mainAlpha * 0.80), 35, 255));

    if (style.effect == TextEffect::GlassPill) {
        float padX = std::max(10.0f, mainFontPx * 0.72f);
        float padY = std::max(6.0f, mainFontPx * 0.42f);
        Gdiplus::RectF pillRect(originX - padX, originY - padY, blockW + 2.0f * padX, blockH + 2.0f * padY);

        if (pillRect.X < 4.0f) {
            float shift = 4.0f - pillRect.X;
            pillRect.X += shift;
            originX += shift;
        }
        if (pillRect.X + pillRect.Width > imgWidth - 4.0f) {
            float shift = (pillRect.X + pillRect.Width) - (imgWidth - 4.0f);
            pillRect.X = std::max(4.0f, pillRect.X - shift);
            originX = pillRect.X + padX;
        }
        if (pillRect.Y < 4.0f) {
            float shift = 4.0f - pillRect.Y;
            pillRect.Y += shift;
            originY += shift;
        }
        if (pillRect.Y + pillRect.Height > imgHeight - 4.0f) {
            float shift = (pillRect.Y + pillRect.Height) - (imgHeight - 4.0f);
            pillRect.Y = std::max(4.0f, pillRect.Y - shift);
            originY = pillRect.Y + padY;
        }

        float radius = std::min(22.0f * scaleFactor, pillRect.Height * 0.45f);
        Gdiplus::RectF shadowRect = pillRect;
        shadowRect.Y += std::max(1.5f, 4.0f * scaleFactor);
        Gdiplus::GraphicsPath sp;
        AddRoundedRectPath(sp, shadowRect, radius);
        Gdiplus::SolidBrush sb(Gdiplus::Color(70, 0, 0, 0));
        graphics.FillPath(&sb, &sp);

        Gdiplus::GraphicsPath pp;
        AddRoundedRectPath(pp, pillRect, radius);
        Gdiplus::SolidBrush pb(Gdiplus::Color(135, 12, 15, 22));
        graphics.FillPath(&pb, &pp);

        Gdiplus::Pen bp(Gdiplus::Color(70, 255, 255, 255), std::max(1.0f, 1.2f * scaleFactor));
        graphics.DrawPath(&bp, &pp);
    }

    Gdiplus::RectF mainRect(originX, originY, blockW, mainH + mainFontPx * 0.25f);
    DrawTextRunWithEffect(graphics, primaryText, family.get(), style.gdiFontStyle, mainFontPx,
                          mainRect, fmt, style.color, mainAlpha, style.effect);

    if (!formattedSub.empty()) {
        Gdiplus::RectF subRect(originX, originY + mainH + subGap, blockW, subH + subFontPx * 0.25f);
        DrawTextRunWithEffect(graphics, formattedSub, family.get(), Gdiplus::FontStyleRegular, subFontPx,
                              subRect, fmt, style.color, subAlpha, style.effect);
    }
}

static void DrawTopClockGradientScrim(Gdiplus::Graphics& graphics, INT width, INT height, BYTE topAlpha) {
    INT gradHeight = std::max(1, static_cast<INT>(height * 0.44));
    Gdiplus::LinearGradientBrush gradBrush(
        Gdiplus::Point(0, 0), Gdiplus::Point(0, gradHeight + 1),
        Gdiplus::Color(topAlpha, 0, 0, 0), Gdiplus::Color(0, 0, 0, 0));
    gradBrush.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
    const Gdiplus::REAL blendFactors[4] = {0.0f, 0.25f, 0.72f, 1.0f};
    const Gdiplus::REAL blendPositions[4] = {0.0f, 0.35f, 0.70f, 1.0f};
    gradBrush.SetBlend(blendFactors, blendPositions, 4);
    graphics.FillRectangle(&gradBrush, 0, 0, width, gradHeight);
}

// Sparse premultiplied-alpha overlay pixel (ultra-fast per-frame blend onto Live Video/GIF)
struct SparseOverlayPixel {
    uint32_t offset;
    uint32_t pbgra;
};

static std::vector<SparseOverlayPixel> BuildLiveTextOverlay(INT width,
                                                            INT height,
                                                            const ModSettings& s,
                                                            const QuoteEntry* selectedQuote) {
    std::vector<SparseOverlayPixel> sparse;
    if (!s.enableImageProcessing || width < 64 || height < 64) return sparse;

    bool hasClockScrim = s.autoDimClockArea;
    bool hasQuote = s.enableQuotes && selectedQuote && !selectedQuote->text.empty();
    bool hasWatermark = !s.watermarkText.empty();
    if (!hasClockScrim && !hasQuote && !hasWatermark) return sparse;
    if (!EnsureGdiPlusStarted()) return sparse;

    auto bmp = std::make_unique<Gdiplus::Bitmap>(width, height, PixelFormat32bppPARGB);
    if (!bmp || bmp->GetLastStatus() != Gdiplus::Ok) return sparse;

    {
        Gdiplus::Graphics g(bmp.get());
        g.Clear(Gdiplus::Color(0, 0, 0, 0));
        g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);

        // Subtle soft top scrim for live video so white clock digits remain readable across bright scenes
        if (hasClockScrim) {
            BYTE scrimAlpha = static_cast<BYTE>(std::clamp(115 - s.color.dim, 45, 115));
            DrawTopClockGradientScrim(g, width, height, scrimAlpha);
        }

        if (hasQuote) {
            std::wstring authorText = s.showQuoteAuthor ? selectedQuote->author : L"";
            DrawStyledTextBlock(g, width, height, selectedQuote->text, authorText, s.quoteStyle, L"LiveQuotes");
        }
        if (hasWatermark) {
            DrawStyledTextBlock(g, width, height, s.watermarkText, L"", s.watermarkStyle, L"LiveWatermark");
        }
    }

    Gdiplus::Rect rect(0, 0, width, height);
    Gdiplus::BitmapData data{};
    if (bmp->LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppPARGB, &data) == Gdiplus::Ok) {
        const BYTE* basePtr = static_cast<const BYTE*>(data.Scan0);
        sparse.reserve(static_cast<size_t>(width) * height / 6);
        for (INT y = 0; y < height; ++y) {
            const uint32_t* row =
                reinterpret_cast<const uint32_t*>(basePtr + static_cast<ptrdiff_t>(y) * data.Stride);
            uint32_t rowOff = static_cast<uint32_t>(y * width);
            for (INT x = 0; x < width; ++x) {
                uint32_t px = row[x];
                if (px >> 24) {
                    sparse.push_back({rowOff + static_cast<uint32_t>(x), px});
                }
            }
        }
        bmp->UnlockBits(&data);
    }

    FileLog(L"[LiveOverlay] Built sparse text/scrim layer: %zu active pixels (canvas %dx%d).",
            sparse.size(), width, height);
    return sparse;
}

static inline void BlendSparseOverlayInPlace(uint32_t* dst,
                                             size_t totalPixels,
                                             const std::vector<SparseOverlayPixel>& sparse) noexcept {
    for (const auto& ov : sparse) {
        if (ov.offset >= totalPixels) continue;
        uint32_t s = ov.pbgra;
        uint32_t a = s >> 24;
        if (a == 255) {
            dst[ov.offset] = s;
            continue;
        }
        uint32_t p = dst[ov.offset];
        uint32_t ia = 255 - a;
        uint32_t r = ((s >> 16) & 255) + ((((p >> 16) & 255) * ia + 127) / 255);
        uint32_t g = ((s >> 8) & 255) + ((((p >> 8) & 255) * ia + 127) / 255);
        uint32_t b = (s & 255) + (((p & 255) * ia + 127) / 255);
        if (r > 255) r = 255;
        if (g > 255) g = 255;
        if (b > 255) b = 255;
        dst[ov.offset] = 0xFF000000u | (r << 16) | (g << 8) | b;
    }
}

// ============================================================================
// Shared WIC / GDI+ Static Image Decoder & Full Processor
// ============================================================================
static bool GetImageDimensionsFast(IWICImagingFactory* wicFactory,
                                   const std::wstring& filePath,
                                   UINT& outWidth,
                                   UINT& outHeight) {
    outWidth = 0;
    outHeight = 0;
    if (wicFactory) {
        ComPtr<IWICBitmapDecoder> decoder;
        if (SUCCEEDED(wicFactory->CreateDecoderFromFilename(
                filePath.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, decoder.Put())) &&
            decoder) {
            ComPtr<IWICBitmapFrameDecode> frame;
            if (SUCCEEDED(decoder->GetFrame(0, frame.Put())) && frame &&
                SUCCEEDED(frame->GetSize(&outWidth, &outHeight)) && outWidth > 0 && outHeight > 0) {
                return true;
            }
        }
    }
    std::unique_ptr<Gdiplus::Image> img(Gdiplus::Image::FromFile(filePath.c_str(), FALSE));
    if (img && img->GetLastStatus() == Gdiplus::Ok) {
        outWidth = img->GetWidth();
        outHeight = img->GetHeight();
        return outWidth > 0 && outHeight > 0;
    }
    return false;
}

static std::unique_ptr<Gdiplus::Bitmap> LoadBitmapViaWicOrGdiPlus(IWICImagingFactory* wicFactory,
                                                                  const std::wstring& filePath) {
    if (wicFactory) {
        ComPtr<IWICBitmapDecoder> decoder;
        if (SUCCEEDED(wicFactory->CreateDecoderFromFilename(
                filePath.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad, decoder.Put())) &&
            decoder) {
            ComPtr<IWICBitmapFrameDecode> frame;
            if (SUCCEEDED(decoder->GetFrame(0, frame.Put())) && frame) {
                UINT width = 0, height = 0;
                if (SUCCEEDED(frame->GetSize(&width, &height)) &&
                    width > 0 && height > 0 && width <= 16384 && height <= 16384) {
                    ComPtr<IWICFormatConverter> converter;
                    if (SUCCEEDED(wicFactory->CreateFormatConverter(converter.Put())) && converter &&
                        SUCCEEDED(converter->Initialize(frame.Get(),
                                                        kGUID_WICPixelFormat32bppBGRA,
                                                        WICBitmapDitherTypeNone,
                                                        nullptr, 0.0, WICBitmapPaletteTypeCustom))) {
                        auto bmp = std::make_unique<Gdiplus::Bitmap>(
                            static_cast<INT>(width), static_cast<INT>(height), PixelFormat32bppARGB);
                        if (bmp && bmp->GetLastStatus() == Gdiplus::Ok) {
                            Gdiplus::Rect rect(0, 0, static_cast<INT>(width), static_cast<INT>(height));
                            Gdiplus::BitmapData bmpData{};
                            if (bmp->LockBits(&rect, Gdiplus::ImageLockModeWrite,
                                              PixelFormat32bppARGB, &bmpData) == Gdiplus::Ok) {
                                bool copied = false;
                                if (bmpData.Stride > 0 && bmpData.Scan0 != nullptr) {
                                    UINT stride = static_cast<UINT>(bmpData.Stride);
                                    copied = SUCCEEDED(converter->CopyPixels(
                                        nullptr, stride, stride * height, static_cast<BYTE*>(bmpData.Scan0)));
                                }
                                bmp->UnlockBits(&bmpData);
                                if (copied) return bmp;
                            }
                        }
                    }
                }
            }
        }
    }

    std::unique_ptr<Gdiplus::Bitmap> src(Gdiplus::Bitmap::FromFile(filePath.c_str(), FALSE));
    if (!src || src->GetLastStatus() != Gdiplus::Ok) return nullptr;

    UINT w = src->GetWidth(), h = src->GetHeight();
    if (w == 0 || h == 0 || w > 16384 || h > 16384) return nullptr;

    auto copy = std::make_unique<Gdiplus::Bitmap>(
        static_cast<INT>(w), static_cast<INT>(h), PixelFormat32bppARGB);
    if (!copy || copy->GetLastStatus() != Gdiplus::Ok) return nullptr;

    Gdiplus::Graphics g(copy.get());
    g.DrawImage(src.get(), 0, 0, static_cast<INT>(w), static_cast<INT>(h));
    return (g.GetLastStatus() == Gdiplus::Ok) ? std::move(copy) : nullptr;
}

static bool GetEncoderClsid(const wchar_t* mimeType, CLSID* outClsid) {
    UINT num = 0, size = 0;
    if (Gdiplus::GetImageEncodersSize(&num, &size) != Gdiplus::Ok || size == 0) return false;
    std::vector<BYTE> buffer(size);
    auto* encoders = reinterpret_cast<Gdiplus::ImageCodecInfo*>(buffer.data());
    if (Gdiplus::GetImageEncoders(num, size, encoders) != Gdiplus::Ok) return false;
    for (UINT i = 0; i < num; ++i) {
        if (encoders[i].MimeType && wcscmp(encoders[i].MimeType, mimeType) == 0) {
            *outClsid = encoders[i].Clsid;
            return true;
        }
    }
    return false;
}

static double MeasureClockAreaLuminance(Gdiplus::Bitmap* bmp) {
    const INT w = static_cast<INT>(bmp->GetWidth());
    const INT h = static_cast<INT>(bmp->GetHeight());
    if (w < 16 || h < 16) return 0.0;

    INT x0 = static_cast<INT>(w * 0.25), x1 = static_cast<INT>(w * 0.75);
    INT y0 = static_cast<INT>(h * 0.05), y1 = static_cast<INT>(h * 0.35);
    INT rw = std::max(1, x1 - x0), rh = std::max(1, y1 - y0);
    Gdiplus::Rect roi(x0, y0, rw, rh);

    Gdiplus::BitmapData data{};
    if (bmp->LockBits(&roi, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &data) != Gdiplus::Ok) {
        return 0.0;
    }

    double sumLuma = 0.0;
    uint64_t sampleCount = 0;
    const int step = std::max(1, std::min(rw, rh) / 120);
    const BYTE* basePtr = static_cast<const BYTE*>(data.Scan0);

    for (INT y = 0; y < rh; y += step) {
        const BYTE* row = basePtr + static_cast<ptrdiff_t>(y) * data.Stride;
        for (INT x = 0; x < rw; x += step) {
            sumLuma += 0.2126 * row[x * 4 + 2] + 0.7152 * row[x * 4 + 1] + 0.0722 * row[x * 4 + 0];
            ++sampleCount;
        }
    }
    bmp->UnlockBits(&data);
    return sampleCount > 0 ? (sumLuma / static_cast<double>(sampleCount)) : 0.0;
}

static void ApplyAllVisualsToBitmap(Gdiplus::Bitmap* bmp,
                                    const ModSettings& s,
                                    const QuoteEntry* selectedQuote) {
    const INT width = static_cast<INT>(bmp->GetWidth());
    const INT height = static_cast<INT>(bmp->GetHeight());

    // 1. Color Grading + Global Dim (applied to background BEFORE typography)
    ColorFilterRuntime cf;
    cf.Build(s.color);
    if (!cf.identity) {
        Gdiplus::Rect fullRect(0, 0, width, height);
        Gdiplus::BitmapData data{};
        if (bmp->LockBits(&fullRect, Gdiplus::ImageLockModeRead | Gdiplus::ImageLockModeWrite,
                          PixelFormat32bppARGB, &data) == Gdiplus::Ok) {
            BYTE* base = static_cast<BYTE*>(data.Scan0);
            for (INT y = 0; y < height; ++y) {
                uint32_t* row = reinterpret_cast<uint32_t*>(base + static_cast<ptrdiff_t>(y) * data.Stride);
                cf.ApplyInPlace(row, static_cast<size_t>(width), false);
            }
            bmp->UnlockBits(&data);
        }
    }

    // 2. Measure effective clock luminance AFTER color grading/dim
    double effectiveLuma = s.autoDimClockArea ? MeasureClockAreaLuminance(bmp) : 0.0;

    Gdiplus::Graphics graphics(bmp);
    graphics.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
    graphics.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
    graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);

    if (s.autoDimClockArea) {
        constexpr double kBrightnessThreshold = 110.0;
        if (effectiveLuma > kBrightnessThreshold) {
            double excess = std::clamp(
                (effectiveLuma - kBrightnessThreshold) / (255.0 - kBrightnessThreshold), 0.0, 1.0);
            BYTE topAlpha = static_cast<BYTE>(std::lround(65.0 + excess * 115.0));
            DrawTopClockGradientScrim(graphics, width, height, topAlpha);
            FileLog(L"[ImageProc] Clock region bright (luma=%.1f) -> top gradient alpha=%u.",
                    effectiveLuma, topAlpha);
        }
    }

    // 3. Vietnamese Quote
    if (s.enableQuotes && selectedQuote && !selectedQuote->text.empty()) {
        std::wstring authorText = s.showQuoteAuthor ? selectedQuote->author : L"";
        DrawStyledTextBlock(graphics, width, height, selectedQuote->text, authorText, s.quoteStyle, L"Quotes");
    }

    // 4. Watermark / Personal Signature
    if (!s.watermarkText.empty()) {
        DrawStyledTextBlock(graphics, width, height, s.watermarkText, L"", s.watermarkStyle, L"Watermark");
    }
}

// ============================================================================
// PART 1: EXPLORER.EXE ROLE (Static Image Manager + Shuffle Bag + Tweaks)
// ============================================================================
namespace ExplorerRole {

constexpr UINT WM_APP_REFRESH_TIMER = WM_APP + 1;
constexpr UINT WM_APP_SHUTDOWN = WM_APP + 2;
constexpr UINT_PTR kTimerIdHeartbeat = 1001;
constexpr wchar_t kMsgWindowClassName[] = L"LaoTruLockscreenMsgWndClass";
constexpr wchar_t kSingletonMutexName[] = L"Local\\LaoTruLockscreen_ExplorerSingleton";

static std::mutex g_settingsMutex;
static ModSettings g_settings;
static ModSettings g_prevAppliedTweaks;
static bool g_hasAppliedTweaksOnce = false;

static HANDLE g_singletonMutex = nullptr;
static HANDLE g_stopEvent = nullptr;
static HANDLE g_workEvent = nullptr;
static HANDLE g_settingsEvent = nullptr;
static HANDLE g_msgWindowReadyEvent = nullptr;
static HANDLE g_workerThread = nullptr;
static HANDLE g_msgThread = nullptr;
static DWORD g_msgThreadId = 0;
static std::atomic<HWND> g_msgHwnd{nullptr};
static std::atomic<bool> g_forceImmediateChange{false};
static std::atomic<uint64_t> g_lastTriggerTickMs{0};

struct StaticShuffleState {
    std::vector<std::wstring> bag;
    std::wstring lastShownImage;
    std::wstring activeScanFolder;
    bool lastIncludeSubfolders = false;
    bool lastOnlyLandscape = false;
    int cacheSlot = 0;
    QuoteBagState quoteBag;
};

static ModSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

static LONG WriteRegDword(HKEY root, const wchar_t* subKey, const wchar_t* valueName, DWORD data) {
    HKEY hKey = nullptr;
    LONG status = RegCreateKeyExW(
        root, subKey, 0, nullptr, REG_OPTION_NON_VOLATILE, KEY_SET_VALUE, nullptr, &hKey, nullptr);
    if (status != ERROR_SUCCESS) return status;
    status = RegSetValueExW(
        hKey, valueName, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&data), sizeof(data));
    RegCloseKey(hKey);
    return status;
}

static LONG WriteRegString(HKEY root, const wchar_t* subKey, const wchar_t* valueName, const std::wstring& data) {
    HKEY hKey = nullptr;
    LONG status = RegCreateKeyExW(
        root, subKey, 0, nullptr, REG_OPTION_NON_VOLATILE, KEY_SET_VALUE, nullptr, &hKey, nullptr);
    if (status != ERROR_SUCCESS) return status;
    status = RegSetValueExW(hKey, valueName, 0, REG_SZ,
                            reinterpret_cast<const BYTE*>(data.c_str()),
                            static_cast<DWORD>((data.size() + 1) * sizeof(wchar_t)));
    RegCloseKey(hKey);
    return status;
}

static LONG DeleteRegValueIfPresent(HKEY root, const wchar_t* subKey, const wchar_t* valueName) {
    HKEY hKey = nullptr;
    LONG status = RegOpenKeyExW(root, subKey, 0, KEY_SET_VALUE, &hKey);
    if (status == ERROR_FILE_NOT_FOUND) return ERROR_SUCCESS;
    if (status != ERROR_SUCCESS) return status;
    status = RegDeleteValueW(hKey, valueName);
    RegCloseKey(hKey);
    return (status == ERROR_FILE_NOT_FOUND) ? ERROR_SUCCESS : status;
}

static void EnsureSpotlightDoesNotOverridePicture() {
    WriteRegDword(HKEY_CURRENT_USER,
                  L"Software\\Microsoft\\Windows\\CurrentVersion\\ContentDeliveryManager",
                  L"RotatingLockScreenEnabled", 0);
}

static void ApplyRegistryTweaks(const ModSettings& s) {
    ModSettings prev;
    bool hadPrev = false;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        prev = g_prevAppliedTweaks;
        hadPrev = g_hasAppliedTweaksOnce;
    }

    const wchar_t* cdmKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\ContentDeliveryManager";
    if (s.hideLockScreenFacts) {
        WriteRegDword(HKEY_CURRENT_USER, cdmKey, L"RotatingLockScreenOverlayEnabled", 0);
        WriteRegDword(HKEY_CURRENT_USER, cdmKey, L"SubscribedContent-338387Enabled", 0);
        WriteRegDword(HKEY_CURRENT_USER, cdmKey, L"SubscribedContent-338388Enabled", 0);
        WriteRegDword(HKEY_CURRENT_USER, cdmKey, L"SubscribedContent-338389Enabled", 0);
        FileLog(L"[Tweaks] Disabled Lock Screen fun facts & tips (HKCU).");
    } else if (hadPrev && prev.hideLockScreenFacts) {
        WriteRegDword(HKEY_CURRENT_USER, cdmKey, L"RotatingLockScreenOverlayEnabled", 1);
        WriteRegDword(HKEY_CURRENT_USER, cdmKey, L"SubscribedContent-338387Enabled", 1);
    }

    const wchar_t* lockScreenKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Lock Screen";
    const wchar_t* feedsKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Feeds";
    const wchar_t* dshPolicyKey = L"SOFTWARE\\Policies\\Microsoft\\Dsh";
    if (s.hideWidgets) {
        WriteRegDword(HKEY_CURRENT_USER, lockScreenKey, L"LockScreenWidgetsEnabled", 0);
        WriteRegDword(HKEY_CURRENT_USER, feedsKey, L"LSWE", 0);
        WriteRegDword(HKEY_LOCAL_MACHINE, dshPolicyKey, L"DisableWidgetsOnLockScreen", 0);
        FileLog(L"[Tweaks] Disabled Lock Screen widgets.");
    } else if (hadPrev && prev.hideWidgets) {
        WriteRegDword(HKEY_CURRENT_USER, lockScreenKey, L"LockScreenWidgetsEnabled", 1);
        WriteRegDword(HKEY_CURRENT_USER, feedsKey, L"LSWE", 1);
        DeleteRegValueIfPresent(HKEY_LOCAL_MACHINE, dshPolicyKey, L"DisableWidgetsOnLockScreen");
    }

    const wchar_t* sysPolicyKey = L"SOFTWARE\\Policies\\Microsoft\\Windows\\System";
    if (s.hideEmailOnLogon) {
        LONG rc = WriteRegDword(HKEY_LOCAL_MACHINE, sysPolicyKey, L"BlockUserFromShowingAccountDetailsOnSignin", 1);
        if (rc == ERROR_ACCESS_DENIED) {
            FileLog(L"[Tweaks] hideEmailOnLogon requires Admin write access to HKLM\\%ls.", sysPolicyKey);
        }
    } else if (hadPrev && prev.hideEmailOnLogon) {
        DeleteRegValueIfPresent(HKEY_LOCAL_MACHINE, sysPolicyKey, L"BlockUserFromShowingAccountDetailsOnSignin");
    }

    const wchar_t* persPolicyKey = L"SOFTWARE\\Policies\\Microsoft\\Windows\\Personalization";
    if (s.skipLockScreen) {
        LONG rc = WriteRegDword(HKEY_LOCAL_MACHINE, persPolicyKey, L"NoLockScreen", 1);
        if (rc == ERROR_ACCESS_DENIED) {
            FileLog(L"[Tweaks] skipLockScreen requires Admin write access to HKLM\\%ls.", persPolicyKey);
        }
    } else if (hadPrev && prev.skipLockScreen) {
        DeleteRegValueIfPresent(HKEY_LOCAL_MACHINE, persPolicyKey, L"NoLockScreen");
    }

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_prevAppliedTweaks = s;
        g_hasAppliedTweaksOnce = true;
    }
}

static void ScanFolderRecursive(const std::wstring& folder, bool includeSubfolders, int depth,
                                std::vector<std::wstring>& outFiles) {
    if (depth > 16) return;
    if (g_stopEvent && WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) return;

    std::wstring searchPattern = JoinPath(folder, L"*");
    WIN32_FIND_DATAW ffd{};
    HANDLE hFind = FindFirstFileExW(
        searchPattern.c_str(), FindExInfoBasic, &ffd, FindExSearchNameMatch, nullptr, 0);
    if (hFind == INVALID_HANDLE_VALUE) return;

    do {
        if (wcscmp(ffd.cFileName, L".") == 0 || wcscmp(ffd.cFileName, L"..") == 0) continue;
        std::wstring fullPath = JoinPath(folder, ffd.cFileName);
        if (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (includeSubfolders && !(ffd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) {
                ScanFolderRecursive(fullPath, true, depth + 1, outFiles);
            }
        } else if (IsSupportedImageExtension(GetFileExtensionLower(fullPath))) {
            outFiles.push_back(std::move(fullPath));
        }
    } while (FindNextFileW(hFind, &ffd));
    FindClose(hFind);
}

static std::wstring ResolveEffectiveImageFolder(const ModSettings& s) {
    if (s.imageFolder.empty() || !DirectoryExists(s.imageFolder)) return s.imageFolder;
    if (s.timeBasedFolders) {
        std::wstring bucket = JoinPath(s.imageFolder, GetCurrentTimeBucketFolderName());
        if (DirectoryExists(bucket)) return bucket;
    }
    return s.imageFolder;
}

static bool RefillImageBag(IWICImagingFactory* wicFactory, const ModSettings& s,
                           const std::wstring& effectiveFolder, StaticShuffleState& state) {
    state.bag.clear();
    state.activeScanFolder = effectiveFolder;
    state.lastIncludeSubfolders = s.includeSubfolders;
    state.lastOnlyLandscape = s.onlyLandscape;

    if (effectiveFolder.empty() || !DirectoryExists(effectiveFolder)) {
        if (!effectiveFolder.empty()) FileLog(L"[Scanner] Image folder not found: %ls", effectiveFolder.c_str());
        return false;
    }

    std::vector<std::wstring> rawFiles;
    ScanFolderRecursive(effectiveFolder, s.includeSubfolders, 0, rawFiles);
    if (rawFiles.empty() && s.timeBasedFolders && effectiveFolder != s.imageFolder) {
        state.activeScanFolder = s.imageFolder;
        ScanFolderRecursive(s.imageFolder, s.includeSubfolders, 0, rawFiles);
    }
    if (rawFiles.empty()) {
        FileLog(L"[Scanner] No supported images in: %ls", state.activeScanFolder.c_str());
        return false;
    }

    if (s.onlyLandscape) {
        for (const auto& path : rawFiles) {
            if (g_stopEvent && WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) return false;
            UINT w = 0, h = 0;
            if (GetImageDimensionsFast(wicFactory, path, w, h) && w >= h) state.bag.push_back(path);
        }
    } else {
        state.bag = std::move(rawFiles);
    }

    if (state.bag.empty()) {
        FileLog(L"[Scanner] No landscape images available in: %ls", state.activeScanFolder.c_str());
        return false;
    }

    std::shuffle(state.bag.begin(), state.bag.end(), state.quoteBag.rng);
    if (state.bag.size() > 1 && state.bag.back() == state.lastShownImage) {
        std::swap(state.bag.back(), state.bag.front());
    }
    FileLog(L"[ShuffleBag] Built cycle with %zu images from %ls.", state.bag.size(), state.activeScanFolder.c_str());
    return true;
}

static bool PickNextImage(IWICImagingFactory* wicFactory, const ModSettings& s,
                          StaticShuffleState& state, std::wstring& outPath) {
    std::wstring effectiveFolder = ResolveEffectiveImageFolder(s);
    if (effectiveFolder.empty()) return false;

    bool changed = (effectiveFolder != state.activeScanFolder) ||
                   (s.includeSubfolders != state.lastIncludeSubfolders) ||
                   (s.onlyLandscape != state.lastOnlyLandscape);
    if (changed || state.bag.empty()) {
        if (!RefillImageBag(wicFactory, s, effectiveFolder, state)) return false;
    }
    while (!state.bag.empty()) {
        std::wstring cand = std::move(state.bag.back());
        state.bag.pop_back();
        if (FileExists(cand)) {
            outPath = std::move(cand);
            return true;
        }
    }
    return false;
}

static bool RenderStaticImageToCache(IWICImagingFactory* wicFactory, const std::wstring& sourcePath,
                                     const ModSettings& s, const QuoteEntry* quote, int cacheSlot,
                                     bool transcodeOnly, std::wstring& outCachePath) {
    auto bmp = LoadBitmapViaWicOrGdiPlus(wicFactory, sourcePath);
    if (!bmp) return false;
    if (!transcodeOnly) ApplyAllVisualsToBitmap(bmp.get(), s, quote);

    CLSID encoderClsid{};
    bool usePng = false;
    if (!GetEncoderClsid(L"image/jpeg", &encoderClsid)) {
        if (!GetEncoderClsid(L"image/png", &encoderClsid)) return false;
        usePng = true;
    }

    outCachePath = JoinPath(g_storageDir,
                            L"lockscreen_cache_" + std::to_wstring(cacheSlot) + (usePng ? L".png" : L".jpg"));
    Gdiplus::Status st = Gdiplus::GenericError;
    if (!usePng) {
        Gdiplus::EncoderParameters ep{};
        ep.Count = 1;
        ep.Parameter[0].Guid = kEncoderQualityGuid;
        ep.Parameter[0].Type = Gdiplus::EncoderParameterValueTypeLong;
        ep.Parameter[0].NumberOfValues = 1;
        ULONG q = 95;
        ep.Parameter[0].Value = &q;
        st = bmp->Save(outCachePath.c_str(), &encoderClsid, &ep);
    } else {
        st = bmp->Save(outCachePath.c_str(), &encoderClsid, nullptr);
    }
    return st == Gdiplus::Ok;
}

struct WinRtLoader {
    HMODULE hCombase = nullptr, hShcore = nullptr;
    WinRtLockAbi::PfnRoInitialize RoInitialize = nullptr;
    WinRtLockAbi::PfnRoUninitialize RoUninitialize = nullptr;
    WinRtLockAbi::PfnRoGetActivationFactory RoGetActivationFactory = nullptr;
    WinRtLockAbi::PfnWindowsCreateString WindowsCreateString = nullptr;
    WinRtLockAbi::PfnWindowsDeleteString WindowsDeleteString = nullptr;
    WinRtLockAbi::PfnCreateRandomAccessStreamOverStream CreateRandomAccessStreamOverStream = nullptr;
    bool roInit = false;

    bool Init() {
        hCombase = LoadLibraryW(L"combase.dll");
        hShcore = LoadLibraryW(L"shcore.dll");
        if (!hCombase || !hShcore) return false;
        RoInitialize = reinterpret_cast<WinRtLockAbi::PfnRoInitialize>(GetProcAddress(hCombase, "RoInitialize"));
        RoUninitialize = reinterpret_cast<WinRtLockAbi::PfnRoUninitialize>(GetProcAddress(hCombase, "RoUninitialize"));
        RoGetActivationFactory = reinterpret_cast<WinRtLockAbi::PfnRoGetActivationFactory>(
            GetProcAddress(hCombase, "RoGetActivationFactory"));
        WindowsCreateString = reinterpret_cast<WinRtLockAbi::PfnWindowsCreateString>(
            GetProcAddress(hCombase, "WindowsCreateString"));
        WindowsDeleteString = reinterpret_cast<WinRtLockAbi::PfnWindowsDeleteString>(
            GetProcAddress(hCombase, "WindowsDeleteString"));
        CreateRandomAccessStreamOverStream = reinterpret_cast<WinRtLockAbi::PfnCreateRandomAccessStreamOverStream>(
            GetProcAddress(hShcore, "CreateRandomAccessStreamOverStream"));
        if (!RoInitialize || !RoUninitialize || !RoGetActivationFactory || !WindowsCreateString ||
            !WindowsDeleteString || !CreateRandomAccessStreamOverStream) return false;
        HRESULT hr = RoInitialize(WinRtLockAbi::RO_INIT_MT);
        if (SUCCEEDED(hr)) roInit = true;
        else if (hr != RPC_E_CHANGED_MODE) return false;
        return true;
    }

    void Shutdown() {
        if (roInit && RoUninitialize) { RoUninitialize(); roInit = false; }
        if (hShcore) { FreeLibrary(hShcore); hShcore = nullptr; }
        if (hCombase) { FreeLibrary(hCombase); hCombase = nullptr; }
    }
};

static bool ApplyLockScreenViaWinRt(WinRtLoader& winrt, const std::wstring& imagePath) {
    if (!winrt.RoGetActivationFactory || !winrt.CreateRandomAccessStreamOverStream) return false;
    ComPtr<IStream> fileStream;
    if (FAILED(SHCreateStreamOnFileEx(imagePath.c_str(), STGM_READ | STGM_SHARE_DENY_WRITE,
                                      FILE_ATTRIBUTE_NORMAL, FALSE, nullptr, fileStream.Put())) || !fileStream) {
        return false;
    }
    ComPtr<IUnknown> ras;
    if (FAILED(winrt.CreateRandomAccessStreamOverStream(
            fileStream.Get(), WinRtLockAbi::BSOS_DEFAULT_VAL, WinRtLockAbi::IID_IRandomAccessStream, ras.PutVoid())) ||
        !ras) {
        return false;
    }
    const wchar_t* cls = L"Windows.System.UserProfile.LockScreen";
    WinRtLockAbi::HSTRING_HANDLE hCls = nullptr;
    if (FAILED(winrt.WindowsCreateString(cls, static_cast<UINT32>(wcslen(cls)), &hCls)) || !hCls) return false;

    ComPtr<WinRtLockAbi::ILockScreenStaticsAbi> statics;
    HRESULT hr = winrt.RoGetActivationFactory(hCls, WinRtLockAbi::IID_ILockScreenStatics, statics.PutVoid());
    winrt.WindowsDeleteString(hCls);
    if (FAILED(hr) || !statics) return false;

    ComPtr<WinRtLockAbi::IAsyncActionAbi> action;
    if (FAILED(statics->SetImageStreamAsync(ras.Get(), action.Put())) || !action) return false;

    ComPtr<WinRtLockAbi::IAsyncInfoAbi> info;
    if (FAILED(action->QueryInterface(WinRtLockAbi::IID_IAsyncInfo, info.PutVoid())) || !info) return false;

    uint64_t t0 = GetTickCount64();
    WinRtLockAbi::AsyncStatus st = WinRtLockAbi::Started;
    while (SUCCEEDED(info->get_Status(&st)) && st == WinRtLockAbi::Started) {
        if (GetTickCount64() - t0 >= 15000 ||
            (g_stopEvent && WaitForSingleObject(g_stopEvent, 20) == WAIT_OBJECT_0)) {
            info->Cancel();
            info->Close();
            return false;
        }
    }
    bool ok = (st == WinRtLockAbi::Completed) && SUCCEEDED(action->GetResults());
    info->Close();
    if (ok) FileLog(L"[Explorer] Applied static Lock Screen: %ls", imagePath.c_str());
    return ok;
}

static bool ApplyLockScreenFallbackCsp(const std::wstring& imagePath) {
    const wchar_t* cspKey = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\PersonalizationCSP";
    LONG r1 = WriteRegString(HKEY_LOCAL_MACHINE, cspKey, L"LockScreenImagePath", imagePath);
    if (r1 != ERROR_SUCCESS) return false;
    LONG r2 = WriteRegString(HKEY_LOCAL_MACHINE, cspKey, L"LockScreenImageUrl", imagePath);
    LONG r3 = WriteRegDword(HKEY_LOCAL_MACHINE, cspKey, L"LockScreenImageStatus", 1);
    return r2 == ERROR_SUCCESS && r3 == ERROR_SUCCESS;
}

static void ExecuteStaticWallpaperChange(WinRtLoader& winrt, IWICImagingFactory* wic, StaticShuffleState& state) {
    ModSettings s = GetSettingsSnapshot();
    if (s.imageFolder.empty()) return;

    uint64_t now = GetTickCount64();
    bool forced = g_forceImmediateChange.exchange(false);
    uint64_t prev = g_lastTriggerTickMs.load();
    if (!forced && prev != 0 && (now - prev) < 3000ULL) return;

    QuoteEntry pickedQuote;
    bool hasQuote = s.enableImageProcessing && PickNextQuoteFromBag(s, state.quoteBag, pickedQuote);

    for (int attempt = 0; attempt < 5; ++attempt) {
        if (g_stopEvent && WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0) return;
        std::wstring srcImg;
        if (!PickNextImage(wic, s, state, srcImg)) return;

        std::wstring finalPath = srcImg;
        bool isWebp = (GetFileExtensionLower(srcImg) == L".webp");
        if (s.enableImageProcessing || isWebp) {
            bool transcodeOnly = !s.enableImageProcessing && isWebp;
            std::wstring cached;
            if (!RenderStaticImageToCache(wic, srcImg, s, hasQuote ? &pickedQuote : nullptr,
                                          state.cacheSlot, transcodeOnly, cached)) {
                continue;
            }
            finalPath = std::move(cached);
            state.cacheSlot = 1 - state.cacheSlot;
        }

        EnsureSpotlightDoesNotOverridePicture();
        bool applied = ApplyLockScreenViaWinRt(winrt, finalPath);
        if (!applied) applied = ApplyLockScreenFallbackCsp(finalPath);
        if (applied) {
            state.lastShownImage = srcImg;
            g_lastTriggerTickMs.store(GetTickCount64());
            return;
        }
        return;
    }
}

static DWORD WINAPI WorkerThreadProc(LPVOID) {
    WinRtLoader winrt;
    bool ok = winrt.Init();
    bool comFallback = !ok && SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));

    ComPtr<IWICImagingFactory> wic;
    CoCreateInstance(kCLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                     kIID_IWICImagingFactory, wic.PutVoid());

    StaticShuffleState state;
    HANDLE handles[3] = {g_stopEvent, g_settingsEvent, g_workEvent};
    while (true) {
        DWORD rc = WaitForMultipleObjects(3, handles, FALSE, INFINITE);
        if (rc == WAIT_OBJECT_0) break;
        if (rc == WAIT_OBJECT_0 + 1) ApplyRegistryTweaks(GetSettingsSnapshot());
        else if (rc == WAIT_OBJECT_0 + 2) ExecuteStaticWallpaperChange(winrt, wic.Get(), state);
        else break;
    }

    wic.Reset();
    winrt.Shutdown();
    if (comFallback) CoUninitialize();
    return 0;
}

struct MsgLoopState {
    bool wtsRegistered = false;
    uint64_t nextChangeTickMs = 0;
    uint64_t intervalMs = 0;
    bool intervalActive = false;
};

static void ConfigureTimer(HWND hwnd, MsgLoopState* st) {
    KillTimer(hwnd, kTimerIdHeartbeat);
    ModSettings s = GetSettingsSnapshot();
    st->intervalActive = (s.triggerMode == TriggerMode::Interval || s.triggerMode == TriggerMode::Both);
    if (!st->intervalActive) return;

    st->intervalMs = ComputeIntervalMs(s);
    st->nextChangeTickMs = GetTickCount64() + st->intervalMs;
    UINT hb = static_cast<UINT>(std::clamp<uint64_t>(st->intervalMs, 5000ULL, 60000ULL));
    SetTimer(hwnd, kTimerIdHeartbeat, hb, nullptr);
}

static void CheckTimer(MsgLoopState* st) {
    if (!st->intervalActive || st->intervalMs == 0) return;
    uint64_t now = GetTickCount64();
    if (now >= st->nextChangeTickMs) {
        st->nextChangeTickMs = now + st->intervalMs;
        if (g_workEvent) SetEvent(g_workEvent);
    }
}

static LRESULT CALLBACK HiddenWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    auto* st = reinterpret_cast<MsgLoopState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
        case WM_NCCREATE:
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams));
            return TRUE;
        case WM_CREATE:
            if (st) {
                st->wtsRegistered = WTSRegisterSessionNotification(hwnd, NOTIFY_FOR_THIS_SESSION) != FALSE;
                ConfigureTimer(hwnd, st);
            }
            return 0;
        case WM_APP_REFRESH_TIMER:
            if (st) ConfigureTimer(hwnd, st);
            return 0;
        case WM_TIMER:
            if (wp == kTimerIdHeartbeat && st) CheckTimer(st);
            return 0;
        case WM_POWERBROADCAST:
            if (wp == PBT_APMRESUMEAUTOMATIC && st) CheckTimer(st);
            return TRUE;
        case WM_WTSSESSION_CHANGE: {
            ModSettings s = GetSettingsSnapshot();
            if ((s.triggerMode == TriggerMode::SessionLockUnlock || s.triggerMode == TriggerMode::Both) &&
                (wp == WTS_SESSION_LOCK || wp == WTS_SESSION_UNLOCK || wp == WTS_SESSION_LOGON)) {
                if (st && st->intervalActive && st->intervalMs > 0) {
                    st->nextChangeTickMs = GetTickCount64() + st->intervalMs;
                }
                if (g_workEvent) SetEvent(g_workEvent);
            }
            return 0;
        }
        case WM_APP_SHUTDOWN:
            if (st) {
                KillTimer(hwnd, kTimerIdHeartbeat);
                if (st->wtsRegistered) {
                    WTSUnRegisterSessionNotification(hwnd);
                    st->wtsRegistered = false;
                }
            }
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            if (st) {
                KillTimer(hwnd, kTimerIdHeartbeat);
                if (st->wtsRegistered) {
                    WTSUnRegisterSessionNotification(hwnd);
                    st->wtsRegistered = false;
                }
            }
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static DWORD WINAPI MsgThreadProc(LPVOID) {
    HINSTANCE hi = GetModuleHandleW(nullptr);
    MsgLoopState st{};
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = HiddenWndProc;
    wc.hInstance = hi;
    wc.lpszClassName = kMsgWindowClassName;
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, kMsgWindowClassName, L"LaoTruLockscreenMsg",
                                0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, hi, &st);
    g_msgHwnd.store(hwnd);
    if (g_msgWindowReadyEvent) SetEvent(g_msgWindowReadyEvent);
    if (!hwnd) {
        UnregisterClassW(kMsgWindowClassName, hi);
        return 1;
    }
    MSG m{};
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    g_msgHwnd.store(nullptr);
    UnregisterClassW(kMsgWindowClassName, hi);
    return 0;
}

static void Uninit() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    HWND hwnd = g_msgHwnd.load();
    if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_SHUTDOWN, 0, 0);
    else if (g_msgThreadId) PostThreadMessageW(g_msgThreadId, WM_QUIT, 0, 0);

    if (g_msgThread) { WaitForSingleObject(g_msgThread, 5000); CloseHandle(g_msgThread); g_msgThread = nullptr; }
    if (g_workerThread) { WaitForSingleObject(g_workerThread, 10000); CloseHandle(g_workerThread); g_workerThread = nullptr; }

    ShutdownGdiPlus();

    if (g_msgWindowReadyEvent) { CloseHandle(g_msgWindowReadyEvent); g_msgWindowReadyEvent = nullptr; }
    if (g_settingsEvent) { CloseHandle(g_settingsEvent); g_settingsEvent = nullptr; }
    if (g_workEvent) { CloseHandle(g_workEvent); g_workEvent = nullptr; }
    if (g_stopEvent) { CloseHandle(g_stopEvent); g_stopEvent = nullptr; }
    if (g_singletonMutex) { ReleaseMutex(g_singletonMutex); CloseHandle(g_singletonMutex); g_singletonMutex = nullptr; }
}

static BOOL Init() {
    g_singletonMutex = CreateMutexW(nullptr, TRUE, kSingletonMutexName);
    if (!g_singletonMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
        if (g_singletonMutex) { CloseHandle(g_singletonMutex); g_singletonMutex = nullptr; }
        return FALSE;
    }

    InitStoragePaths();
    ModSettings initS = LoadModSettings();
    g_debugLog = initS.debugLog;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = initS;
        g_hasAppliedTweaksOnce = false;
    }

    if (!EnsureGdiPlusStarted()) { Uninit(); return FALSE; }

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_workEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_settingsEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_msgWindowReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent || !g_workEvent || !g_settingsEvent || !g_msgWindowReadyEvent) { Uninit(); return FALSE; }

    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    g_msgThread = CreateThread(nullptr, 0, MsgThreadProc, nullptr, 0, &g_msgThreadId);
    if (!g_workerThread || !g_msgThread) { Uninit(); return FALSE; }

    WaitForSingleObject(g_msgWindowReadyEvent, 3000);
    SetEvent(g_settingsEvent);
    if (initS.changeOnStartup && !initS.imageFolder.empty()) {
        g_forceImmediateChange.store(true);
        SetEvent(g_workEvent);
    }
    FileLog(L"[Explorer] Static Lock Screen Manager initialized.");
    return TRUE;
}

static void OnSettingsChanged() {
    ModSettings oldS;
    ModSettings newS = LoadModSettings();
    g_debugLog = newS.debugLog;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        oldS = g_settings;
        g_settings = newS;
    }
    HWND hwnd = g_msgHwnd.load();
    if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_REFRESH_TIMER, 0, 0);
    if (g_settingsEvent) SetEvent(g_settingsEvent);

    bool visualChanged =
        oldS.imageFolder != newS.imageFolder || oldS.includeSubfolders != newS.includeSubfolders ||
        oldS.onlyLandscape != newS.onlyLandscape || oldS.timeBasedFolders != newS.timeBasedFolders ||
        oldS.enableImageProcessing != newS.enableImageProcessing ||
        oldS.autoDimClockArea != newS.autoDimClockArea || oldS.color != newS.color ||
        oldS.watermarkText != newS.watermarkText || oldS.watermarkStyle != newS.watermarkStyle ||
        oldS.enableQuotes != newS.enableQuotes || oldS.quoteSourceMode != newS.quoteSourceMode ||
        oldS.quoteCategory != newS.quoteCategory || oldS.customQuotesFile != newS.customQuotesFile ||
        oldS.showQuoteAuthor != newS.showQuoteAuthor || oldS.quoteStyle != newS.quoteStyle;

    if (visualChanged && !newS.imageFolder.empty() && g_workEvent) {
        g_forceImmediateChange.store(true);
        SetEvent(g_workEvent);
    }
}

}  // namespace ExplorerRole

// ============================================================================
// PART 2: LIVE VIDEO / GIF + LOGONUI + LOCKAPP OVERLAY + PREVIEW TOOL ENGINE
//
// Attribution / Credit (GPL-3.0):
// Derived from "Lock Screen Live Wallpaper" (lock-screen-live-wallpaper v1.1.0)
// by grn15RenS (https://github.com/grn15RenS | https://ko-fi.com/grn15rens)
// Licensed under GNU General Public License v3.0 (GPL-3.0).
// Extended here with GDI+ SparseOverlayPixel typography/quotes blending,
// time-based folder selection, and static-image preview support.
// ============================================================================
namespace LiveEngine {

#ifndef AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM
#define AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM 0x80000000
#endif
#ifndef AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY
#define AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY 0x08000000
#endif

struct CacheHdr { uint32_t magic, w, h, pad; };
static constexpr uint32_t kFrameMagic = 0x4C565734; // "LVW4"
static constexpr uint32_t kOvMagic = 0x4C4F5631;    // "LOV1"

static ModSettings g_cur;
static ColorFilterRuntime g_cf;
static std::vector<SparseOverlayPixel> g_textOverlay;
static QuoteBagState g_liveQuoteBag;

static int g_kW = 960, g_kH = 540;
static int g_screenW = 1920, g_screenH = 1080;
static size_t g_frameBytes = 0;
static std::wstring g_mediaFile;
static bool g_isGif = false;
static bool g_previewMode = false;

static HWND g_wnd = nullptr;
static std::atomic<HHOOK> g_hook{nullptr};
static std::atomic<bool> g_stop{false};
static HANDLE g_workerThread = nullptr;
static HANDLE g_decThread = nullptr;
static HANDLE g_audioThread = nullptr;

static CRITICAL_SECTION g_cs;
static bool g_csReady = false;
static std::vector<uint8_t> g_shared;
static volatile LONG g_seq = 0;
static LONG g_lastSeq = 0;

[[clang::no_destroy]] static Xaml::Media::Imaging::WriteableBitmap g_wb{nullptr};
[[clang::no_destroy]] static Xaml::Controls::Image g_imgA{nullptr};
[[clang::no_destroy]] static Xaml::Controls::Image g_imgB{nullptr};
[[clang::no_destroy]] static Xaml::Media::ImageSource g_origSrcA{nullptr};
[[clang::no_destroy]] static Xaml::Media::ImageSource g_origSrcB{nullptr};
static Xaml::Media::Stretch g_origStrA = Xaml::Media::Stretch::Uniform;
static Xaml::Media::Stretch g_origStrB = Xaml::Media::Stretch::Uniform;
static bool g_savedA = false, g_savedB = false;
[[clang::no_destroy]] static Xaml::Controls::Grid g_rootGrid{nullptr};
[[clang::no_destroy]] static Xaml::Media::Brush g_origBrush{nullptr};
static bool g_brushOn = false;
static uint8_t* g_pixels = nullptr;

static std::atomic<bool> g_teardown{false}, g_tornDown{false};
static std::atomic<DWORD> g_lightUntil{0};
static DWORD g_lastFind = 0, g_initTick = 0;

// Playback state & power/fail-safe
static bool g_bootStill = false, g_saveLast = false, g_cacheHit = false;
static std::atomic<bool> g_needSave{false};
static std::wstring g_cacheFile;
static std::atomic<bool> g_decoderDone{false}, g_decodeDead{false};
static std::atomic<bool> g_frameDone{false}, g_audioDone{true}, g_pendingCleared{false};
static std::atomic<bool> g_decPublished{false}, g_gpuActive{false};
static std::atomic<LONG> g_loopSerial{0};
static std::atomic<bool> g_idlePaused{false}, g_lowBat{false}, g_batHold{false};
static UINT32 g_natW = 0, g_natH = 0;

static DWORD g_lastInput = 0;
static bool g_pwScene = false, g_msgSceneUp = false;
static DWORD g_pwGoneTick = 0, g_pwShownTick = 0;

static std::atomic<bool> g_failed{false};
static constexpr DWORD kFailSafeMs = 30000;
static constexpr int kMinMissTries = 20;
static constexpr int kMaxErrors = 3;
static constexpr DWORD kErrWindowMs = 30000;
static constexpr DWORD kErrThrottleMs = 500;
static bool g_everFound = false;
static DWORD g_missSince = 0;
static int g_missTries = 0, g_errCount = 0;
static DWORD g_errWindowStart = 0, g_lastErrTick = 0;

static void UnhookOnce() {
    HHOOK h = g_hook.exchange(nullptr);
    if (h) UnhookWindowsHookEx(h);
}

static void TryClearPending() {
    if (!g_previewMode && g_frameDone && g_audioDone && !g_pendingCleared.exchange(true)) {
        Wh_SetIntValue(L"pendingStarts", 0);
    }
}

// Picks a video/GIF file (supports single file, folder, and Morning/Afternoon/Evening/Night subfolders)
static std::wstring PickLiveMedia(const ModSettings& s) {
    if (s.live.videoPath.empty()) return L"";
    std::wstring target = s.live.videoPath;
    DWORD attr = GetFileAttributesW(target.c_str());
    if (attr == INVALID_FILE_ATTRIBUTES) {
        FileLog(L"[Live] videoPath not found: %ls", target.c_str());
        return L"";
    }
    if (!(attr & FILE_ATTRIBUTE_DIRECTORY)) return target;

    if (s.timeBasedFolders) {
        std::wstring bucket = JoinPath(target, GetCurrentTimeBucketFolderName());
        if (DirectoryExists(bucket)) target = bucket;
    }

    auto collectVideos = [](const std::wstring& dir) {
        std::vector<std::wstring> files;
        WIN32_FIND_DATAW fd{};
        HANDLE h = FindFirstFileW(JoinPath(dir, L"*").c_str(), &fd);
        if (h != INVALID_HANDLE_VALUE) {
            do {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                    std::wstring fp = JoinPath(dir, fd.cFileName);
                    if (IsSupportedVideoExtension(GetFileExtensionLower(fp))) {
                        files.push_back(std::move(fp));
                    }
                }
            } while (FindNextFileW(h, &fd));
            FindClose(h);
        }
        return files;
    };

    std::vector<std::wstring> files = collectVideos(target);
    if (files.empty() && target != s.live.videoPath) {
        files = collectVideos(s.live.videoPath);
    }
    if (files.empty()) {
        FileLog(L"[Live] No video/GIF files found in: %ls", s.live.videoPath.c_str());
        return L"";
    }

    std::sort(files.begin(), files.end(), [](const std::wstring& a, const std::wstring& b) {
        return _wcsicmp(a.c_str(), b.c_str()) < 0;
    });

    if (s.live.folderOrder == 2) return files[0];
    if (s.live.folderOrder == 1) {
        int idx = Wh_GetIntValue(L"folderIndex", 0);
        if (idx < 0 || idx >= static_cast<int>(files.size())) idx = 0;
        if (!g_previewMode) Wh_SetIntValue(L"folderIndex", idx + 1);
        return files[idx];
    }
    return files[GetTickCount64() % files.size()];
}

static void BuildCachePath() {
    std::wstring key = g_mediaFile + L"|" + std::to_wstring(g_kW) + L"|" + std::to_wstring(g_kH) +
                       L"|" + std::to_wstring(g_cur.live.fitMode) + L"|raw";
    uint64_t h = Fnv1a64(key);
    wchar_t name[64];
    wsprintfW(name, L"frame_%08X%08X.bgra", static_cast<unsigned>(h >> 32), static_cast<unsigned>(h));
    g_cacheFile = JoinPath(g_storageDir, name);
}

static bool LoadFirstFrameCache() {
    HANDLE f = CreateFileW(g_cacheFile.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    CacheHdr hd{};
    DWORD got = 0;
    bool ok = ReadFile(f, &hd, sizeof(hd), &got, nullptr) && got == sizeof(hd) &&
              hd.magic == kFrameMagic && hd.w == static_cast<uint32_t>(g_kW) && hd.h == static_cast<uint32_t>(g_kH) &&
              ReadFile(f, g_shared.data(), static_cast<DWORD>(g_frameBytes), &got, nullptr) && got == g_frameBytes;
    CloseHandle(f);
    if (ok) g_seq = 1;
    return ok;
}

static void PruneFirstFrameCaches() {
    WIN32_FIND_DATAW fd{};
    HANDLE h = FindFirstFileW(JoinPath(g_storageDir, L"frame_*.bgra").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    struct Entry { std::wstring path; ULONGLONG t; };
    std::vector<Entry> v;
    FILETIME nowFt{};
    GetSystemTimeAsFileTime(&nowFt);
    ULONGLONG now = (static_cast<ULONGLONG>(nowFt.dwHighDateTime) << 32) | nowFt.dwLowDateTime;
    const ULONGLONG kMaxAge = 30ULL * 24 * 3600 * 10000000ULL;
    do {
        std::wstring p = JoinPath(g_storageDir, fd.cFileName);
        if (p == g_cacheFile) continue;
        ULONGLONG t = (static_cast<ULONGLONG>(fd.ftLastWriteTime.dwHighDateTime) << 32) | fd.ftLastWriteTime.dwLowDateTime;
        if (now > t && now - t > kMaxAge) DeleteFileW(p.c_str());
        else v.push_back({std::move(p), t});
    } while (FindNextFileW(h, &fd));
    FindClose(h);
    if (v.size() <= 5) return;
    std::sort(v.begin(), v.end(), [](const Entry& a, const Entry& b) { return a.t > b.t; });
    for (size_t i = 5; i < v.size(); ++i) DeleteFileW(v[i].path.c_str());
}

static void SaveFirstFrameCache(const uint8_t* px) {
    CreateDirectoryW(g_storageDir, nullptr);
    HANDLE f = CreateFileW(g_cacheFile.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    CacheHdr hd = {kFrameMagic, static_cast<uint32_t>(g_kW), static_cast<uint32_t>(g_kH), 0};
    DWORD w = 0;
    WriteFile(f, &hd, sizeof(hd), &w, nullptr);
    WriteFile(f, px, static_cast<DWORD>(g_frameBytes), &w, nullptr);
    CloseHandle(f);
    PruneFirstFrameCaches();
}

static void SaveLastFrame() {
    std::vector<uint8_t> copy(g_frameBytes);
    EnterCriticalSection(&g_cs);
    memcpy(copy.data(), g_shared.data(), g_frameBytes);
    LeaveCriticalSection(&g_cs);
    CreateDirectoryW(g_storageDir, nullptr);
    HANDLE f = CreateFileW(g_lastFrameTmp, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    CacheHdr hd = {kFrameMagic, static_cast<uint32_t>(g_kW), static_cast<uint32_t>(g_kH), 0};
    DWORD w = 0;
    bool ok = WriteFile(f, &hd, sizeof(hd), &w, nullptr) &&
              WriteFile(f, copy.data(), static_cast<DWORD>(g_frameBytes), &w, nullptr);
    CloseHandle(f);
    if (ok) MoveFileExW(g_lastFrameTmp, g_lastFrameFile, MOVEFILE_REPLACE_EXISTING);
}

static bool LoadLastFrame() {
    HANDLE f = CreateFileW(g_lastFrameFile, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    CacheHdr hd{};
    DWORD got = 0;
    bool ok = ReadFile(f, &hd, sizeof(hd), &got, nullptr) && got == sizeof(hd) &&
              hd.magic == kFrameMagic && hd.w == static_cast<uint32_t>(g_kW) && hd.h == static_cast<uint32_t>(g_kH) &&
              ReadFile(f, g_shared.data(), static_cast<DWORD>(g_frameBytes), &got, nullptr) && got == g_frameBytes;
    CloseHandle(f);
    if (ok) g_seq = 1;
    return ok;
}

static bool RenderFrame(const BYTE* data, size_t stride, bool flip, int sw, int sh,
                        uint8_t* out, std::vector<int>& xmap) {
    if (sw <= 0 || sh <= 0 || stride < static_cast<size_t>(sw) * 4) return false;
    float scX = 1.0f, scY = 1.0f;
    switch (g_cur.live.fitMode) {
        case kFitFill:   scX = static_cast<float>(g_kW) / sw; scY = static_cast<float>(g_kH) / sh; break;
        case kFitFit:    scX = scY = std::min(static_cast<float>(g_kW) / sw, static_cast<float>(g_kH) / sh); break;
        case kFitCenter: scX = scY = static_cast<float>(g_kW) / static_cast<float>(g_screenW); break;
        default:         scX = scY = std::max(static_cast<float>(g_kW) / sw, static_cast<float>(g_kH) / sh); break;
    }
    constexpr uint32_t kBlack = 0xFF000000u;
    for (int x = 0; x < g_kW; x++) {
        int sx = static_cast<int>(std::floor(((float)x + 0.5f - g_kW * 0.5f) / scX + sw * 0.5f));
        xmap[x] = (sx >= 0 && sx < sw) ? sx : -1;
    }
    for (int y = 0; y < g_kH; y++) {
        uint32_t* dst = reinterpret_cast<uint32_t*>(out + static_cast<size_t>(y) * g_kW * 4);
        int sy = static_cast<int>(std::floor(((float)y + 0.5f - g_kH * 0.5f) / scY + sh * 0.5f));
        if (sy < 0 || sy >= sh) {
            for (int x = 0; x < g_kW; x++) dst[x] = kBlack;
            continue;
        }
        int row = flip ? (sh - 1 - sy) : sy;
        const uint32_t* src = reinterpret_cast<const uint32_t*>(data + static_cast<size_t>(row) * stride);
        for (int x = 0; x < g_kW; x++) dst[x] = xmap[x] < 0 ? kBlack : (src[xmap[x]] | kBlack);
    }
    return true;
}

static void PostProcessFinishedFrame(uint32_t* px) {
    size_t n = static_cast<size_t>(g_kW) * g_kH;
    bool keepBlack = (g_cur.live.fitMode == kFitFit || g_cur.live.fitMode == kFitCenter);
    g_cf.ApplyInPlace(px, n, keepBlack);
    if (!g_textOverlay.empty()) {
        BlendSparseOverlayInPlace(px, n, g_textOverlay);
    }
}

// ---------- WASAPI Shared Audio Thread ----------
static DWORD WINAPI AudioThread(LPVOID) {
    bool coOk = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    bool mfOk = SUCCEEDED(MFStartup(MF_VERSION));
    IMFSourceReader* rd = nullptr;
    IMMDeviceEnumerator* en = nullptr;
    IMMDevice* dev = nullptr;
    IAudioClient* ac = nullptr;
    IAudioRenderClient* rc = nullptr;
    do {
        if (!mfOk) break;
        const DWORD AS = static_cast<DWORD>(MF_SOURCE_READER_FIRST_AUDIO_STREAM);
        if (FAILED(MFCreateSourceReaderFromURL(g_mediaFile.c_str(), nullptr, &rd)) || !rd) break;
        rd->SetStreamSelection(static_cast<DWORD>(MF_SOURCE_READER_ALL_STREAMS), FALSE);
        IMFMediaType* nat = nullptr;
        if (FAILED(rd->SetStreamSelection(AS, TRUE)) || FAILED(rd->GetNativeMediaType(AS, 0, &nat)) || !nat) break;
        UINT32 ch = std::clamp<UINT32>(MFGetAttributeUINT32(nat, MF_MT_AUDIO_NUM_CHANNELS, 2), 1, 2);
        UINT32 rate = MFGetAttributeUINT32(nat, MF_MT_AUDIO_SAMPLES_PER_SECOND, 48000);
        nat->Release();

        IMFMediaType* mt = nullptr;
        if (FAILED(MFCreateMediaType(&mt)) || !mt) break;
        mt->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
        mt->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_Float);
        mt->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, ch);
        mt->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, rate);
        mt->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 32);
        mt->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT, ch * 4);
        mt->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, rate * ch * 4);
        HRESULT hr = rd->SetCurrentMediaType(AS, nullptr, mt);
        mt->Release();
        if (FAILED(hr)) break;

        if (FAILED(CoCreateInstance(kClsidMMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                    __uuidof(IMMDeviceEnumerator), reinterpret_cast<void**>(&en))) || !en) break;
        if (FAILED(en->GetDefaultAudioEndpoint(eRender, eConsole, &dev)) || !dev) break;
        if (FAILED(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&ac))) || !ac) break;

        WAVEFORMATEX wf{};
        wf.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
        wf.nChannels = static_cast<WORD>(ch);
        wf.nSamplesPerSec = rate;
        wf.wBitsPerSample = 32;
        wf.nBlockAlign = static_cast<WORD>(ch * 4);
        wf.nAvgBytesPerSec = rate * wf.nBlockAlign;
        if (FAILED(ac->Initialize(AUDCLNT_SHAREMODE_SHARED,
                                  AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM | AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY,
                                  2000000, 0, &wf, nullptr))) break;

        UINT32 bufFrames = 0;
        ac->GetBufferSize(&bufFrames);
        if (FAILED(ac->GetService(__uuidof(IAudioRenderClient), reinterpret_cast<void**>(&rc))) || !rc) break;

        std::vector<uint8_t> pend;
        size_t pos = 0;
        bool ended = false, running = false;
        LONG seen = g_loopSerial.load();
        const UINT32 frameBytes = ch * 4;
        float gain = 0.0f;
        const float fadeStep = 1.0f / static_cast<float>(rate * 0.6);

        while (!g_stop && !g_decoderDone) {
            if (g_idlePaused.load() && g_audioDone && (!running || gain <= 0.001f)) {
                gain = 0.0f;
                if (running) { ac->Stop(); running = false; }
                Sleep(100);
                continue;
            }
            if (seen != g_loopSerial.load()) {
                seen = g_loopSerial.load();
                PROPVARIANT pv;
                PropVariantInit(&pv);
                pv.vt = VT_I8;
                pv.hVal.QuadPart = 0;
                rd->SetCurrentPosition(kGuidNull, pv);
                pend.clear();
                pos = 0;
                ended = false;
                ac->Stop();
                ac->Reset();
                gain = 0.0f;
                running = false;
            }
            if (pos >= pend.size() && !ended) {
                pend.clear();
                pos = 0;
                DWORD flags = 0;
                IMFSample* s = nullptr;
                hr = rd->ReadSample(AS, 0, nullptr, &flags, nullptr, &s);
                if (FAILED(hr) || (flags & MF_SOURCE_READERF_ERROR)) { if (s) s->Release(); break; }
                if (flags & MF_SOURCE_READERF_ENDOFSTREAM) ended = true;
                if (s) {
                    IMFMediaBuffer* b = nullptr;
                    if (SUCCEEDED(s->ConvertToContiguousBuffer(&b)) && b) {
                        BYTE* d = nullptr;
                        DWORD cur = 0;
                        if (SUCCEEDED(b->Lock(&d, nullptr, &cur)) && d) {
                            pend.assign(d, d + cur);
                            if (!g_audioDone) { g_audioDone = true; TryClearPending(); }
                            b->Unlock();
                        }
                        b->Release();
                    }
                    s->Release();
                }
            }
            if (g_idlePaused.load() && gain <= 0.001f) { Sleep(10); continue; }
            UINT32 padding = 0;
            if (FAILED(ac->GetCurrentPadding(&padding))) break;
            UINT32 freeFrames = bufFrames > padding ? bufFrames - padding : 0;
            UINT32 haveFrames = static_cast<UINT32>((pend.size() - pos) / frameBytes);
            if (haveFrames == 0) pos = pend.size();
            UINT32 n = std::min(freeFrames, haveFrames);
            if (n > 0) {
                BYTE* outBuf = nullptr;
                if (FAILED(rc->GetBuffer(n, &outBuf)) || !outBuf) break;
                float vol = static_cast<float>(g_cur.live.audioVolume) / 100.0f;
                vol *= vol;
                const float* in = reinterpret_cast<const float*>(pend.data() + pos);
                float* o = reinterpret_cast<float*>(outBuf);
                const float tgt = g_idlePaused.load() ? 0.0f : 1.0f;
                for (UINT32 i = 0; i < n; i++) {
                    if (gain < tgt) gain = std::min(tgt, gain + fadeStep);
                    else if (gain > tgt) gain = std::max(tgt, gain - fadeStep);
                    for (UINT32 c = 0; c < ch; c++) o[i * ch + c] = in[i * ch + c] * vol * gain;
                }
                rc->ReleaseBuffer(n, 0);
                if (!g_audioDone) { g_audioDone = true; TryClearPending(); }
                pos += static_cast<size_t>(n) * frameBytes;
                if (!running) { ac->Start(); running = true; }
            }
            Sleep(10);
        }
    } while (false);

    if (ac) ac->Stop();
    SafeRelease(rc); SafeRelease(ac); SafeRelease(dev); SafeRelease(en); SafeRelease(rd);
    if (mfOk) MFShutdown();
    if (coOk) CoUninitialize();
    g_audioDone = true;
    TryClearPending();
    return 0;
}

// ---------- D3D11 Hardware Video Decoder Helper ----------
struct GpuState {
    ID3D11Device* dev = nullptr;
    ID3D11DeviceContext* ctx = nullptr;
    IMFDXGIDeviceManager* mgr = nullptr;
    ID3D11Texture2D* staging = nullptr;
    UINT stW = 0, stH = 0;
    DXGI_FORMAT stFmt = DXGI_FORMAT_UNKNOWN;

    bool Init() {
        D3D_FEATURE_LEVEL fl;
        UINT flags = D3D11_CREATE_DEVICE_VIDEO_SUPPORT | D3D11_CREATE_DEVICE_BGRA_SUPPORT;
        if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
                                     nullptr, 0, D3D11_SDK_VERSION, &dev, &fl, &ctx)) || !dev || !ctx) {
            return false;
        }
        ID3D11Multithread* mtp = nullptr;
        if (SUCCEEDED(dev->QueryInterface(__uuidof(ID3D11Multithread), reinterpret_cast<void**>(&mtp))) && mtp) {
            mtp->SetMultithreadProtected(TRUE);
            mtp->Release();
        }
        UINT token = 0;
        if (FAILED(MFCreateDXGIDeviceManager(&token, &mgr)) || !mgr) return false;
        return SUCCEEDED(mgr->ResetDevice(dev, token));
    }

    bool Map(IMFSample* s, D3D11_MAPPED_SUBRESOURCE& m, UINT& w, UINT& h) {
        IMFMediaBuffer* b = nullptr;
        if (FAILED(s->GetBufferByIndex(0, &b)) || !b) return false;
        bool ok = false;
        IMFDXGIBuffer* db = nullptr;
        if (SUCCEEDED(b->QueryInterface(__uuidof(IMFDXGIBuffer), reinterpret_cast<void**>(&db))) && db) {
            ID3D11Texture2D* tex = nullptr;
            if (SUCCEEDED(db->GetResource(__uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&tex))) && tex) {
                UINT sub = 0;
                db->GetSubresourceIndex(&sub);
                D3D11_TEXTURE2D_DESC d{};
                tex->GetDesc(&d);
                if (!staging || stW != d.Width || stH != d.Height || stFmt != d.Format) {
                    SafeRelease(staging);
                    D3D11_TEXTURE2D_DESC sd = d;
                    sd.Usage = D3D11_USAGE_STAGING;
                    sd.BindFlags = 0;
                    sd.MiscFlags = 0;
                    sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
                    sd.ArraySize = 1;
                    sd.MipLevels = 1;
                    if (SUCCEEDED(dev->CreateTexture2D(&sd, nullptr, &staging))) {
                        stW = d.Width; stH = d.Height; stFmt = d.Format;
                    }
                }
                if (staging) {
                    ctx->CopySubresourceRegion(staging, 0, 0, 0, 0, tex, sub, nullptr);
                    if (SUCCEEDED(ctx->Map(staging, 0, D3D11_MAP_READ, 0, &m))) {
                        w = d.Width; h = d.Height; ok = true;
                    }
                }
                tex->Release();
            }
            db->Release();
        }
        b->Release();
        return ok;
    }

    void Unmap() { if (ctx && staging) ctx->Unmap(staging, 0); }
    ~GpuState() { SafeRelease(staging); SafeRelease(mgr); SafeRelease(ctx); SafeRelease(dev); }
};

// ---------- Video Decoder (Media Foundation + D3D11/CPU) ----------
static DWORD DecodeVideoRun(bool gpu) {
    struct ExitGuard {
        ~ExitGuard() {
            if (g_gpuActive && !g_decPublished && !g_stop) return;
            if (g_seq == 0) g_decodeDead = true;
            g_decoderDone = true;
            if (!g_previewMode) Wh_SetIntValue(L"pendingStarts", 0);
        }
    } exitGuard;

    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    struct CoGuard { bool on; ~CoGuard() { if (on) CoUninitialize(); } } coGuard{SUCCEEDED(hrCo)};
    timeBeginPeriod(1);
    struct TimerGuard { ~TimerGuard() { timeEndPeriod(1); } } timerGuard;

    if (FAILED(MFStartup(MF_VERSION))) return 1;
    struct MfGuard { ~MfGuard() { MFShutdown(); } } mfGuard;

    IMFAttributes* at = nullptr;
    MFCreateAttributes(&at, 1);
    if (at) at->SetUINT32(MF_SOURCE_READER_ENABLE_ADVANCED_VIDEO_PROCESSING, TRUE);

    GpuState gs;
    g_gpuActive = false;
    if (gpu) {
        if (at && gs.Init()) {
            at->SetUnknown(MF_SOURCE_READER_D3D_MANAGER, gs.mgr);
            at->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS, TRUE);
            g_gpuActive = true;
        } else {
            gpu = false;
        }
    }

    IMFSourceReader* rd = nullptr;
    HRESULT hr = MFCreateSourceReaderFromURL(g_mediaFile.c_str(), at, &rd);
    if (at) at->Release();
    if (FAILED(hr) || !rd) {
        FileLog(L"[Live] Failed to open video (hr=0x%08lX): %ls", static_cast<unsigned long>(hr), g_mediaFile.c_str());
        return 1;
    }

    const DWORD VS = static_cast<DWORD>(MF_SOURCE_READER_FIRST_VIDEO_STREAM);
    rd->SetStreamSelection(static_cast<DWORD>(MF_SOURCE_READER_ALL_STREAMS), FALSE);
    rd->SetStreamSelection(VS, TRUE);

    IMFMediaType* mt = nullptr;
    if (FAILED(MFCreateMediaType(&mt)) || !mt) { rd->Release(); return 1; }
    mt->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
    mt->SetGUID(MF_MT_SUBTYPE, gpu ? MFVideoFormat_ARGB32 : MFVideoFormat_RGB32);
    {
        IMFMediaType* nat = nullptr;
        UINT32 nw = 0, nh = 0;
        if (SUCCEEDED(rd->GetNativeMediaType(VS, 0, &nat)) && nat) {
            MFGetAttributeSize(nat, MF_MT_FRAME_SIZE, &nw, &nh);
            g_natW = nw; g_natH = nh;
            nat->Release();
        }
        if (nw > 0 && nh > 0) {
            float sc = (g_cur.live.fitMode == kFitFit)
                           ? std::min(static_cast<float>(g_kW) / nw, static_cast<float>(g_kH) / nh)
                           : ((g_cur.live.fitMode == kFitCenter)
                                  ? 1.0f
                                  : std::max(static_cast<float>(g_kW) / nw, static_cast<float>(g_kH) / nh));
            if (sc < 0.98f) {
                UINT32 tw = (static_cast<UINT32>(nw * sc + 0.5f) + 1) & ~1u;
                UINT32 th = (static_cast<UINT32>(nh * sc + 0.5f) + 1) & ~1u;
                if (tw >= 2 && th >= 2) MFSetAttributeSize(mt, MF_MT_FRAME_SIZE, tw, th);
            }
        }
    }
    hr = rd->SetCurrentMediaType(VS, nullptr, mt);
    if (FAILED(hr)) {
        mt->DeleteItem(MF_MT_FRAME_SIZE);
        hr = rd->SetCurrentMediaType(VS, nullptr, mt);
    }
    mt->Release();
    if (FAILED(hr)) { rd->Release(); return 1; }

    UINT32 sw = 0, sh = 0, visH = 0;
    LONG stride = 0;
    auto readType = [&]() {
        IMFMediaType* cur = nullptr;
        if (SUCCEEDED(rd->GetCurrentMediaType(VS, &cur)) && cur) {
            MFGetAttributeSize(cur, MF_MT_FRAME_SIZE, &sw, &sh);
            stride = static_cast<LONG>(MFGetAttributeUINT32(cur, MF_MT_DEFAULT_STRIDE, sw * 4));
            visH = sh;
            MFVideoArea ap{};
            if (SUCCEEDED(cur->GetBlob(MF_MT_MINIMUM_DISPLAY_APERTURE, reinterpret_cast<UINT8*>(&ap), sizeof(ap), nullptr)) &&
                ap.Area.cy > 0 && static_cast<UINT32>(ap.Area.cy) <= sh && ap.OffsetY.value == 0) {
                visH = static_cast<UINT32>(ap.Area.cy);
            }
            if (g_natW == sw && g_natH > 0 && g_natH < visH) visH = g_natH;
            cur->Release();
        }
    };
    readType();
    if (!sw || !sh) { rd->Release(); return 1; }

    std::vector<uint8_t> tmp(g_frameBytes), rawFirst;
    std::vector<int> xmap(g_kW);
    ULONGLONG startTick = GetTickCount64(), t0 = startTick;
    LONG seqAtRewind = -1;
    bool firstPublished = false, savedOnce = false;
    LONGLONG lastKeptTs = -1;
    int gpuMiss = 0;

    while (!g_stop) {
        if (g_idlePaused.load() && firstPublished) { Sleep(100); continue; }
        DWORD actual = 0, flags = 0;
        LONGLONG ts = 0;
        IMFSample* sample = nullptr;
        hr = rd->ReadSample(VS, 0, &actual, &flags, &ts, &sample);
        if (FAILED(hr) || (flags & MF_SOURCE_READERF_ERROR)) { if (sample) sample->Release(); break; }
        if (flags & MF_SOURCE_READERF_ENDOFSTREAM) {
            PROPVARIANT pv;
            PropVariantInit(&pv);
            pv.vt = VT_I8;
            pv.hVal.QuadPart = 0;
            rd->SetCurrentPosition(kGuidNull, pv);
            t0 = GetTickCount64();
            if (g_seq == seqAtRewind) Sleep(500);
            seqAtRewind = g_seq;
            g_loopSerial++;
            if (sample) sample->Release();
            continue;
        }
        if (flags & MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED) readType();
        if (!sample) continue;

        if (g_lowBat.load() && (g_cur.live.lowBatteryLevel == 1 || g_cur.live.lowBatteryLevel == 2) && firstPublished) {
            const LONGLONG minGap = (g_cur.live.lowBatteryLevel == 1) ? 300000LL : 600000LL;
            if (lastKeptTs >= 0 && ts >= lastKeptTs && ts - lastKeptTs < minGap) {
                sample->Release();
                continue;
            }
        }
        lastKeptTs = ts;

        bool have = false;
        if (gpu) {
            D3D11_MAPPED_SUBRESOURCE mp{};
            UINT tw = 0, th = 0;
            if (gs.Map(sample, mp, tw, th)) {
                if (mp.pData && mp.RowPitch >= sw * 4 && th > 0) {
                    have = RenderFrame(static_cast<const BYTE*>(mp.pData), mp.RowPitch, false,
                                       static_cast<int>(sw), static_cast<int>(std::min<UINT>(visH ? visH : sh, th)),
                                       tmp.data(), xmap);
                }
                gs.Unmap();
            }
        }
        if (!gpu) {
            IMFMediaBuffer* buf = nullptr;
            if (SUCCEEDED(sample->ConvertToContiguousBuffer(&buf)) && buf) {
                BYTE* data = nullptr;
                DWORD maxLen = 0, curLen = 0;
                if (SUCCEEDED(buf->Lock(&data, &maxLen, &curLen)) && data) {
                    bool flip = stride < 0;
                    size_t absStride = stride < 0 ? static_cast<size_t>(-static_cast<long long>(stride))
                                                  : static_cast<size_t>(stride);
                    if (absStride >= static_cast<size_t>(sw) * 4 && absStride * sh <= curLen) {
                        have = RenderFrame(data, absStride, flip, static_cast<int>(sw),
                                           static_cast<int>(visH && visH < sh ? visH : sh), tmp.data(), xmap);
                    }
                    buf->Unlock();
                }
                buf->Release();
            }
        }
        sample->Release();

        if (!have) {
            if (gpu && !firstPublished && ++gpuMiss >= 10) break;
            continue;
        }

        if (g_needSave && rawFirst.empty()) rawFirst = tmp;
        PostProcessFinishedFrame(reinterpret_cast<uint32_t*>(tmp.data()));

        if (!g_cur.live.paused) {
            ULONGLONG mediaMs = static_cast<ULONGLONG>(ts / 10000);
            ULONGLONG due = t0 + mediaMs * 100ULL / static_cast<ULONGLONG>(g_cur.live.speed);
            for (;;) {
                ULONGLONG now = GetTickCount64();
                if (g_stop || now >= due) {
                    if (now > due + 250) t0 += (now - due);
                    break;
                }
                Sleep(static_cast<DWORD>(std::min<ULONGLONG>(due - now, 4)));
            }
            if (g_stop) break;
        }

        EnterCriticalSection(&g_cs);
        memcpy(g_shared.data(), tmp.data(), g_frameBytes);
        InterlockedIncrement(&g_seq);
        LeaveCriticalSection(&g_cs);
        HWND w = g_wnd;
        if (w) PostMessageW(w, WM_NULL, 0, 0);

        if (!firstPublished) {
            firstPublished = true;
            g_decPublished = true;
            g_frameDone = true;
            TryClearPending();
            FileLog(gpu ? L"[Live] Video active (D3D11 GPU)" : L"[Live] Video active (CPU)");
        }
        if (g_needSave) {
            g_needSave = false;
            SaveFirstFrameCache(rawFirst.empty() ? tmp.data() : rawFirst.data());
        }
        if (g_saveLast && !savedOnce && GetTickCount64() - startTick > 10000) {
            savedOnce = true;
            SaveLastFrame();
        }
        if (g_cur.live.paused) break;
    }

    rd->Release();
    if (g_saveLast && g_seq > 0) SaveLastFrame();
    return 0;
}

// ---------- Animated GIF Decoder (WIC) ----------
static UINT WicU16(IWICMetadataQueryReader* q, const wchar_t* name, UINT def) {
    UINT v = def;
    if (!q) return v;
    PROPVARIANT pv;
    PropVariantInit(&pv);
    if (SUCCEEDED(q->GetMetadataByName(name, &pv))) {
        if (pv.vt == VT_UI2) v = pv.uiVal;
        else if (pv.vt == VT_UI1) v = pv.bVal;
    }
    PropVariantClear(&pv);
    return v;
}

static DWORD DecodeGifRun() {
    struct ExitGuard {
        ~ExitGuard() {
            if (g_seq == 0) g_decodeDead = true;
            g_decoderDone = true;
            if (!g_previewMode) Wh_SetIntValue(L"pendingStarts", 0);
        }
    } exitGuard;

    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    struct CoGuard { bool on; ~CoGuard() { if (on) CoUninitialize(); } } coGuard{SUCCEEDED(hrCo)};
    timeBeginPeriod(1);
    struct TimerGuard { ~TimerGuard() { timeEndPeriod(1); } } timerGuard;

    ComPtr<IWICImagingFactory> fac;
    ComPtr<IWICBitmapDecoder> dec;
    if (FAILED(CoCreateInstance(kCLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                kIID_IWICImagingFactory, fac.PutVoid())) || !fac) return 1;
    if (FAILED(fac->CreateDecoderFromFilename(g_mediaFile.c_str(), nullptr, GENERIC_READ,
                                              WICDecodeMetadataCacheOnDemand, dec.Put())) || !dec) return 1;
    UINT count = 0;
    dec->GetFrameCount(&count);
    if (count == 0) return 1;

    UINT lw = 0, lh = 0;
    {
        ComPtr<IWICMetadataQueryReader> q;
        if (SUCCEEDED(dec->GetMetadataQueryReader(q.Put())) && q) {
            lw = WicU16(q.Get(), L"/logscrdesc/Width", 0);
            lh = WicU16(q.Get(), L"/logscrdesc/Height", 0);
        }
    }
    if (!lw || !lh) {
        ComPtr<IWICBitmapFrameDecode> f0;
        if (SUCCEEDED(dec->GetFrame(0, f0.Put())) && f0) f0->GetSize(&lw, &lh);
    }
    if (!lw || !lh || lw > 8192 || lh > 8192 || static_cast<uint64_t>(lw) * lh > 3840ULL * 2160ULL) return 1;

    std::vector<uint32_t> canvas(static_cast<size_t>(lw) * lh, 0), prev, frame;
    std::vector<uint8_t> tmp(g_frameBytes), rawFirst;
    std::vector<int> xmap(g_kW);
    ULONGLONG startTick = GetTickCount64(), nextDue = startTick;
    bool firstPublished = false, savedOnce = false;
    UINT idx = 0;

    while (!g_stop) {
        if (g_idlePaused.load() && firstPublished) {
            Sleep(100);
            nextDue = GetTickCount64();
            continue;
        }
        ComPtr<IWICBitmapFrameDecode> fr;
        if (FAILED(dec->GetFrame(idx, fr.Put())) || !fr) break;

        ComPtr<IWICMetadataQueryReader> q;
        fr->GetMetadataQueryReader(q.Put());
        UINT left = WicU16(q.Get(), L"/imgdesc/Left", 0);
        UINT top = WicU16(q.Get(), L"/imgdesc/Top", 0);
        UINT delay = WicU16(q.Get(), L"/grctlext/Delay", 10);
        UINT disp = WicU16(q.Get(), L"/grctlext/Disposal", 0);

        UINT fw = 0, fh = 0;
        bool ok = false;
        ComPtr<IWICFormatConverter> cv;
        if (SUCCEEDED(fac->CreateFormatConverter(cv.Put())) && cv &&
            SUCCEEDED(cv->Initialize(fr.Get(), kGUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone,
                                     nullptr, 0.0, WICBitmapPaletteTypeCustom)) &&
            SUCCEEDED(cv->GetSize(&fw, &fh)) && fw && fh && fw <= lw && fh <= lh) {
            frame.resize(static_cast<size_t>(fw) * fh);
            ok = SUCCEEDED(cv->CopyPixels(nullptr, fw * 4, static_cast<UINT>(frame.size() * 4),
                                          reinterpret_cast<BYTE*>(frame.data())));
        }
        if (!ok) break;

        if (disp == 3) prev = canvas;
        for (UINT y = 0; y < fh && top + y < lh; y++) {
            for (UINT x = 0; x < fw && left + x < lw; x++) {
                uint32_t p = frame[static_cast<size_t>(y) * fw + x];
                if (p >> 24) canvas[static_cast<size_t>(top + y) * lw + (left + x)] = p;
            }
        }
        if (!RenderFrame(reinterpret_cast<const BYTE*>(canvas.data()), static_cast<size_t>(lw) * 4,
                         false, static_cast<int>(lw), static_cast<int>(lh), tmp.data(), xmap)) break;

        if (g_needSave && rawFirst.empty()) rawFirst = tmp;
        PostProcessFinishedFrame(reinterpret_cast<uint32_t*>(tmp.data()));

        for (;;) {
            ULONGLONG now = GetTickCount64();
            if (g_stop || now >= nextDue) {
                if (now > nextDue + 250) nextDue = now;
                break;
            }
            Sleep(static_cast<DWORD>(std::min<ULONGLONG>(nextDue - now, 4)));
        }
        if (g_stop) break;

        EnterCriticalSection(&g_cs);
        memcpy(g_shared.data(), tmp.data(), g_frameBytes);
        InterlockedIncrement(&g_seq);
        LeaveCriticalSection(&g_cs);
        HWND w = g_wnd;
        if (w) PostMessageW(w, WM_NULL, 0, 0);

        if (!firstPublished) {
            firstPublished = true;
            g_decPublished = true;
            g_frameDone = true;
            TryClearPending();
            FileLog(L"[Live] Animated GIF active.");
        }
        if (g_needSave) {
            g_needSave = false;
            SaveFirstFrameCache(rawFirst.empty() ? tmp.data() : rawFirst.data());
        }
        if (g_saveLast && !savedOnce && GetTickCount64() - startTick > 10000) {
            savedOnce = true;
            SaveLastFrame();
        }
        if (g_cur.live.paused || count <= 1) break;

        UINT d = (delay <= 1) ? 10 : delay;
        nextDue += static_cast<ULONGLONG>(d) * 10ULL * 100ULL / static_cast<ULONGLONG>(g_cur.live.speed);
        if (disp == 2) {
            for (UINT y = 0; y < fh && top + y < lh; y++)
                for (UINT x = 0; x < fw && left + x < lw; x++)
                    canvas[static_cast<size_t>(top + y) * lw + (left + x)] = 0;
        } else if (disp == 3 && !prev.empty()) {
            canvas = prev;
        }
        if (++idx >= count) {
            idx = 0;
            std::fill(canvas.begin(), canvas.end(), 0u);
            g_loopSerial++;
        }
    }

    if (g_saveLast && g_seq > 0) SaveLastFrame();
    return 0;
}

static DWORD WINAPI DecodeThread(LPVOID) {
    try {
        if (g_isGif) return DecodeGifRun();
        DWORD r = DecodeVideoRun(g_cur.live.hwDecode);
        if (g_cur.live.hwDecode && g_gpuActive && !g_decPublished && !g_stop) {
            FileLog(L"[Live] Hardware decode failed -> retrying software decode.");
            g_gpuActive = false;
            r = DecodeVideoRun(false);
        }
        return r;
    } catch (...) {
        g_decodeDead = true;
        return 1;
    }
}

// ---------- XAML Helpers (LogonUI.exe & LockApp.exe) ----------
static Xaml::DependencyObject FindByName(Xaml::DependencyObject const& o, winrt::hstring const& target, int depth) {
    if (depth > 60) return nullptr;
    if (auto fe = o.try_as<Xaml::FrameworkElement>()) {
        if (fe.Name() == target) return o;
    }
    int n = Xaml::Media::VisualTreeHelper::GetChildrenCount(o);
    for (int i = 0; i < n; i++) {
        auto r = FindByName(Xaml::Media::VisualTreeHelper::GetChild(o, i), target, depth + 1);
        if (r) return r;
    }
    return nullptr;
}

struct SceneNodes {
    Xaml::DependencyObject msg{nullptr}, lock{nullptr}, cred{nullptr}, imgA{nullptr}, imgB{nullptr};
};

static void CollectNodes(Xaml::DependencyObject const& o, int depth, SceneNodes& s) {
    if (depth > 60) return;
    if (auto fe = o.try_as<Xaml::FrameworkElement>()) {
        auto n = fe.Name();
        if (!n.empty()) {
            if (!s.msg && n == L"DisplayMessageUserControl") s.msg = o;
            else if (!s.lock && n == L"LockScreenUserControl") s.lock = o;
            else if (!s.cred && n == L"RequestCredentialUserControl") s.cred = o;
            else if (!s.imgA && n == L"LockLogonImage") s.imgA = o;
            else if (!s.imgB && n == L"SwapLockLogonImage") s.imgB = o;
        }
    }
    int cnt = Xaml::Media::VisualTreeHelper::GetChildrenCount(o);
    for (int i = 0; i < cnt; i++) CollectNodes(Xaml::Media::VisualTreeHelper::GetChild(o, i), depth + 1, s);
}

static void EnsureBitmap() {
    if (g_wb) return;
    Xaml::Media::Imaging::WriteableBitmap wb(g_kW, g_kH);
    winrt::com_ptr<IBufferByteAccess> bba;
    winrt::check_hresult(winrt::get_unknown(wb.PixelBuffer())->QueryInterface(kIidBufferByteAccess, bba.put_void()));
    uint8_t* p = nullptr;
    winrt::check_hresult(bba->Buffer(&p));
    uint32_t* px = reinterpret_cast<uint32_t*>(p);
    for (int i = 0; i < g_kW * g_kH; i++) px[i] = 0xFF000000u;
    g_pixels = p;
    g_wb = wb;
    g_wb.Invalidate();
}

static void UpdateBrush(Xaml::DependencyObject const& content, Xaml::DependencyObject const& o) {
    auto fe = o ? o.try_as<Xaml::FrameworkElement>() : nullptr;
    bool msg = fe && fe.Visibility() == Xaml::Visibility::Visible && fe.ActualWidth() > 0;
    g_msgSceneUp = msg;
    bool hideOnShutdown = !g_cur.live.showOnShutdown;
    if (msg && hideOnShutdown) {
        if (g_brushOn && g_rootGrid) {
            g_rootGrid.Background(g_origBrush);
            g_brushOn = false;
        }
        return;
    }
    if (msg && !g_brushOn) {
        if (Xaml::Media::VisualTreeHelper::GetChildrenCount(content) < 1) return;
        auto g = Xaml::Media::VisualTreeHelper::GetChild(content, 0).try_as<Xaml::Controls::Grid>();
        if (!g) return;
        g_origBrush = g.Background();
        Xaml::Media::ImageBrush b;
        b.ImageSource(g_wb);
        b.Stretch(Xaml::Media::Stretch::UniformToFill);
        g.Background(b);
        g_rootGrid = g;
        g_brushOn = true;
    } else if (!msg && g_brushOn) {
        if (g_rootGrid) g_rootGrid.Background(g_origBrush);
        g_brushOn = false;
    }
}

static void UpdatePasswordScene(Xaml::DependencyObject const& o, Xaml::DependencyObject const& l) {
    auto fe = o ? o.try_as<Xaml::FrameworkElement>() : nullptr;
    bool credVisible = fe && fe.Visibility() == Xaml::Visibility::Visible && fe.ActualWidth() > 0;
    auto lfe = l ? l.try_as<Xaml::FrameworkElement>() : nullptr;
    bool pw = credVisible && lfe && lfe.Visibility() != Xaml::Visibility::Visible;
    if (pw != g_pwScene) {
        if (!g_pwScene && pw) g_pwShownTick = GetTickCount();
        if (g_pwScene && !pw) {
            g_pwGoneTick = GetTickCount();
            if (GetTickCount() - g_pwShownTick >= 1000) Wh_SetIntValue(L"pendingStarts", 0);
        }
        g_pwScene = pw;
    }
}

static bool AttachImage(Xaml::Controls::Image const& im, bool isA) {
    auto cur = im.Source();
    if (cur && cur == g_wb) return true;
    if (isA) { g_origSrcA = cur; g_origStrA = im.Stretch(); g_savedA = true; }
    else { g_origSrcB = cur; g_origStrB = im.Stretch(); g_savedB = true; }
    im.Source(g_wb);
    im.Stretch(Xaml::Media::Stretch::UniformToFill);
    auto after = im.Source();
    return after && after == g_wb;
}

static void RestoreImages() {
    try {
        if (g_imgA && g_savedA && g_imgA.Source() == g_wb) { g_imgA.Source(g_origSrcA); g_imgA.Stretch(g_origStrA); }
        if (g_imgB && g_savedB && g_imgB.Source() == g_wb) { g_imgB.Source(g_origSrcB); g_imgB.Stretch(g_origStrB); }
    } catch (...) {}
}

static void TeardownXaml() {
    RestoreImages();
    try {
        if (g_brushOn && g_rootGrid) g_rootGrid.Background(g_origBrush);
    } catch (...) {}
    g_rootGrid = nullptr; g_origBrush = nullptr; g_brushOn = false;
    g_imgA = nullptr; g_imgB = nullptr;
    g_origSrcA = nullptr; g_origSrcB = nullptr;
    g_wb = nullptr; g_pixels = nullptr;
    g_tornDown = true;
}

static void TripFailSafe(const wchar_t* reason) {
    if (g_failed.exchange(true)) return;
    FileLog(L"[Live] FAIL-SAFE TRIPPED: %ls -> restored original wallpaper.", reason);
    if (!g_tornDown) TeardownXaml();
    g_stop = true;
}

static void OnStepError(const wchar_t* what) {
    DWORD now = GetTickCount();
    if (g_pwGoneTick && now - g_pwGoneTick < 10000) return;
    if (g_lastErrTick && now - g_lastErrTick < kErrThrottleMs) return;
    g_lastErrTick = now;
    if (g_errCount == 0 || now - g_errWindowStart > kErrWindowMs) {
        g_errWindowStart = now;
        g_errCount = 0;
    }
    g_errCount++;
    FileLog(L"[Live] UI ERROR #%d: %ls", g_errCount, what);
    if (g_errCount >= kMaxErrors) TripFailSafe(L"too many XAML UI errors");
}

static void StepLogonUi() {
    if (g_failed) return;
    try {
        DWORD now = GetTickCount();
        bool light = now < g_lightUntil.load();
        EnsureBitmap();

        if (g_seq == 0) {
            if (g_decodeDead || now - g_initTick >= kFailSafeMs) {
                TripFailSafe(g_decodeDead ? L"decoder failed" : L"no frame before timeout");
            }
            return;
        }

        if (g_seq != g_lastSeq && TryEnterCriticalSection(&g_cs)) {
            memcpy(g_pixels, g_shared.data(), g_frameBytes);
            g_lastSeq = g_seq;
            LeaveCriticalSection(&g_cs);
            g_wb.Invalidate();
        }

        bool both = g_imgA && g_imgB;
        DWORD interval = both ? (light ? 250u : 1000u) : (now - g_initTick < 5000 ? 30u : 100u);
        if (now - g_lastFind >= interval) {
            g_lastFind = now;
            auto window = Xaml::Window::Current();
            auto content = window ? window.Content() : nullptr;
            if (content) {
                SceneNodes sn;
                CollectNodes(content, 0, sn);
                UpdateBrush(content, sn.msg);
                UpdatePasswordScene(sn.cred, sn.lock);
                g_imgA = sn.imgA ? sn.imgA.try_as<Xaml::Controls::Image>() : nullptr;
                g_imgB = sn.imgB ? sn.imgB.try_as<Xaml::Controls::Image>() : nullptr;
            } else {
                g_imgA = nullptr; g_imgB = nullptr;
            }

            if (g_imgA || g_imgB || g_brushOn || g_msgSceneUp) {
                g_everFound = true; g_missSince = 0; g_missTries = 0;
            } else {
                if (!g_missSince) g_missSince = now ? now : 1;
                if (++g_missTries >= kMinMissTries && !g_everFound && now - g_missSince >= kFailSafeMs) {
                    TripFailSafe(L"LockLogonImage not found");
                    return;
                }
            }
        }

        const bool hideNow = !g_cur.live.showOnShutdown && g_msgSceneUp;
        if (hideNow) RestoreImages();

        bool idle = false;
        if (g_cur.live.idlePauseMs) {
            if (!g_lastInput) g_lastInput = now;
            idle = (now - g_lastInput) >= g_cur.live.idlePauseMs;
        }

        static DWORD s_lastBat = 0;
        if (!s_lastBat || now - s_lastBat >= 5000) {
            s_lastBat = now ? now : 1;
            SYSTEM_POWER_STATUS sps{};
            bool bh = false, lowNow = false;
            if (GetSystemPowerStatus(&sps)) {
                bool onBattery = g_cur.live.lowBatteryOnAC || sps.ACLineStatus == 0;
                if (g_cur.live.lowBatteryPercent > 0 && onBattery &&
                    sps.BatteryLifePercent != 255 && sps.BatteryLifePercent <= g_cur.live.lowBatteryPercent) {
                    if (g_cur.live.lowBatteryLevel == 3) bh = true;
                    else if (g_cur.live.lowBatteryLevel >= 1) lowNow = true;
                }
            }
            g_batHold = bh;
            g_lowBat = lowNow;
        }

        g_idlePaused = idle || hideNow || g_batHold.load() || (!g_cur.live.playOnPasswordScreen && g_pwScene);

        bool ok = true;
        if (g_imgA && !hideNow) ok = AttachImage(g_imgA, true) && ok;
        if (g_imgB && !hideNow) ok = AttachImage(g_imgB, false) && ok;
        if (!ok) OnStepError(L"Attach failed");
    } catch (winrt::hresult_error const& e) {
        g_imgA = nullptr; g_imgB = nullptr;
        OnStepError(e.message().c_str());
    } catch (...) {
        g_imgA = nullptr; g_imgB = nullptr;
        OnStepError(L"unexpected UI exception");
    }
}

static LRESULT CALLBACK LogonGetMsgProc(int code, WPARAM w, LPARAM l) {
    if (code >= 0) {
        if (g_teardown) {
            if (!g_tornDown) TeardownXaml();
        } else if (!g_stop && !g_failed) {
            MSG* m = reinterpret_cast<MSG*>(l);
            if (m && (m->message == WM_KEYDOWN || m->message == WM_MOUSEMOVE || m->message == WM_LBUTTONDOWN ||
                      m->message == 0x0246 || m->message == 0x0245)) {
                g_lastInput = GetTickCount();
            }
            if (m && (m->message == WM_KEYDOWN || m->message == WM_LBUTTONDOWN || m->message == 0x0246)) {
                g_lightUntil = GetTickCount() + 600000;
            }
            StepLogonUi();
        }
    }
    return CallNextHookEx(g_hook.load(), code, w, l);
}

static BOOL CALLBACK FindLogonWndProc(HWND hwnd, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;
    wchar_t cls[128] = {};
    GetClassNameW(hwnd, cls, 128);
    if (wcscmp(cls, L"LogonUI Logon Window") == 0) {
        g_wnd = hwnd;
        return FALSE;
    }
    return TRUE;
}

static DWORD WINAPI LogonWorkerThread(LPVOID) {
    for (int i = 0; i < 3000 && !g_stop; i++) {
        g_wnd = nullptr;
        EnumWindows(FindLogonWndProc, 0);
        if (g_wnd) break;
        Sleep(10);
    }
    if (!g_wnd) return 0;

    DWORD tid = GetWindowThreadProcessId(g_wnd, nullptr);
    HHOOK hk = SetWindowsHookExW(WH_GETMESSAGE, LogonGetMsgProc, nullptr, tid);
    g_hook = hk;
    if (!hk) { g_stop = true; g_wnd = nullptr; return 0; }

    while (!g_stop && IsWindow(g_wnd)) {
        PostMessageW(g_wnd, WM_NULL, 0, 0);
        Sleep((g_idlePaused.load() || g_decoderDone.load() || !g_decThread)
                  ? 1000
                  : (GetTickCount() - g_initTick < 5000 ? 16 : 200));
    }
    UnhookOnce();
    g_wnd = nullptr;
    return 0;
}

// ---------- Static Image Fallback Preview (when Live Video is OFF) ----------
static bool RenderStaticPreviewFrame(const ModSettings& s) {
    if (s.imageFolder.empty() || !DirectoryExists(s.imageFolder)) return false;
    if (!EnsureGdiPlusStarted()) return false;

    bool coOk = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    ComPtr<IWICImagingFactory> wic;
    CoCreateInstance(kCLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                     kIID_IWICImagingFactory, wic.PutVoid());

    std::wstring scanDir = s.imageFolder;
    if (s.timeBasedFolders) {
        std::wstring bucket = JoinPath(s.imageFolder, GetCurrentTimeBucketFolderName());
        if (DirectoryExists(bucket)) scanDir = bucket;
    }

    std::vector<std::wstring> imgs;
    ExplorerRole::ScanFolderRecursive(scanDir, s.includeSubfolders, 0, imgs);
    if (imgs.empty() && scanDir != s.imageFolder) {
        ExplorerRole::ScanFolderRecursive(s.imageFolder, s.includeSubfolders, 0, imgs);
    }
    if (imgs.empty()) {
        if (coOk) CoUninitialize();
        return false;
    }

    std::wstring chosen;
    std::shuffle(imgs.begin(), imgs.end(), g_liveQuoteBag.rng);
    for (const auto& p : imgs) {
        if (!s.onlyLandscape) { chosen = p; break; }
        UINT w = 0, h = 0;
        if (GetImageDimensionsFast(wic.Get(), p, w, h) && w >= h) { chosen = p; break; }
    }
    if (chosen.empty()) chosen = imgs[0];

    auto srcBmp = LoadBitmapViaWicOrGdiPlus(wic.Get(), chosen);
    wic.Reset();
    if (coOk) CoUninitialize();
    if (!srcBmp) return false;

    // Scale source image to preview canvas (cover mode) then apply exact full visuals (color + clock scrim + quote + watermark)
    auto canvas = std::make_unique<Gdiplus::Bitmap>(g_kW, g_kH, PixelFormat32bppARGB);
    if (!canvas || canvas->GetLastStatus() != Gdiplus::Ok) return false;
    {
        Gdiplus::Graphics g(canvas.get());
        g.Clear(Gdiplus::Color(255, 0, 0, 0));
        g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
        float sw = static_cast<float>(srcBmp->GetWidth()), sh = static_cast<float>(srcBmp->GetHeight());
        float sc = std::max(static_cast<float>(g_kW) / sw, static_cast<float>(g_kH) / sh);
        float dw = sw * sc, dh = sh * sc;
        g.DrawImage(srcBmp.get(), (g_kW - dw) * 0.5f, (g_kH - dh) * 0.5f, dw, dh);
    }

    QuoteEntry q;
    bool hasQ = s.enableImageProcessing && PickNextQuoteFromBag(s, g_liveQuoteBag, q);
    if (s.enableImageProcessing) ApplyAllVisualsToBitmap(canvas.get(), s, hasQ ? &q : nullptr);

    Gdiplus::Rect rect(0, 0, g_kW, g_kH);
    Gdiplus::BitmapData data{};
    if (canvas->LockBits(&rect, Gdiplus::ImageLockModeRead, PixelFormat32bppARGB, &data) != Gdiplus::Ok) return false;

    EnterCriticalSection(&g_cs);
    const BYTE* base = static_cast<const BYTE*>(data.Scan0);
    for (int y = 0; y < g_kH; ++y) {
        memcpy(g_shared.data() + static_cast<size_t>(y) * g_kW * 4,
               base + static_cast<ptrdiff_t>(y) * data.Stride,
               static_cast<size_t>(g_kW) * 4);
    }
    InterlockedIncrement(&g_seq);
    LeaveCriticalSection(&g_cs);
    canvas->UnlockBits(&data);
    return true;
}

// ---------- Preview Window (runs in dedicated windhawk.exe tool process) ----------
static HANDLE g_prevThread = nullptr;
static DWORD g_prevTid = 0;
static HWND g_prevCtl = nullptr, g_prevWnd = nullptr;
static bool g_prevAutoOpen = false, g_prevTray = false, g_prevTopmost = true, g_prevShowOverlay = true;
static bool g_prevHasHotkey = false;
static UINT g_prevHkMods = 0, g_prevHkVk = 0;
static std::vector<uint8_t> g_prevPx;
static std::vector<uint32_t> g_ovPx;
static FILETIME g_ovStamp{};
static bool g_ovDirty = false;
static LONG g_prevLastSeq = 0;
static UINT g_msgTaskbar = 0;
static bool g_previewStaticMode = false;

static constexpr wchar_t kPrevClass[] = L"LaoTruLockscreenPreviewWnd";
static constexpr wchar_t kPrevTitle[] = L"Windows 11 Smart Lock Screen - Live Preview";
static constexpr UINT kTrayMsg = WM_APP + 1;
static constexpr UINT kReloadMsg = WM_APP + 2;

static bool ParseHotkey(const wchar_t* text, UINT& outMods, UINT& outVk) {
    if (!text) return false;
    std::wstring s;
    for (const wchar_t* c = text; *c; c++)
        if (*c != L' ' && *c != L'\t') s += static_cast<wchar_t>(std::towupper(*c));
    if (s.empty()) return false;

    struct NamedKey { const wchar_t* name; UINT vk; };
    static const NamedKey kNamed[] = {
        {L"SPACE", VK_SPACE}, {L"TAB", VK_TAB}, {L"ENTER", VK_RETURN}, {L"ESC", VK_ESCAPE},
        {L"INSERT", VK_INSERT}, {L"DELETE", VK_DELETE}, {L"HOME", VK_HOME}, {L"END", VK_END},
        {L"PGUP", VK_PRIOR}, {L"PGDN", VK_NEXT}, {L"UP", VK_UP}, {L"DOWN", VK_DOWN},
        {L"LEFT", VK_LEFT}, {L"RIGHT", VK_RIGHT}
    };
    UINT mods = 0, vk = 0;
    size_t pos = 0;
    while (pos <= s.size()) {
        size_t plus = s.find(L'+', pos);
        std::wstring tok = (plus == std::wstring::npos) ? s.substr(pos) : s.substr(pos, plus - pos);
        pos = (plus == std::wstring::npos) ? s.size() + 1 : plus + 1;
        if (tok.empty()) return false;
        if (tok == L"CTRL" || tok == L"CONTROL") mods |= MOD_CONTROL;
        else if (tok == L"ALT") mods |= MOD_ALT;
        else if (tok == L"SHIFT") mods |= MOD_SHIFT;
        else if (tok == L"WIN" || tok == L"WINDOWS") mods |= MOD_WIN;
        else {
            if (vk) return false;
            if (tok.size() == 1 && ((tok[0] >= L'A' && tok[0] <= L'Z') || (tok[0] >= L'0' && tok[0] <= L'9'))) {
                vk = static_cast<UINT>(tok[0]);
            } else if (tok[0] == L'F' && tok.size() >= 2 && tok.size() <= 3) {
                int n = 0;
                for (size_t i = 1; i < tok.size(); i++) {
                    if (tok[i] < L'0' || tok[i] > L'9') return false;
                    n = n * 10 + (tok[i] - L'0');
                }
                if (n < 1 || n > 24) return false;
                vk = static_cast<UINT>(VK_F1 + n - 1);
            } else {
                for (const auto& k : kNamed) if (tok == k.name) vk = k.vk;
            }
            if (!vk) return false;
        }
    }
    if (!vk || !mods) return false;
    outMods = mods; outVk = vk;
    return true;
}

static bool PreviewLoadClockOverlay(bool force) {
    if (!g_prevShowOverlay) {
        if (!g_ovPx.empty()) { g_ovPx.clear(); g_ovDirty = true; }
        return false;
    }
    WIN32_FILE_ATTRIBUTE_DATA fa{};
    if (!g_overlayFile[0] || !GetFileAttributesExW(g_overlayFile, GetFileExInfoStandard, &fa)) {
        if (!g_ovPx.empty()) { g_ovPx.clear(); g_ovDirty = true; }
        return false;
    }
    if (!force && g_ovPx.size() == static_cast<size_t>(g_kW) * g_kH &&
        CompareFileTime(&fa.ftLastWriteTime, &g_ovStamp) == 0) return true;

    HANDLE f = CreateFileW(g_overlayFile, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    if (f == INVALID_HANDLE_VALUE) return false;
    CacheHdr hd{};
    DWORD got = 0;
    bool ok = ReadFile(f, &hd, sizeof(hd), &got, nullptr) && got == sizeof(hd) &&
              hd.magic == kOvMagic && hd.w > 0 && hd.h > 0 && hd.w <= 4096 && hd.h <= 4096;
    std::vector<uint32_t> src;
    int w = static_cast<int>(hd.w), h = static_cast<int>(hd.h);
    if (ok) {
        src.resize(static_cast<size_t>(w) * h);
        ok = ReadFile(f, src.data(), static_cast<DWORD>(src.size() * 4), &got, nullptr) && got == src.size() * 4;
    }
    CloseHandle(f);
    if (!ok) return false;

    std::vector<uint32_t> out(static_cast<size_t>(g_kW) * g_kH);
    for (int y = 0; y < g_kH; y++) {
        int y0 = static_cast<int>(static_cast<long long>(y) * h / g_kH);
        int y1 = std::min(h, std::max(y0 + 1, static_cast<int>(static_cast<long long>(y + 1) * h / g_kH)));
        for (int x = 0; x < g_kW; x++) {
            int x0 = static_cast<int>(static_cast<long long>(x) * w / g_kW);
            int x1 = std::min(w, std::max(x0 + 1, static_cast<int>(static_cast<long long>(x + 1) * w / g_kW)));
            uint32_t sa = 0, sr = 0, sg = 0, sb = 0, cnt = 0;
            for (int yy = y0; yy < y1; yy++) {
                const uint32_t* row = src.data() + static_cast<size_t>(yy) * w;
                for (int xx = x0; xx < x1; xx++) {
                    uint32_t p = row[xx];
                    sa += p >> 24; sr += (p >> 16) & 255; sg += (p >> 8) & 255; sb += p & 255; cnt++;
                }
            }
            out[static_cast<size_t>(y) * g_kW + x] =
                cnt ? (((sa / cnt) << 24) | ((sr / cnt) << 16) | ((sg / cnt) << 8) | (sb / cnt)) : 0u;
        }
    }
    g_ovPx.swap(out);
    g_ovStamp = fa.ftLastWriteTime;
    g_ovDirty = true;
    return true;
}

static void PreviewBlendClockOverlay() {
    size_t n = static_cast<size_t>(g_kW) * g_kH;
    if (g_ovPx.size() != n || g_prevPx.size() != g_frameBytes) return;
    uint32_t* d = reinterpret_cast<uint32_t*>(g_prevPx.data());
    const uint32_t* o = g_ovPx.data();
    for (size_t i = 0; i < n; i++) {
        uint32_t s = o[i], a = s >> 24;
        if (!a) continue;
        if (a == 255) { d[i] = s; continue; }
        uint32_t p = d[i], ia = 255 - a;
        uint32_t r = ((s >> 16) & 255) + ((((p >> 16) & 255) * ia + 127) / 255);
        uint32_t g = ((s >> 8) & 255) + ((((p >> 8) & 255) * ia + 127) / 255);
        uint32_t b = (s & 255) + (((p & 255) * ia + 127) / 255);
        d[i] = 0xFF000000u | (std::min(255u, r) << 16) | (std::min(255u, g) << 8) | std::min(255u, b);
    }
}

static void PreviewSavePlacement() {
    if (!g_prevWnd || IsIconic(g_prevWnd)) return;
    RECT wr{}, cr{};
    if (!GetWindowRect(g_prevWnd, &wr) || !GetClientRect(g_prevWnd, &cr)) return;
    Wh_SetIntValue(L"previewX", wr.left);
    Wh_SetIntValue(L"previewY", wr.top);
    Wh_SetIntValue(L"previewCW", cr.right);
}

static void PreviewCreateWindow() {
    int cw = std::clamp(Wh_GetIntValue(L"previewCW", 720), 240, 3840);
    int ch = static_cast<int>(static_cast<long long>(cw) * g_kH / g_kW);
    DWORD style = WS_OVERLAPPEDWINDOW;
    RECT rc = {0, 0, cw, ch};
    AdjustWindowRect(&rc, style, FALSE);
    int x = Wh_GetIntValue(L"previewX", static_cast<int>(CW_USEDEFAULT));
    int y = Wh_GetIntValue(L"previewY", static_cast<int>(CW_USEDEFAULT));
    if (x != static_cast<int>(CW_USEDEFAULT)) {
        POINT pt = {x + 40, y + 40};
        if (!MonitorFromPoint(pt, MONITOR_DEFAULTTONULL)) x = y = static_cast<int>(CW_USEDEFAULT);
    }
    g_prevWnd = CreateWindowExW(g_prevTopmost ? WS_EX_TOPMOST : 0, kPrevClass, kPrevTitle, style,
                                x, y, rc.right - rc.left, rc.bottom - rc.top,
                                nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!g_prevWnd) return;
    WTA_OPTIONS wo = {WTNCA_NODRAWICON, WTNCA_NODRAWICON};
    SetWindowThemeAttribute(g_prevWnd, WTA_NONCLIENT, &wo, sizeof(wo));
    SetTimer(g_prevWnd, 1, 33, nullptr);
}

static void PreviewShow() {
    if (!g_prevWnd) PreviewCreateWindow();
    if (!g_prevWnd) return;
    g_idlePaused = false;
    PreviewLoadClockOverlay(false);
    if (!g_previewStaticMode && !g_decThread && !g_mediaFile.empty() && !(g_cur.live.paused && g_cacheHit)) {
        g_decThread = CreateThread(nullptr, 0, DecodeThread, nullptr, 0, nullptr);
    }
    SetTimer(g_prevWnd, 1, 33, nullptr);
    ShowWindow(g_prevWnd, IsIconic(g_prevWnd) ? SW_RESTORE : SW_SHOW);
    SetForegroundWindow(g_prevWnd);
}

static void PreviewHide() {
    if (!g_prevWnd) return;
    PreviewSavePlacement();
    ShowWindow(g_prevWnd, SW_HIDE);
    KillTimer(g_prevWnd, 1);
    g_idlePaused = true;
}

static void PreviewToggle() {
    if (g_prevWnd && IsWindowVisible(g_prevWnd) && !IsIconic(g_prevWnd)) PreviewHide();
    else PreviewShow();
}

static void PreviewTrayAdd() {
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_prevCtl;
    nid.uID = 1;
    nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    nid.uCallbackMessage = kTrayMsg;
    nid.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    lstrcpynW(nid.szTip, L"Windows 11 Smart Lock Screen - Preview", ARRAYSIZE(nid.szTip));
    Shell_NotifyIconW(NIM_ADD, &nid);
}

static void PreviewTrayRemove() {
    NOTIFYICONDATAW nid{};
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_prevCtl;
    nid.uID = 1;
    Shell_NotifyIconW(NIM_DELETE, &nid);
}

static BOOL InitCommon(bool previewRole);

static bool PreviewReloadInPlace() {
    g_stop = true;
    if (g_decThread) {
        WaitForSingleObject(g_decThread, INFINITE);
        CloseHandle(g_decThread);
        g_decThread = nullptr;
    }
    g_stop = false;
    g_decoderDone = false; g_decodeDead = false;
    g_decPublished = false; g_frameDone = false; g_gpuActive = false;
    g_lowBat = false; g_seq = 0; g_mediaFile.clear(); g_isGif = false;

    const bool oldOpen = g_prevAutoOpen, oldTray = g_prevTray, oldTop = g_prevTopmost;
    const bool oldHk = g_prevHasHotkey;
    const UINT oldMods = g_prevHkMods, oldVk = g_prevHkVk;

    InitCommon(true);

    if (g_prevPx.size() != g_frameBytes) g_prevPx.assign(g_frameBytes, 0);
    if (g_seq == 0) std::fill(g_prevPx.begin(), g_prevPx.end(), static_cast<uint8_t>(0));
    g_prevLastSeq = 0;
    PreviewLoadClockOverlay(true);

    if (g_prevCtl) {
        if (oldHk != g_prevHasHotkey || oldMods != g_prevHkMods || oldVk != g_prevHkVk) {
            UnregisterHotKey(g_prevCtl, 1);
            if (g_prevHasHotkey) RegisterHotKey(g_prevCtl, 1, g_prevHkMods | MOD_NOREPEAT, g_prevHkVk);
        }
        if (oldTray != g_prevTray) {
            if (g_prevTray) PreviewTrayAdd(); else PreviewTrayRemove();
        }
    }
    if (g_prevWnd && oldTop != g_prevTopmost) {
        SetWindowPos(g_prevWnd, g_prevTopmost ? HWND_TOPMOST : HWND_NOTOPMOST,
                     0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    if (oldOpen != g_prevAutoOpen) {
        if (g_prevAutoOpen) PreviewShow(); else PreviewHide();
    }
    bool visible = g_prevWnd && IsWindowVisible(g_prevWnd) && !IsIconic(g_prevWnd);
    if (visible && !g_previewStaticMode && !g_decThread && !g_mediaFile.empty() && !(g_cur.live.paused && g_cacheHit)) {
        g_idlePaused = false;
        g_decThread = CreateThread(nullptr, 0, DecodeThread, nullptr, 0, nullptr);
    }
    if (g_prevWnd) InvalidateRect(g_prevWnd, nullptr, FALSE);
    return true;
}

static LRESULT CALLBACK PreviewProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (hwnd == g_prevCtl) {
        if (msg == WM_HOTKEY) { PreviewToggle(); return 0; }
        if (msg == kReloadMsg) return PreviewReloadInPlace() ? 1 : 0;
        if (msg == kTrayMsg) {
            if (lp == WM_LBUTTONUP) PreviewToggle();
            else if (lp == WM_RBUTTONUP) {
                HMENU m = CreatePopupMenu();
                AppendMenuW(m, MF_STRING, 1, L"Show / hide preview");
                AppendMenuW(m, MF_STRING, 3, L"Next sample image / quote (F5)");
                AppendMenuW(m, MF_STRING, 2, L"Remove tray icon");
                POINT pt{};
                GetCursorPos(&pt);
                SetForegroundWindow(hwnd);
                int cmd = static_cast<int>(TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, nullptr));
                PostMessageW(hwnd, WM_NULL, 0, 0);
                DestroyMenu(m);
                if (cmd == 1) PreviewToggle();
                else if (cmd == 2) PreviewTrayRemove();
                else if (cmd == 3) PreviewReloadInPlace();
            }
            return 0;
        }
        if (g_msgTaskbar && msg == g_msgTaskbar && g_prevTray) { PreviewTrayAdd(); return 0; }
        return DefWindowProcW(hwnd, msg, wp, lp);
    }

    switch (msg) {
        case WM_TIMER: {
            static int s_ovTick = 0;
            if (wp == 1 && ++s_ovTick % 60 == 0) PreviewLoadClockOverlay(false);
            if (wp == 1 && (g_seq != g_prevLastSeq || g_ovDirty) && TryEnterCriticalSection(&g_cs)) {
                if (g_prevPx.size() == g_frameBytes && g_shared.size() == g_frameBytes) {
                    memcpy(g_prevPx.data(), g_shared.data(), g_frameBytes);
                }
                g_prevLastSeq = g_seq;
                PreviewBlendClockOverlay();
                g_ovDirty = false;
                LeaveCriticalSection(&g_cs);
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC realDc = BeginPaint(hwnd, &ps);
            HDC dc = realDc;
            RECT cr0{};
            GetClientRect(hwnd, &cr0);
            BP_PAINTPARAMS bpp = {sizeof(bpp)};
            HDC bufDc = nullptr;
            HPAINTBUFFER hbuf = BeginBufferedPaint(realDc, &cr0, BPBF_TOPDOWNDIB, &bpp, &bufDc);
            if (hbuf && bufDc) dc = bufDc;

            int cw = cr0.right, ch = cr0.bottom;
            if (cw > 0 && ch > 0 && g_prevPx.size() == g_frameBytes) {
                double sc = std::min(static_cast<double>(cw) / g_kW, static_cast<double>(ch) / g_kH);
                int dw = static_cast<int>(g_kW * sc), dh = static_cast<int>(g_kH * sc);
                int dx = (cw - dw) / 2, dy = (ch - dh) / 2;
                BITMAPINFO bmi{};
                bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                bmi.bmiHeader.biWidth = g_kW;
                bmi.bmiHeader.biHeight = -g_kH;
                bmi.bmiHeader.biPlanes = 1;
                bmi.bmiHeader.biBitCount = 32;
                bmi.bmiHeader.biCompression = BI_RGB;
                SetStretchBltMode(dc, HALFTONE);
                SetBrushOrgEx(dc, 0, 0, nullptr);
                StretchDIBits(dc, dx, dy, dw, dh, 0, 0, g_kW, g_kH, g_prevPx.data(), &bmi, DIB_RGB_COLORS, SRCCOPY);
                HBRUSH blk = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
                if (dx > 0) { RECT a = {0, 0, dx, ch}, b = {dx + dw, 0, cw, ch}; FillRect(dc, &a, blk); FillRect(dc, &b, blk); }
                if (dy > 0) { RECT a = {0, 0, cw, dy}, b = {0, dy + dh, cw, ch}; FillRect(dc, &a, blk); FillRect(dc, &b, blk); }
            }
            if (g_seq == 0 && cw > 0 && ch > 0) {
                SetBkMode(dc, TRANSPARENT);
                SetTextColor(dc, RGB(255, 255, 255));
                RECT hint = {12, 12, cw - 12, 44};
                DrawTextW(dc, L"No image or video yet: set source.imageFolder or liveWallpaper.videoPath in mod settings",
                          -1, &hint, DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS);
            }
            if (g_prevShowOverlay && g_ovPx.empty() && cw > 0 && ch > 0) {
                SetBkMode(dc, TRANSPARENT);
                SetTextColor(dc, RGB(230, 230, 230));
                RECT tr = {10, ch - 28, cw - 10, ch - 4};
                DrawTextW(dc, L"Tip: Lock your PC once (Win+L) and wait ~5 s to capture the real Windows 11 clock overlay",
                          -1, &tr, DT_LEFT | DT_SINGLELINE | DT_BOTTOM | DT_END_ELLIPSIS);
            }
            if (hbuf) {
                BufferedPaintSetAlpha(hbuf, &cr0, 255);
                EndBufferedPaint(hbuf, TRUE);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_SIZING: {
            RECT* r = reinterpret_cast<RECT*>(lp);
            RECT nc = {0, 0, 0, 0};
            AdjustWindowRectEx(&nc, static_cast<DWORD>(GetWindowLongW(hwnd, GWL_STYLE)), FALSE,
                               static_cast<DWORD>(GetWindowLongW(hwnd, GWL_EXSTYLE)));
            int ncw = nc.right - nc.left, nch = nc.bottom - nc.top;
            int cw = (r->right - r->left) - ncw;
            int ch = static_cast<int>(static_cast<long long>(cw) * g_kH / g_kW);
            if (wp == WMSZ_TOP || wp == WMSZ_TOPLEFT || wp == WMSZ_TOPRIGHT) r->top = r->bottom - (ch + nch);
            else r->bottom = r->top + ch + nch;
            return TRUE;
        }
        case WM_SIZE:
            g_idlePaused = (wp == SIZE_MINIMIZED);
            break;
        case WM_EXITSIZEMOVE:
            PreviewSavePlacement();
            break;
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE) { PreviewHide(); return 0; }
            if (wp == VK_F5) { PreviewReloadInPlace(); return 0; }
            break;
        case WM_CLOSE:
            PreviewHide();
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static DWORD WINAPI PreviewThread(LPVOID) {
    g_prevPx.assign(g_frameBytes, 0);
    HINSTANCE hi = GetModuleHandleW(nullptr);
    BufferedPaintInit();
    WNDCLASSW wc{};
    wc.lpfnWndProc = PreviewProc;
    wc.hInstance = hi;
    wc.lpszClassName = kPrevClass;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassW(&wc)) return 1;

    g_prevCtl = CreateWindowExW(WS_EX_TOOLWINDOW, kPrevClass, L"", WS_POPUP,
                                0, 0, 0, 0, nullptr, nullptr, hi, nullptr);
    g_msgTaskbar = RegisterWindowMessageW(L"TaskbarCreated");
    if (g_prevCtl) {
        if (g_prevHasHotkey) RegisterHotKey(g_prevCtl, 1, g_prevHkMods | MOD_NOREPEAT, g_prevHkVk);
        if (g_prevTray) PreviewTrayAdd();
    }
    if (g_prevAutoOpen) PreviewShow();

    MSG m{};
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }

    if (g_prevCtl) {
        UnregisterHotKey(g_prevCtl, 1);
        if (g_prevTray) PreviewTrayRemove();
    }
    if (g_prevWnd) { PreviewSavePlacement(); DestroyWindow(g_prevWnd); g_prevWnd = nullptr; }
    if (g_prevCtl) { DestroyWindow(g_prevCtl); g_prevCtl = nullptr; }
    BufferedPaintUnInit();
    UnregisterClassW(kPrevClass, hi);
    return 0;
}

static void EnsurePreviewThread() {
    if (g_previewMode && !g_prevThread) {
        g_prevThread = CreateThread(nullptr, 0, PreviewThread, nullptr, 0, &g_prevTid);
    }
}

// ---------- LockApp.exe Clock Overlay Capture (Read-Only) ----------
static bool g_ovWanted = false;
static std::atomic<int> g_ovState{0}, g_ovRunning{0};
static DWORD g_ovLastTry = 0, g_ovSession = 0, g_ovLastMsg = 0;
static HANDLE g_probeThread = nullptr;
static std::atomic<HHOOK> g_probeHook{nullptr};
static HWND g_probeWnd = nullptr;

static void SaveClockOverlay(const uint8_t* px, int w, int h) {
    CreateDirectoryW(g_storageDir, nullptr);
    HANDLE f = CreateFileW(g_overlayTmp, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) return;
    CacheHdr hd = {kOvMagic, static_cast<uint32_t>(w), static_cast<uint32_t>(h), 0};
    DWORD wr = 0;
    bool ok = WriteFile(f, &hd, sizeof(hd), &wr, nullptr) &&
              WriteFile(f, px, static_cast<DWORD>(static_cast<size_t>(w) * h * 4), &wr, nullptr);
    CloseHandle(f);
    if (ok) MoveFileExW(g_overlayTmp, g_overlayFile, MOVEFILE_REPLACE_EXISTING);
}

static winrt::fire_and_forget CaptureOverlayParts(Xaml::UIElement root) {
    g_ovRunning++;
    struct RunGuard { ~RunGuard() { g_ovRunning--; } } runGuard;
    bool ok = false;
    try {
        auto rootFe = root.try_as<Xaml::FrameworkElement>();
        if (rootFe && rootFe.ActualWidth() > 0 && rootFe.ActualHeight() > 0) {
            struct Part { std::vector<uint32_t> px; int w = 0, h = 0, x = 0, y = 0; };
            std::vector<Part> parts;
            double scale = 0;
            const wchar_t* names[] = {L"Time", L"Date", L"BackplateBorder", L"MediaControlsContainer"};
            for (const wchar_t* name : names) {
                auto o = FindByName(root, name, 0);
                auto fe = o ? o.try_as<Xaml::FrameworkElement>() : nullptr;
                if (!fe || fe.ActualWidth() <= 0 || fe.ActualHeight() <= 0 || fe.Visibility() != Xaml::Visibility::Visible) continue;
                auto pt = fe.TransformToVisual(rootFe).TransformPoint(winrt::Windows::Foundation::Point{0.0f, 0.0f});
                Xaml::Media::Imaging::RenderTargetBitmap rtb;

                double padTop = 0, padBottom = 0;
                auto tbk = fe.try_as<Xaml::Controls::TextBlock>();
                Xaml::Thickness oldPad{};
                double oldH = fe.Height();
                bool heightChanged = false;
                if (tbk) {
                    oldPad = tbk.Padding();
                    if (wcscmp(name, L"Time") == 0) { padTop = 90; padBottom = 40; }
                    else if (wcscmp(name, L"Date") == 0) { padTop = 8; padBottom = 8; }
                    if (padTop + padBottom > 0) {
                        tbk.Padding(Xaml::Thickness{oldPad.Left, oldPad.Top + padTop, oldPad.Right, oldPad.Bottom + padBottom});
                        if (!std::isnan(oldH) && oldH > 0) { fe.Height(oldH + padTop + padBottom); heightChanged = true; }
                    }
                }
                bool renderedPart = false;
                try { co_await rtb.RenderAsync(fe); renderedPart = true; } catch (...) {}
                if (tbk) { tbk.Padding(oldPad); if (heightChanged) fe.Height(oldH); }
                if (g_stop) { g_ovState = 0; co_return; }
                if (!renderedPart) continue;

                int pw = rtb.PixelWidth(), ph = rtb.PixelHeight();
                if (pw <= 0 || ph <= 0 || pw > 4096 || ph > 4096) continue;
                auto buf = co_await rtb.GetPixelsAsync();
                if (g_stop) { g_ovState = 0; co_return; }
                winrt::com_ptr<IBufferByteAccess> bba;
                winrt::check_hresult(winrt::get_unknown(buf)->QueryInterface(kIidBufferByteAccess, bba.put_void()));
                uint8_t* p = nullptr;
                winrt::check_hresult(bba->Buffer(&p));
                if (!p || buf.Length() < static_cast<uint32_t>(pw) * static_cast<uint32_t>(ph) * 4) continue;

                if (scale <= 0) {
                    try { auto xr = rootFe.XamlRoot(); if (xr) scale = xr.RasterizationScale(); } catch (...) {}
                    if (scale < 0.5 || scale > 4.0) scale = static_cast<double>(GetDpiForSystem()) / 96.0;
                    if (scale < 0.5 || scale > 4.0) scale = 1.0;
                }
                Part pr;
                pr.w = pw; pr.h = ph;
                pr.x = (wcscmp(name, L"MediaControlsContainer") == 0)
                           ? static_cast<int>(std::lround((pt.X + fe.ActualWidth() * 0.5) * scale - pw * 0.5))
                           : static_cast<int>(std::lround(rootFe.ActualWidth() * 0.5 * scale - pw * 0.5));
                pr.y = tbk ? static_cast<int>(std::lround((pt.Y - padTop) * scale))
                           : static_cast<int>(std::lround((pt.Y + fe.ActualHeight() * 0.5) * scale - ph * 0.5));
                pr.px.assign(reinterpret_cast<const uint32_t*>(p),
                             reinterpret_cast<const uint32_t*>(p) + static_cast<size_t>(pw) * ph);
                parts.push_back(std::move(pr));
            }
            if (!parts.empty()) {
                int W = static_cast<int>(std::lround(rootFe.ActualWidth() * scale));
                int H = static_cast<int>(std::lround(rootFe.ActualHeight() * scale));
                if (W > 0 && H > 0 && W <= 4096 && H <= 4096) {
                    std::vector<uint32_t> canvas(static_cast<size_t>(W) * H, 0u);
                    for (auto& pr : parts) {
                        for (int yy = 0; yy < pr.h; yy++) {
                            int cy = pr.y + yy;
                            if (cy < 0 || cy >= H) continue;
                            for (int xx = 0; xx < pr.w; xx++) {
                                int cx = pr.x + xx;
                                if (cx < 0 || cx >= W) continue;
                                uint32_t s = pr.px[static_cast<size_t>(yy) * pr.w + xx];
                                uint32_t a = s >> 24;
                                if (!a) continue;
                                uint32_t& d = canvas[static_cast<size_t>(cy) * W + cx];
                                if (a == 255) { d = s; continue; }
                                uint32_t ia = 255 - a;
                                uint32_t ra = a + ((d >> 24) * ia + 127) / 255;
                                uint32_t rr = ((s >> 16) & 255) + (((d >> 16) & 255) * ia + 127) / 255;
                                uint32_t rg = ((s >> 8) & 255) + (((d >> 8) & 255) * ia + 127) / 255;
                                uint32_t rb = (s & 255) + ((d & 255) * ia + 127) / 255;
                                d = (std::min(255u, ra) << 24) | (std::min(255u, rr) << 16) |
                                    (std::min(255u, rg) << 8) | std::min(255u, rb);
                            }
                        }
                    }
                    SaveClockOverlay(reinterpret_cast<const uint8_t*>(canvas.data()), W, H);
                    ok = true;
                }
            }
        }
    } catch (...) {}
    g_ovState = ok ? 2 : 0;
}

static void TryStartOverlayCapture() {
    if (g_ovRunning.load() > 0) return;
    try {
        auto window = Xaml::Window::Current();
        auto content = window ? window.Content() : nullptr;
        if (!content) return;
        auto o = FindByName(content, L"LockScreenTextContent", 0);
        auto fe = o ? o.try_as<Xaml::FrameworkElement>() : nullptr;
        if (!fe || fe.ActualWidth() < 100) return;
        auto t = FindByName(content, L"Time", 0);
        auto tb = t ? t.try_as<Xaml::Controls::TextBlock>() : nullptr;
        if (!tb || tb.Text().empty() || tb.ActualWidth() <= 0) return;
        g_ovState = 1;
        CaptureOverlayParts(content);
    } catch (...) {}
}

static LRESULT CALLBACK ProbeMsgProc(int code, WPARAM w, LPARAM l) {
    if (code >= 0 && !g_stop) {
        DWORD nowT = GetTickCount();
        static bool s_vis = false;
        bool vis = false;
        try { auto w2 = Xaml::Window::Current(); vis = w2 && w2.Visible(); } catch (...) {}
        if ((vis && !s_vis) || (g_ovLastMsg && nowT - g_ovLastMsg > 5000)) {
            g_ovSession = nowT;
            g_ovState = 0;
        }
        s_vis = vis;
        g_ovLastMsg = nowT;
        if (g_ovWanted && g_ovState == 0 && nowT - g_ovSession > 3500 &&
            nowT - g_ovSession < 20000 && nowT - g_ovLastTry > 1000) {
            g_ovLastTry = nowT;
            TryStartOverlayCapture();
        }
    }
    return CallNextHookEx(g_probeHook.load(), code, w, l);
}

static BOOL CALLBACK ProbeEnum(HWND hwnd, LPARAM lp) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != GetCurrentProcessId()) return TRUE;
    wchar_t cls[128] = {};
    GetClassNameW(hwnd, cls, 128);
    if (wcscmp(cls, L"Windows.UI.Core.CoreWindow") == 0) {
        *reinterpret_cast<HWND*>(lp) = hwnd;
        return FALSE;
    }
    return TRUE;
}

static DWORD WINAPI ProbeThread(LPVOID) {
    HWND w = nullptr;
    for (int i = 0; i < 2000 && !g_stop && !w; i++) {
        EnumWindows(ProbeEnum, reinterpret_cast<LPARAM>(&w));
        if (!w) Sleep(10);
    }
    if (!w) return 0;
    DWORD tid = GetWindowThreadProcessId(w, nullptr);
    g_probeWnd = w;
    g_ovSession = GetTickCount();
    HHOOK hk = SetWindowsHookExW(WH_GETMESSAGE, ProbeMsgProc, nullptr, tid);
    g_probeHook = hk;
    if (!hk) return 0;
    while (!g_stop && IsWindow(w)) {
        PostMessageW(w, WM_NULL, 0, 0);
        Sleep(200);
    }
    HHOOK h = g_probeHook.exchange(nullptr);
    if (h) UnhookWindowsHookEx(h);
    return 0;
}

static BOOL InitLockApp() {
    InitStoragePaths();
    g_debugLog = Wh_GetIntSetting(L"tweaks.debugLog") != 0;
    g_ovWanted = Wh_GetIntSetting(L"preview.showOverlay") != 0;
    if (!g_ovWanted) return FALSE;
    g_probeThread = CreateThread(nullptr, 0, ProbeThread, nullptr, 0, nullptr);
    return g_probeThread != nullptr;
}

// ---------- Shared Initialization for LogonUI.exe & PreviewTool ----------
static BOOL InitCommon(bool previewRole) {
    InitStoragePaths();
    g_previewMode = previewRole;
    g_cur = LoadModSettings();
    g_debugLog = g_cur.debugLog;
    g_cf.Build(g_cur.color);

    // If running in LogonUI.exe and Live Wallpaper is disabled, stay completely out of LogonUI.exe
    if (!previewRole && !g_cur.live.enabled) {
        return FALSE;
    }

    if (previewRole) {
        g_prevAutoOpen = g_cur.preview.enabled;
        g_prevTray = g_cur.preview.trayIcon;
        g_prevTopmost = g_cur.preview.alwaysOnTop;
        g_prevShowOverlay = g_cur.preview.showOverlay;
        g_prevHasHotkey = ParseHotkey(g_cur.preview.hotkey.c_str(), g_prevHkMods, g_prevHkVk);
    }

    int w = g_cur.live.renderWidth;
    SYSTEM_POWER_STATUS sps0{};
    if (!previewRole && g_cur.live.lowBatteryPercent > 0 &&
        (g_cur.live.lowBatteryLevel == 1 || g_cur.live.lowBatteryLevel == 2) &&
        GetSystemPowerStatus(&sps0) && (g_cur.live.lowBatteryOnAC || sps0.ACLineStatus == 0) &&
        sps0.BatteryLifePercent != 255 && sps0.BatteryLifePercent <= g_cur.live.lowBatteryPercent) {
        g_lowBat = true;
        if (g_cur.live.lowBatteryLevel == 2 && w > 960) w = 960;
    }
    if (previewRole && w > 960) w = 960;
    w = std::clamp(w, 320, 1920);
    g_kW = (w / 2) * 2;
    g_screenW = GetSystemMetrics(SM_CXSCREEN);
    g_screenH = GetSystemMetrics(SM_CYSCREEN);
    if (g_screenW < 320 || g_screenH < 200) { g_screenW = 1920; g_screenH = 1080; }
    g_kH = std::clamp(static_cast<int>(static_cast<long long>(g_kW) * g_screenH / g_screenW) / 2 * 2, 180, 4096);
    g_frameBytes = static_cast<size_t>(g_kW) * g_kH * 4;
    g_shared.assign(g_frameBytes, 0);

    if (!g_csReady) {
        InitializeCriticalSection(&g_cs);
        g_csReady = true;
    }

    g_initTick = GetTickCount();
    g_bootStill = !previewRole && g_cur.live.bootStillMode && (GetTickCount64() < g_cur.live.bootStillMs);
    g_saveLast = !previewRole && g_cur.live.bootStillMode;

    // Preview in Static Image Mode (when Live Wallpaper is OFF)
    g_previewStaticMode = previewRole && !g_cur.live.enabled;
    if (g_previewStaticMode) {
        g_textOverlay.clear();
        RenderStaticPreviewFrame(g_cur);
        EnsurePreviewThread();
        return TRUE;
    }

    g_mediaFile = PickLiveMedia(g_cur);
    if (g_mediaFile.empty()) {
        if (previewRole) {
            // Fallback preview to static image if live video path isn't set yet
            g_previewStaticMode = true;
            RenderStaticPreviewFrame(g_cur);
            EnsurePreviewThread();
            return TRUE;
        }
        return FALSE;
    }
    g_isGif = (GetFileExtensionLower(g_mediaFile) == L".gif");

    // Pre-render the GDI+ typography overlay (Clock Scrim + Quote + Watermark) ONCE for this session
    QuoteEntry pickedQuote;
    bool hasQuote = g_cur.enableImageProcessing && PickNextQuoteFromBag(g_cur, g_liveQuoteBag, pickedQuote);
    g_textOverlay = BuildLiveTextOverlay(g_kW, g_kH, g_cur, hasQuote ? &pickedQuote : nullptr);

    BuildCachePath();
    g_cacheHit = LoadFirstFrameCache();
    if (g_cacheHit) {
        PostProcessFinishedFrame(reinterpret_cast<uint32_t*>(g_shared.data()));
    }
    g_needSave = !g_cacheHit && !previewRole;

    if (g_bootStill) {
        if (LoadLastFrame()) {
            g_cacheHit = true;
            g_needSave = false;
        } else {
            g_bootStill = false;
        }
    }

    if (!(g_cur.live.paused && g_cacheHit) && !g_bootStill && !previewRole) {
        uint64_t fp = Fnv1a64(g_cur.live.videoPath + L"|" + std::to_wstring(g_kW) + L"|" +
                              std::to_wstring(g_cur.live.fitMode) + L"|" + std::to_wstring(g_cur.live.hwDecode ? 1 : 0));
        int key = static_cast<int>(fp ^ (fp >> 32));
        if (Wh_GetIntValue(L"pendingKey", 0) != key) {
            Wh_SetIntValue(L"pendingKey", key);
            Wh_SetIntValue(L"pendingStarts", 0);
        }
        int pending = Wh_GetIntValue(L"pendingStarts", 0);
        if (pending >= 2) {
            FileLog(L"[Live] Crash guard active: 2 LogonUI sessions ended before frame #1. Change videoPath/renderWidth/hwDecode to retry.");
            return FALSE;
        }
        Wh_SetIntValue(L"pendingStarts", pending + 1);
        g_audioDone = !(g_cur.live.audioVolume > 0 && !g_cur.live.paused && g_cur.live.speed == 100 && !g_isGif);
    }

    if (previewRole) {
        EnsurePreviewThread();
        return TRUE;
    }

    if (!(g_cur.live.paused && g_cacheHit) && !g_bootStill) {
        g_decThread = CreateThread(nullptr, 0, DecodeThread, nullptr, 0, nullptr);
    }
    if (g_cur.live.audioVolume > 0 && g_decThread && !g_cur.live.paused && g_cur.live.speed == 100 && !g_isGif) {
        g_audioThread = CreateThread(nullptr, 0, AudioThread, nullptr, 0, nullptr);
    }
    if (!g_audioThread) { g_audioDone = true; TryClearPending(); }

    g_workerThread = CreateThread(nullptr, 0, LogonWorkerThread, nullptr, 0, nullptr);
    return TRUE;
}

static void UninitAll() {
    if (g_role == ProcessRole::LockApp) {
        g_stop = true;
        if (g_probeThread) { WaitForSingleObject(g_probeThread, INFINITE); CloseHandle(g_probeThread); g_probeThread = nullptr; }
        HWND pw = g_probeWnd;
        if (pw && IsWindow(pw)) { DWORD_PTR r = 0; SendMessageTimeoutW(pw, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 5000, &r); }
        for (int i = 0; i < 100 && g_ovRunning.load() > 0; i++) Sleep(50);
        if (pw && IsWindow(pw)) { DWORD_PTR r2 = 0; SendMessageTimeoutW(pw, WM_NULL, 0, 0, SMTO_ABORTIFHUNG, 5000, &r2); }
        return;
    }

    if (g_previewMode && g_prevThread) {
        g_stop = true;
        for (int i = 0; i < 50 && !PostThreadMessageW(g_prevTid, WM_QUIT, 0, 0); i++) Sleep(10);
        WaitForSingleObject(g_prevThread, INFINITE);
        CloseHandle(g_prevThread);
        g_prevThread = nullptr;
    }

    g_teardown = true;
    HWND w = g_wnd;
    for (int i = 0; i < 60 && !g_tornDown && w && IsWindow(w); i++) {
        PostMessageW(w, WM_NULL, 0, 0);
        Sleep(50);
    }

    g_stop = true;
    if (g_workerThread) { WaitForSingleObject(g_workerThread, INFINITE); CloseHandle(g_workerThread); g_workerThread = nullptr; }
    if (g_audioThread) { WaitForSingleObject(g_audioThread, INFINITE); CloseHandle(g_audioThread); g_audioThread = nullptr; }
    if (g_decThread) { WaitForSingleObject(g_decThread, INFINITE); CloseHandle(g_decThread); g_decThread = nullptr; }

    UnhookOnce();
    if (w && IsWindow(w)) SendMessageW(w, WM_NULL, 0, 0);
    g_textOverlay.clear();
    ShutdownGdiPlus();
}

static void OnPreviewSettingsChanged() {
    if (!g_prevCtl) return;
    DWORD_PTR res = 0;
    SendMessageTimeoutW(g_prevCtl, kReloadMsg, 0, 0, SMTO_ABORTIFHUNG, 15000, &res);
}

}  // namespace LiveEngine

// ============================================================================
// PART 3: WINDHAWK MULTI-PROCESS ROUTER & TOOL-MOD GLUE
// ============================================================================
static HANDLE g_toolModProcessMutex = nullptr;

static void WINAPI EntryPoint_Hook() {
    ExitThread(0);
}

BOOL Wh_ModInit() {
    wchar_t exePath[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    const wchar_t* base = wcsrchr(exePath, L'\\');
    base = base ? base + 1 : exePath;

    // 1. explorer.exe -> Static Image Manager + Shuffle Bag + WTS + Registry Tweaks
    if (_wcsicmp(base, L"explorer.exe") == 0) {
        g_role = ProcessRole::Explorer;
        return ExplorerRole::Init();
    }

    // 2. LogonUI.exe -> Live Video / Animated GIF + Typography Overlay + Fail-safe
    if (_wcsicmp(base, L"LogonUI.exe") == 0) {
        g_role = ProcessRole::LogonUI;
        return LiveEngine::InitCommon(false);
    }

    // 3. LockApp.exe -> Read-only clock overlay capture for Live Preview
    if (_wcsicmp(base, L"LockApp.exe") == 0) {
        g_role = ProcessRole::LockApp;
        return LiveEngine::InitLockApp();
    }

    // 4. windhawk.exe -> Windhawk Tool-Mod process hosting the Live Preview window
    DWORD sessionId = 0;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) && sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return FALSE;

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 || wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }
    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) isCurrentToolModProcess = true;
            break;
        }
    }
    LocalFree(argv);

    if (isExcluded) return FALSE;

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex = CreateMutexW(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex || GetLastError() == ERROR_ALREADY_EXISTS) {
            if (g_toolModProcessMutex) CloseHandle(g_toolModProcessMutex);
            ExitProcess(1);
        }
        g_role = ProcessRole::PreviewTool;
        if (!LiveEngine::InitCommon(true)) ExitProcess(1);

        IMAGE_DOS_HEADER* dosHeader = reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandleW(nullptr));
        IMAGE_NT_HEADERS* ntHeaders =
            reinterpret_cast<IMAGE_NT_HEADERS*>(reinterpret_cast<BYTE*>(dosHeader) + dosHeader->e_lfanew);
        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = reinterpret_cast<BYTE*>(dosHeader) + entryPointRVA;
        Wh_SetFunctionHook(entryPoint, reinterpret_cast<void*>(EntryPoint_Hook), nullptr);
        return TRUE;
    }

    if (isToolModProcess) return FALSE;

    g_role = ProcessRole::ToolLauncher;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (g_role != ProcessRole::ToolLauncher) return;

    WCHAR currentProcessPath[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, currentProcessPath, ARRAYSIZE(currentProcessPath));
    if (len == 0 || len == ARRAYSIZE(currentProcessPath)) return;

    WCHAR commandLine[MAX_PATH + 2 + (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath, WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandleW(L"kernelbase.dll");
    if (!kernelModule) kernelModule = GetModuleHandleW(L"kernel32.dll");
    if (!kernelModule) return;

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE, LPCWSTR, LPWSTR, LPSECURITY_ATTRIBUTES, LPSECURITY_ATTRIBUTES, BOOL, DWORD,
        LPVOID, LPCWSTR, LPSTARTUPINFOW, LPPROCESS_INFORMATION, PHANDLE);
    auto pCreateProcessInternalW =
        reinterpret_cast<CreateProcessInternalW_t>(GetProcAddress(kernelModule, "CreateProcessInternalW"));
    if (!pCreateProcessInternalW) return;

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION pi{};
    if (pCreateProcessInternalW(nullptr, currentProcessPath, commandLine, nullptr, nullptr, FALSE,
                                NORMAL_PRIORITY_CLASS, nullptr, nullptr, &si, &pi, nullptr)) {
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    }
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    switch (g_role) {
        case ProcessRole::Explorer:
            ExplorerRole::OnSettingsChanged();
            *bReload = FALSE;
            return TRUE;
        case ProcessRole::LogonUI:
        case ProcessRole::LockApp:
            *bReload = TRUE;
            return TRUE;
        case ProcessRole::PreviewTool:
            LiveEngine::OnPreviewSettingsChanged();
            *bReload = FALSE;
            return TRUE;
        case ProcessRole::ToolLauncher:
        default:
            return TRUE;
    }
}

void Wh_ModUninit() {
    switch (g_role) {
        case ProcessRole::Explorer:
            ExplorerRole::Uninit();
            break;
        case ProcessRole::LogonUI:
        case ProcessRole::LockApp:
            LiveEngine::UninitAll();
            break;
        case ProcessRole::PreviewTool:
            LiveEngine::UninitAll();
            ExitProcess(0);
            break;
        case ProcessRole::ToolLauncher:
        default:
            break;
    }
}
