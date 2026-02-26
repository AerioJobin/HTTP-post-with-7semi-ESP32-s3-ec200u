According to the hardware manual for your board, the processors are internally linked via specific pins:


GPIO 13 is the ESP32 TX.


GPIO 12 is the ESP32 RX.


GPIO 10 is the Power Key (ON/OFF).

The compiler was failing because those citation markers (e.g., ) were placed inside the code blocks, which is valid for text but invalid in C++ programming. By removing those markers, the code will now compile properly.
