# LỘ TRÌNH 180 NGÀY HOÀN THIỆN GAME KINH DỊ "OÁN KHIÊN" (UNREAL ENGINE 5)

> **Mục tiêu:** Hoàn thành một tựa game kinh dị góc nhìn thứ nhất hoàn chỉnh (thời lượng chơi ~90–120 phút, đóng gói thành file `.exe` chơi độc lập), lấy bối cảnh hư cấu vùng quê đất đỏ Đông Nam Bộ (cảm hứng không gian Tây Ninh — nhà cấp 4 bị phong tỏa sau bi kịch gia đình do gia chủ phát điên vì lời nguyền Thần Rắn, xung quanh là rẫy vắng và miếu cổ), kết hợp **Điều tra phá án + Quy tắc tâm linh + Nghi lễ trừ tà + Đa kết thúc**.
>
> **Nguyên tắc an toàn nội dung:** Toàn bộ tên nhân vật, địa danh và chi tiết vụ việc đều **hư cấu 100%** (tuyệt đối không dùng tên người thật/địa danh vụ án có thật ngoài đời, và không đưa cảnh bạo lực trực tiếp liên quan đến trẻ nhỏ để đảm bảo nhân văn cũng như đủ chuẩn kiểm duyệt phát hành trên Steam/Epic).
>
> **Thời gian ước tính:** **180 ngày (~6 tháng)** nếu làm đều đặn **2.5 – 3.5 tiếng/ngày** (nếu chỉ làm 1–2 tiếng/ngày thì tương ứng khoảng 9–12 tháng).
>
> **Cấu hình mục tiêu (máy hiện tại của bạn):** Intel Core i7-13650HX | RTX 4050 Laptop (6GB VRAM) | 16GB RAM | Cài đặt toàn bộ trên ổ `D:\`.

---

## NGUYÊN TẮC BẮT BUỘC ĐỂ ĐẠT CHẤT LƯỢNG NGANG / VƯỢT *TAI ƯƠNG*

1. **Không tự nặn mọi thứ từ số 0:** Dùng **Fab / Quixel Megascans** cho vật liệu nền (tường ẩm, đất, cây cối, đá) để đạt độ chân thực AAA; dùng **Blender** tập trung làm các vật thể thuần Việt đặc trưng (bàn thờ, cửa xếp sắt, miếu rắn, lịch xé, phích nước, nhang đèn).
2. **Âm thanh chiếm 50% nỗi sợ:** Không dùng âm thanh mặc định thô. Mọi căn phòng phải có độ vang (Reverb) riêng, tiếng bước chân đổi theo chất liệu sàn, và âm thanh định hướng 3D (Spatial Audio).
3. **Chất lượng khung hình thực tế:** Game phải chạy ổn định **≥ 60 FPS ở độ phân giải 1080p** trên chính chiếc RTX 4050 của bạn (bật DLSS/TSR hợp lý, tối ưu ánh sáng Lumen).
4. **Quy tắc Cổng Kiểm Định (Quality Gate):** Hết mỗi giai đoạn phải tự chơi kiểm tra đạt đủ tiêu chí mới được tick qua giai đoạn tiếp theo.

---

## GIAI ĐOẠN 1: THIẾT KẾ CỐT TRUYỆN & THIẾT LẬP CÔNG CỤ (NGÀY 1 – NGÀY 15)

- [x] **Ngày 1:** Chốt ý tưởng cốt lõi (Logline 3 câu), tên nhân vật chính (ví dụ: người thân/điều tra viên vào căn nhà bị niêm phong), nguyên nhân người gia chủ năm đó phát điên và nguồn gốc hư cấu của lời nguyền Thần Rắn (đổi tên tuổi & địa danh hoàn toàn).
- [x] **Ngày 2:** Viết tóm tắt cốt truyện trọn vẹn 3 Chương (Mở đầu — Cao trào — 3 Kết thúc phân nhánh: *Siêu độ*, *Trấn yểm*, *Bị nuốt chửng*).
- [x] **Ngày 3:** Thiết kế danh sách **8 Quy tắc Tâm linh (Rule Horror)** xuyên suốt game (cách người chơi biết luật, dấu hiệu báo trước và hình phạt khi phạm luật).
- [x] **Ngày 4:** Thiết kế hệ thống **Điều tra & Bảng Manh mối** (liệt kê 12–15 tài liệu, ảnh chụp, băng ghi âm và cách ghép nối để tìm ra sự thật).
- [ ] **Ngày 5:** Thiết kế hệ thống **Nghi lễ Trừ tà & Vật phẩm** (nhang trầm, muối hột, tro bếp, gương bát quái, bùa cổ, máy ảnh/đèn dầu và công dụng của từng món).
- [ ] **Ngày 6:** Phác thảo sơ đồ bản đồ 2D (trên giấy hoặc Miro/Figma) cho 3 khu vực: *Căn nhà cấp 4 bị niêm phong (sân trước, phòng khách, phòng sau xảy ra thảm kịch)*, *Đường đất đỏ & Rẫy cao su/vườn tạp ban đêm*, *Miếu Thần Rắn & Hầm bí mật*.
- [ ] **Ngày 7:** Dọn dẹp ổ `D:\` (đảm bảo trống ~100GB+), cài đặt **Epic Games Launcher** vào `D:\EpicGames`.
- [ ] **Ngày 8:** Tải và cài **Unreal Engine 5.4 hoặc 5.5** vào `D:\UE_5` (bỏ chọn Android, iOS, Linux để tiết kiệm ~30GB, chỉ giữ Windows & Starter Content).
- [ ] **Ngày 9:** Chuyển thư mục cache `DerivedDataCache` của UE5 sang ổ `D:\`, tạo project mẫu **First Person (Blueprint)** tên `OanKhien` trong `D:\DUANCANHAN\Oan-Khien\UEProject`.
- [ ] **Ngày 10:** Cài **Git** + tạo tài khoản lưu trữ backup (hoặc chuẩn bị ổ cứng/Google Drive backup định kỳ mỗi tuần để không bao giờ mất dự án).
- [ ] **Ngày 11:** Học giao diện UE5: Viewport, Outliner, Details, Content Drawer, cách di chuyển camera, kéo thả vật thể và bấm Play test.
- [ ] **Ngày 12:** Học Blueprint cơ bản 1: Biến (Variables), Sự kiện (Events), Hàm (Functions), In chuỗi Debug (`Print String`).
- [ ] **Ngày 13:** Học Blueprint cơ bản 2: `Line Trace` (tia chiếu từ mắt nhân vật để nhìn vào vật thể) và `Blueprint Interface` (giao tiếp giữa nhân vật và đồ vật).
- [ ] **Ngày 14:** Học Blueprint cơ bản 3: `Timeline` (làm cửa xoay mượt, đèn chớp tắt) và `Trigger Box` (đi vào vùng nhất định thì kích hoạt sự kiện).
- [ ] **Ngày 15:** Cài **Blender** (vào `D:\Blender`) và làm quen 3 thao tác cơ bản: di chuyển, xoay, co giãn khối, Export ra file `.fbx` đưa thử vào UE5.

> **Quality Gate Giai đoạn 1:** Đã có file kịch bản hoàn chỉnh, UE5 chạy mượt trên ổ `D:`, tạo được dự án `OanKhien` và xuất nhập thử được 1 khối hộp từ Blender sang UE5.

---

## GIAI ĐOẠN 2: XÂY DỰNG XƯƠNG SỐNG GAMEPLAY (NGÀY 16 – NGÀY 45)

### Tuần 3: Điều khiển nhân vật & Không khí góc nhìn thứ nhất
- [ ] **Ngày 16:** Tùy chỉnh nhân vật (`BP_FirstPersonCharacter`): tốc độ đi bộ chậm tạo cảm giác nặng nề, đi rón rén (Crouch), chạy nhanh (Sprint).
- [ ] **Ngày 17:** Làm hệ thống **Thể lực (Stamina)** khi chạy và hiệu ứng thở dốc, giảm tầm nhìn nhẹ khi mệt.
- [ ] **Ngày 18:** Làm **Camera Headbob** (độ lắc tự nhiên khi bước đi, rón rén, chạy) bằng Camera Shake để tạo cảm giác người thật giống *Tai Ương*.
- [ ] **Ngày 19:** Làm **Đèn pin / Đèn dầu** gắn theo chuyển động tay mượt mà (có độ trễ nhẹ khi quay đầu, không cứng đơ).
- [ ] **Ngày 20:** Thêm cơ chế **Pin / Dầu đèn** và hiệu ứng đèn chập chờn khi gần hết năng lượng hoặc khi có thực thể lại gần.
- [ ] **Ngày 21:** Kiểm tra và tinh chỉnh lại cảm giác di chuyển & camera trong một phòng hộp thử nghiệm.

### Tuần 4: Tương tác môi trường, Cửa & Đọc tài liệu
- [ ] **Ngày 22:** Làm **Hệ thống Tương tác (`BPI_Interact`)**: nhìn vào đồ vật hiện tâm ngắm nhỏ + dòng chữ gợi ý bấm `E`.
- [ ] **Ngày 23:** Làm **Cửa 1 cánh & Cửa 2 cánh** mở xoay mượt theo Timeline, hỗ trợ cửa khóa cần đúng chìa khóa hoặc chốt từ bên trong.
- [ ] **Ngày 24:** Làm **Cửa hé nhìn (Peek Door)** — cho phép hé nhẹ cửa nhìn ra ngoài hành lang trước khi quyết định mở hẳn.
- [ ] **Ngày 25:** Làm hệ thống **Tủ / Góc ẩn nấp (`BP_HidingSpot`)**: bấm `E` chui vào tủ, nhìn qua khe tủ, giữ nút nín thở khi ma đi ngang.
- [ ] **Ngày 26:** Làm hệ thống **Nhặt và Soi Vật thể 3D (Inspect Mode)**: cầm vật phẩm lên trước mặt, dùng chuột xoay 360 độ xem mặt sau/mặt đáy để tìm mật mã ẩn.
- [ ] **Ngày 27:** Làm hệ thống **Đọc Tài liệu / Nhật ký / Thư cũ** có nút lật trang và nút đọc chữ rõ ràng (phòng trường hợp font viết tay khó đọc).
- [ ] **Ngày 28:** Test liên hoàn: đi -> mở tủ -> nhặt chìa khóa -> soi chìa khóa -> mở cửa khóa -> chui vào tủ nấp.

### Tuần 5: Túi đồ, Điều tra & Bảng Manh mối (Điểm khác biệt cốt lõi)
- [ ] **Ngày 29:** Thiết kế cấu trúc dữ liệu vật phẩm (`Struct_Item` & `DataTable`) gồm tên, icon, mô tả, loại vật phẩm (chìa khóa, manh mối, đồ trừ tà).
- [ ] **Ngày 30:** Làm **Túi đồ (Inventory System)** gọn gàng, bấm `Tab` hoặc `I` để mở, chọn sử dụng hoặc kết hợp 2 món đồ.
- [ ] **Ngày 31:** Làm **Máy ảnh cũ / Đèn UV soi dấu vết**: bật chế độ nhìn đặc biệt để phát hiện vết máu, chữ bùa hoặc dấu vết rắn vô hình trên tường.
- [ ] **Ngày 32:** Làm **Máy ghi âm (EVP)** thu lại tiếng thì thầm siêu nhiên tại các điểm oán khí và phát lại trong túi đồ.
- [ ] **Ngày 33:** Làm **Bảng Manh Mối Điều Tra (Evidence Board UI)**: nơi các chứng cứ thu thập được tự ghim lên bảng, người chơi kéo dây nối 2 manh mối để mở khóa suy luận.
- [ ] **Ngày 34:** Làm **Hệ thống Giải đố Đa dạng 1**: Khóa số / Khóa chữ / Xoay đĩa bát quái theo manh mối.
- [ ] **Ngày 35:** Làm **Hệ thống Giải đố Đa dạng 2**: Đặt đúng vật phẩm lên bàn thờ / mâm cúng theo đúng thứ tự hướng dẫn.

### Tuần 6: Quy tắc Tâm linh, Nghi lễ & Lưu Game
- [ ] **Ngày 36:** Làm **Hệ thống Quản lý Quy tắc Tâm linh (`AC_RuleManager`)**: lưu trạng thái các điều cấm kỵ đang hiệu lực ở từng khu vực.
- [ ] **Ngày 37:** Lập trình 3 điều kiện vi phạm luật mẫu: *bước qua vật cấm*, *bật đèn khi có tiếng cảnh báo*, *nhìn thẳng vào tượng/gương quá lâu*.
- [ ] **Ngày 38:** Làm **Chỉ số Ám Ảnh / Tâm Lý (Sanity / Oán Khí)**: tăng lên khi phạm luật hoặc ở trong bóng tối lâu, gây ảo giác nhẹ ở rìa màn hình.
- [ ] **Ngày 39:** Làm **Hệ thống Nghi lễ Trừ tà (Ritual System)**: tương tác đúng trình tự (rải muối -> thắp nhang -> đốt bùa/chiếu gương) khi thực thể xuất hiện để đẩy lùi hoặc phong ấn.
- [ ] **Ngày 40:** Làm **Hệ thống Lưu & Tải Game (`SaveGame`)**: tự lưu tại điểm thắp hương (Checkpoint) và lưu lại vật phẩm, cửa đã mở, manh mối đã tìm.
- [ ] **Ngày 41:** Thiết kế bộ **UI/UX phong cách hồ sơ điều tra & giấy ố cũ** (chữ viết tay/máy đánh chữ, màu giấy biên bản/hồ sơ cũ, hiệu ứng chuyển cảnh mượt).
- [ ] **Ngày 42:** Làm **Hệ thống Nhiệm vụ / Sổ tay (Journal UI)** ghi lại mục tiêu hiện tại để người chơi không bị lạc đường.
- [ ] **Ngày 43:** Làm **Hệ thống Lựa chọn (Choices Tracker)** lưu lại các quyết định quan trọng dẫn đến 3 kết cục.
- [ ] **Ngày 44:** Dọn dẹp, đặt tên chuẩn cho toàn bộ Blueprint và thư mục (`Blueprints/`, `UI/`, `Data/`).
- [ ] **Ngày 45:** Chạy thử một màn test tổng hợp chứa đủ mọi cơ chế đã làm từ Ngày 16–44, sửa sạch lỗi đỏ (Compile/Runtime Errors).

> **Quality Gate Giai đoạn 2:** Toàn bộ cơ chế chơi (di chuyển, đèn, cửa, nấp, soi đồ, bảng manh mối, luật tâm linh, nghi lễ, save/load) chạy trơn tru 100% trên môi trường hộp thô.

---

## GIAI ĐOẠN 3: THIẾT KẾ MÀN CHƠI & NHỊP ĐỘ KINH DỊ (NGÀY 46 – NGÀY 75)

### Tuần 7–8: Blockout (Dựng thô) Khu vực 1 — Căn nhà cấp 4 bị niêm phong
- [ ] **Ngày 46:** Dựng kích thước chuẩn tỷ lệ người thật (tường cao ~2.8–3m, cửa rộng ~1m) cho cổng rào, sân đất đỏ trước nhà và hiên nhà cấp 4 vùng Đông Nam Bộ.
- [ ] **Ngày 47:** Dựng thô phòng khách, gian thờ chính giữa, dây niêm phong hiện trường và lối hành lang dẫn xuống phía sau nhà.
- [ ] **Ngày 48:** Dựng thô gian bếp cũ, phòng ngủ của hai vợ chồng và căn phòng phía sau (nơi khởi phát cơn cuồng loạn trong câu chuyện).
- [ ] **Ngày 49:** Dựng thô khu nhà tắm/sân nước phía sau (chiếc thau nhựa đỏ/đồ vật hiện trường đóng vai trò manh mối tâm lý, không lạm dụng máu me phản cảm) và cửa hậu khóa xích dẫn ra rẫy.
- [ ] **Ngày 50:** Đặt toàn bộ cửa tương tác, tủ nấp, vị trí manh mối (giấy khám tâm thần, biên bản lời khai nhân chứng) và câu đố của Khu vực 1.
- [ ] **Ngày 51:** Cài đặt kịch bản sự kiện Khu vực 1 (tiếng gõ cửa sau lưng, đèn tuýp chập chờn, tiếng la thất thanh vọng lại từ ký ức căn phòng phía sau).
- [ ] **Ngày 52:** Cài đặt **Quy tắc Tâm linh Khu vực 1** (ví dụ: quy tắc không bật đèn khi nghe tiếng trườn trên trần tôn, quy tắc không chạm vào vật phẩm cấm trên nền sân sau).
- [ ] **Ngày 53:** Playtest trọn vẹn Khu vực 1 từ đầu đến khi mở được cửa hậu (thời lượng ~25–30 phút), chỉnh lại khoảng cách đi lại cho không bị chán.

### Tuần 9: Blockout Khu vực 2 — Đường đất đỏ, Xóm vắng & Rẫy cao su ban đêm
- [ ] **Ngày 54:** Tạo địa hình (Landscape) vùng đất đỏ Đông Nam Bộ: sân vườn tạp, đường đất đỏ lầy lội sau mưa và triền rẫy cao su/mía tối mịt.
- [ ] **Ngày 55:** Dựng thô 2 căn nhà hàng xóm xung quanh (nhà cha mẹ ruột của gia chủ từng chạy sang can ngăn và một căn chòi rẫy của thầy cúng địa phương).
- [ ] **Ngày 56:** Thiết kế bố cục mê cung nhẹ trong rẫy cao su / bụi rậm ban đêm (đặt điểm mốc ánh sáng đèn dầu/biển báo nhỏ để người chơi định hướng).
- [ ] **Ngày 57:** Đặt các manh mối lịch sử (băng ghi âm lời kể hàng xóm trưa hôm đó, hồ sơ y tế, dấu vết rắn bò trên đất đỏ) và điểm dùng đèn UV.
- [ ] **Ngày 58:** Cài đặt **Quy tắc Tâm linh Khu vực 2** (quy tắc xác rắn lột chắn lối đi và quy tắc tiếng gọi tên giữa rẫy đêm).
- [ ] **Ngày 59:** Thiết kế màn chạm trán & lén lút đầu tiên băng qua rẫy tối để lấy chìa khóa cổng miếu.
- [ ] **Ngày 60:** Playtest nối tiếp từ Khu vực 1 sang Khu vực 2, kiểm tra nhịp độ căng – giãn (có đoạn nghỉ ngơi suy luận xen kẽ đoạn thót tim).

### Tuần 10–11: Blockout Khu vực 3 — Miếu Thần Rắn, Hầm bí mật & Các kết thúc
- [ ] **Ngày 61:** Dựng thô sân miếu cổ, cổng tam quan rêu phong và chính điện thờ Thần Rắn.
- [ ] **Ngày 62:** Dựng thô **Không gian Hầm ngầm / Ảo giác tâm trí** (biến dạng kiến trúc, lặp lại hành lang giống *Lucid Dream* nhưng theo hướng giải mã ký ức).
- [ ] **Ngày 63:** Thiết kế **Bàn Nghi lễ Trừ tà cuối game** tại chính điện miếu (nơi tổng hợp toàn bộ chứng cứ & vật phẩm đã tìm).
- [ ] **Ngày 64:** Cài đặt sự kiện nối manh mối cuối cùng trên Evidence Board để mở khóa sự thật về nguồn gốc oán khiên.
- [ ] **Ngày 65:** Lập trình luồng kích hoạt **3 Kết thúc phân nhánh** dựa trên lựa chọn nghi lễ và số chứng cứ tìm được.
- [ ] **Ngày 66:** Làm hệ thống **Chuyển cảnh mượt** giữa hiện thực và ảo giác (Seamless Teleport / Level Streaming không bị giật lag).
- [ ] **Ngày 67:** Kiểm tra toàn bộ đường đi (Navigation Mesh `NavMesh`) để đảm bảo AI thực thể có thể đi mọi nơi hợp lý.
- [ ] **Ngày 68:** Đặt hệ thống Checkpoint Save tự động hợp lý trước các đoạn nguy hiểm để người chơi không bị ức chế.
- [ ] **Ngày 69:** Chơi thử một mạch toàn bộ game bản Blockout (từ phút 0 đến màn Credits), ghi chép mọi điểm bị bí đường hoặc thiếu gợi ý.
- [ ] **Ngày 70:** Tinh chỉnh gợi ý thị giác (ánh sáng dẫn đường, vật thể nổi bật nhẹ) để người chơi tự hiểu phải đi đâu mà không cần chỉ dẫn lộ liễu.
- [ ] **Ngày 71:** Tinh chỉnh lại độ khó câu đố dựa trên thời gian giải thực tế.
- [ ] **Ngày 72:** Hoàn thiện kịch bản lời thoại / chữ phụ đề cho tất cả cảnh cắt (Cutscenes) và tương tác.
- [ ] **Ngày 73:** Tạo hệ thống **Level Sequence (Cutscene góc nhìn thứ nhất)** cho các đoạn cao trào quan trọng.
- [ ] **Ngày 74:** Sửa sạch lỗi logic nhiệm vụ (ví dụ: nhặt nhầm thứ tự đồ vẫn chạy đúng, mở cửa rồi load lại không bị khóa).
- [ ] **Ngày 75:** Chốt bản **Greybox Hoàn Chỉnh** (chơi trọn vẹn từ đầu tới cuối không lỗi).

> **Quality Gate Giai đoạn 3:** Toàn bộ game đã chơi được từ đầu đến cuối với 3 kết thúc, nhịp độ cuốn hút, không có điểm chết hay lỗi kẹt nhiệm vụ.

---

## GIAI ĐOẠN 4: ĐỒ HỌA CHẤT LƯỢNG CAO & BẢN SẮC VIỆT NAM (NGÀY 76 – NGÀY 115)

### Tuần 11–12: Đạo cụ thuần Việt bằng Blender & Kho tài nguyên Fab
- [ ] **Ngày 76:** Lập tài khoản **Fab** (tích hợp Megascans miễn phí của Epic), tải bộ vật liệu nền: tường vôi bong tróc, gỗ cũ, gạch bông, đất ẩm, rêu.
- [ ] **Ngày 77:** Tạo bộ công cụ làm **Decal** (vết nứt tường, vết nước thấm, rêu mốc góc tường, chữ viết nguệch ngoạc, vết trườn) để làm cũ mọi bề mặt.
- [ ] **Ngày 78:** Trong Blender: Dựng bộ **Cửa sắt hộp/cửa xếp, cửa gỗ và song cửa sổ nhà cấp 4 Việt Nam** chuẩn tỷ lệ, UV unwrap gọn gàng.
- [ ] **Ngày 79:** Trong Blender: Dựng **Bàn thờ gia tiên, bát hương, chân đèn, khung ảnh cũ, dây niêm phong hiện trường** (đem sang UE5 gắn vật liệu chân thực).
- [ ] **Ngày 80:** Trong Blender: Dựng **Đồ sinh hoạt vùng quê Đông Nam Bộ** (tủ gỗ/nhôm kính, phích nước, quạt bàn cũ, thau nhựa đỏ, võng dù, lịch treo tường).
- [ ] **Ngày 81:** Trong Blender: Dựng **Đạo cụ nghi lễ & Thần Rắn** (tượng rắn đá cổ rêu phong, lọ bùa, mâm cúng, đèn dầu, gương bát quái).
- [ ] **Ngày 82:** Tạo bộ **Texture 2D chữ Việt** (biên bản hiện trường, giấy xét nghiệm/hồ sơ tâm thần, tờ báo địa phương, bùa chú, bìa sổ tay) bằng công cụ chỉnh ảnh/AI và đưa vào UE5.

### Tuần 13–14: Trang trí Môi trường (Set Dressing) đạt độ chân thực cao
- [ ] **Ngày 83:** Thay thế toàn bộ kiến trúc Khu vực 1 bằng tường sơn cũ bong tróc/gạch men/mái tôn & trần la-phông thật; thêm dây điện nổi, ổ cắm, công tắc đúng nhà cấp 4 Việt Nam.
- [ ] **Ngày 84:** Set dressing chi tiết Khu vực 1: rải bụi, mạng nhện, đồ đạc xáo trộn sau cơn cuồng loạn có chủ đích kể chuyện (Environmental Storytelling).
- [ ] **Ngày 85:** Hoàn thiện Khu vực 1 với Decal ẩm mốc/vết trầy xước và kiểm tra góc nhìn ở khoảng cách sát tường xem texture có bị mờ không.
- [ ] **Ngày 86:** Thay thế địa hình & thảm thực vật Khu vực 2 bằng đất đỏ bazan, hàng cây cao su thẳng tắp, cỏ dại từ Fab (dùng Foliage Tool tối ưu cho 6GB VRAM).
- [ ] **Ngày 87:** Trang trí 2 căn nhà hàng xóm & chòi rẫy Khu vực 2 (xe máy cũ/xe đạp gỉ, lu nước mưa, sạp gỗ, đèn pin hỏng).
- [ ] **Ngày 88:** Tạo các vũng nước mưa trên đường đất đỏ có phản chiếu ánh trăng và gợn sóng nhẹ bằng Water/Puddle Shader tối ưu.
- [ ] **Ngày 89:** Thay thế kiến trúc Khu vực 3 (Miếu Thần Rắn): mái cong rêu phong, cột đá khắc hoa văn rắn, rễ cây si quấn quanh miếu.
- [ ] **Ngày 90:** Trang trí Không gian Hầm ngầm / Ảo giác Khu vực 3 (ánh sáng đỏ/xanh ma mị, xác rắn lột vương vãi, kết cấu siêu thực).

### Tuần 15–16: Ánh sáng Lumen, Thời tiết, Nhân vật & Hiệu ứng
- [ ] **Ngày 91:** Thiết lập hệ thống ánh sáng đêm ngoài trời (Sky Atmosphere, ánh trăng xanh lạnh, Exponential Height Fog có độ dày vừa phải).
- [ ] **Ngày 92:** Chỉnh ánh sáng nội thất **Lumen** Khu vực 1 (độ tương phản sáng-tối cao, ánh sáng ấm yếu từ đèn dầu/nhang đối lập bóng tối sâu).
- [ ] **Ngày 93:** Tinh chỉnh ánh sáng Khu vực 2 & Khu vực 3; khắc phục hiện tượng nhấp nháy bóng (Lumen Noise) thường gặp trên card 6GB VRAM.
- [ ] **Ngày 94:** Tạo **Post Process Volume** chuẩn điện ảnh: cân chỉnh màu (Color Grading ám xanh rêu & vàng cũ), Film Grain nhẹ, Vignette tối 4 góc, Lens Distortion tinh tế.
- [ ] **Ngày 95:** Làm hiệu ứng **Mưa rơi & Giọt nước chảy trên kính** + hạt bụi bay trong tia đèn pin bằng **Niagara VFX**.
- [ ] **Ngày 96:** Làm hiệu ứng **Khói nhang bay lên tự nhiên** và tàn tro lơ lửng trong không gian miếu.
- [ ] **Ngày 97:** Chuẩn bị mô hình 3D **Thực thể Thần Rắn / Oan hồn** (dùng base mesh từ Fab/Blender kết hợp biến đổi vảy rắn, mắt phát sáng mờ, chất liệu ướt nhớp).
- [ ] **Ngày 98:** Chuẩn bị mô hình tay nhân vật chính (First-person Arms) cầm đèn pin, cầm bùa, cầm máy ảnh (hoặc dùng animation tay từ UE5 Mannequin/MetaHuman tùy chỉnh áo sơ mi cũ).
- [ ] **Ngày 99:** Tải và chỉnh sửa bộ **Animation** (Mixamo / Fab): đi khập khiễng, bò trườn, quay đầu giật cục, vồ lấy người chơi.
- [ ] **Ngày 100:** Gắn **Physics & Ragdoll nhẹ / Cloth** cho rèm cửa cũ, màn tuyn, dây bùa đung đưa khi có gió lùa.
- [ ] **Ngày 101:** Kiểm tra toàn bộ Collision (va chạm tường/bàn ghế) để người chơi không xuyên tường hoặc kẹt góc nhọn.
- [ ] **Ngày 102:** Tối ưu bộ nhớ VRAM (nén texture đúng chuẩn 1K–2K cho vật nhỏ, 2K–4K cho bề mặt lớn, bật Nanite cho khối đá/tượng nặng).
- [ ] **Ngày 103:** Kiểm tra FPS ở tất cả các phòng nặng nhất trên RTX 4050 (bật DLSS/TSR chế độ Quality), đảm bảo **≥ 60 FPS**.
- [ ] **Ngày 104:** Tinh chỉnh lại độ sáng/tối tổng thể trên màn hình laptop (tránh tối đen thui không nhìn thấy đường như nhiều game indie hay mắc phải).
- [ ] **Ngày 105:** Bổ sung chi tiết nhỏ tăng độ thật: bóng nhân vật đổ lên tường khi rọi đèn, hơi thở mờ, đồng hồ treo tường tích tắc thật.
- [ ] **Ngày 106–115:** Dành 10 ngày rà soát toàn bộ mỹ thuật 3 khu vực, sửa các góc trống trải, đánh bóng ánh sáng từng hành lang để mọi bức ảnh chụp màn hình (Screenshot) đều đẹp ngang hoặc hơn *Tai Ương*.

> **Quality Gate Giai đoạn 4:** Toàn bộ 3 khu vực hoàn chỉnh về mặt hình ảnh 3D, ánh sáng Lumen chân thực, đậm chất vùng quê đất đỏ Đông Nam Bộ và nhà cấp 4 Việt Nam, chạy ổn định ≥ 60 FPS trên RTX 4050.

---

## GIAI ĐOẠN 5: AI THỰC THỂ, RƯỢT ĐUỔI & ĐẤU TRÍ NGHI LỄ (NGÀY 116 – NGÀY 140)

- [ ] **Ngày 116:** Tạo **AI Controller & Behavior Tree** cho thực thể tuần tra (biết tự đi theo lộ trình quanh nhà/vườn).
- [ ] **Ngày 117:** Gắn **AI Perception (Thị giác)** cho thực thể: phát hiện người chơi dựa trên khoảng cách và ánh sáng đèn pin (tắt đèn thì khó bị thấy hơn).
- [ ] **Ngày 118:** Gắn **AI Perception (Thính giác)**: nghe tiếng chạy mạnh, tiếng mở cửa gấp hoặc làm rơi đồ vật để đi tới kiểm tra.
- [ ] **Ngày 119:** Lập trình trạng thái **Nghi ngờ & Tìm kiếm**: thực thể đi chậm tới chỗ có tiếng động, soi tìm xung quanh rồi mới bỏ đi nếu người chơi nín thở trốn kỹ.
- [ ] **Ngày 120:** Lập trình trạng thái **Truy đuổi (Chase)**: tăng tốc, đổi animation bò/lao tới, kích hoạt hiệu ứng rung màn hình và nhịp tim đập mạnh.
- [ ] **Ngày 121:** Tạo các **Sự kiện Hù dọa có chiều sâu (Không lạm dụng Jumpscare rẻ tiền)**: bóng đứng cuối hành lang rồi biến mất khi chớp đèn, tiếng thì thầm sau lưng, bàn thờ tự động dịch chuyển.
- [ ] **Ngày 122:** Kết nối **Hệ thống Quy tắc Tâm linh với AI**: nếu người chơi phạm luật (ví dụ bước qua xác rắn hoặc nhìn tượng), thực thể lập tức dịch chuyển gần lại hoặc khóa cửa phòng.
- [ ] **Ngày 123:** Làm cơ chế **Phản công / Đẩy lùi tạm thời**: rọi đèn/gương bát quái hoặc ném muối hột làm thực thể chững lại 3–5 giây để chạy thoát.
- [ ] **Ngày 124:** Làm hoạt ảnh **Bị bắt (Death / Jumpscare Animation)** kết hợp âm thanh bùng nổ và chuyển sang màn hình thông báo nguyên nhân chết (kèm gợi ý luật bị phạm nếu chết do phạm luật).
- [ ] **Ngày 125:** Thiết kế kịch bản **Màn Rượt Đuổi Cao Trào** cuối Chương 2 (chạy xuyên rẫy cao su tối mịt và đường đất đỏ trơn trượt giữa trời mưa bão về miếu).
- [ ] **Ngày 126:** Lập trình **Trận Đấu Trí Nghi Lễ Cuối Game** tại Miếu Thần Rắn (vừa né đòn/cảnh giác thực thể, vừa hoàn thành 4 bước nghi lễ đúng thứ tự).
- [ ] **Ngày 127–130:** Làm hoạt ảnh & Cutscene hoàn chỉnh cho **3 Kết thúc phân nhánh** (tùy vào việc bạn giải oan được bằng Evidence Board hay chỉ cưỡng ép trấn yểm).
- [ ] **Ngày 131–135:** Cân bằng độ khó AI (Test liên tục xem AI có quá khôn gây ức chế hay quá ngu dễ qua không; đảm bảo luôn có đường sống nếu quan sát kỹ).
- [ ] **Ngày 136–140:** Sửa toàn bộ lỗi AI (kẹt cửa, nhìn xuyên tường, không reset vị trí sau khi người chơi Load Game).

> **Quality Gate Giai đoạn 5:** AI thông minh, biết nghe/nhìn theo ánh sáng và tiếng động, màn rượt đuổi nghẹt thở và trận nghi lễ cuối game hoạt động hoàn hảo.

---

## GIAI ĐOẠN 6: ÂM THANH ĐIỆN ẢNH, LỒNG TIẾNG & NHẠC NỀN (NGÀY 141 – NGÀY 160)

- [ ] **Ngày 141:** Thu thập kho âm thanh bản quyền miễn phí/CC0 (Freesound, Soniss, Pixabay) và phân loại: *Ambience*, *Foley*, *UI*, *Horror*, *Music*.
- [ ] **Ngày 142:** Thiết lập **Sound Attenuation & Spatialization** (âm thanh 3D nghe rõ hướng trái/phải/trên/dưới bằng tai nghe).
- [ ] **Ngày 143:** Thiết lập **Audio Volumes & Reverb** riêng cho từng phòng (phòng gỗ ấm kín, hành lang đá vang lạnh, ngoài vườn gió rít).
- [ ] **Ngày 144:** Thiết lập **Âm thanh bị bóp nghẹt (Sound Occlusion)**: tiếng bên ngoài cửa đóng kín nghe trầm đục, mở hé cửa lập tức rõ tiếng mưa/tiếng trườn.
- [ ] **Ngày 145:** Làm hệ thống **Tiếng bước chân theo vật liệu (Physical Material Footsteps)**: bước trên gạch bông, ván gỗ mục, đất bùn, vũng nước kêu khác nhau hoàn toàn.
- [ ] **Ngày 146:** Gắn âm thanh tương tác cho **mọi đồ vật**: kẽo kẹt từng cánh cửa, tiếng sột soạt khi lật giấy, tiếng cạch bật đèn pin, tiếng quẹt diêm thắp nhang.
- [ ] **Ngày 147:** Làm lớp **Âm thanh Môi trường (Ambience Layers)**: tiếng dế đêm, tiếng mưa rơi trên mái tôn, tiếng gió rít qua khe cửa, tiếng đồng hồ tích tắc.
- [ ] **Ngày 148:** Thiết kế **Âm thanh Đặc trưng Thần Rắn**: tiếng vảy trườn sột soạt trên mái ngói/trần nhà, tiếng khè trầm rợn gáy vọng từ xung quanh.
- [ ] **Ngày 149:** Làm **Hệ thống Nhạc nền Thích ứng (Dynamic Music / MetaSounds)**: nhạc yên ắng khi điều tra -> dồn dập khi gần nguy hiểm -> bùng nổ khi bị rượt đuổi.
- [ ] **Ngày 150:** Chèn các bản nhạc/âm hưởng dân gian Việt Nam (tiếng đàn bầu, sáo trúc, mõ, chuông đồng) xử lý méo nhẹ đầy ma mị.
- [ ] **Ngày 151–154:** Thu âm **Lồng tiếng Việt** (tự thu hoặc nhờ bạn bè/thuê voice actor cho nhân vật chính, băng ghi âm cũ, tiếng thì thầm); xử lý lọc tạp âm & hiệu ứng băng cassette cũ trong Audacity.
- [ ] **Ngày 155:** Ghép toàn bộ file lồng tiếng đồng bộ khớp với hệ thống Phụ đề song ngữ (**Tiếng Việt + Tiếng Anh**).
- [ ] **Ngày 156–160:** Ngồi đeo tai nghe nhắm mắt chơi thử để cân chỉnh âm lượng (Audio Mixing): không để tiếng hù quá chói tai gây khó chịu, giữ tiếng thở và môi trường rõ nét như phim điện ảnh.

> **Quality Gate Giai đoạn 6:** Chỉ cần đeo tai nghe nhắm mắt lại cũng cảm nhận rõ không gian, hướng di chuyển của thực thể và bầu không khí rợn ngợp chuẩn điện ảnh.

---

## GIAI ĐOẠN 7: HOÀN THIỆN, TỐI ƯU, PLAYTEST & XUẤT BẢN (NGÀY 161 – NGÀY 180)

- [ ] **Ngày 161:** Thiết kế **Menu Chính (Main Menu) dạng cảnh 3D trực tiếp** (góc máy quay chậm trước hiên nhà/miếu rắn trong đêm mưa, khói nhang bay).
- [ ] **Ngày 162:** Làm **Menu Cài Đặt (Settings)** đầy đủ: Đồ họa (Low/Medium/High/Epic, bật tắt DLSS, giới hạn FPS), Âm lượng (Master/SFX/Music/Voice), Độ nhạy chuột, Chỉnh độ sáng (Gamma).
- [ ] **Ngày 163:** Làm **Chuyển đổi Ngôn ngữ (Tiếng Việt / Tiếng Anh)** cho toàn bộ UI, phụ đề và tài liệu đọc để sẵn sàng cho cả game thủ quốc tế.
- [ ] **Ngày 164:** Làm tính năng **Hỗ trợ người chơi (Accessibility)**: chỉnh cỡ chữ phụ đề, tắt/giảm rung màn hình nếu chóng mặt.
- [ ] **Ngày 165:** Làm màn hình **Load Game / Chọn Chương / Bộ sưu tập Kết thúc đã mở (Gallery)** để tăng giá trị chơi lại.
- [ ] **Ngày 166:** Làm phần **Credits** (giới thiệu tên bạn, nguồn asset/âm thanh sử dụng đúng bản quyền).
- [ ] **Ngày 167–170:** **Playtest Vòng 1 (Nội bộ):** Tự chơi đi chơi lại theo nhiều cách phá game (cố tình kẹt góc, spam nút, bấm Esc lúc đang cutscene, thoát ra vào lại) và sửa hết lỗi phát sinh.
- [ ] **Ngày 171:** Tối ưu đóng gói dự án: xóa toàn bộ asset rác không dùng đến (Fix Up Redirectors, Migrate sang project sạch nếu cần) để giảm dung lượng file game.
- [ ] **Ngày 172:** Build thử bản **Shipping Package (Windows 64-bit `.exe`)** đầu tiên sang ổ `D:\Builds\OanKhien`.
- [ ] **Ngày 173–175:** **Playtest Vòng 2 (Người ngoài chơi thử):** Gửi file `.exe` cho 2–3 người bạn (chơi trực tiếp không được gợi ý trước), quan sát chỗ nào họ bị kẹt, chỗ nào họ sợ hoặc chưa hiểu luật.
- [ ] **Ngày 176:** Sửa toàn bộ góp ý quan trọng từ Playtest Vòng 2 (chỉnh lại độ khó, độ sáng, gợi ý nhiệm vụ, cân bằng âm thanh).
- [ ] **Ngày 177:** Build lại bản **Final Release Candidate `.exe`** và chơi nghiệm thu toàn bộ lần cuối từ đầu đến cuối trên file `.exe` độc lập (không chạy qua Editor).
- [ ] **Ngày 178:** Quay phim trong game bằng OBS và dựng **1 Trailer 60 giây** + chụp **6–8 tấm ảnh Screenshot đẹp nhất**.
- [ ] **Ngày 179:** Viết trang giới thiệu game (Mô tả, cấu hình yêu cầu, hướng dẫn điều khiển) sẵn sàng đăng lên **itch.io** hoặc tạo trang **Steam**.
- [ ] **Ngày 180:** **PHÁT HÀNH BẢN HOÀN CHỈNH v1.0** — Chia sẻ bản chơi thử/chính thức cho cộng đồng trải nghiệm và ăn mừng thành quả 180 ngày!

---

## CÁCH SỬ DỤNG CHECKLIST NÀY CÙNG TRỢ LÝ AI
- Mỗi ngày trước khi bắt đầu, chỉ cần nhắn: **"Hôm nay tui làm Ngày X"** (ví dụ: *"Hôm nay tui làm Ngày 1"* hoặc *"Ngày 22"*).
- Mình sẽ hướng dẫn chi tiết từng nút bấm trong Unreal Engine 5 / Blender, viết sẵn cấu trúc Blueprint/Script và kiểm tra kết quả cùng bạn trước khi bạn đánh dấu `[x]` vào file này.
