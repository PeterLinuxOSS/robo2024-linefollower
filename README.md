# robo2024-linefollower

Line-follower roboty 2024 — Arduino, PID regulácia, QTR senzory.
Tím SPŠ Poprad. Nástupca: [linefollower-ROBO2025](https://github.com/PeterLinuxOSS/linefollower-ROBO2025).

> Súkromný archív pre osobné použitie.

![DPS 3D](docs/img/pcb-3d.png)

| Vrch (z Gerberov) | Spodok (z Gerberov) |
|---|---|
| ![vrch](docs/img/pcb-top.png) | ![spodok](docs/img/pcb-bottom.png) |

## DPS

- 58 × 95 mm, 2 vrstvy, všetko THT
- ESP32 DevKit (30 pin) zasunutý na doske
- 1 motor cez MOSFET FQP30N06L + dióda 1N4007
- 1 servo na riadenie
- konektor na lištu čiarových senzorov (11 pin)
- farebný senzor (7 pin)
- XT30 batéria → Mini360 menič na 5 V
- ARGB LED, tlačidlo, reset

## Súbory

| Súbor | Čo |
|---|---|
| `hardware/robo2024-linefollower.epro` | projekt EasyEDA Pro (`linefollower`) |
| `hardware/robo2024-linefollower-gerber.zip` | Gerber pre JLCPCB |
| `hardware/BOM.tsv` | súčiastky |
| `hardware/pick-and-place.tsv` | pozície súčiastok |
| `hardware/schematic.pdf` | schéma |
| `linefollow1-auto/` … | Arduino skice (PID, QTR, farebný senzor) |

Schéma: [hardware/schematic.pdf](hardware/schematic.pdf)
