# RF and hardware safety

HackRF Edge changes software behavior; it does not remove the electrical,
radio, or recovery limits of the underlying hardware.

## Receive-only qualification

P16 qualification was receive-only. Edge adds no transmit feature, but the
underlying HackRF and Mayhem firmware families contain transmit capabilities
outside the qualified workflow.

Do not interpret this project's receive qualification as permission to
transmit. Comply with applicable spectrum, power, licensing, and
interference rules in your jurisdiction.

## Antenna bias

Antenna bias can place DC power on the antenna connector. Leave it off unless:

- the connected device explicitly requires bias power;
- its voltage and current requirements match the hardware;
- every intervening filter, splitter, amplifier, and instrument is
  DC-compatible; and
- the active procedure intentionally enables it.

P16's qualified final state had antenna bias off.

## RF input

Observe the published input limits for the exact HackRF revision. Use
attenuation and DC blocking where appropriate. Do not connect an unknown or
high-power transmitter directly to the receiver input.

Firmware cannot protect the RF front end from excessive power, static
discharge, or an incompatible powered accessory.

## Firmware and power

- Verify the target, image role, length, and checksum before any write.
- Use stable power and a reliable data cable.
- Avoid hubs or adapters that disconnect under load.
- Do not remove power during an active persistent write.
- Retain a known stock-recovery path before testing an experimental image.
- Stop after a verification mismatch rather than repeatedly reflashing.

## Capture interpretation

A clean continuity result means the recorded acquisition satisfied defined
accounting checks. It does not prove:

- the RF signal's origin;
- absolute amplitude or frequency accuracy;
- UTC alignment;
- legal authority to monitor a signal; or
- absence of malicious capture replacement.

Respect privacy and communications law. Share the minimum evidence necessary
to reproduce a software problem.
