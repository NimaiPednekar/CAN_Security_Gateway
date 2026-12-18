# Power Supply Design & Selection — Multi-ECU CAN Testbed

This document records the complete power supply evaluation for the **SecOC + CINNAMON** multi-ECU automotive CAN bus security testbed—from early ideas (resistive voltage divider and Li-ion battery) through intermediate SMPS and charger options to the finalized **5 V 10 A (60 W) regulated metal-box SMPS**.

---

## 1. Testbed Load & Power Budget (All Loads on 5 V)

Current figures are approximate typical and worst-case estimates and can vary slightly across clone boards and servo batches:

| Component | Qty | Supply Requirement | Typical Draw (5 V) | Peak / Inrush Draw (5 V) | Notes |
| :--- | :---: | :--- | :---: | :---: | :--- |
| **BeagleBone Black** | 1 | 5.0 V strict (5.5×2.1 mm center-positive barrel jack) | ~0.50 A | ~1.50 A *(2 A rec.)* | TPS65217C PMIC shuts down on voltage dips; keep under 5.2 V |
| **ESP32-S3** | 1 | 5.0 V (USB / `5V` pin) | ~0.15 A | ~0.50 A | Short Wi-Fi TX current bursts |
| **STM32 Boards + CAN Transceivers** | 3 | 5.0 V (`5V` / `E5V` / `VIN`) | ~0.35 A | ~0.75 A | Covers boards plus CAN bus TX peaks |
| **SG90 Micro Servo** | 1 | 4.8 V – 6.0 V | ~0.20 A *(~5–10 mA idle)* | ~0.80 A *(~0.55–0.80 A stall)* | Millisecond startup inrush matches stall current |
| **MG995 Metal-Gear Servo** | 1 | 4.8 V – 7.2 V | ~0.30 A *(~5–10 mA idle)* | ~1.80 A *(~1.2–1.8 A stall)* | ~1.2 A stall at 4.8 V; ~1.8 A stall at 6.0 V |
| **Total (5 V Rail)** | **7** | **5.0 V** | **~1.50 A (~7.5 W)** | **~5.35 A (~26.8 W)** | Simultaneous dual-servo stall plus MCU peaks |

> **Sizing rule:** Size the power supply for **stall/inrush current**, not running current. When a servo starts from rest, back-EMF is zero, so the initial startup surge (first ~10–50 ms) reaches stall current.

---

## 2. Quick Comparison Summary (All 7 Options)

| # | Power Supply Option | Input → Output | Peak Margin vs. ~5.35 A | Verdict | Primary Reason |
| :-: | :--- | :--- | :--- | :--- | :--- |
| 1 | **Voltage Divider / Potentiometer** | Higher DC → ~5 V (unregulated) | Fails immediately | **Discarded** | Overheats, sags under load, zero regulation |
| 2 | **Li-ion Battery Pack (2S)** | 7.4 V nom. (8.4 V max) | Requires buck + BMS | **Discarded** | Exceeds servo max ratings; unnecessary for bench setup |
| 3 | **12 V 5 A SMPS + Dual 5 V Bucks** | 12 V → two 5 V rails | Adequate (~2.6 A @ 12 V) | **Discarded** | Extra buck converters add drift risk and failure points |
| 4 | **5 V 6 A (30 W) SMPS** | AC → 5 V / 6 A | ~0.65 A (tight) | **Discarded** | Little margin for future sensors or actuators |
| 5 | **5 V 10 A (50 W) Metal-Box SMPS** | AC → 5 V / 10 A | ~4.65 A (comfortable) | **Selected** | Native 5 V, strong headroom, clean screw-terminal wiring |

---

## 3. Detailed Evaluation of All Options

### 3.1 Option 1 — Variable Voltage Divider / Potentiometer *(Discarded)*

