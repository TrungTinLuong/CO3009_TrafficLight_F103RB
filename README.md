# CO3009 - Hệ thống đèn giao thông 2 tuyến đường trên XNUCLEO-F103RB (LOTUS-F103)

- **Môn học:** Vi Xử Lý – Vi Điều Khiển (CO3009)
- **Sinh viên thực hiện:** Lương Trung Tín – MSSV: 1852203
- **Video demo:** https://drive.google.com/file/d/1_xv03HY_RDWr3i_sfBs98HwSBF7u4WIQ/view?usp=sharing

## 1. Mô tả dự án
Hệ thống điều khiển đèn giao thông ngã tư 2 tuyến đường chạy trên vi điều khiển STM32F103RB (board LOTUS-F103 / XNUCLEO-F103RB) kết hợp Shield Grove, hoạt động hoàn toàn trên **Cooperative Scheduler O(1)** (tick 10 ms từ `TIM2`, hỗ trợ `one-shot task`):
- **Chế độ Tự động (`AUTOMATIC`):** Hai tuyến Đỏ – Xanh – Vàng chạy luân phiên an toàn kèm đếm ngược giây trên LCD 16x2.
- **Chế độ Bằng tay (`MANUAL`):** Chuyển pha đèn thủ công, nháy Vàng cảnh báo 2 Hz, hoặc dừng Đỏ khẩn cấp 2 tuyến.
- **Chế độ Chỉnh thời gian (`TUNING`):** Điều chỉnh thời gian Đỏ – Vàng – Xanh (1–99s), kiểm tra ràng buộc hợp lệ `T_Đỏ = T_Xanh + T_Vàng`, báo lỗi nếu nhập sai và hỗ trợ hủy nháp an toàn.
- **Giám sát môi trường:** Đọc cảm biến **DHT20** (I2C `0x38`) không chặn mỗi 2 giây và hiển thị nhiệt độ, độ ẩm lên **LCD 1602** (I2C `0x21`).

## 2. Cấu trúc thư mục

    CO3009_TrafficLight_F103RB/
    ├── Core/
    │   ├── Inc/
    │   │   ├── button.h, dht20.h, global.h, lcd.h, scheduler.h,
    │   │   ├── software_timer.h, traffic_light.h,
    │   │   └── fsm_automatic.h, fsm_manual.h, fsm_tuning.h
    │   └── Src/ (các file .c tương ứng và main.c)
    ├── Drivers/
    ├── TrafficLight_F103RB.ioc
    └── README.md

## 3. Sơ đồ đấu nối phần cứng
- **Đèn 1 (`D3-D4`):** `PB3` (`TL1_A`), `PB5` (`TL1_B`)
- **Đèn 2 (`D5-D6`):** `PB4` (`TL2_A`), `PB10` (`TL2_B`)
- **Nút nhấn 1–4 (`D7-D10`):** `PA8` (`BTN_1`), `PA9` (`BTN_2`), `PC7` (`BTN_3`), `PB6` (`BTN_4`) – cấu hình `Pull-up`
- **I2C1 (LCD `0x21` & DHT20 `0x38`):** `PB8` (`SCL`), `PB9` (`SDA`)

## 4. Hướng dẫn Build và Nạp chương trình
1. Clone repository:
   `git clone https://github.com/TrungTinLuong/CO3009_TrafficLight_F103RB.git`
2. Mở **STM32CubeIDE** -> `File` -> `Open Projects from File System...` -> chọn thư mục dự án.
3. Kiểm tra cấu hình `.ioc`: Board `NUCLEO-F103RB`, `SYS -> Debug = Serial Wire`.
4. Build (`Ctrl + B`).
5. Cắm dây Micro-USB vào cổng **`STLink`** trên mạch. Nếu dùng board `LOTUS-F103`, trong `Run Configurations -> Debugger` chọn **`ST-LINK (OpenOCD)`** -> `Show generator options...` -> `Reset Mode: Software system reset`, sau đó bấm **`Run`**.

## 5. Hướng dẫn vận hành
- **Nút 1 (`D7`):** Chuyển đổi vòng tròn giữa 3 chế độ `AUTOMATIC -> MANUAL -> TUNING -> AUTOMATIC` (ở `TUNING`, nhấn Nút 1 sẽ hủy giá trị nháp chưa lưu và quay về `AUTOMATIC`).
- **Nút 2 (`D8`):**
  - Trong `MANUAL`: chuyển pha đèn an toàn kế tiếp.
  - Trong `TUNING`: chọn đèn cần chỉnh (`Đỏ -> Vàng -> Xanh`); nhấn giữ >= 1s để reset về mặc định `(5, 2, 3)`.
- **Nút 3 (`D9`):**
  - Trong `MANUAL`: bật nháy Vàng cảnh báo cả 2 tuyến (2 Hz).
  - Trong `TUNING`: tăng thời gian +1s (nhấn giữ tăng nhanh).
- **Nút 4 (`D10`):**
  - Trong `MANUAL`: dừng Đỏ khẩn cấp cả 2 tuyến.
  - Trong `TUNING`: xác nhận lưu thời gian mới (chỉ cho phép lưu khi `Đỏ = Xanh + Vàng`).