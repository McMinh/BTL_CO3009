# Hệ thống đèn giao thông 2 tuyến trên XNUCLEO-F103RB
 
Bài tập lớn môn **Vi xử lý – Vi điều khiển (CO3009)**, Trường Đại học Bách Khoa – ĐHQG TP.HCM.
 
| | |
|---|---|
| Sinh viên | [Họ tên] – [MSSV] |
| Nhóm | [Số nhóm] (1 thành viên) |
| Học kỳ | [HK…, năm học …] |
 
## 1. Giới thiệu
 
Hệ thống điều khiển đèn giao thông cho ngã tư 2 tuyến đường, chạy trên mạch **XNUCLEO-F103RB** (chip STM32F103RB). Toàn bộ chương trình chạy trên một **scheduler O(1)** tự viết; chương trình chính không dùng `HAL_Delay`.
 
**Chức năng:**
- **Chế độ tự động:** đèn Đỏ – Xanh – Vàng của 2 tuyến chạy luân phiên theo thời gian cài đặt.
- **Chế độ bằng tay:** người dùng chuyển pha đèn bằng nút nhấn.
- **Chế độ chỉnh thời gian:** thay đổi thời gian đèn Xanh và Vàng bằng nút nhấn, hiển thị trên LCD.
- **Hiển thị môi trường:** đọc cảm biến DHT20, hiển thị nhiệt độ và độ ẩm trên LCD.
- **An toàn:** không bao giờ có 2 tuyến cùng Xanh. Mỗi lần chuyển chế độ, cả 2 tuyến đều Đỏ trong 2 giây.
 
## 2. Phần cứng
 
### 2.1. Thiết bị và kết nối
 
| Thiết bị | Vị trí kết nối (khe GROVE) | Chân STM32 |
|---|---|---|
| Module đèn giao thông 1 | D3 – D4 | PB3, PB5 |
| Module đèn giao thông 2 | D5 – D6 | PB4, PB10 |
| Module nút nhấn 1 (BTN_1, BTN_2) | D7 – D8 | PA8, PA9 |
| Module nút nhấn 2 (BTN_3, BTN_4) | D9 – D10 | PC7, PB6 |
| Cảm biến DHT20 | Khe I2C | PB8 (SCL), PB9 (SDA) |
| LCD 16x2 (I2C, PCF8574) | Khe I2C | PB8 (SCL), PB9 (SDA) |
| LED / nút USER có sẵn | Trên mạch | PA5 / PC13 |
 
### 2.2. Bảng tra chân
 
| Chân Arduino | Chân STM32 | Chế độ GPIO | User Label |
|---|---|---|---|
| D3 | PB3 | Output Push-Pull | TL1_A |
| D4 | PB5 | Output Push-Pull | TL1_B |
| D5 | PB4 | Output Push-Pull | TL2_A |
| D6 | PB10 | Output Push-Pull | TL2_B |
| D7 | PA8 | Input | BTN_1 |
| D8 | PA9 | Input | BTN_2 |
| D9 | PC7 | Input | BTN_3 |
| D10 | PB6 | Input | BTN_4 |
 
### 2.3. Đặc tính đo được (Bước 3)
 
**Module đèn**, tổ hợp tín hiệu (A, B):
 
| A | B | Đèn |
|---|---|---|
| 0 | 0 | Tắt |
| 0 | 1 | Vàng |
| 1 | 0 | Xanh |
| 1 | 1 | Đỏ |
 
**Nút nhấn:** cả 5 nút (BTN_1–BTN_4 và USER) đều **tích cực mức thấp**: nhấn đọc mức 0, thả đọc mức 1.
 
**Địa chỉ I2C** (7 bit, quét bằng `HAL_I2C_IsDeviceReady`):
 
| Thiết bị | Địa chỉ |
|---|---|
| DHT20 | 0x38 |
| LCD | 0x21 |
 
## 3. Cấu hình STM32CubeIDE
 
- **Board:** NUCLEO-F103RB (tạo bằng Board Selector)
- **Debug:** Serial Wire. Bắt buộc, để giải phóng PB3/PB4 và tránh khóa nạp.
- **Clock:** HSI 8 MHz → PLL (HSI/2 × 16) → SYSCLK = **64 MHz**; tắt HSE và LSE.
- **I2C1:** remap sang PB8/PB9 (vì PB6 đã dùng cho BTN_4), Standard Mode 100 kHz.
- **TIM2:** tạo tick **10 ms** cho scheduler, có bật ngắt trong NVIC.
  - f_TIM = APB1 Timer clock = 64 MHz
  - PSC = 6399, ARR = 99 → T = (6399 + 1) × (99 + 1) / 64 000 000 = **10 ms**
 
