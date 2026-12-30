# HƯỚNG DẪN THIẾT KẾ GIAO DIỆN UMG WIDGETS (NGÀY 30 – 43, 161 – 165)

> Tài liệu này chỉ rõ từng Widget cần tạo trong `/Game/OanKhien/UI/` và **nối đúng Event của các file C++** trong `UE_Source_Templates/` để giao diện tự động cập nhật mượt mà.

---

## 1. `WBP_HUD` (Màn hình chơi chính)
- **Tâm ngắm & Gợi ý (`Center Anchor`):**
  - Lấy ô `(0,0)` (chấm trắng) hoặc `(256,0)` (nút `[E]`) từ `T_Crosshair_UI_Pack` (`Materials/UI_Atlas`).
  - Mỗi `0.05s`, `TraceInteractable()` trả về Actor -> hiện `TextBlock` bằng `GetInteractPrompt()`.
- **Thanh Stamina & Pin (`Bottom-Left`):**
  - Hai thanh mảnh tối giản (trắng ngà mờ, tự ẩn khi đạt 100% để màn hình sạch như *Tai Ương*!).
- **Hiệu ứng Oán Khí (`Full Screen Overlay`):**
  - Lắng nghe Event **`OnCurseChanged(NewCursePercent)`** từ `URuleManagerComponent`:
    - Cập nhật `MPC_OanKhien → CurseIntensity = NewCursePercent / 100.0`.
    - Khi `>= 70%`, phát lặp `SFX_Heartbeat_Loop` với `VolumeMultiplier` tăng dần.
- **Phụ đề Song ngữ (`Bottom-Center`):**
  - Đọc cỡ chữ từ `UOanKhienSettingsSubsystem → SubtitleScale` (hỗ trợ Accessibility Ngày 164).

---

## 2. `WBP_EvidenceBoard` (Bảng Manh Mối — Ngày 33)
- **Nền:** Gắn ảnh `T_BangManhMoi_UI_Bg` (`1920×1080`) chia sẵn 3 cột theo Chương 1–3.
- **Các thẻ chứng cứ (`WBP_CluePin`):**
  - Đọc dữ liệu từ `DT_Clues.csv`. Thẻ nào có trong `UEvidenceBoardComponent → CollectedClues` mới hiện rõ; chưa nhặt thì hiện bóng mờ `"???"`.
  - Riêng cặp **`C02` (`T_AnhGiaDinh_C02`)** và **`C12` (`T_AnhGiaDinh_GocXe_C12`)**: khi người chơi nối đúng **`D05`**, cho 2 mảnh ảnh trượt lại gần khớp khít thành 1 bức ảnh hoàn chỉnh!
- **Nối dây đỏ (`OnPaint`):**
  - Click thẻ 1 → Click thẻ 2 → gọi `TryLinkEvidence(CardA, CardB)`.
  - Nếu trả về `D01..D06` (`!= None`): vẽ đường thẳng màu đỏ (`DrawLine` trong `OnPaint`), phát `SFX_UI_PaperFlip`.
  - Lắng nghe Event **`OnFullTruthRevealed`** (khi giải xong `D06`) → đóng bảng UI và kích hoạt **Flashback 3 (12h trưa định mệnh)**!

---

## 3. `WBP_Inventory` & `WBP_Journal` (Túi đồ & Sổ tay — Ngày 30, 42)
- **Túi đồ (`Tab` / `I`):**
  - Đọc `UInventoryComponent → Items`, kết hợp `DT_Items.csv` để hiện tên & mô tả theo ngôn ngữ `vi`/`en`.
  - Nút **"Kết hợp"**: Gọi `TryCombineItems(ItemA, ItemB)` (Muối + Tro → Gói Tẩy Uế).
- **Sổ tay Quy tắc Tâm linh (`J`):**
  - Liệt kê các luật đã mở khóa trong `URuleManagerComponent → DiscoveredRules` lấy nội dung từ `DT_Rules.csv`.

---

## 4. `WBP_MainMenu` & `WBP_Settings` (Ngày 161 – 166)
- **Cảnh 3D nền Main Menu (`Lv_MainMenu`):**
  - Đặt camera nhìn chéo vào hiên nhà cấp 4 hoặc chính điện Miếu Thần Rắn trong đêm mưa (bật `AMB_Rain_Night_Loop` + `MUS_DanBau_Horror_Theme`).
  - Đặt ảnh **`T_MainMenu_Logo_OanKhien`** ở góc trái trên.
- **Các nút bên trái:**
  - `Tiếp tục (Continue)` — chỉ sáng lên nếu `AOanKhienGameMode → DoesSaveExist() == true`!
  - `Chơi mới (New Game)`
  - `Cài đặt (Settings)` — gọi `UOanKhienSettingsSubsystem` (`SetGameLanguage("vi"/"en")`, `ApplyGraphicsPreset()`, chỉnh `Master/SFX/Music/Voice`, `bReduceHeadbob`).
  - `Kết thúc đã mở (Endings Gallery)` & `Credits`.
