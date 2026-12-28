# OÁN KHIÊN (THE SERPENTINE GRUDGE) — UNREAL ENGINE 5 PROJECT

Kho lưu trữ toàn bộ tài liệu thiết kế, mã nguồn C++, kịch bản song ngữ, texture 2D, script dựng 3D Blender và âm thanh nền chuẩn bị sẵn cho lộ trình 180 ngày trong [CHECKLIST_OAN_KHIEN_180_NGAY.md](CHECKLIST_OAN_KHIEN_180_NGAY.md).

## Cấu trúc thư mục đã chuẩn bị sẵn

| Thư mục / File | Nội dung | Phục vụ cho Ngày |
| :--- | :--- | :---: |
| `GDD_01` → `GDD_06` | Thiết kế cốt truyện, 3 chương + 3 Flashback + 3 kết thúc, 8 quy tắc, 15 manh mối, nghi lễ & sơ đồ 2D | **Ngày 1 – 6** |
| `maps/` & `assets_concept/` | 3 bản vẽ mặt bằng 2D (`1600×1120`) + 2 Concept Art bộ vật phẩm & Miếu Thần Rắn | **Ngày 5 – 6** |
| `UE_Imports/Data/` | 4 file CSV (`DT_Items`, `DT_Clues`, `DT_Rules`, `DT_Dialogues_Subtitles`) song ngữ Việt–Anh nhập thẳng vào UE5 DataTables | **Ngày 29, 33, 36, 72, 163** |
| `UE_Imports/Textures_2D/` | **13 Texture PNG** chữ Việt & UI 199x (Lệnh niêm phong, Ảnh rách khớp mép `C02`/`C12`, Toa thuốc, Bùa UV, Sổ nợ `M.K.`, Văn bia `C11`, Giấy nhận con nuôi, Lịch `3/5`, Bùa cổ, Nền bảng manh mối, Bộ icon HUD) | **Ngày 41, 82** |
| `UE_Imports/Audio_WAV/` | **13 file `.wav` 48kHz 16-bit có Reverb không gian** (Mưa đêm Stereo + sấm rền, Nhạc nền Đàn bầu & Mõ, Tim đập, Trườn mái tôn Luật 1, Gõ 3 nhịp Luật 3, Khè rắn Luật 4, Ù tai Luật 6, Cửa kẽo kẹt, Chuông thắp nhang, Jumpscare Stinger, Lật giấy, Máy ảnh) | **Ngày 141 – 150** |
| `Blender_Scripts/` | **4 Script Python nâng cấp** (Bevel, Smooth Normals, Material Slots tách riêng cho UE5 PBR): Đạo cụ Chương 1 (`Thau nhựa đỏ`, `Bàn thờ`, `Cửa gỗ`, `Tủ nấp có khe nhìn`), Đạo cụ Chương 2 (`Xác rắn lột`, `Đèn dầu`, `Máy EVP`, `Mảnh ấn`), Miếu Thần Rắn (`Tượng rắn tách đầu + mắt phát sáng`, `Gương Bát Quái`), Kiến trúc (`Tường cửa`, `Cửa sổ song sắt`, `Cột đá`, `Mái tôn sóng`) | **Ngày 15, 78 – 81** |
| `UE_Source_Templates/` | **Bộ kiến trúc C++ UE 5.9 đầy đủ (12 file `.h/.cpp`)**: `OanKhienCharacterBase` (Sprint/Crouch/Stamina/Đèn pin-UV-Flash), `InventoryComponent`, `RuleManagerComponent`, `EvidenceBoardComponent`, `RitualManagerComponent`, `SnakeEntityAIController` (4 trạng thái + AIPerception + Đánh hơi Luật 4), `OanKhienSettingsSubsystem`, `OanKhienSaveGame`, `OanKhienInteractInterface` | **Ngày 16 – 45, 116 – 126, 162 – 164** |
| `docs/BLUEPRINT_RECIPES.md` | Sổ tay công thức Blueprint & thông số tối ưu Lumen/DLSS đạt ≥ 60 FPS trên RTX 4050 | **Ngày 11 – 103** |
| `docs/UE5_LIGHTING_AUDIO_PACKAGING_GUIDE.md` | Hướng dẫn ánh sáng chuyển cảnh Đêm ↔ Flashback 12h trưa, HRTF Audio Occlusion/Reverb và đóng gói `.exe` | **Ngày 91 – 177** |
| `docs/STORE_PAGE_STEAM_ITCHIO.md` | Bản mô tả trang phát hành Steam / itch.io song ngữ Việt–Anh & cảnh báo nội dung | **Ngày 179** |
| `UEProject/` | Thư mục đích để tạo project `OanKhien` bằng Unreal Project Browser (First Person → Survival Horror) | **Ngày 9** |
