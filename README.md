
# 80cm 3D-Printed F-35 EDF RC Jet

An 80cm wingspan 3D-printed F-35 RC fighter jet powered by a **50mm 4300KV EDF** with a **60A ESC** and **4S LiPo (~1300–1500mAh)** battery. The design integrates **retractable landing gear**, a **servo-actuated internal ventral payload bay** for releasing lightweight 3D-printed pods, and **ESP32-S3 + MPU-6050** flight stabilization driving **8x SG90 micro servos**.
![80cm 3D-Printed F-35 EDF RC Jet](Images/1796625292873.jpg)
![80cm 3D-Printed F-35 EDF RC Jet on Landing Gear](Images/1796626345950.jpg)

## Key Features & Architecture
- **Airframe:** ~80cm 3D-printed F-35 geometry printed with `PLA+ / LW-PLA` filament.
- **Propulsion:** 50mm 2627-4300KV EDF paired with a 60A ESC (XT60) and 4S LiPo battery.
- **Mechanical Systems:** Retractable landing gear frames and an internal payload bay door/release mechanism.
- **Avionics & Stabilization:** ESP32-S3 microcontroller reading orientation data from an MPU-6050 (GY-521) module to assist stabilization and control 8x SG90 9g micro servos via an RC transmitter & receiver link.

## Repository Structure
- `README.md` — Project overview, architecture, wiring notes, and Bill of Materials.
- `BOM.csv` — Complete Bill of Materials with quantities, prices, and links.
- `JOURNAL.md` — Engineering progress log with images per entry.
- `CAD/` — Full assembly `.STEP` file (including electronics) and source CAD files.
- `Firmware/` — ESP32-S3 control and MPU-6050 stabilization firmware.
- `Images/` — Model renders, wiring diagram, and journal images.

## Electronics & Wiring Overview (No Custom PCB)
This build uses off-the-shelf modules wired cleanly without a custom-fabricated PCB:
- **4S LiPo Battery** → **60A ESC (XT60)** → powers the **50mm 4300KV EDF motor** and provides regulated **BEC 5V** power for servos/logic (or separate regulated 5V rail as needed).
- **MPU-6050 (GY-521)** → connected to **ESP32-S3** over **I2C** (`SDA`, `SCL`, `VCC`, `GND`).
- **8x SG90 Micro Servos** → PWM signal pins driven by **ESP32-S3** (control surfaces, retractable gear, and payload bay mechanism), with shared common ground (`GND`).
- **RC Receiver** → connected to **ESP32-S3** for pilot command input (throttle/mode/gear/payload/control).

> Note: Replace `Images/full-model-render.png` and `Images/wiring-diagram.png` with your actual image paths once uploaded to the `Images/` folder.

## Bill of Materials (Summary)
See `BOM.csv` in the root directory for exact quantities, prices, shipping, and links.
