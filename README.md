# OÁN KHIÊN (THE SERPENTINE GRUDGE) — UNREAL ENGINE 5 PROJECT

Kho lưu trữ toàn bộ tài liệu thiết kế, mã nguồn C++, kịch bản song ngữ, texture 2D/PBR, script dựng 3D Blender, công cụ auto-import UE5 và âm thanh nền chuẩn bị sẵn cho lộ trình 180 ngày trong [CHECKLIST_OAN_KHIEN_180_NGAY.md](CHECKLIST_OAN_KHIEN_180_NGAY.md).

## Cấu trúc thư mục đã chuẩn bị sẵn

| Thư mục / File | Nội dung | Phục vụ cho Ngày |
| :--- | :--- | :---: |
| `GDD_01` → `GDD_06` | Thiết kế cốt truyện, 3 chương + 3 Flashback + 3 kết thúc, 8 quy tắc, 15 manh mối, nghi lễ & sơ đồ 2D | **Ngày 1 – 6** |
| `maps/` & `assets_concept/` | 3 bản vẽ mặt bằng 2D (`1600×1120`) + **3 Concept Art UE5** (Bộ vật phẩm, Miếu Thần Rắn, Hành lang Flashback 12h trưa nắng gắt) | **Ngày 5 – 6** |
| `UE_Imports/Data/` | 4 file CSV (`DT_Items`, `DT_Clues`, `DT_Rules`, `DT_Dialogues_Subtitles`) song ngữ Việt–Anh nhập thẳng vào UE5 DataTables | **Ngày 29, 33, 36, 72, 163** |
| `UE_Imports/Textures_2D/` | **16 Texture PNG** tài liệu/UI/Decal/Logo (`C01..C13`, Logo `T_MainMenu_Logo_OanKhien`, Decal Vết trườn & Vạch phấn UV, HUD Pack) + **12 bản đồ PBR (`Albedo`, `Normal`, `Roughness`)** trong `PBR_Materials/` cho **Gạch bông 90s, Tường vôi bong tróc, Đất đỏ bazan & Gỗ lim cũ** | **Ngày 41, 82 – 88, 161** |
| `UE_Imports/Audio_WAV/` | **25 file `.wav` 48kHz 16-bit** (Stereo mưa đêm + sấm, Stereo ve sầu trưa nắng Flashback, Stereo dế đêm, **4 bước chân theo chất liệu**, Đàn bầu + Mõ, Gió tắt nến, Mở khóa xích, Bùa cháy, EVP thì thầm, Ván gỗ cọt kẹt, Rải muối, Trườn mái tôn, Khè rắn, Cửa kẽo kẹt, Chuông nhang, Stinger, Gõ 3 nhịp, Ù tai, Tim đập) | **Ngày 141 – 150** |
| `Blender_Scripts/` | **4 Script Python** (Bevel, Smooth Normals, Material Slots tách riêng cho UE5 PBR) + [auto_export_all_fbx.bat](Tools/auto_export_all_fbx.bat) tự sinh toàn bộ đạo cụ thuần Việt & kiến trúc | **Ngày 15, 78 – 81** |
| `UE_Source_Templates/` | **Bộ kiến trúc C++ UE 5.9 trọn bộ (29 file `.h/.cpp` + `OanKhien.Build.cs`)**: `GameMode`, `PlayerController`, `CharacterBase`, `Inventory`, `RuleManager`, `EvidenceBoard`, `RitualManager`, `SnakeEntityAIController`, `SaveGame`, `SettingsSubsystem`, `SnakeStatueActor`, `RuleTriggerZone`, và 4 Interactable Actors (`Door`, `Cabinet`, `Altar`, `Clue`) | **Ngày 16 – 45, 116 – 126, 162 – 164** |
| `Tools/import_to_ue5.py` | **Script chạy thẳng trong UE 5.9 Editor** (`Tools → Execute Python Script`) tự động tạo cây thư mục, import toàn bộ tài nguyên, **tự động dựng 4 PBR Materials (`M_GachBong`, `M_TuongVoi`, `M_DatDo`, `M_GoCu`)** và **`MPC_OanKhien`** trong 1 click | **Ngày 29, 82, 141** |
| `docs/` | `BLUEPRINT_RECIPES.md`, `UE5_LIGHTING_AUDIO_PACKAGING_GUIDE.md`, `UE5_UMG_WIDGET_BLUEPRINTS.md`, `STORE_PAGE_STEAM_ITCHIO.md` | **Ngày 11 – 179** |
| `UEProject/` | Thư mục đích để tạo project `OanKhien` bằng Unreal Project Browser (First Person → Survival Horror) | **Ngày 9** |
