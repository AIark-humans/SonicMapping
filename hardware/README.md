# Scanner hardware

The HC-SR04 mounts to an SG90 servo over a 3D-printed base. An Arduino Uno R3 reads the sensor and drives the servo, with the signal and power connections routed through a breadboard.

## Schematic and pin assignments

[![KiCad schematic for the ultrasonic scanner](kicad/circuit-schematic.png)](kicad/circuit-schematic.png)

| Signal | Arduino Uno pin |
| --- | --- |
| HC-SR04 Trig | D10 |
| HC-SR04 Echo | D11 |
| SG90 pulse-width modulation (PWM) | D5 |

The schematic shows two 220 µF decoupling capacitors. Open the [KiCad project](kicad/CircuitDiagram.kicad_pro) and its [schematic](kicad/CircuitDiagram.kicad_sch) in KiCad 10. The [project symbol table](kicad/sym-lib-table) resolves the [custom HC-SR04 symbol](kicad/MappingLibrary.kicad_sym) from the same folder.

## Build photos

| Scanner assembly | Controller and breadboard |
| --- | --- |
| <a href="photos/scanner-assembly.jpg"><img src="photos/scanner-assembly.jpg" alt="Assembled scanner with the mounted sensor, breadboard, and Arduino" width="280"></a> | <a href="photos/controller-and-breadboard.jpg"><img src="photos/controller-and-breadboard.jpg" alt="Arduino Uno and overall breadboard wiring" width="280"></a> |
| **Capacitor wiring** | **Arduino pin connections** |
| <a href="photos/capacitor-wiring.jpg"><img src="photos/capacitor-wiring.jpg" alt="Close-up of the capacitors and breadboard power connections" width="280"></a> | <a href="photos/controller-connections.jpg"><img src="photos/controller-connections.jpg" alt="Close-up of jumper wires at the Arduino headers" width="280"></a> |

## Printable mounts

- [HC-SR04 mount for the SG90](cad/HC-SR04_SG90_Mount.stl)
- [Extended SG90 base](cad/SG90_Mount_Extended_Base.stl)
