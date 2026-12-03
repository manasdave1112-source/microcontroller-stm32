## Project 3: FDCAN_LED_Control

* This project implements Classic CAN communication over FDCAN1—periodically transmitting an 8-byte frame and receiving commands to blink an LED—using STM32G474RETx with STM32 HAL library.

* The hardware includes an external CAN transceiver connected to FDCAN1 and an LED wired to the microcontroller output pin.

* FDCAN1 TX/RX pins (`PA11` / `PA12`, `AF9`) are connected to the CAN transceiver, and the LED is connected to microcontroller pin `'PA5'`.

* The target output of transmitting standard ID `0x22` frames every 2000 ms and blinking `PA5` (`rxBlinkCount` times with `rxDelayMs` delay) upon receiving standard ID `0x11` frames is achieved by configuring `HAL_FDCAN_ConfigFilter()`, sending messages via `HAL_FDCAN_AddMessageToTxFifoQ()`, and reading FIFO0 frames inside `HAL_FDCAN_RxFifo0Callback()`.

![STM32G474RETx Pinout](<img width="422" height="405" alt="WhatsApp Image 2026-12-03 at 22 13 15" src="https://github.com/user-attachments/assets/2cad9639-e0cd-413d-8805-8582a0ef40c2" />
)
