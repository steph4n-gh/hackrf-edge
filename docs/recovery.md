# Recovery

Plan and verify recovery before installing HackRF Edge. A retry is not a
recovery plan.

## Pinned stock baseline

The public recovery baseline for the documented regular HackRF One +
PortaPack H2+ path is official PortaPack Mayhem `v2.4.0`. Do not substitute a
moving `latest` download.

| Official upstream asset | Bytes | SHA-256 |
| --- | ---: | --- |
| [`OCI_hackrf_mayhem_v2.4.0.ppfw.tar`](https://github.com/portapack-mayhem/mayhem-firmware/releases/download/v2.4.0/OCI_hackrf_mayhem_v2.4.0.ppfw.tar) | 2,560,000 | `01217eb8e933a1cbc7fbf9a297316304b12a5cf5c1e9788a8be4a8e8acb65329` |
| [`FIRMWARE_mayhem_v2.4.0.zip`](https://github.com/portapack-mayhem/mayhem-firmware/releases/download/v2.4.0/FIRMWARE_mayhem_v2.4.0.zip) | 8,434,462 | `62cb7f579423ae64414c70548361dd239a4afc7adbd288ae41fbbbfa14be96bd` |

The regular-HackRF files inside the verified firmware ZIP are:

| Extracted file | Bytes | SHA-256 |
| --- | ---: | --- |
| `firmware/firmware_hackrf.bin` | 1,048,576 | `5b06461c411f0d8f1f12fc1506fd9d6db5b2cecd9590281ea18dbb960ba13ec2` |
| `firmware/hackrf_usb.bin` | 49,032 | `a821e886b9b0185d3ef6aafa97da38174ac6934b366c341ff0755aac209197ec` |
| `firmware/hackrf_usb.dfu` | 49,096 | `8a45403d9e8b68cef4c90ccc9c5cb4dd5e31c905ef8bfe89ad669ad2c0945eca` |

Use only the regular-HackRF files above. The same archive contains images for
other hardware that are not interchangeable.

The authoritative procedures remain the
[Mayhem update guide](https://github.com/portapack-mayhem/mayhem-firmware/wiki/Update-firmware)
and
[HackRF firmware update documentation](https://hackrf.readthedocs.io/en/latest/updating_firmware.html).
The pins above prevent those procedures from silently selecting a newer
artifact.

## Before experimentation

- Download the two pinned stock assets and verify their hashes.
- Record the board revision and RF-front-end family without publishing the
  device serial.
- Prove that ROM DFU can be entered independently of application firmware.
- Retain the correct cable, host tools, and stable power.
- Back up user data and the complete SD-card contents separately.
- Keep antenna bias off.

## Stop conditions

Stop writes and preserve the observed state if:

- more than one target is visible;
- the board, flash geometry, or current USB mode is uncertain;
- an artifact hash, length, or role differs;
- USB disconnects at an unexpected phase;
- write/readback verification fails;
- the aggregate and application cohort do not match;
- the unit repeatedly faults after boot; or
- antenna-bias state cannot be established.

Repeatedly applying the same write after an unexplained mismatch can destroy
useful diagnostic evidence.

## Recovery order

1. **Application cohort** — if Edge boots and Flash Utility is available,
   apply the pinned stock `.ppfw.tar` using the same clean-`APPS` procedure as
   installation. Never merge old and new app directories.
2. **Mayhem aggregate** — if HackRF mode is available, extract the verified
   firmware ZIP and follow the upstream `hackrf_spiflash` procedure with
   `firmware/firmware_hackrf.bin`. It must be exactly 1 MiB and match the hash
   above.
3. **ROM DFU** — if application and HackRF modes are unavailable, enter ROM
   DFU and follow the upstream procedure with the verified
   `firmware/hackrf_usb.dfu`. This loads a stock HackRF runtime; it does not by
   itself restore the persistent Mayhem aggregate.
4. **Persistent stock restore** — after the verified DFU runtime enumerates
   in HackRF mode, write the pinned 1 MiB `firmware_hackrf.bin` using the
   upstream procedure.
5. **Verify stock** — reboot, confirm Mayhem `v2.4.0` and normal
   HackRF/PortaPack operation, install the complete matching stock app cohort,
   and confirm antenna bias is off.

The Edge `.bin` is not a DFU container. The alpha release intentionally ships
no loose DFU image. Do not extract a developer DFU or RAM binary from the
source build and treat it as a supported recovery artifact.

## Preserve a useful report

Keep the exact terminal message, tool exit status, public artifact checksum,
public commit, and sanitized USB mode. Do not rename partial or failed
capture files to successful names.

Do not post device serials, personal paths, raw captures, recovery images, or
private logs in a public issue. Use the
[hardware report form](https://github.com/steph4n-gh/hackrf-edge/issues/new?template=hardware-report.yml)
for a sanitized report and [SECURITY.md](../SECURITY.md) for sensitive
failures.
