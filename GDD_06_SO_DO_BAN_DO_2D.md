# OÁN KHIÊN — TÀI LIỆU THIẾT KẾ NGÀY 6: SƠ ĐỒ BẢN ĐỒ 2D (LEVEL DESIGN BLUEPRINT)

> **Trạng thái:** Hoàn thành Ngày 6
> **Mục đích:** Làm bản vẽ mặt bằng chuẩn tỷ lệ mét (`1m = 100 Unreal Units`) để khi bước sang **Giai đoạn 3 (Ngày 46–65)** dựng Blockout trong UE5 không phải đoán mò kích thước, đường đi hay vị trí đặt manh mối.
> **Quy chuẩn kích thước chung:** Chiều cao trần nhà `2.8m – 3.0m` | Cửa đi rộng `1.0m` cao `2.1m` | Hành lang tối thiểu rộng `1.4m` (đủ tránh thực thể khi cần).

---

## KÝ HIỆU TRÊN SƠ ĐỒ

- `[C01..C15]` : Vị trí 15 Manh mối
- `[TỦ]` : Tủ gỗ / Góc ẩn nấp (`BP_HidingSpot`)
- `[NHANG]` : Lư hương / Bàn thờ lưu game (`Checkpoint`)
- `[L1..L8]` : Điểm kích hoạt 8 Quy tắc Tâm linh
- `[K]` : Chìa khóa / Mảnh ấn mở khóa
- `[ĐỒ]` : Vật phẩm tâm linh (Muối, Nhang, Tro, Bùa, Gương, Kỷ vật)

---

## KHU VỰC 1: CĂN NHÀ CẤP 4 BỊ NIÊM PHONG *(Chương 1 — Diện tích ~12m × 24m)*

![Sơ đồ bản đồ 2D Khu vực 1 - Căn nhà cấp 4 bị niêm phong](maps/map_01_nha_cap_4.png)

```text
         [Cổng Rào Rỉ Sét]  <-- Bắt đầu Game (Prologue)
                 |  [C01: Tờ niêm phong]
     +-----------+-----------+
     |    SÂN ĐẤT ĐỎ (6x12m) |  (Mưa rơi, vũng nước, bụi rậm 2 bên)
     +-----------+-----------+
     |    HIÊN NHÀ (2.5x12m) |  (Võng dù cũ, đôi dép bỏ lại)
     +-----+-----------+-----+
     |  PHÒNG KHÁCH &  |     |
     |  GIAN THỜ CHÍNH |     |---> Lối rẽ phải:
     |  [NHANG] [C02]  |     |     [PHÒNG NGỦ] (4x4.5m)
     |                 |     |     - [C03] Toa thuốc
     +-----+-----+-----+     |     - [ĐỒ] Kỷ vật Hải Yến (tủ áo)
           |     |           |     - [TỦ 1] Tủ gỗ nấp
           |     +-----------+     - [L2] Ghi chú sau cửa
           |                 |
     +-----+-----+     +-----+-----+
     | BẾP CỦI   |     | HÀNH LANG |  (Rộng 1.5m, dài 6m)
     | [L1] Giấy |<--->| [L1] Trần |
     | dặn cửa   |     | tôn kêu   |
     | (Lối vòng |     | [TỦ 2]    |
     |  né ma)   |     +-----+-----+
     +-----+-----+           | [L2] Vạch phấn trắng
           |           ======+======  [L3] Cửa gỗ gõ 3 nhịp
           |           | PHÒNG SAU |  (4.5x5m - Nơi phát cơn điên)
           |           | [C05] EVP |
           +---------->| [K] Chìa  |  (Có cửa thông qua Bếp để tạo vòng chạy)
                       | cửa hậu   |
                       +-----+-----+
                             |
                       +-----+-----+
                       | SÂN NƯỚC  |  (3.5x5m)
                       | & NHÀ TẮM |  - [C04] THAU NHỰA ĐỎ (Soi UV -> Flashback 1)
                       | [L6] Gương|  - [ĐỒ] Muối hột / Tro bếp
                       +-----+-----+
                             |
                     [CỬA HẬU KHÓA XÍCH] --> Ra Khu vực 2 (Đường đất đỏ)
```

### Luồng chơi & Thiết kế Vòng lặp thoát (Loop) Khu vực 1
- **Vòng chạy an toàn:** Phòng khách ↔ Bếp củi ↔ Phòng sau ↔ Hành lang. Nếu thực thể chặn ở Hành lang, người chơi luôn có thể chạy vòng qua **Bếp củi** hoặc chui vào `[TỦ 1]`, `[TỦ 2]`.
- **Thứ tự mở khóa:** Thu `C01`–`C03` → Thắp `[NHANG]` tại Phòng khách để phá `[L2]` → Vào Phòng sau & Sân nước soi UV `[C04]` (kích hoạt **Flashback 1**) + thu `[C05]` → Chui `[TỦ 2]` né thực thể đầu tiên → Mở cửa hậu ra Khu vực 2.

---

## KHU VỰC 2: ĐƯỜNG ĐẤT ĐỎ, XÓM VẮNG & RẪY CAO SU *(Chương 2 — Diện tích ~80m × 110m)*

![Sơ đồ bản đồ 2D Khu vực 2 - Đường đất đỏ và rẫy cao su](maps/map_02_duong_dat_do_ray_cao_su.png)

