# Recovery boundary

Recovery must be planned before a firmware write. A retry is not a recovery
plan.

This document states public invariants rather than device-specific button
sequences. Follow only the procedure and images supplied by an authorized
release for the exact hardware.

## Before experimentation

- Record the board revision and RF front-end family without publishing the
  device serial.
- Obtain stock firmware from its authoritative upstream source.
- Verify all recovery-artifact checksums.
- Understand how to enter the hardware's ROM DFU mode independently of the
  installed application firmware.
- Retain the correct cable, host tools, and a stable power source.
- Back up user data and SD content separately.

## Stop conditions

Stop writes and preserve the observed state if:

- more than one target is visible;
- the board, flash geometry, or current mode is uncertain;
- an artifact hash or length differs;
- USB disconnects at an unexpected phase;
- write/readback verification fails;
- the aggregate and application cohort do not match;
- the unit repeatedly faults after boot; or
- antenna-bias state cannot be established.

Repeatedly applying the same write after an unexplained mismatch can destroy
useful diagnostic evidence.

## Recovery layers

1. **Application recovery** — replace the complete matching removable-app
   cohort; never repair only one app across a compatibility mismatch.
2. **Mayhem aggregate recovery** — restore a verified aggregate using the
   mode and format intended for persistent flash.
3. **HackRF USB recovery** — use ROM DFU with a verified DFU container
   intended for that target. A raw RAM `.bin` is not a substitute.
4. **Stock restoration** — restore the authoritative upstream firmware and
   verify identity and normal operation before additional experimentation.

If a release cannot supply these boundaries, it is not ready to recommend
installation.

## Preserve evidence

Keep the exact terminal message, tool exit status, artifact checksum, public
commit, and sanitized USB mode. Do not rename partial or failed capture files
to successful names.

Do not post device serials, personal paths, raw captures, recovery images, or
private logs in a public issue. See [SUPPORT.md](../SUPPORT.md) for a safe
report and [SECURITY.md](../SECURITY.md) for sensitive failures.
