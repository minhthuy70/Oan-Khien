# SỔ TAY CÔNG THỨC BLUEPRINT & TỐI ƯU RTX 4050 (NGÀY 11 – NGÀY 126)

> Tài liệu tham chiếu nhanh giúp bạn làm trực tiếp trong Unreal Engine 5 (dù dùng 100% Blueprint hay kết hợp với các file C++ trong `UE_Source_Templates/`).

---

## 1. PHÍM TẮT & GIAO DIỆN UE5 CƠ BẢN (NGÀY 11)
- **Di chuyển trong Viewport:** Giữ **Chuột phải** + `W A S D` (`Q`/`E` lên xuống); lăn **Con lăn chuột** để chỉnh tốc độ bay.
- **Tập trung vào vật thể đang chọn:** Bấm `F`.
- **Chuyển công cụ:** `W` (Di chuyển), `E` (Xoay), `R` (Co giãn). Bật/tắt **Snap lưới** để đặt tường khớp khít (`10` hoặc `50` cm).
- **Chạy thử ngay trong Viewport:** `Alt + P` (Thoát bằng `Esc`).

---

## 2. CÔNG THỨC BLUEPRINT CỐT LÕI (NGÀY 16 – NGÀY 45)

### A. Tương tác nhìn vào vật thể (`Line Trace` — Ngày 13 & 22)
1. Trong `BP_FirstPersonCharacter` (hoặc nhân vật Variant Survival Horror), tạo hàm `CheckInteractable` chạy mỗi `0.05s` (dùng `Set Timer by Event`, **Looping = true** — nhẹ hơn `Event Tick`).
2. Lấy `CameraComponent → GetWorldLocation` làm `Start`, và `Start + (GetForwardVector × 250.0)` làm `End` (tầm với tay 2.5m).
3. Gọi `LineTraceByChannel` (Visibility).
4. Nếu `Return Value == true`, lấy `Out Hit → Hit Actor → Does Implement Interface (BPI_Interact)`. Nếu đúng thì hiện Widget chữ `[E] + GetInteractPrompt()`.
5. Khi bấm phím `E` (Enhanced Input `IA_Interact`), gọi `OnInteract` lên `Hit Actor` đang nhìn trúng.

### B. Cửa xoay mượt & Hé nhìn (`Peek Door` — Ngày 23 & 24)
1. Tạo `BP_Door` chứa `StaticMesh` (`SM_CuaGo.fbx` đã đặt Pivot ở bản lề!).
2. Tạo biến `bIsLocked` (Boolean), `RequiredKeyID` (Name), `bIsOpen` (Boolean).
3. Tạo **Timeline (`TL_Swing`)**: chiều dài `0.6s`, đồ thị `0.0 → 1.0`.
4. Kết nối `Lerp (Rotator)` từ `Yaw = 0` sang `Yaw = 90` → `SetRelativeRotation` cho Mesh cánh cửa.
5. **Chức năng Hé nhìn (`Peek`):** Khi giữ chuột phải (`OnSecondaryInteract`), chạy Timeline dừng ở `0.25` (`Yaw = 22.5°`); khi thả chuột phải thì `Reverse` lại về `0°`.

### C. Đèn pin / Đèn UV có độ trễ mượt (Ngày 19 & 31)
1. Không gắn `SpotLight` cứng đơ trực tiếp vào Camera — gắn vào một **`SpringArmComponent`** đặt dưới Camera:
   - `TargetArmLength = 0`
   - Bật `Enable Camera Rotation Lag = true`, đặt `Camera Rotation Lag Speed = 12.0` → Khi xoay đầu, ánh đèn pin lướt theo sau tự nhiên y như cầm tay thật!
2. Với **Chế độ Đèn UV (`2`):** Khi bật UV, đổi `Light Color` của SpotLight sang tím đậm `(R:0.45, G:0.05, B:1.0)` VÀ set một biến Material Parameter Collection (`MPC_Global → UVIntensity = 1.0`) để các chữ phấn UV (`T_BuaChuDo_UV_C04`) chỉ phát sáng rực khi đang bật UV!

### D. Tủ gỗ ẩn nấp (`BP_HidingSpot` — Ngày 25)
1. Đặt `BoxCollision` trước tủ và `SceneComponent` (`HideCameraPoint`) bên trong tủ hướng ra khe cửa.
2. Khi bấm `E`:
   - Tắt chuyển động nhân vật (`DisableInput` hoặc `Set Movement Mode = None`).
   - Dùng `Set View Target with Blend` (`Blend Time = 0.4s`) chuyển góc nhìn mượt từ nhân vật sang `Camera` gắn trong tủ.
   - Đánh dấu biến `bIsPlayerHidden = true` trên nhân vật để AI không phát hiện trừ khi bạn gây tiếng động hoặc hết hơi nín thở!

---

## 3. TỐI ƯU ÁNH SÁNG LUMEN & ĐẠT ≥ 60 FPS TRÊN RTX 4050 6GB (NGÀY 91 – 103)

Trong `Project Settings → Rendering` và `PostProcessVolume`:
1. **Bật Upscaling:** Kích hoạt plugin **NVIDIA DLSS** (chế độ `Quality` hoặc `Balanced`) hoặc dùng **TSR** mặc định của UE5 với `r.ScreenPercentage 75` → tăng ~30–40% FPS ngay lập tức ở 1080p mà hình vẫn cực nét.
2. **Giảm Lumen Noise trên 6GB VRAM:**
   - Trong `PostProcessVolume → Global Illumination (Lumen)`:
     - `Final Gather Quality`: `1.5` (mặc định 1.0 hay bị đốm nhiễu trong phòng tối).
     - `Lumen Scene Lighting Quality`: `1.0`.
   - Trong `Reflections (Lumen)`: đặt `Reflection Quality = 1.0`, tránh dùng quá nhiều gương phản chiếu toàn màn hình cùng lúc.
3. **Vignette & Film Grain kiểu *Tai Ương* (Ngày 94):**
   - `Color Grading → Global Saturation`: `0.85` (hơi nhạt màu tạo cảm giác u ám cũ kỹ).
   - `Film → Slope / Toe`: tăng nhẹ độ tương phản vùng tối.
   - `Lens → Vignette Intensity`: `0.55` (tăng lên `0.85` khi Oán Khí > 70%!).
   - `Grain Intensity`: `0.15` (hạt phim nhẹ tự nhiên, không quá mờ mắt).

---

## 4. HƯỚNG DẪN NHẬP FILE CSV & TEXTURE VÀO UE5 (NGÀY 29 & 82)
1. Kéo thả toàn bộ file trong `UE_Imports/Textures_2D/` vào thư mục `Content/OanKhien/Textures/` trong Content Drawer.
2. Tạo `Struct` trong UE5 khớp với các cột của `UE_Imports/Data/*.csv` (`S_ItemData`, `S_ClueData`, `S_RuleData`, `S_DialogueLine`), rồi kéo thẳng file `.csv` vào Content Drawer → Chọn Struct tương ứng là có ngay toàn bộ dữ liệu song ngữ Việt–Anh!