```text
    [TỪ CỬA HẬU KHU 1]
            |
     =======+=======  ĐƯỜNG ĐẤT ĐỎ LẦY LỘI (Vũng nước [L6])
            |
            +-----------------------> [NHÀ CHA MẸ QUỐC THÀNH] (8x10m)
            |                         - Sân hiên + Phòng khách: [C06] Băng lời khai, [NHANG 2]
            |                         - Phòng ngủ: [C07] Nhật ký dưới gầm giường, [TỦ 3]
            |                         - Hành lang sau: [C08] Dấu giày đất đỏ UV + [K] Mảnh Ấn 1
            |
        [L4] Xác rắn lột chắn ngang đường (Rắc muối hoặc đi vòng mép cỏ)
            |
     +------+------------------------------------+
     |         RẪY CAO SU TỐI MỊT (50x70m)       |
     |                                           |
     |   (Hàng cây thẳng tắp, có 3 đèn dầu mốc)  |
     |   - [L5] Tiếng gọi tên sau lưng           |
     |   - [K] Mảnh Ấn 2 (tại gốc cây đánh dấu)  |
     |   - Lối mòn vòng chữ U để cắt đuôi AI     |
     +--------------------+----------------------+
                          |
                          v
             [CHÒI RẪY LÃO TƯ BÙA] (5x6m)
             - [C09] Sổ ghi nợ "M.K." | [C10] Lọ thảo dược (-> Flashback 2)
             - [ĐỒ] GƯƠNG BÁT QUÁI, Bùa cổ, Muối | [K] Mảnh Ấn 3 | [TỦ 4]
                          |
    [MÀN RƯỢT ĐUỔI NGƯỢC XUYÊN RẪY VỀ CỔNG ĐÁ]
                          |
                          v
             [CỔNG ĐÁ MIẾU THẦN RẮN] (Cần đủ 3 Mảnh Ấn) --> Vào Khu vực 3
```

### Điểm nhấn Level Design Khu vực 2
- **Định hướng trong đêm tối:** Khu rẫy cao su rộng nhưng không làm người chơi bị lạc nhờ **3 cột mốc ánh sáng yếu** (ánh đèn dầu bỏ quên ở ngã ba, ánh trăng hắt lên vũng nước đường đất đỏ, ngọn đèn leo lét trong chòi Lão Tư Bùa).
- **Lối chạy rượt đuổi:** Từ Chòi Lão Tư Bùa về Cổng đá Miếu có **2 đường song song** (đường đất đỏ chính rộng rãi nhưng có `[L4]` xác rắn lột, hoặc đường luống cao su hẹp hơn nhưng nhiều vật cản né góc nhìn).

---

## KHU VỰC 3: MIẾU THẦN RẮN & HẦM KÝ ỨC *(Chương 3 — Diện tích ~30m × 35m + Tầng Hầm)*

![Sơ đồ bản đồ 2D Khu vực 3 - Miếu Thần Rắn và Hầm Ký Ức](maps/map_03_mieu_than_ran_ham_ky_uc.png)

```text
                    [TỪ CỔNG ĐÁ KHU 2]
                            |
                 +----------+----------+
                 |  SÂN MIẾU RÊU PHONG |  (14x12m)
                 |  [C11] Văn bia cổ   |
                 |  [NHANG 3] Lư hương |
                 +----------+----------+
                            |
                   [CỬA CHÍNH ĐIỆN]  (Có thể tự đóng sập nếu phạm [L7])
                            |
        +-------------------+-------------------+
        |      CHÍNH ĐIỆN MIẾU THẦN RẮN         |  (12x14m)
        |                                       |
        |   [Cột đá 1]           [Cột đá 2]     |  <-- 4 cột đá để chạy vòng
        |                                       |      né thực thể ở Trận Cuối
        |         (ÁN THỜ NGHI LỄ) [L8]         |
        |        [2 Cây Nến Đá] [Lư Hương]      |
        |         [TƯỢNG THẦN RẮN] [L7]         |
        |                                       |
        |   [Cột đá 3]           [Cột đá 4]     |
        +-------------------+-------------------+
                            | (Mở bệ ẩn sau Tượng Rắn sau khi xem Văn bia)
                            v
     =======================================================
       HẦM NGẦM / KHÔNG GIAN ẢO GIÁC KÝ ỨC (Level Streaming)
     =======================================================
       [Hành lang cấp 4 biến dạng] -> [Bàn học ảo giác: C12 Góc ảnh rách]
                                   -> [Rương sắt khóa: C13 Giấy nhận con nuôi]
                                   -> [Góc bếp tái hiện: C14 Lọ thuốc rỗng UV]
                                   -> [Trung tâm Hầm: C15 Băng EVP gốc]
                                   -> Giải D06 trên Bảng Manh Mối -> FLASHBACK 3!
     =======================================================
                            |
           (Quay ngược lên Chính điện -> Thực hiện 4 bước Nghi lễ cuối)
```

---

## LUỒNG KẾT NỐI TỔNG THỂ GIỮA 3 KHU VỰC (FLOWCHART)

```mermaid
flowchart LR
    P["Mở đầu (Sân nhà)"] --> K1["Khu 1: Nhà cấp 4 (C01-C05, Flashback 1)"]
    K1 -->|Mở cửa hậu| K2["Khu 2: Đường đất đỏ & Chòi rẫy (C06-C10, Flashback 2)"]
    K2 -->|Rượt đuổi + 3 Mảnh ấn| K3A["Khu 3: Sân & Chính điện Miếu (C11)"]
    K3A -->|Mở bệ ẩn| K3B["Hầm Ký Ức (C12-C15, Giải D06 -> Flashback 3)"]
    K3B -->|Lên lại Chính điện| Final["Trận Đấu Trí Nghi Lễ Cuối (4 Bước)"]
    Final -->|D06 + Kỷ vật + Thú nhận| E1["Kết 1: Siêu Độ"]
    Final -->|Chối bỏ / Phong ấn| E2["Kết 2: Trấn Yểm"]
    Final -->|Thất bại / Oán Khí 100%| E3["Kết 3: Bị Nuốt Chửng"]
```
