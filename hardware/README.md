# Scanner hardware

The HC-SR04 mounts to an SG90 servo over a 3D-printed base. An Arduino Uno R3 reads the sensor and drives the servo, with the signal and power connections routed through a breadboard.

## Schematic and pin assignments

<p align="center">
  <a href="kicad/circuit-schematic.png"><img src="kicad/circuit-schematic.png" alt="KiCad schematic for the ultrasonic scanner" width="640"></a>
</p>

| Signal | Arduino Uno pin |
| --- | --- |
| HC-SR04 Trig | D10 |
| HC-SR04 Echo | D11 |
| SG90 pulse-width modulation (PWM) | D5 |

The schematic shows two 220 µF decoupling capacitors. Open the [KiCad project](kicad/CircuitDiagram.kicad_pro) and its [schematic](kicad/CircuitDiagram.kicad_sch) in KiCad 10. The [project symbol table](kicad/sym-lib-table) resolves the [custom HC-SR04 symbol](kicad/MappingLibrary.kicad_sym) from the same folder.

## Build photos

<p align="center">
  <a href="photos/scanner-assembly.jpg"><img src="photos/scanner-assembly.jpg" alt="Assembled scanner with the mounted sensor, breadboard, and Arduino" width="640"></a>
  <br>
  <strong>Scanner assembly</strong>
</p>

<p align="center">
  <a href="photos/controller-and-breadboard.jpg"><img src="photos/controller-and-breadboard.jpg" alt="Arduino Uno and overall breadboard wiring" width="640"></a>
  <br>
  <strong>Controller and breadboard</strong>
</p>

<p align="center">
  <a href="photos/capacitor-wiring.jpg"><img src="photos/capacitor-wiring.jpg" alt="Close-up of the capacitors and breadboard power connections" width="640"></a>
  <br>
  <strong>Capacitor wiring</strong>
</p>

<p align="center">
  <a href="photos/controller-connections.jpg"><img src="photos/controller-connections.jpg" alt="Close-up of jumper wires at the Arduino headers" width="640"></a>
  <br>
  <strong>Arduino pin connections</strong>
</p>

## Printable mounts

- [HC-SR04 mount for the SG90](cad/HC-SR04_SG90_Mount.stl)
- [Extended SG90 base](cad/SG90_Mount_Extended_Base.stl)

## Nano carrier board

The rev 1.0 draft is a 60 × 61 mm, two-layer carrier. Open the
[project](kicad/UltraSonicMappingPCB/UltraSonicMappingPCB.kicad_pro) in KiCad 10. Use the
[schematic PDF](kicad/UltraSonicMappingPCB/schematic.pdf) to trace connections and the
[top-side board preview](kicad/UltraSonicMappingPCB/pcb-top.png) to locate the connectors.

| Reference | Connection | Pin assignments |
| --- | --- | --- |
| J1 | HC-SR04 sensor | 1 = 5 V, 2 = TRIG (D10), 3 = ECHO (D11), 4 = GND |
| M1 | SG90 servo | 1 = PWM (D5), 2 = 5 V, 3 = GND |
| J2 | External 5 V buck-boost regulator | 1 = VIN, 2 = GND, 3 = VOUT (5 V) |
| J3 | Four-AA battery holder | 1 = battery negative, 2 = battery positive |
| SW1 | External power switch | 1 = battery positive, 2 = input to D1 |
| JP1 | Nano supply jumper | 1 = regulated 5 V, 2 = Nano 5 V |

Fit the Arduino Nano v3.x module at A1 with its USB connector aligned with the outline marked `USB`. For battery operation, close JP1 with a 2.54 mm shunt to connect the regulated supply to the Nano. For USB-only programming, open JP1 and disconnect peripherals that would otherwise be unpowered.

D3 indicates power on the regulated 5 V rail. The D2 scan LED is wired to D7 and requires firmware control.

KiCad 10.0.8 reports library warnings for the schematic's cached `PWR_FLAG` and `+5V` symbols.
