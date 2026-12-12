# ESP32-Based Smart Home Automation

A basic Wi-Fi-enabled smart home automation project built around an **ESP32** and the **Blynk IoT platform**. The project provides app-based and physical-switch control for four relay channels, intended for three bulbs and one CPU cooling fan.

## Features

- Control four relay channels through the Blynk mobile app over Wi-Fi.
- Control the same four channels using four physical ON/OFF switches.
- Synchronize physical-switch changes with the corresponding Blynk virtual pin.
- Uses active-LOW relay control logic in the sketch.
- Built around an ESP32 development board.

## Hardware Components

- ESP32 development board
- 4-channel relay module
- 4 × ON/OFF switches
- 3 × bulbs
- 1 × CPU cooling fan
- AC-to-DC adapter
- Buck converter
- Connecting wires and suitable enclosures/terminals

> **Important:** Confirm the voltage and current ratings of the adapter, buck converter, relay module, bulbs and fan before wiring. The Arduino sketch does not specify the load voltage or power-supply ratings.

## GPIO Connections

### ESP32 to relay module

| ESP32 GPIO | Relay input | Intended load |
|---|---|---|
| GPIO 2 | IN1 | Bulb 1 |
| GPIO 5 | IN2 | Bulb 2 |
| GPIO 18 | IN3 | Bulb 3 |
| GPIO 19 | IN4 | CPU cooling fan |

### ESP32 to physical switches

The sketch configures all four switch pins as `INPUT_PULLUP`. Connect one terminal of each switch to its assigned GPIO and the other terminal to **GND**.

| Switch | ESP32 GPIO |
|---|---|
| SW1 | GPIO 4 |
| SW2 | GPIO 16 |
| SW3 | GPIO 17 |
| SW4 | GPIO 21 |

## Blynk Configuration

The sketch uses these Blynk virtual pins:

| Blynk virtual pin | Relay channel | Intended load |
|---|---|---|
| V0 | Relay IN1 | Bulb 1 |
| V1 | Relay IN2 | Bulb 2 |
| V2 | Relay IN3 | Bulb 3 |
| V3 | Relay IN4 | CPU cooling fan |

Create four suitable controls in your Blynk template and assign them to **V0, V1, V2 and V3**. Configure each control to send an integer value of `0` or `1`.

## Software Requirements

- Arduino IDE
- ESP32 board support package
- `Blynk` library compatible with the ESP32

The sketch includes:

```cpp
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
```

## Setup

1. Install the ESP32 board package in Arduino IDE.
2. Install the Blynk library.
3. Create a Blynk template and device.
4. Copy the template ID, template name and device authentication token into the corresponding definitions in the sketch.
5. Enter your Wi-Fi network name and password.
6. Select the correct ESP32 board and COM port in Arduino IDE.
7. Upload the sketch to the ESP32.
8. Configure the Blynk dashboard controls to use V0–V3.
9. Test the control circuit with the loads disconnected or with a safe low-voltage test load before connecting the actual loads.

### Credentials to configure

Replace the placeholders at the top of `Basic_Smart_Home_Automation.ino`:

```cpp
#define BLYNK_TEMPLATE_ID "Your BLYNK Template ID HERE"
#define BLYNK_TEMPLATE_NAME "Your BLYNK Template Name HERE"
#define BLYNK_AUTH_TOKEN "Paste your BLYNK AUTH TOCKEN HERE"

char ssid[] = "Your WiFi SSID HERE";
char pass[] = "Your WiFi Password HERE";
```

**Do not commit real Wi-Fi passwords or Blynk authentication tokens to a public repository.** Use placeholders in the published sketch and keep your actual credentials private.

## How the Code Works

### App control

When a Blynk control writes to V0, V1, V2 or V3, the corresponding `BLYNK_WRITE()` handler updates the channel state and writes the inverted state to its ESP32 output:

```cpp
digitalWrite(relayPin, !ledState);
```

This is active-LOW relay logic: a LOW output is intended to energize the relay, and a HIGH output is intended to release it. Confirm that your relay module supports this input logic.

### Physical-switch control

The four switch pins use `INPUT_PULLUP`. The sketch reads each switch in `handleSwitch()`. When a switch input changes, it updates the corresponding channel state, changes the relay output and sends the updated value to the matching Blynk virtual pin.

With the wiring described above (switch between GPIO and GND), the input reads LOW when the switch is closed and HIGH when it is open. The code maps those input levels to the channel state.

## Circuit Diagram

Add the project circuit diagram to this repository (for example, in an `images/` folder) and link it here:

```md
![ESP32 Smart Home Automation Circuit Diagram](images/smart-home-automation-circuit.png)
```

The diagram should show the ESP32 GPIO connections, four switch inputs, relay control connections, power-supply arrangement and the separately isolated load-side wiring.

## Safety Notes

- **Mains voltage can cause fatal electric shock and fire.** Do not work on live AC wiring.
- Have all mains-side wiring, protective devices, terminal connections and enclosures selected and installed by a qualified electrician.
- Use relay contacts rated for the actual load voltage, current and load type. Motor loads such as fans can have starting currents that differ from their normal running current.
- Keep mains wiring physically separated from the ESP32, switches and other low-voltage circuitry. Use suitable insulation, strain relief and an enclosed, non-accessible terminal area.
- Verify the buck converter output with a multimeter before connecting it to the ESP32 or relay module. Do not assume the adapter or relay module is 5 V; check their labels and datasheets.
- Ensure the power supply can safely provide the combined current required by the ESP32 and relay module. Do not power the bulbs or fan from the ESP32.
- Test the relay logic and load wiring independently before putting the system into service.

## Project Notes and Limitations

- The sketch labels the four output pins `LED1`–`LED4`, but they are used as relay-control outputs in this project.
- The code defines the GPIO and Blynk control logic; it does not identify the electrical ratings of the connected bulbs, fan, adapter, buck converter or relay contacts.
- The sketch uses a 50 ms delay for switch debounce.
- The sketch does not implement a separate startup-safe relay initialization sequence before Blynk connects. Verify the relay outputs' power-up behaviour with the actual hardware before connecting mains-powered loads.
- The physical switches are read as maintained ON/OFF inputs; they are not implemented as momentary push-button toggles.

## Repository Structure

A simple suggested layout:

```text
Basic-Smart-Home-Automation/
├── Basic_Smart_Home_Automation.ino
├── README.md
└── images/
    └── smart-home-automation-circuit.png
```

## License

Add a license file if you want others to reuse, modify or distribute this project. Until a license is added, the repository is not explicitly granting reuse permissions.