* **How it works:** Uses two resistors or a potentiometer connected across a higher-voltage supply to drop voltage down to 5 V.
* **Pros:** Inexpensive and simple for **low-current reference signals**.
* **Cons:**
  * Standard potentiometers are typically rated for only **~0.1–0.5 W**, while servo startup spikes pull **~0.55–1.8 A**.
  * Any change in load current alters the divider ratio, causing the output voltage to collapse whenever a servo moves or an MCU boots.
  * Wastes power continuously as heat and provides no voltage regulation or over-current protection.
* **Why discarded:** Unsafe for powering motors or digital boards; the wiper burns out quickly and voltages swing unpredictably. *(Potentiometers are only suited for high-impedance ADC inputs such as the throttle sensor.)*

---

### 3.2 Option 2 — Li-ion Battery Pack (2S, 7.4 V Nominal) *(Discarded)*

* **How it works:** Uses two Li-ion cells in series (`7.4 V` nominal, `8.4 V` fully charged) as a portable DC source.
* **Pros:** High burst current capability and portable/untethered operation.
* **Cons:**
  * Direct battery voltage exceeds the **SG90's 6.0 V max** and **MG995's 7.2 V max**, and would damage 5 V logic inputs.
  * Requires an external **5 V buck converter**, **BMS (Battery Management System)** for safe cutoffs, and a dedicated charging circuit.
  * Adds recharging downtime that offers no benefit for a stationary lab bench testbed.
* **Why discarded:** Over-complicated and unsafe to connect directly for a fixed bench setup.
---

### 3.3 Option 3 — 12 V 5 A (60 W) SMPS + Two 5 V Buck Converters *(Discarded)*

* **How it works:** Feeds a regulated `12 V 5 A` SMPS into two separate `5 A` DC-DC buck converters (e.g., XL4015 modules)—one tuned to `5.0 V` for the BeagleBone Black/ESP32-S3/STM32 logic rail, and one tuned to `5.0 V` for the servo rail.
* **Load check (at ~85% buck efficiency):**
  * Typical running: `~7.5 W ÷ 0.85 ≈ 8.8 W` (**~0.73 A** at 12 V).
  * Worst-case peak: `~26.8 W ÷ 0.85 ≈ 31.5 W` (**~2.6 A** at 12 V).
* **Pros:** Leaves plenty of 12 V capacity (~28 W spare) and supports 12 V loads (DC motors, automotive lamps, relays) if added later.
* **Cons:**
  * **Cannot connect 12 V directly** to any of the 7 current components.
  * Extra buck modules add wiring bulk, potentiometer trim-drift risk (potentially exceeding 5.2 V and damaging the BeagleBone Black), and extra points of failure.
* **Why discarded:** Every component in the current build runs natively on 5 V, so stepping AC → 12 V → 5 V is unnecessary conversion. 

---

### 3.4 Option 6 — 5 V 6 A (30 W) SMPS *(Discarded — Tight Margin)*

* **How it works:** Single regulated `5 V 6 A` switching power supply feeding all 7 loads directly.
* **Pros:** Handles normal running (~1.5 A) easily and stays within `4.8 A` continuous under the 80% rule; catches brief ~5.35 A peaks when paired with bulk capacitors and staggered servo moves (~50–100 ms apart).
* **Cons:**
  * Leaves only **~0.65 A** spare during worst-case simultaneous peaks—tight if adding sensors, OLEDs, or another servo later.
  * Branded industrial 5 V 6 A units often cost noticeably more than generic 5 V 10 A metal-box SMPS units.
* **Why discarded:** Workable for the bare 7-part list, but stepping up to 10 A gives nearly double the headroom for minimal extra cost.
---

### 3.5 Option 7 — 5 V 10 A (60 W) power Adapter *(Selected)*

* **How it works:** Single regulated `5 V 10 A` AC-to-DC switching power supply with screw terminals feeding separate **Logic** and **Servo** star branches at `5.0 V`.
* **Pros:**
  * Powers all 7 components natively at **5.0 V**—no buck converters or trigger boards needed.
  * Meets the **80% continuous rule (`8.0 A`)** easily and leaves **~4.65 A** of headroom above the ~5.35 A worst-case peak.
  * Metal-box SMPS units generally include **over-voltage, over-current, and short-circuit protection** plus screw terminals for clean star power and star ground wiring.
  * Keeps the power path simple with fewer failure points than multi-converter designs.
