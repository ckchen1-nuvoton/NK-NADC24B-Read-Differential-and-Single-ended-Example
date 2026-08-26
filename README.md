# Nuvoton M251 with NADC24B Differential and Single-Ended Input Example

This project demonstrates how to interface the **Nuvoton M251 microcontroller** with the **NADC24B 24-bit Delta-Sigma ADC** through SPI.

The example shows how to configure the NADC24B input multiplexer and read both **differential** and **single-ended** analog signals. It is suitable as a reference for high-precision measurement applications such as electronic scales, power meters, sensor interfaces, and industrial data acquisition systems.

---

## 🚀 Key Features

- **High-Resolution 24-bit ADC:** Reads signed 24-bit conversion results from the NADC24B.
- **Differential Input Measurement:** Measures the voltage difference between two analog input pins.
- **Single-Ended Input Measurement:** Measures an analog input voltage relative to the configured common or reference input.
- **Input Channel Switching:** Demonstrates how to configure and switch the NADC24B input multiplexer.
- **Signed Data Conversion:** Converts the raw 24-bit ADC output into a standard signed 32-bit integer.
- **Voltage Calculation:** Converts the raw ADC code into an actual input voltage using the configured reference voltage and PGA gain.
- **Interrupt-Driven Data Ready Detection:** Uses the NADC24B `/DRDY` signal to notify the MCU when a new conversion result is available.
- **SPI Communication:** Uses the M251 SPI peripheral to configure the NADC24B and retrieve conversion data.
- **UART Debug Output:** Displays raw ADC values and calculated voltages through a serial terminal.

---

## 📊 System Architecture

The M251 configures the NADC24B through SPI and waits for the `/DRDY` pin to indicate that a conversion has completed.

```text
Analog Signal
     │
     ▼
┌───────────────┐       SPI       ┌──────────────────┐
│    NADC24B    │◄───────────────►│   Nuvoton M251  │
│  24-bit ADC   │                 │ Cortex-M23 MCU   │
└───────────────┘                 └──────────────────┘
        │                                  │
        └──────── /DRDY Interrupt ─────────┘
                                           │
                                           ▼
                                    UART Debug Console
```

---

## 🔌 Pin Mapping

| MCU Pin | Peripheral | Connected To | Signal Description |
| :--- | :--- | :--- | :--- |
| **PA.0** | SPI0_MOSI | NADC24B SDI | Serial data from MCU to ADC |
| **PA.1** | SPI0_MISO | NADC24B SDO | Serial data from ADC to MCU |
| **PA.2** | SPI0_CLK | NADC24B SCLK | SPI serial clock |
| **PA.3** | SPI0_SS | NADC24B /CS | SPI chip select |
| **PA.4** | GPIO Input | NADC24B /DRDY | Data-ready interrupt input |
| **PB.12** | UART0_RXD | Debug UART | UART receive |
| **PB.13** | UART0_TXD | Debug UART | UART transmit |

> Verify the pin assignments against the hardware configuration used in the project.

---

## 🔍 Input Measurement Modes

### Differential Input Mode

In differential mode, the ADC measures the voltage difference between the positive and negative analog inputs:

```text
VDIFF = AINP - AINN
```

A positive ADC result indicates that `AINP` is higher than `AINN`. A negative result indicates that `AINP` is lower than `AINN`.

This mode is suitable for:

- Load cells
- Shunt current sensing
- Wheatstone bridge sensors
- Differential pressure sensors
- Low-level bipolar signals

### Single-Ended Input Mode

In single-ended mode, the ADC measures one analog input relative to the configured common or reference input:

```text
VINPUT = AIN - VCOMMON
```

This mode is suitable for:

- Voltage monitoring
- Temperature sensors
- Potentiometers
- Pressure sensors
- Other ground-referenced analog signals

---

## 🛠️ Data Processing Flow

1. **ADC Configuration**

   The M251 initializes the SPI interface and configures the NADC24B input channel, PGA gain, conversion mode, and output data rate.

2. **Conversion Start**

   The MCU sends the required command to start an ADC conversion.

3. **Data-Ready Detection**

   When the conversion is complete, the NADC24B pulls the `/DRDY` pin LOW.

4. **GPIO Interrupt**

   The falling edge of `/DRDY` triggers the M251 GPIO interrupt handler.

5. **SPI Data Read**

   The MCU reads the 24-bit conversion result from the NADC24B through SPI.

6. **Sign Extension**

   The signed 24-bit ADC result is extended to a signed 32-bit integer.

7. **Voltage Conversion**

   The raw ADC code is converted into the corresponding input voltage.

8. **UART Output**

   The raw ADC result and calculated voltage are displayed through UART0.

---

## 🔢 24-bit Sign Extension

The NADC24B conversion result is a signed 24-bit two's-complement value. It must be sign-extended before further calculations.

```c
int32_t ADC_SignExtend24(uint32_t rawData)
{
    rawData &= 0x00FFFFFFUL;

    if (rawData & 0x00800000UL)
    {
        rawData |= 0xFF000000UL;
    }

    return (int32_t)rawData;
}
```

The valid signed 24-bit range is:

```text
-8,388,608 to +8,388,607
```

---

## 🧮 Voltage Calculation

The input voltage can be calculated from the signed ADC code using:

```text
VINPUT = (ADC_CODE / FULL_SCALE_CODE) × (VREF / PGA_GAIN)
```

For a signed 24-bit ADC:

```text
FULL_SCALE_CODE = 2²³ = 8,388,608
```

Example C implementation:

```c
#define ADC_FULL_SCALE_CODE    8388608.0f
#define ADC_REFERENCE_VOLTAGE  2.4f

float ADC_CodeToVoltage(int32_t adcCode, float pgaGain)
{
    return ((float)adcCode / ADC_FULL_SCALE_CODE)
           * (ADC_REFERENCE_VOLTAGE / pgaGain);
}
```

> The actual conversion formula may depend on the NADC24B input mode, reference configuration, PGA setting, and usable input range.

---

## 💻 Development Environment

- **MCU:** Nuvoton NuMicro® M251 Series
- **CPU Core:** Arm® Cortex®-M23
- **External ADC:** Nuvoton NADC24B 24-bit Delta-Sigma ADC
- **Communication Interface:** SPI
- **Debug Interface:** UART0
- **IDE:** Keil MDK-Arm µVision
- **System Clock:** 48 MHz HIRC
- **UART Setting:** 115200 baud, 8 data bits, no parity, 1 stop bit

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

> The displayed values depend on the applied input signal, PGA gain, reference voltage, and ADC configuration.

---

## ⚠️ Important Notes

- Ensure that all analog inputs remain within the allowable input voltage range of the NADC24B.
- The input common-mode voltage must satisfy the ADC electrical specifications.
- Do not apply a negative voltage directly to a single-ended input unless the front-end circuit supports it.
- Use a stable and low-noise reference voltage for high-accuracy measurements.
- Keep analog traces short and separate them from high-speed digital signals.
- Connect the MCU and ADC grounds correctly.
- Place decoupling capacitors close to the NADC24B power and reference pins.
- Discard the first few samples after changing the input channel, PGA gain, or measurement mode if additional settling time is required.
- Perform offset and gain calibration when higher measurement accuracy is required.

---

## 📁 Repository

[NK-NADC24B Read Differential and Single-Ended Example](https://github.com/ckchen1-nuvoton/NK-NADC24B-Read-Differential-and-Single-ended-Example)

---

## 📄 License

This example is provided for evaluation and development purposes. Refer to the license file included in this repository for detailed licensing information.
