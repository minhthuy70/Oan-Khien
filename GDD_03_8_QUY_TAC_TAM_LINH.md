# OÁN KHIÊN — TÀI LIỆU THIẾT KẾ NGÀY 3: HỆ THỐNG 8 QUY TẮC TÂM LINH (RULE HORROR)

> **Trạng thái:** Hoàn thành Ngày 3
> **Mục tiêu thiết kế:** Tạo áp lực tâm lý đặc trưng Việt Nam mà **công bằng cho người chơi** — mọi quy tắc đều có manh mối báo trước trong thế giới game, có **2.5 – 4 giây tín hiệu cảnh báo (Audio/Visual Cue)** trước khi tính phạm luật, và có thông số kỹ thuật rõ ràng để lập trình bằng Blueprint (`AC_RuleManager`) trong Giai đoạn 2.

---

## CƠ CHẾ TỔNG QUÁT (`AC_RuleManager` & CHỈ SỐ OÁN KHÍ)

- **Thanh Oán Khí (`OanKhi`: 0% → 100%):**
  - **0% – 39%:** Bình thường, chỉ có âm thanh rợn nhẹ.
  - **40% – 69%:** Viền màn hình tối sẫm nhẹ (Vignette), nghe tiếng thở gấp và tiếng thì thầm thoảng qua.
  - **70% – 99%:** Bắt đầu xuất hiện ảo giác thị giác/thính giác (đèn chập chờn mạnh, tiếng rắn trườn bao quanh, AI nhạy hơn).
  - **100% (Hoặc phạm luật ngay trong lúc đang bị săn):** Thực thể bùng phát bắt giữ người chơi; nếu xảy ra ở trận cuối Miếu Thần Rắn sẽ dẫn tới Kết thúc **Bị Nuốt Chửng**.
- **Cách hạ Oán Khí:** Thắp nhang tại Điểm Lưu (Checkpoint), đứng gần ánh sáng ấm ổn định, hoặc hoàn thành giải mã manh mối thật.
- **Mọi quy tắc đều được tự động ghi vào Sổ Tay (`Journal UI`)** ngay khi người chơi đọc hoặc nghe thấy manh mối liên quan (không bắt nhớ mù quáng).

---

## DANH SÁCH 8 QUY TẮC TÂM LINH XUYÊN SUỐT GAME

### Quy tắc 1: "Tiếng trườn trên mái tôn" *(Áp dụng: Chương 1 — Nhà cấp 4)*
- **Cách người chơi biết luật:** Mẩu giấy vàng cũ dán bên hông cửa bếp: *"Tối ngủ hễ nghe tiếng sột soạt như rắn bò trên trần la-phông tôn thì tắt hết đèn ngay, đứng im nín thở cho tới khi im hẳn."*
- **Dấu hiệu báo trước (3.5 giây):** Tiếng vảy trườn rào rạo từ phía trên đầu + hạt bụi rơi lả tả từ khe la-phông + bóng đèn phòng nháy loạn.
- **Logic kiểm tra (UE5 Blueprint):** Khi biến `bRoofCrawlWarning` bật trong 5–7 giây, kiểm tra `bIsFlashlightOn == true` hoặc tốc độ di chuyển `CharacterVelocity > 50` (trừ 2 giây đầu để người chơi kịp bấm tắt).
- **Hình phạt khi phạm luật:** Đèn trần nổ tách, **+25% Oán Khí**, thực thể xuất hiện ở cuối hành lang buộc người chơi phải chạy đi nấp tủ ngay lập tức.

### Quy tắc 2: "Đường phấn trắng & Thau đỏ úp" *(Áp dụng: Chương 1 — Phòng sau & Sân nước)*
- **Cách người chơi biết luật:** Dòng chữ cào sau cánh cửa phòng ngủ: *"Đừng bước qua vạch phấn trước phòng sau nếu chưa thắp nhang bàn thờ; thấy thau đỏ úp dưới nền tuyệt đối đừng lật tay không."*
- **Dấu hiệu báo trước:** Bụi phấn trắng phát sáng mờ khi soi Đèn UV; từ mép dưới chiếc **thau nhựa đỏ** hắt ra vệt sáng đỏ lờ mờ kèm tiếng tim đập nặng dần khi đứng sát (`< 1.5m`).
- **Logic kiểm tra (UE5 Blueprint):**
  - `TriggerBox_ChalkLine`: Kiểm tra `bMainAltarIncenseLit == false` khi bước qua.
  - `BP_RedBasin`: Bấm `E` lật thau khi chưa dùng Đèn UV soi trước hoặc chưa có Găng tay/Bùa hộ thân.
