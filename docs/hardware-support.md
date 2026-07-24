# Hardware support for v0.1.0-alpha.1

HackRF Edge currently has a qualification result for one hardware
configuration, not a broad support matrix.

## Qualified evidence scope

| Component | Public evidence |
| --- | --- |
| HackRF | One regular pre-r6/MAX2837 HackRF One |
| PortaPack | One PortaPack H2+ |
| SD media | One card; no broad media claim |
| Receiver count | One |
| Qualification mode | Receive-only |
| RF calibration | None |

`PASS_WITH_PROCEDURAL_ERRATUM` means the tested candidate passed the defined
checks on that target subject to the published E2 correction. It does not
mean every unit of the same model will behave identically.

## Status vocabulary

- **Qualified** — project-reviewed evidence exists for the exact named
  configuration and procedure.
- **Community observed** — a sanitized report exists, but the project has not
  reproduced or promoted it.
- **Unsupported/unknown** — no claim is made. This does not necessarily mean
  the configuration cannot work.

## Current matrix

| Configuration | Status |
| --- | --- |
| Regular pre-r6/MAX2837 HackRF One + PortaPack H2+ matching the P16 scope | Qualified on one unit; `v0.1.0-alpha.1` experimental release |
| Additional pre-r6 HackRF One or H2+ units | Unsupported until independently tested |
| HackRF One r6 or another RF front end | Unsupported |
| HackRF Pro | Unsupported |
| Other PortaPack variants or clones | Unsupported |
| Broad SD-card models, capacities, or filesystems | Unsupported |
| Two-receiver synchronized operation | Not evaluated |

No claim is made for RF sensitivity, dynamic range, absolute frequency,
oscillator stability, UTC accuracy, or performance relative to another
receiver.

## Contributing a hardware report

Use the hardware-report issue form and include:

- public candidate, commit, and artifact checksum;
- board revision and RF front-end family;
- PortaPack model;
- SD make, model, capacity, filesystem, and allocation-unit size when used;
- rate, duration, and exact terminal state;
- loss/error counters and strict-decoder result; and
- recovery outcome.

Do not include a device serial, volume UUID, personal path, raw capture, or
private evidence. A maintainer may ask for additional information through an
appropriate private channel.

Hardware status changes only through a reviewed project decision. A single
issue does not silently expand this table.
