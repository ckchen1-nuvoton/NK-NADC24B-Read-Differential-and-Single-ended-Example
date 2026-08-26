
## 💻 Development Environment

- **MCU:** Nuvoton NuMicro® M251 Series
- **CPU Core:** Arm® Cortex®-M23
- **External ADC:** Nuvoton NADC24B 24-bit Delta-Sigma ADC
- **Communication Interface:** SPI
- **Debug Interface:** UART0
- **IDE:** Keil MDK-Arm µVision
- **System Clock:** 48 MHz HIRC
- **UART Setting:** 115200 baud, 8 data bits, no parity, 1 stop bit

<img width="80%" alt="Differential_Connection" src="https://github.com/user-attachments/assets/f51998c8-78a3-4a86-9780-e049f1ab121b" />

---

## ▶️ Getting Started

1. Connect the M251 board to the NADC24B driver board according to the pin-mapping table.
2. Connect the analog signal to the required differential or single-ended input channel.
3. Open the Keil MDK project file.
4. Build the project.
5. Program the firmware into the M251 using Nu-Link.
6. Open a serial terminal with the following settings:

   ```text
   Baud rate : 115200
   Data bits : 8
   Parity    : None
   Stop bits : 1
   Flow Ctrl : None
   ```

7. Reset the MCU.
8. Observe the raw ADC codes and calculated input voltages in the serial terminal.

---

## 📟 Example UART Output

```text
NADC24B Differential and Single-Ended Input Example

Differential Mode:
Raw ADC Data = 125460
Input Voltage = 0.035900 V

Single-Ended Mode:
Raw ADC Data = 1048576
Input Voltage = 0.300000 V
```

<img width="80%" alt="image" src="https://github.com/user-attachments/assets/fc5667cf-d2db-4a52-86ee-bc2ceac3e2b7" />