## 4. Kiến trúc phần mềm
 
```
┌───────────────────────────────────────────────────────┐
│  main.c: khởi tạo, đăng ký task, while(1) Dispatch     │
├───────────────────────────────────────────────────────┤
│  Máy trạng thái (KHÔNG gọi HAL)                        │
│  fsm_mode · fsm_automatic · fsm_manual · fsm_tuning    │
│  display (vẽ LCD từ trạng thái hệ thống)               │
├───────────────────────────────────────────────────────┤
│  Module phụ trợ (nơi DUY NHẤT gọi HAL)                 │
│  traffic_light · button · software_timer · lcd · dht20 │
├───────────────────────────────────────────────────────┤
│  scheduler O(1): SCH_Update gọi trong ngắt TIM2        │
└───────────────────────────────────────────────────────┘
```
 
### 4.1. Các task của scheduler
 
| Task | Chu kỳ | Nhiệm vụ |
|---|---|---|
| `timerRun` | 10 ms | Cập nhật các software timer |
| `button_read` | 10 ms | Đọc và chống dội 5 nút nhấn |
| `fsm_run` | 10 ms | Chạy máy trạng thái |
| `display_update` | 250 ms | Vẽ lại LCD |
| `task_env` | 1 s | Đọc DHT20 (không chặn) |
 
### 4.2. Scheduler O(1)
 
- Danh sách task lưu bằng **mảng tĩnh** (tối đa 10 task), sắp xếp theo thời điểm chạy.
- Mỗi task lưu **Delay tương đối** so với task đứng trước, nên `SCH_Update()` chỉ cần giảm Delay của **task đầu danh sách**, đạt độ phức tạp O(1).
- `SCH_Add_Task()` tìm vị trí chèn và điều chỉnh Delay của task phía sau.
- `SCH_Dispatch_Tasks()` chạy task đến hạn, xóa khỏi danh sách và thêm lại nếu là task định kỳ (giữ nguyên TaskID). Task one-shot (Period = 0) thì không thêm lại.
- Các thao tác sửa danh sách được bảo vệ bằng `__disable_irq()` / `__enable_irq()` để tránh xung đột với ngắt.
 
### 4.3. Máy trạng thái
 
```mermaid
stateDiagram-v2
    [*] --> SAFE_ALL_RED : khởi động
 
    state "TỰ ĐỘNG" as AUTO {
        AUTO_RED1_GREEN2 --> AUTO_RED1_AMBER2 : hết Xanh
        AUTO_RED1_AMBER2 --> AUTO_GREEN1_RED2 : hết Vàng
        AUTO_GREEN1_RED2 --> AUTO_AMBER1_RED2 : hết Xanh
        AUTO_AMBER1_RED2 --> AUTO_RED1_GREEN2 : hết Vàng
    }
 
    state "BẰNG TAY" as MAN {
        MAN_RED1_GREEN2 --> MAN_RED1_AMBER2 : BTN_2
        MAN_RED1_AMBER2 --> MAN_GREEN1_RED2 : BTN_2
        MAN_GREEN1_RED2 --> MAN_AMBER1_RED2 : BTN_2
        MAN_AMBER1_RED2 --> MAN_RED1_GREEN2 : BTN_2
    }
 
    state "CHỈNH THỜI GIAN" as TUNE {
        TUNE_GREEN --> TUNE_AMBER : BTN_4 (lưu)
        TUNE_AMBER --> TUNE_GREEN : BTN_4 (lưu)
    }
 
    SAFE_ALL_RED --> AUTO_RED1_GREEN2 : hết 2 s (vào Tự động)
    SAFE_ALL_RED --> MAN_RED1_GREEN2 : hết 2 s (vào Bằng tay)
    SAFE_ALL_RED --> TUNE_GREEN : hết 2 s (vào Chỉnh)
 
    AUTO --> SAFE_ALL_RED : BTN_1
    MAN --> SAFE_ALL_RED : BTN_1
    TUNE --> SAFE_ALL_RED : BTN_1
```
 
### 4.4. Các biện pháp an toàn
 
