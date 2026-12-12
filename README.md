# robo2024-linefollower

Line-following robots built by the **SPŠ techniky a dizajnu Poprad** team for **ROBO 2024** in Plzeň (Pilsen Region, March 2024).
Arduino on ESP32, PID control and QTR reflectance sensors, plus the custom PCB designed in EasyEDA.

PCB on OSHWLab: [linefollower-robo2024](https://oshwlab.com/rigopeter11/linefollower)  
Successor: [linefollower-ROBO2025](https://github.com/PeterLinuxOSS/linefollower-ROBO2025)

![Robot #11 at ROBO 2024](docs/img/robot-11-front.jpg)

## The robots

Our school entered two robots:

| # | Team | Photos |
|---|---|---|
| 11 | Peter Rigo, Martin Jucha | [front](docs/img/robot-11-front.jpg) · [top](docs/img/robot-11-top.jpg) · [side](docs/img/robot-11-side.jpg) |
| 15 | Peter Janiček, Matej Mikita | [front](docs/img/robot-15-front.jpg) · [close-up](docs/img/robot-15-closeup.jpg) · [top](docs/img/robot-15-top.jpg) · [side](docs/img/robot-15-side.jpg) |

| #11 | #15 |
|---|---|
| ![#11](docs/img/robot-11-side.jpg) | ![#15](docs/img/robot-15-side.jpg) |

## PCB

![PCB 3D render](docs/img/pcb-3d.png)

| Top (rendered from Gerber) | Bottom (rendered from Gerber) |
|---|---|
| ![top](docs/img/pcb-top.png) | ![bottom](docs/img/pcb-bottom.png) |

- 58 × 95 mm, 2 layers, all through-hole
- ESP32 DevKit (30 pin) plugs onto the board
- 11-pin header for the QTR line sensor bar
- 7-pin colour sensor header
- 1 DC motor through an FQP30N06L low-side MOSFET with a 1N4007 flyback diode
- steering servo header
- XT30 battery input and a Mini360 buck converter for 5 V
- ARGB LED, button and reset headers

Silkscreen credits: developer Peter Rigo · designers Martin Jucha, Matej Mikita · technic Peter Janiček.

The 3D images and the top and bottom views are renders, not photos. The robot pictures are real photos from the event.

## Files

| File | What |
|---|---|
| `hardware/robo2024-linefollower.epro` | EasyEDA Pro project (`linefollower`) |
| `hardware/robo2024-linefollower-gerber.zip` | Gerber files, ready for JLCPCB |
| `hardware/BOM.tsv` | bill of materials |
| `hardware/pick-and-place.tsv` | component positions |
| `hardware/schematic.pdf` | schematic ([PNG](docs/img/schematic.png)) |
| `linefollow1-auto/`, `linefollow2-auto/`, `linefollower/`, … | Arduino sketches (PID, QTR, colour sensor) |

## License

Hardware is published on OSHWLab under CERN-OHL-P-2.0.
