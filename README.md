# OÁN KHIÊN (THE SERPENTINE GRUDGE) — UNREAL ENGINE 5 PROJECT

Kho lưu trữ toàn bộ tài liệu thiết kế, mã nguồn C++, kịch bản song ngữ, texture 2D/PBR, script dựng 3D Blender, công cụ auto-import UE5 và âm thanh nền chuẩn bị sẵn cho lộ trình 180 ngày trong [CHECKLIST_OAN_KHIEN_180_NGAY.md](CHECKLIST_OAN_KHIEN_180_NGAY.md).

## Cấu trúc thư mục đã chuẩn bị sẵn

| Thư mục / File | Nội dung | Phục vụ cho Ngày |
| :--- | :--- | :---: |
| `GDD_01` → `GDD_06` | Thiết kế cốt truyện, 3 chương + 3 Flashback + 3 kết thúc, 8 quy tắc, 15 manh mối, nghi lễ & sơ đồ 2D | **Ngày 1 – 6** |
| `maps/` & `assets_concept/` | 3 bản vẽ mặt bằng 2D (`1600×1120`) + **5 Concept Art UE5 hoàn chỉnh** (Bộ vật phẩm, Miếu Thần Rắn, Sân nước Thau đỏ UV, Hành lang Flashback 12h trưa, Hầm Ký Ức ảo giác) | **Ngày 5 – 6** |
| `UE_Imports/Data/` | 4 file CSV (`DT_Items`, `DT_Clues`, `DT_Rules`, `DT_Dialogues_Subtitles`) song ngữ Việt–Anh nhập thẳng vào UE5 DataTables | **Ngày 29, 33, 36, 72, 163** |
| `UE_Imports/Textures_2D/` | **20 Texture PNG** tài liệu/UI/Decal/Logo/Vignette (`C01..C13`, ảnh gia đình thật xé đôi `C02`/`C12`, Logo `T_MainMenu_Logo_OanKhien`, `T_OanKhi_UI_Vignette`, khung thẻ ghim Polaroid, sổ tay đôi, khung hội thoại, Decal Vết trườn & Vạch phấn UV, HUD Pack) + **18 bản đồ PBR** trong `PBR_Materials/` cho **Gạch bông 90s, Tường vôi, Đất đỏ, Gỗ lim, Mái tôn rỉ sét, Thau nhựa đỏ & Mắt rắn** | **Ngày 41, 82 – 88, 161** |
| `UE_Imports/Audio_WAV/` | **28 file `.wav` 48kHz 16-bit** (Stereo mưa đêm + sấm, Stereo ve sầu trưa nắng, Stereo dế đêm, **4 bước chân theo chất liệu**, Đàn bầu + Mõ, Nín thở tủ, Xung Gương Bát Quái, Chuyển cảnh Flashback, Gió tắt nến, Mở khóa xích, Bùa cháy, EVP thì thầm, Ván cọt kẹt, Rải muối, Trườn mái tôn, Khè rắn, Cửa kẽo kẹt, Chuông nhang, Stinger, Gõ 3 nhịp, Ù tai, Tim đập) | **Ngày 141 – 150** |
| `Blender_Scripts/` | **6 Script Python** (Bevel, Smooth Normals, Material Slots tách riêng) + [auto_export_all_fbx.bat](Tools/auto_export_all_fbx.bat) tự sinh toàn bộ đạo cụ Chương 1–3, **đồ 90s (Cửa xếp sắt, Phích nước, Quạt bàn, Lịch)**, Cổng đá Miếu, Hòm đồ lễ & Kiến trúc | **Ngày 15, 78 – 81** |
| `UE_Source_Templates/` | **Bộ kiến trúc C++ UE 5.9 trọn bộ (47 file `.h/.cpp/.cs`, đã kiểm định `PhysicsCore` + UHT + IWYU)**: `GameMode`, `PlayerController`, `CharacterBase` (auto-UV & Curse MPC + DynamicAudio binding), `SnakeEntityCharacter`, `SnakeEntityAIController`, `CombinationLockActor`, `LocalizationLibrary`, `Inventory`, `RuleManager`, `EvidenceBoard`, `RitualManager`, `DynamicAudioManager`, `FlashbackController`, `SaveGame`, `SettingsSubsystem`, `SnakeStatueActor`, `MirrorAnomalyActor`, `RuleTriggerZone`, `RitualAltarActor`, `DoorActor` (SaveID), `HidingCabinet`, `CheckpointAltar`, `InspectableClue` | **Ngày 16 – 45, 91 – 164** |
| `Tools/` | [import_to_ue5.py](Tools/import_to_ue5.py) (1-click auto-import + auto-Loop SoundWaves + dựng **7 PBR Materials + 2 UV Decals + 4 PhysicalMaterials + `MPC_OanKhien`**), [install_cpp_to_ueproject.bat](Tools/install_cpp_to_ueproject.bat), [auto_export_all_fbx.bat](Tools/auto_export_all_fbx.bat), [validate_project_assets.py](Tools/validate_project_assets.py) | **Ngày 15 – 141** |
| `docs/` | `BLUEPRINT_RECIPES.md`, `UE5_LIGHTING_AUDIO_PACKAGING_GUIDE.md`, `UE5_UMG_WIDGET_BLUEPRINTS.md`, `STORE_PAGE_STEAM_ITCHIO.md` | **Ngày 11 – 179** |
| `UEProject/` | Thư mục đích để tạo project `OanKhien` bằng Unreal Project Browser (First Person → Survival Horror) | **Ngày 9** |
