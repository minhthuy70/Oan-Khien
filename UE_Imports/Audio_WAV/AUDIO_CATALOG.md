# DANH MỤC 31 FILE ÂM THANH 48KHZ 16-BIT — OÁN KHIÊN

Toàn bộ được tự động import vào `/Game/OanKhien/Audio/` qua [import_to_ue5.py](../../Tools/import_to_ue5.py), trong đó các file `AMB_*`, `MUS_*` và `*_Loop` được tự động bật `bLooping = True`.

| File | Kênh | Thời lượng | Chế độ | Nơi gắn trong UE5 |
| :--- | :---: | :---: | :---: | :--- |
| `AMB_Rain_Night_Loop.wav` | Stereo | 8.0s | Loop | `DynamicAudioManager → RainNightAmbience` |
| `AMB_Night_Crickets_Grove.wav` | Stereo | 8.0s | Loop | `DynamicAudioManager → GroveCricketsAmbience` |
| `AMB_Cicadas_Noon_Flashback.wav` | Stereo | 8.0s | Loop | `DynamicAudioManager → CicadasNoonAmbience` |
| `AMB_Drone_Horror_OanKhi.wav` | Mono | 8.0s | Loop | `DynamicAudioManager → HorrorDroneLoop` (tăng theo % Oán Khí) |
| `MUS_DanBau_Horror_Theme.wav` | Mono | 12.0s | Loop | Main Menu 3D & Chính điện Miếu Thần Rắn |
| `SFX_Heartbeat_Loop.wav` | Mono | 1.0s | Loop | `DynamicAudioManager → HeartbeatLoop` (bật khi Oán Khí ≥ 40%) |
| `SFX_Footstep_Tile.wav` | Mono | 0.22s | 1-Shot | `DynamicAudioManager → StepTileSFX` (`SurfaceType1`) |
| `SFX_Footstep_Wood.wav` | Mono | 0.22s | 1-Shot | `DynamicAudioManager → StepWoodSFX` (`SurfaceType2`) |
| `SFX_Footstep_RedDirt.wav` | Mono | 0.26s | 1-Shot | `DynamicAudioManager → StepRedDirtSFX` (`SurfaceType3`) |
| `SFX_Footstep_WaterPuddle.wav` | Mono | 0.38s | 1-Shot | `DynamicAudioManager → StepWaterPuddleSFX` (`SurfaceType4`) |
| `SFX_Snake_Slither_Roof.wav` | Mono | 4.0s | `SA_Entity_3D` | Luật 1 (`OanKhienRuleTriggerZone` trên trần tôn) |
| `SFX_ThreeKnocks_Rule3.wav` | Mono | 2.8s | `SA_Entity_3D` | Luật 3 (`OanKhienDoorActor → TriggerThreeKnocksEvent`) |
| `SFX_Snake_Hiss_Deep.wav` | Mono | 2.4s | `SA_Entity_3D` | Luật 4 (Xác rắn lột) & Thực thể đến gần |
| `SFX_Tinnitus_Ringing_Rule6.wav` | Mono | 3.5s | 1-Shot | Luật 6 (`OanKhienMirrorAnomalyActor`) |
| `SFX_Candle_BlowOut_Wind.wav` | Mono | 2.6s | `SA_Entity_3D` | Luật 7 (Gió lạnh thổi tắt nến án thờ) |
| `SFX_Entity_Chase_Roar.wav` | Mono | 2.8s | `SA_Entity_3D` | AI chuyển sang trạng thái `Chase` |
| `SFX_Jumpscare_Stinger_Impact.wav` | Mono | 2.2s | 1-Shot | Phạm Luật 5 / Bị bắt (`OnPlayerCaught`) |
| `SFX_Door_Creak_Open.wav` | Mono | 1.6s | `SA_Entity_3D` | `OanKhienDoorActor` khi mở / hé nhìn |
| `SFX_Door_Unlock_Key.wav` | Mono | 1.3s | 1-Shot | Mở khóa cửa hậu & ổ khóa số |
| `SFX_WoodFloor_Creak_Random.wav` | Mono | 1.4s | `SA_Entity_3D` | `DynamicAudioManager → RandomWoodCreakSFX` |
| `SFX_Incense_Light_Chime.wav` | Mono | 3.8s | 1-Shot | `OanKhienCheckpointAltar` khi thắp nhang lưu game |
| `SFX_Salt_Scatter.wav` | Mono | 1.1s | 1-Shot | Rải muối (Phím `5` & tẩy uế xác rắn) |
| `SFX_Bagua_Mirror_Pulse.wav` | Mono | 2.6s | 1-Shot | Chiếu Gương Bát Quái đẩy lùi thực thể |
| `SFX_Match_Light_TalismanBurn.wav` | Mono | 2.0s | 1-Shot | Làm sai trình tự Nghi lễ bùa bốc cháy |
| `SFX_Breath_Hold_Gasp.wav` | Mono | 2.1s | 1-Shot | `OanKhienHidingCabinet` khi nín thở trong tủ |
| `SFX_FlashCamera_Click.wav` | Mono | 0.28s | 1-Shot | Bấm chụp UV / Flash làm choáng (`TryTriggerCameraFlash`) |
| `SFX_EVP_Static_Whisper.wav` | Mono | 3.4s | `SA_Entity_3D` | Máy ghi âm EVP khi thu & phát băng oán khí |
| `SFX_Flashback_Transition_Whoosh.wav` | Mono | 2.0s | 1-Shot | `OanKhienFlashbackController → EnterFlashbackNoon` |
| `SFX_Thunder_Crack_Close.wav` | Mono | 4.2s | 1-Shot | Cao trào cuối Chương 2 khi nhặt Mảnh Ấn 3 |
| `SFX_UI_Evidence_Link_Snap.wav` | Mono | 0.45s | 1-Shot | `WBP_EvidenceBoard` khi nối dây đúng (`OnEvidencePairLinked`) |
| `SFX_UI_PaperFlip.wav` | Mono | 0.35s | 1-Shot | Đọc tài liệu & lật trang Sổ tay `WBP_Journal` |
