# IoT Lab Homework

Tổng hợp các bài thực hành lập trình nhúng STM32. Các project sử dụng **C**, **ARM Assembly**, **STM32CubeIDE**, **STM32CubeMX** và **STM32 HAL** trên STM32F103 và STM32F401.

Tài liệu tiến độ và giải thích chi tiết theo từng tuần: [Google Slides](https://docs.google.com/presentation/d/1YPuxtM02O0CWDc4GCb5DM86VsOLfvX1zrCVpzRzVggM/edit?usp=sharing)

## Tổng quan

| Bài | Chủ đề | Thư mục |
| --- | --- | --- |
| 1 | Kiểm tra parity bằng ARM Assembly | [`lab 1/stm_parity`](lab%201/stm_parity) |
| 2 | Hàm C và màn hình OLED SSD1306 | [`lab 2/stm_func`](lab%202/stm_func) |
| 3 | Điều khiển LED bằng timer | [`lab 3/stm_led`](lab%203/stm_led) |
| 4 | Chưa có trong repository | - |
| 5 | Bộ điều khiển đèn giao thông bằng finite-state machine | [`lab 5/stm_traffic_led`](lab%205/stm_traffic_led) |
| 6 | Đàn piano bằng DAC | [`lab 6/Lab6_PianoDAC`](lab%206/Lab6_PianoDAC) |
| 7 | Hiển thị và chuyển đổi số trên LCD ST7735 | [`lab 7/st7735_drv`](lab%207/st7735_drv) |
| 8 | Đọc ADC và hiển thị vị trí | [`lab 8/Lab8_ADC`](lab%208/Lab8_ADC) |
| 9 | Truyền dữ liệu qua UART | [`lab 9/Lab9_UART`](lab%209/Lab9_UART) |
| 9H | Truyền dữ liệu qua liên kết hồng ngoại | [`lab 9H/adc_f401`](lab%209H/adc_f401) |
| 10 | Thiết kế trò chơi trên LCD ST7735 | [`lab 10/Lab10_DesignGame1`](lab%2010/Lab10_DesignGame1) |

## Phần cứng

- STM32F103C8T6 (Blue Pill)
- STM32F401CCU6 (Black Pill)
- OLED SSD1306
- LCD ST7735 1.8 inch
- Nút nhấn, biến trở, DAC, LED IR và phototransistor

## Công nghệ sử dụng

- GPIO và EXTI
- Timer và SysTick
- ADC và DAC
- SPI và USART
- STM32 HAL và CMSIS
- `stm32-ssd1306` cho OLED
- Finite-state machine
- FIFO, ring buffer và packet parsing

## Nội dung từng bài

### Lab 1 - Parity Checker

Đọc ba đầu vào GPIO, gộp trạng thái nút nhấn và tính parity bằng hàm ARM Assembly. Kết quả parity được dùng để điều khiển LED.

- Nguồn chính: `lab 1/stm_parity/Core/Src/main.c`
- Assembly: `lab 1/stm_parity/Core/Src/parity.s`

### Lab 2 - Function Practice and OLED

Luyện tập viết hàm C, khởi tạo I2C và hiển thị văn bản trên OLED SSD1306 bằng thư viện `stm32-ssd1306`.

- Nguồn chính: `lab 2/stm_func/Core/Src/main.c`

### Lab 3 - LED Brightness Control

Dùng `TIM2` để điều khiển LED theo chế độ nhấp nháy hoặc hiệu ứng breathing. Nút nhấn được dùng để chuyển trạng thái.

- Nguồn chính: `lab 3/stm_led/Core/Src/main.c`

### Lab 4

Lab 4 chưa có project trong repository này.

### Lab 5 - Traffic Light Controller

Mô phỏng hệ thống đèn giao thông bằng finite-state machine và hiển thị trạng thái trên OLED. Các trạng thái bao gồm Go, Wait và Clear cho các hướng South, West và Walk.

- Nguồn chính: `lab 5/stm_traffic_led/Core/Src/main.c`

### Lab 6 - Piano with DAC

Sử dụng bốn nút nhấn để phát nốt D4, F4, A4 và B4. Một bảng sin 64 mẫu được cập nhật từ SysTick để tạo sóng và xuất qua 6-bit DAC trên GPIOA.

- Nguồn chính: `lab 6/Lab6_PianoDAC/mainlab6.c`
- Module âm thanh: `lab 6/Lab6_PianoDAC/Sound.c`
- Module DAC: `lab 6/Lab6_PianoDAC/DAC.c`

### Lab 7 - ST7735 and Number Conversion

Giao tiếp LCD ST7735 1.8 inch qua SPI1. Cài đặt hàm chuyển số nguyên thập phân và fixed-point sang chuỗi để hiển thị.

- Nguồn chính: `lab 7/st7735_drv/Core/Src/main.c`

### Lab 8 - ADC and Position Display

Đọc biến trở bằng ADC1, lấy mẫu định kỳ với `TIM3`, chuyển đổi giá trị ADC sang khoảng cách và hiển thị trên LCD ST7735.

- Nguồn chính: `lab 8/Lab8_ADC/Core/Src/main.c`

### Lab 9 - Concurrent UART

Board STM32F103 lấy giá trị từ ADC và gửi frame `<xxxxx>\n` qua USART1. Board nhận đưa byte vào FIFO, kiểm tra và giải mã packet trước khi hiển thị lên LCD.

- Nguồn chính: `lab 9/Lab9_UART/Core/Src/main.c`
- UART: `lab 9/Lab9_UART/Core/Src/UART1.c`
- Packet: `lab 9/Lab9_UART/Core/Src/Packet.c`

### Lab 9H - Infrared Data Link

Thực hiện truyền dữ liệu vị trí qua UART hồng ngoại:

- STM32F401 đọc giá trị biến trở bằng ADC.
- USART1 điều khiển IR LED phát dữ liệu.
- `PB7`, EXTI và `TIM4` thực hiện software UART để thu dữ liệu.
- Frame có header và XOR checksum.
- LCD ST7735 hiển thị giá trị nhận, byte thô và lỗi truyền.

- Nguồn chính: `lab 9H/adc_f401/Core/Src/main.c`

### Lab 10 - Design Game

Xây dựng trò chơi Flappy-style trên LCD ST7735:

- `TIM2` sinh hiệu ứng âm thanh bằng DAC.
- `TIM3` lấy mẫu biến trở điều chỉnh tốc độ.
- `TIM4` cập nhật frame game.
- Nút FLAP điều khiển chim.
- Nút PAUSE tạm dừng hoặc tiếp tục.
- Hiển thị điểm, điểm cao nhất và các sprite trên LCD.

- Nguồn chính: `lab 10/Lab10_DesignGame1/Core/Src/main.c`
- Logic game: `lab 10/Lab10_DesignGame1/Core/Src/Game.c`

## Cấu trúc repository

```text
lab 1/    # ARM Assembly parity
lab 2/    # C function và OLED
lab 3/    # Timer và LED
lab 5/    # Traffic-light FSM
lab 6/    # Piano với DAC
lab 7/    # ST7735 và number conversion
lab 8/    # ADC và position display
lab 9/    # UART truyền/nhận
lab 9H/   # IR data link
lab 10/   # Game design
```

## Mở và build project

1. Cài **STM32CubeIDE**.
2. Chọn `File > Open Projects from File System`.
3. Chọn thư mục project cần mở.
4. Mở file `.ioc` để kiểm tra clock và cấu hình ngoại vi.
5. Build và nạp firmware bằng ST-Link.

Kiểm tra đúng board STM32, chân GPIO, mức điện áp và loại module ngoại vi trước khi nạp.
