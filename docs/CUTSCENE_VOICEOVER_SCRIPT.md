# KỊCH BẢN CUTSCENE & HƯỚNG DẪN LỒNG TIẾNG TỪNG GIÂY (NGÀY 72 & 151–155)

> Tài liệu dành cho phần **Level Sequence (Góc nhìn thứ nhất)** và buổi **Thu âm Lồng tiếng Việt** khớp với `UE_Imports/Data/DT_Dialogues_Subtitles.csv`.

---

## 1. HƯỚNG DẪN XỬ LÝ GIỌNG NÓI TRONG AUDACITY (MIỄN PHÍ)
- **Giọng Minh Khang (Hiện tại — Trầm, dè dặt):** Lọc tạp âm (`Noise Reduction`) → Nén nhẹ (`Compressor -18dB`) → Giữ nguyên độ rõ.
- **Băng ghi âm EVP & Lời khai cũ (`C05`, `C06`, `C15`):**
  1. `Filter Curve EQ` → Cắt dưới `350 Hz` & cắt trên `3200 Hz` (tạo chất băng cassette cũ).
  2. Thêm nhẹ nhiễu nền từ `SFX_EVP_Static_Whisper.wav` ở mức `-20 dB`.
- **Giọng ma / Tiếng gọi sau lưng (`DLG_009` — Luật 5):**
  - Nhân đôi track giọng Hải Yến → Track 2 làm trễ `+25ms`, kéo xuống `-3 semitones` và hòa `Reverb` ướt 65% để tạo cảm giác vừa dịu dàng vừa sởn gai ốc!

---

## 2. PHÂN CẢNH LEVEL SEQUENCE CHÍNH

### Cảnh 1: Mở đầu tại Cổng Rào (`DLG_001` — 0:00 → 0:25)
- `00:00` Đen màn hình, chỉ nghe `AMB_Rain_Night_Loop.wav`.
- `00:04` Fade-in chậm góc máy hướng lên cổng rào rỉ sét quấn dây niêm phong; tay Khang giơ đèn pin bật sáng (`Tách`).
- `00:08` **DLG_001** *(Giọng trầm, hơi khàn)*: *"Ba năm rồi... Sáng mai người ta giải tỏa khu đất này. Mình phải lấy lại đồ của chị Hai Yến trước khi mọi thứ bị san bằng."*
- `00:18` Trao quyền điều khiển mượt cho người chơi.

### Cảnh 2: Flashback 1 — Sân nước Thau nhựa đỏ (`DLG_006` — 12h Trưa)
- Chạy `SFX_Flashback_Transition_Whoosh.wav` → `FlashbackController.EnterFlashbackNoon(1)`.
- Ánh nắng trưa chói chang rọi xuống hành lang; bóng mờ Quốc Thành đứng khựng trước cửa phòng ngủ.
- **DLG_006 (Hải Yến — Giọng lo lắng run nhẹ):** *"Thành ơi... anh làm sao vậy? Sao tự nhiên lại đóng kín hết cửa giờ trưa thế này?"*

### Cảnh 3: Flashback 3 — Sự thật 12 giờ trưa (`DLG_010` → `DLG_011`)
- Sau khi ghép `D06` dưới Hầm Ký Ức, màn hình rung nhẹ, âm thanh `AMB_Cicadas_Noon_Flashback` dội lớn.
- **DLG_010 (Minh Khang — Giọng vỡ òa, hụt hơi):** *"Không phải trùng hợp... Dấu vân tay trên lọ thuốc... giọng nói trong băng... Tất cả là tôi. Chính tôi đã đẩy anh Thành vào điên loạn."*
- Chuyển cảnh bóng đổ phóng đại trên tường vôi nắng gắt; tiếng đồ đạc vỡ; **DLG_011 (Hét hoảng loạn)**: *"Chị Hai! Dừng lại đi anh Thành! Tôi không muốn chuyện thành ra thế này... Không!!"*

### Cảnh 4: 3 Kết thúc phân nhánh (Tại Án thờ Miếu Thần Rắn)
1. **Kết 1 — SIÊU ĐỘ (`DLG_012`):** Mưa tạnh, `FlashbackController` chuyển sang ánh bình minh vàng dịu. Linh hồn Hải Yến thoáng hiện phía sau khói nhang *(Giọng ấm, thanh thản)*: *"Biết nhận lỗi là đủ rồi Khang à. Đừng tự nhốt mình trong bóng tối nữa... Hãy sống tiếp phần còn lại cho đàng hoàng."* → Khang bước ra đường đất đỏ sáng sớm.
2. **Kết 2 — TRẤN YỂM (`DLG_013`):** Cửa hầm sập xuống; Khang thở dốc *(Giọng gấp gáp tự trấn an)*: *"Xong rồi... Mọi thứ chôn vùi dưới hầm đá đó hết rồi..."* → Cắt cảnh vào gương phòng trọ thấy đồng tử hóa dọc mắt rắn + `SFX_Snake_Slither_Roof`.
3. **Kết 3 — BỊ NUỐT CHỬNG (`DLG_014`):** Nến tắt, `SFX_Jumpscare_Stinger_Impact`, giọng Thần Rắn vang vọng *(Pitch -5)*: *"Lời dối trá đã đóng ấn nghiệp báo. Ngươi sẽ ở lại giữa trưa nắng 3 năm trước... mãi mãi."*
