# HƯỚNG DẪN ÁNH SÁNG ĐIỆN ẢNH, ÂM THANH 3D & ĐÓNG GÓI `.EXE` (NGÀY 91 – 177)

---

## 1. HỆ THỐNG ÁNH SÁNG KÉP: ĐÊM MƯA BÃO ↔ FLASHBACK 12H TRƯA (NGÀY 91 – 94)

Để chuyển cảnh tức thì từ **đêm mưa bão** sang **12 giờ trưa nắng gắt** khi kích hoạt Flashback 1–3 mà không bị giật lag:
1. Đặt 2 **PostProcessVolume** bao trùm bản đồ (`Infinite Extent = True`):
   - **`PPV_NightHorror` (Priority = 0):**
     - `Exposure → Min/Max EV100`: `0.25` / `2.5` (giữ vùng tối vẫn nhìn được đường trên laptop, không bị tối mù).
     - `Color Grading → Global Saturation`: `0.82` | `Temperature`: `5200K` (hơi lạnh xanh rêu).
     - `Vignette Intensity`: `0.55` (kéo lên `0.85` khi `CurrentCurse >= 70%`).
     - `Film Grain Intensity`: `0.14`.
   - **`PPV_FlashbackNoon` (Priority = 10, `BlendWeight = 0.0` mặc định):**
     - `Temperature`: `7800K` (vàng nóng gắt trưa hè).
     - `Bloom Intensity`: `1.2` (chói lòa ở khung cửa sổ).
     - `Lens Distortion / Chromatic Aberration`: `1.5` (cảm giác méo ký ức).
     - Khi vào Flashback: dùng `Timeline` kéo `BlendWeight` từ `0.0 → 1.0` trong `0.8s`, đồng thời tăng cường độ `DirectionalLight` (Mặt trời trưa góc `Pitch = -82°`, tắt `ExponentialHeightFog` mưa, đổi audio sang tiếng ve sầu!).

---

## 2. THIẾT LẬP ÂM THANH CHUẨN TAI NGHE 3D (NGÀY 142 – 150)

### A. Sound Attenuation (Định hướng trái/phải/trước/sau)
Tạo `SA_Entity_3D` (Sound Attenuation Asset) gắn cho `SFX_Snake_Slither_Roof`, `SFX_Snake_Hiss_Deep`, `SFX_ThreeKnocks_Rule3`:
- `Spatialization Method`: **Binaural / Panning** (Bật HRTF nếu dùng plugin Steam Audio / Resonance Audio — miễn phí tích hợp sẵn trong UE5 Plugins!).
- `Inner Radius`: `250 cm` | `Falloff Distance`: `2200 cm` (22m).
- **Occlusion (Âm thanh xuyên tường):** Bật `Enable Occlusion = true`, `Occlusion Low Pass Filter Frequency = 750 Hz`, `Occlusion Volume Attenuation = 0.35` → Cửa đóng kín nghe tiếng gõ/tiếng trườn bị bóp nghẹt trầm đục; vừa hé mở cửa `Peek Door` là âm thanh rõ mồn một ngay!

### B. Audio Volumes & Reverb riêng cho 3 khu vực
Đặt 3 `AudioVolume` bọc từng khu vực với `ReverbEffect` khác nhau:
- **Trong Nhà cấp 4:** `Gain = 0.35`, `Decay Time = 0.7s` (vang ấm, hẹp).
- **Ngoài Rẫy cao su:** `Gain = 0.15`, `Decay Time = 1.6s` (loãng xa, thoáng).
- **Chính điện & Hầm Miếu Thần Rắn:** `Gain = 0.75`, `Decay Time = 2.6s` (đá lạnh vang dội sâu hun hút).

### C. Tiếng bước chân theo chất liệu (Ngày 145)
1. Trong `Project Settings → Physics → Physical Surface`, khai báo 4 bề mặt: `Tile` (Gạch bông), `Wood` (Ván gỗ), `RedDirt` (Đất đỏ), `WaterPuddle` (Vũng nước).
2. Tạo 4 `PhysicalMaterial` gán vào các Material tương ứng.
3. Trong Animation Notify của nhân vật mỗi bước chân: bắn `LineTrace` xuống chân `120cm` → đọc `PhysMat → Switch on SurfaceType` → phát đúng âm thanh bước chân tương ứng!

---

## 3. ĐÓNG GÓI BẢN CHÍNH THỨC `.EXE` SẠCH LỖI (NGÀY 171 – 177)

1. Chuột phải vào thư mục `Content` → bấm **Fix Up Redirectors in Folder**.
2. Vào `Project Settings → Packaging`:
   - `Build Configuration`: chọn **Shipping** (tối ưu FPS tối đa, bỏ thanh Debug).
   - Tick **Full Rebuild** và **Use Pak File**.
   - Trong `List of maps to include in a packaged build`: liệt kê chính xác `MainMenu`, `Lv_Ch1_NhaCap4`, `Lv_Ch2_RayCaoSu`, `Lv_Ch3_MieuThanRan`.
3. Chọn menu `Platforms → Windows → Package Project` → xuất ra **`D:\Builds\OanKhien`**.
4. Chơi nghiệm thu trực tiếp từ file `OanKhien.exe` vừa build (không chạy qua Editor) để kiểm tra FPS trên RTX 4050 trước khi gửi bạn bè Playtest!