- **Hình phạt khi phạm luật:** **+30% Oán Khí**, cửa phòng sau tự động khóa trái trong 15 giây kèm ảo giác tiếng gõ và tiếng la thất thanh vọng lại từ bốn phía.

### Quy tắc 3: "Tiếng gõ cửa ba nhịp" *(Áp dụng: Chương 1 & Hầm Ký Ức Chương 3)*
- **Cách người chơi biết luật:** Băng ghi âm cũ của hàng xóm: *"Khuya mà nghe cửa gõ ba tiếng chậm rãi thì đừng lại gần nhòm qua khe, cứ quay lưng đi làm việc khác."*
- **Dấu hiệu báo trước (3 giây):** Tiếng gõ gỗ *"Cốc... Cốc... Cốc..."* trầm chậm đúng 3 nhịp + tay nắm cửa khẽ rung.
- **Logic kiểm tra (UE5 Blueprint):** Trong 5 giây sau nhịp gõ thứ 3, kiểm tra nếu người chơi đứng cách cửa `< 180cm` VÀ góc nhìn (`DotProduct`) hướng thẳng về cánh cửa hoặc bấm `E` hé nhìn (`Peek Door`).
- **Hình phạt khi phạm luật:** Cửa bật tung đập mạnh vào góc nhìn, bóng thực thể lao sát mặt rồi tan biến (**+30% Oán Khí**), đồng thời kích hoạt trạng thái tuần tra của thực thể trong nhà.

### Quy tắc 4: "Xác rắn lột chắn lối" *(Áp dụng: Chương 2 — Đường đất đỏ & Rẫy cao su)*
- **Cách người chơi biết luật:** Lời khắc thô trên cột gỗ đầu đường đất đỏ: *"Gặp xác rắn lột nằm vắt ngang lối đi thì vòng ra mép cỏ hoặc rắc muối mà qua, chớ dẫm thẳng lên kẻo mang hơi theo người."*
- **Dấu hiệu báo trước:** Ánh trăng hắt lên lớp da rắn trắng đục chắn ngang đường mòn; khi lại gần `< 1.5m` phát ra tiếng rít khô khe khẽ.
- **Logic kiểm tra (UE5 Blueprint):** `TriggerBox_SnakeSkin` nằm ngang lối đi. Nếu người chơi đi vòng qua mép rẫy hoặc sử dụng **Muối hột** lên xác rắn thì an toàn; nếu đi thẳng xuyên Trigger thì phạm luật.
- **Hình phạt khi phạm luật:** **+25% Oán Khí**, gắn trạng thái `bScentMarked = true` trong 45 giây khiến AI thực thể ngoài rẫy tự động dò chính xác vị trí của người chơi.

### Quy tắc 5: "Tiếng gọi tên sau lưng" *(Áp dụng: Chương 2 — Rẫy cao su ban đêm)*
- **Cách người chơi biết luật:** Mẩu giấy nhăn trong nhà cha mẹ Quốc Thành: *"Đi giữa hàng cao su đêm khuya, hễ nghe ai gọi tên mình từ sau lưng thì cứ bước thẳng, tuyệt đối đừng quay đầu lại."*
- **Dấu hiệu báo trước (3 giây):** Âm thanh 3D định hướng chính xác từ phía sau (`-ForwardVector`) giọng nữ dịu nhẹ gọi *"Khang ơi..."* kèm tiếng lá cao su khô sột soạt sát gót chân.
- **Logic kiểm tra (UE5 Blueprint):** Khi sự kiện `bWhisperBehindActive == true` (kéo dài 6 giây), theo dõi tổng góc xoay camera `YawDelta`. Nếu người chơi quay mặt ra sau (`>= 110 độ`) là phạm luật.
- **Hình phạt khi phạm luật:** Thực thể đứng sừng sững ngay sát mặt gây cú sốc thị giác (**+35% Oán Khí**) và lập tức chuyển sang chế độ **Truy đuổi (Chase)** xuyên rừng cao su.

### Quy tắc 6: "Ảnh phản chiếu không khớp" *(Áp dụng: Chương 1, 2 & 3 — Gương soi / Vũng nước mưa)*
- **Cách người chơi biết luật:** Tờ bùa kẹp trong sổ Lão Tư Bùa: *"Soi gương hoặc nhìn xuống vũng nước thấy bóng mình đứng im hay mắt đỏ thì ngoảnh mặt đi ngay, nhìn quá ba hơi là mất hồn."*
- **Dấu hiệu báo trước (3 giây):** Khi lại gần gương nhà tắm hoặc vũng nước đất đỏ, hình phản chiếu khẽ mỉm cười hoặc nghiêng đầu ngược lại với người chơi kèm tiếng ù tai (`Audio Pitch`) tăng dần trong 3 giây.
- **Logic kiểm tra (UE5 Blueprint):** `LineTrace` / `LookAtTimer` kiểm tra camera nhìn vào bề mặt dị thường khi `bAnomalyActive == true`. Nếu nhìn liên tục `>= 3.0 giây` không quay đi -> phạm luật.
- **Hình phạt khi phạm luật:** **+30% Oán Khí**, màn hình bị nhiễu mờ và giảm tối đa Stamina trong 12 giây, rất dễ mất phương hướng nếu đang có thực thể gần đó.

