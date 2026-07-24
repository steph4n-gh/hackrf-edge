# Installing v0.1.0-alpha.1

HackRF Edge `v0.1.0-alpha.1` is an authorized experimental package for one
narrow target: a regular pre-r6/MAX2837 HackRF One with PortaPack H2+. It is
not a general-purpose installer and does not detect every incompatible clone
or board revision for you.

If the hardware identity or recovery path is uncertain, stop before writing.

## Before installation

1. Read [hardware support](hardware-support.md),
   [recovery](recovery.md), and [safety](safety.md).
2. Confirm the target is a regular pre-r6/MAX2837 HackRF One with PortaPack
   H2+. Do not use this alpha on HackRF r6, HackRF Pro, or another PortaPack
   variant.
3. Start from official Mayhem `v2.4.0` on the regular HackRF target. That is
   the pinned prerequisite for this offline `.ppfw.tar` path. If the device is
   on another version or does not show a tar-capable **Flash Utility**, first
   restore the exact `v2.4.0` baseline in [recovery](recovery.md).
4. Prove that you can enter ROM DFU independently of the installed firmware.
5. Back up the microSD card and use a stable USB cable and power source.
6. Ensure only the intended HackRF is connected and leave antenna bias off.

## Download and verify

Download these assets from the
[`v0.1.0-alpha.1` GitHub release](https://github.com/steph4n-gh/hackrf-edge/releases/tag/v0.1.0-alpha.1):

- `hackrf-edge-v0.1.0-alpha.1.ppfw.tar`;
- `hackrf-edge-v0.1.0-alpha.1.bin`;
- `hackrf-edge-v0.1.0-alpha.1-source.tar.gz`; and
- `SHA256SUMS`.

From their download directory, verify all three inventoried assets with the
command for your host:

```sh
# macOS
shasum -a 256 -c SHA256SUMS

# Linux
sha256sum -c SHA256SUMS
```

All three lines must report `OK`. Also confirm that the `.bin` is exactly
1,048,576 bytes. The
[release manifest](../manifests/v0.1.0-alpha.1.json) is authoritative for
names, roles, sizes, hashes, and source commits.

## Preferred PortaPack installation

The `.ppfw.tar` is the preferred package because it keeps the Mayhem
aggregate and all removable applications in one compatibility cohort.

The Flash Utility overwrites files named by the archive, but it does not
remove unrelated stale apps. A merge into an existing `APPS` directory is not
a complete-cohort install.

1. Power the PortaPack off and insert the fully backed-up FAT32 microSD card
   in a computer.
2. Move the existing root `APPS` directory to a uniquely named backup
   directory on the card, or move it off the card. Do not leave an `APPS`
   directory in place. Likewise, move the existing `FIRMWARE` directory aside
   and create a new empty `FIRMWARE` directory.
3. Copy the unopened
   `hackrf-edge-v0.1.0-alpha.1.ppfw.tar` file into the card's `FIRMWARE`
   directory. Do not extract or rename it.
4. Eject the card cleanly, install it in the PortaPack, and boot Mayhem
   `v2.4.0`.
5. Open
   [**Utilities > Flash Utility**](https://github.com/portapack-mayhem/mayhem-firmware/wiki/Flash-Utility).
6. Select the exact `hackrf-edge-v0.1.0-alpha.1.ppfw.tar` entry, confirm once,
   and do not disconnect power while it unpacks and writes. The device should
   restart itself.
7. If the archive does not appear, validation fails, the write reports an
   error, or the device does not restart, stop and use the recovery procedure.
   Do not work around the failure by copying one app or flashing a loose image.

The archive creates a new `APPS` directory containing exactly 94 removable
applications. It contains:

- `FIRMWARE/portapack-mayhem_prxq0016.bin`, SHA-256
  `e45295c31dcc08b5008b3abc92d3ce2da2254883b14292341f57da56a654884d`;
  and
- the complete matching `APPS` cohort, including `precision_rx.ppma`,
  SHA-256
  `f6d931aab050ac57811db1004baef479ab3bdea40f9ae053bbdb4ef360ae9cfc`.

Do not replace the Precision RX app independently. Keep the old app backup
until Edge has booted and recovery has been verified; never merge it back into
the new `APPS` directory.

## First-boot checks

Before connecting RF equipment or starting capture:

1. confirm the splash build is `prxq0016`;
2. reach the main menu without a fault;
3. open Precision RX and confirm its sample-rate selections advance with
   zero loss counters while idle;
4. return to the main menu cleanly; and
5. confirm antenna bias remains off.

A first-boot check is not a new qualification result. Report any mismatch and
restore stock before experimenting further.

## Aggregate-only expert path

`hackrf-edge-v0.1.0-alpha.1.bin` is the exact persistent 1 MiB aggregate for
the qualified flash geometry. It exists for an independently reviewed
persistent-flash or recovery workflow. It is not a ROM-DFU container and must
not be passed to a DFU command.

Use it only when you can independently establish the exact board, flash
geometry, image role, target count, write range, and readback verification.
The public alpha does not provide an automated host flasher. For ordinary
PortaPack evaluation, use the `.ppfw.tar` procedure above.

## Image-role warning

The matching custom HackRF USB runtime is already embedded in the aggregate.
No loose DFU, RAM image, baseband image, or standalone Precision RX app is
part of this release. Images from build directories or unofficial mirrors
are not substitutes for a manifest-listed asset.

The complete Mayhem cohort retains upstream transmit applications. They are
present for compatibility, but they are outside the receive-only P16
qualification. This release does not authorize transmission; follow local law
and the upstream safety controls.