1. **Đỏ = Xanh + Vàng**: thời gian Đỏ luôn được tính tự động, người dùng không chỉnh trực tiếp.
2. **Chặn ở tầng driver**: `traffic_set()` từ chối bật Xanh cho một tuyến khi tuyến kia đang Xanh.
3. **Trạng thái trung gian `SAFE_ALL_RED`**: mỗi lần chuyển chế độ, cả 2 tuyến Đỏ trong 2 giây.
4. **Chế độ bằng tay luôn đi qua Vàng**, không nhảy thẳng từ Xanh sang Đỏ.
5. **Khi chỉnh thời gian**, chỉ đèn tuyến 1 nháy, tuyến 2 luôn Đỏ.
6. **Giá trị chỉnh luôn hợp lệ**: Xanh trong khoảng 1–60 s, Vàng 1–9 s, vượt giới hạn thì quay vòng.
 
## 5. Hướng dẫn vận hành
 
Khi khởi động, cả 2 tuyến Đỏ trong 2 giây rồi hệ thống vào **chế độ Tự động** (mặc định Xanh 3 s, Vàng 2 s, Đỏ 5 s).
 
| Nút | Tự động | Bằng tay | Chỉnh thời gian |
|---|---|---|---|
| **BTN_1** | Chuyển chế độ | Chuyển chế độ | Chuyển chế độ (bỏ giá trị chưa lưu) |
| **BTN_2** | — | Sang pha kế tiếp | Tăng 1 s |
| **BTN_3** | — | — | Giảm 1 s |
| **BTN_4** | — | — | Lưu mục đang chỉnh, sang mục kế |
 
Thứ tự chế độ khi nhấn BTN_1: **Tự động → Bằng tay → Chỉnh thời gian → Tự động…**
 
**Quy tắc lưu khi chỉnh:** mỗi lần nhấn BTN_4 chỉ lưu mục đang chỉnh (Xanh hoặc Vàng). Mục chưa xác nhận sẽ bị bỏ khi rời chế độ.
 
### Nội dung LCD
 
| Chế độ | Dòng 1 | Dòng 2 |
|---|---|---|
| Tự động | `AUTO R1:5 G2:3` (màu, số giây còn lại) | `T:28.5C H:65.2%` |
| Bằng tay | `MANUAL  BTN2>` | `T:28.5C H:65.2%` |
| Chỉnh | `TUNE GREEN` / `TUNE AMBER` | `Val:3s (R=5s)` |
| Chuyển chế độ | `SWITCHING...` | `-> AUTO` |
 
## 6. Cấu trúc thư mục
 
```
BTL_CO3009/
├── README.md
├── .gitignore
└── TrafficLight/                 # Project STM32CubeIDE
    ├── TrafficLight.ioc          # Cấu hình chân, clock, ngoại vi
    ├── Core/
    │   ├── Inc/
    │   │   ├── main.h
    │   │   ├── global.h          # Trạng thái, thời gian, hằng số dùng chung
    │   │   ├── scheduler.h
    │   │   ├── software_timer.h
    │   │   ├── button.h
    │   │   ├── traffic_light.h
    │   │   ├── lcd.h
    │   │   ├── dht20.h
    │   │   ├── display.h
    │   │   ├── fsm_mode.h
    │   │   ├── fsm_automatic.h
    │   │   ├── fsm_manual.h
    │   │   └── fsm_tuning.h
    │   └── Src/                  # Các file .c tương ứng
    └── Drivers/                  # Thư viện HAL (CubeIDE sinh)
```
 
## 7. Build và nạp chương trình
 
**Yêu cầu:** STM32CubeIDE, mạch XNUCLEO-F103RB, cáp USB truyền dữ liệu.
 
1. Clone repository:
```bash
git clone https://github.com/<tai-khoan>/BTL_CO3009.git
```
2. Mở STM32CubeIDE → **File → Import → General → Existing Projects into Workspace**, chọn thư mục `TrafficLight`.
3. Build: **Project → Build Project** (biểu tượng búa).
4. Cắm cáp USB vào cổng **ST-Link** trên mạch (không phải cổng USB).
5. Nạp: **Run → Run As → STM32 C/C++ Application**.
 
**Lưu ý:**
- Nếu báo `No ST-LINK detected`: kiểm tra đã cắm đúng cổng ST-Link chưa, cáp có truyền dữ liệu không, driver ST-Link đã cài chưa.
- Nếu LCD sáng nhưng không thấy chữ: vặn biến trở chỉnh độ tương phản ở mặt sau LCD.
- Khi sửa file `.ioc` và sinh lại code, chỉ viết code trong các vùng `/* USER CODE BEGIN */ ... /* USER CODE END */`.