### Quy tắc 7: "Tượng đá đổi hướng & Nến tắt" *(Áp dụng: Chương 3 — Chính điện Miếu Thần Rắn)*
- **Cách người chơi biết luật:** Bia đá rêu phong trước cổng tam quan miếu: *"Vào điện thờ cấm rọi đèn thẳng vào mặt Tượng Thần; thấy nến án thờ tắt phải châm lại ngay mới được bước lên bệ."*
- **Dấu hiệu báo trước (2.5 giây):** Khi tia đèn pin chạm vào mặt tượng rắn đá, tượng khẽ nghiêng đầu phát tiếng đá nghiến kèn kẹt và hai hốc mắt lóe sáng đỏ. Tương tự, nến thờ tắt kèm luồng gió lạnh thổi qua màn hình.
- **Logic kiểm tra (UE5 Blueprint):**
  - `ConeTrace` của đèn pin (`bIsFlashlightOn == true`) chiếu trúng `Socket_StatueHead` liên tục `>= 2.0 giây`.
  - Hoặc `TriggerBox_AltarPlatform` kích hoạt khi `bAltarCandlesLit == false`.
- **Hình phạt khi phạm luật:** **+35% Oán Khí**, hai cánh cổng đá chính điện tự đóng sập nhốt người chơi bên trong cùng thực thể trong 20 giây cho tới khi châm lại nến hoặc dùng gương bát quái đẩy lùi.

### Quy tắc 8: "Cấm nói dối trước Án Thờ" *(Áp dụng: Cao trào Chương 3 — Trận Nghi lễ cuối)*
- **Cách người chơi biết luật:** Dòng chữ khắc sâu dưới nền đá Hầm Ký Ức, kèm lời thì thầm của Hải Yến sau khi hoàn thành Flashback 3: *"Kẻ mang tội chớ lấy lời dối trá mà thắp nhang cầu an."*
- **Dấu hiệu báo trước:** Khi tương tác với Bàn Nghi Lễ cuối cùng, nhịp tim đập chậm dồn dập và hiện 2 lựa chọn tâm lý: **Thú nhận sự thật** hoặc **Chối bỏ / Đổ tội cho Thần Rắn**.
- **Logic kiểm tra (UE5 Blueprint):** Kiểm tra biến `bEvidenceBoardSolved == true` kết hợp lựa chọn `Confess` vs `Deny`.
- **Hình phạt khi phạm luật (Chối bỏ sự thật):** Ba nén nhang phụt tắt bốc khói đen, khóa vĩnh viễn đường dẫn tới Kết thúc **Siêu Độ** (buộc người chơi chỉ còn đi được nhánh **Trấn Yểm** đầy rủi ro hoặc bị kéo thẳng vào Kết thúc **Bị Nuốt Chửng** nếu Oán Khí đạt 100%).

---

## BẢNG TÓM TẮT NHANH CHO NGƯỜI LẬP TRÌNH (PHASE 2)

| STT | Quy tắc | Khu vực | Cách tuân thủ | Phạt Oán Khí |
| :---: | :--- | :--- | :--- | :---: |
| 1 | Tiếng trườn mái tôn | Chương 1 | Tắt đèn pin & đứng yên | +25% + Gọi ma |
| 2 | Vạch phấn & Thau đỏ | Chương 1 | Thắp nhang / Soi UV trước | +30% + Khóa phòng |
| 3 | Tiếng gõ 3 nhịp | Chương 1, 3 | Không nhìn / Không mở cửa | +30% + Bật tuần tra |
| 4 | Xác rắn lột chắn lối | Chương 2 | Đi vòng hoặc rắc muối | +25% + Đánh hơi 45s |
| 5 | Tiếng gọi sau lưng | Chương 2 | Không quay đầu lại | +35% + Truy đuổi ngay |
| 6 | Ảnh phản chiếu lạ | Chương 1, 2, 3 | Ngoảnh mặt đi trước 3 giây | +30% + Choáng 12s |
| 7 | Tượng đá & Nến thờ | Chương 3 | Không rọi mặt tượng / Thắp nến | +35% + Nhốt trong miếu |
| 8 | Cấm nói dối án thờ | Cao trào cuối | Thú nhận 100% sự thật | Khóa Good Ending |