* **Trade-off accepted:** At `5.0 V`, the **MG995** produces roughly **20–25% less torque** than at `6.0 V`, which is still sufficient for light bench linkages (steering/throttle mockups).


---

## 4. Finalized System Wiring Diagram (5 V 10 A Star-Power & Star-Ground)

```mermaid
flowchart LR
    AC["AC Mains (100-240V AC)<br/>L / N / Earth"] --> SMPS["5V 10A (50W) Metal-Box SMPS<br/>Tune Output to 5.0V First"]

    SMPS -->|"V+ (5.0V)"| VBUS["5.0V Distribution Terminal"]
    SMPS -->|"COM (GND)"| GBUS["Common Star Ground Block"]

    subgraph LOGIC ["Logic Branch (Separate Wire Pairs)"]
        BBB["BeagleBone Black<br/>5.5x2.1mm Barrel Jack<br/>Typ ~0.50A / Peak ~1.50A"]
        ESP["ESP32-S3<br/>5V / USB Pin<br/>Typ ~0.15A / Peak ~0.50A"]
        STM1["STM32 #1 (NUCLEO-F103RB)<br/>5V / E5V + CAN Transceiver"]
        STM2["STM32 #2<br/>5V / VIN + CAN Transceiver"]
        STM3["STM32 #3<br/>5V / VIN + CAN Transceiver"]
    end

    subgraph SERVO ["Servo Branch (Short Wires, under 30 cm)"]
        FUSE["3A Inline Fuse"]
        CAPS["Local Decoupling<br/>1000uF 16V+ Electrolytic<br/>+ 100nF Ceramic Cap"]
        SG90["SG90 Micro Servo<br/>Typ ~0.20A / Stall ~0.65-0.80A"]
        MG995["MG995 Metal-Gear Servo<br/>Typ ~0.30A / Stall ~1.2-1.8A"]
    end

    VBUS --> BBB
    VBUS --> ESP
    VBUS --> STM1
    VBUS --> STM2
    VBUS --> STM3

    VBUS --> FUSE --> CAPS
    CAPS --> SG90
    CAPS --> MG995

    GBUS --- BBB
    GBUS --- ESP
    GBUS --- STM1
    GBUS --- STM2
    GBUS --- STM3
    GBUS --- CAPS
    GBUS --- SG90
    GBUS --- MG995

    STM1 -.->|"PWM Signal (Orange)"| SG90
    STM1 -.->|"PWM Signal (Orange)"| MG995
```

## 5. Key Wiring & Safety Rules

- **Verify voltage before connecting loads:** Measure the SMPS `V+` / `COM` terminals with a multimeter and set the trim pot to **5.0 V** before plugging in the BeagleBone Black (keep under 5.2 V; 6 V can damage its TPS2051 USB switch and PMIC).
- **Separate logic and servo branches:** Run dedicated wire pairs straight from the SMPS screw terminals to the servo rail—do not feed servo power through microcontroller pins or breadboard tracks.
- **Protect the servo branch:** Place a **3 A inline fuse** on the servo `+5 V` line so an accidental short cannot overheat thin jumper wires powered by a 10 A supply.
- **Suppress startup spikes locally:** Add a **1000 µF (16 V+) electrolytic capacitor** in parallel with a **100 nF ceramic capacitor** directly across the servo `+5 V` and `GND` pins, keeping servo leads short (under ~30 cm).
- **Single star ground:** Tie all `GND` returns together at the SMPS `COM` terminal block so servo motor return currents do not flow through MCU or CAN ground traces.
- **Stagger servo movement in firmware:** Offset simultaneous servo starts by ~50–100 ms to avoid overlapping peak spikes.
- **Do not raise the rail to 6.0 V:** Raising the SMPS trim pot to get extra MG995 torque risks damaging both the SG90 (6.0 V max) and the BeagleBone Black (5.25 V max).
