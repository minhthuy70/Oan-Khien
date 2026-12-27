# OÁN KHIÊN (THE SERPENTINE GRUDGE) — UNREAL ENGINE 5 PROJECT

Kho lưu trữ toàn bộ tài liệu thiết kế, mã nguồn, kịch bản, texture 2D, script dựng 3D Blender và âm thanh nền chuẩn bị sẵn cho lộ trình 180 ngày trong [CHECKLIST_OAN_KHIEN_180_NGAY.md](CHECKLIST_OAN_KHIEN_180_NGAY.md).

## Cấu trúc thư mục đã chuẩn bị sẵn

| Thư mục / File | Nội dung | Phục vụ cho Ngày |
| :--- | :--- | :---: |
| `GDD_01` → `GDD_06` | Toàn bộ thiết kế cốt truyện, 3 chương + 3 Flashback + 3 kết thúc, 8 quy tắc, 15 manh mối, nghi lễ & sơ đồ 2D | **Ngày 1 – 6** |
| `maps/` & `assets_concept/` | 3 bản vẽ mặt bằng 2D độ phân giải cao + 2 Concept Art bộ vật phẩm & Miếu Thần Rắn | **Ngày 5 – 6** |
| `UE_Imports/Data/` | 4 file CSV (`DT_Items`, `DT_Clues`, `DT_Rules`, `DT_Dialogues_Subtitles`) song ngữ Việt–Anh nhập thẳng vào UE5 DataTables | **Ngày 29, 33, 36, 72, 163** |
| `UE_Imports/Textures_2D/` | 9 texture PNG chữ Việt & UI 199x (Lệnh niêm phong, Toa thuốc, Bùa UV, Sổ nợ `M.K.`, Giấy nhận con nuôi, Lịch `3/5`, Bùa cổ, Nền bảng manh mối) | **Ngày 41, 82** |
| `UE_Imports/Audio_WAV/` | 7 file `.wav` 48kHz 16-bit (Tim đập, Gõ 3 nhịp Luật 3, Ù tai Luật 6, Lật giấy, Tách máy ảnh, Mưa đêm loop, Drone kinh dị) | **Ngày 141 – 150** |
| `Blender_Scripts/` | 3 script Python chạy trong Blender tự sinh các model `.fbx` thuần Việt chuẩn Pivot & UV (Thau nhựa đỏ, Bàn thờ, Cửa gỗ, Tủ nấp, Gương Bát Quái, Tượng Rắn tách đầu, Lọ thuốc, Cột/Tường nhà cấp 4) | **Ngày 15, 78 – 81** |
| `UE_Source_Templates/` | Code C++ UE 5.9 sạch (`InteractInterface`, `RuleManagerComponent`, `EvidenceBoardComponent`, `RitualManagerComponent`, `SaveGame`) | **Ngày 22 – 43, 122, 126** |
| `docs/BLUEPRINT_RECIPES.md` | Sổ tay công thức Blueprint & tối ưu Lumen/DLSS đạt ≥ 60 FPS trên RTX 4050 6GB | **Ngày 11 – 103** |
| `docs/STORE_PAGE_STEAM_ITCHIO.md` | Bản mô tả trang phát hành Steam / itch.io song ngữ Việt–Anh & cảnh báo nội dung | **Ngày 179** |
| `UEProject/` | Thư mục đích để tạo project `OanKhien` bằng Unreal Project Browser (First Person → Survival Horror) | **Ngày 9** |
