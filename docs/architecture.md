# Architecture

HackRF Edge adds evidence to receive acquisition without changing the RF
converter, ADC resolution, or default HackRF sample format.

## System view

```text
RF front end
     |
ADC / SGPIO sample path
     |
HackRF LPC43xx runtime
     +-- legacy USB C8 (default)
     |
     +-- opt-in Edge framed C8
             |
             +-- sequence and stream epoch
             +-- raw-input sample ticks
             +-- configuration and gain epochs
             +-- known-loss accounting and uncertainty
             +-- transition flags
                         |
                         v
                 strict host consumer

PortaPack Mayhem runtime
     |
Precision RX application + isolated baseband processing
     |
     +-- live receiver-health telemetry
     +-- bounded signed-C8 capture
     +-- PRX2 evidence sidecar
```

The HackRF USB runtime and PortaPack Mayhem runtime are related products, but
they are not active simultaneously in the same operating mode. A public
release must identify the exact matching source and artifacts for each.

## HackRF USB path

Edge USB is opt-in. Boot, reset, and ordinary receive retain legacy
headerless signed C8. A compatible host discovers Edge capability and
explicitly arms framed C8 for one receive activation.

Each framed activation reports:

- a stream epoch and frame sequence;
- device-relative raw-input ticks;
- configuration and gain epochs;
- cumulative known input loss;
- uncertainty when exact loss cannot be established; and
- flags for stream start, retune, configuration, gain, settling, and clock
  reset.

The host must treat discontinuity, an epoch change, uncertain loss, or an
abrupt partial frame as a boundary. It must not splice data across that
boundary and describe the result as continuous.

The normative contract is
[`spec/edge_wire_v1.md`](../spec/edge_wire_v1.md).

## PortaPack Precision RX path

Precision RX separates live display analysis from bounded SD capture:

- live telemetry is available at the application's listed rates;
- SD capture uses signed C8 at the explicitly supported capture rates;
- signal metrics are advisory and do not automatically change gain;
- capture accounting is preserved independently of the display; and
- every published capture pair has an explicit terminal outcome.

PRX2 records target length, terminal reason, byte accounting, capture loss
domains, continuity state, and recent telemetry. A structurally valid PRX2
file is not automatically a complete or zero-loss capture.

The normative contract is
[`spec/precision_rx_sidecar_v2.md`](../spec/precision_rx_sidecar_v2.md).

## Compatibility cohort

The Mayhem aggregate, baseband images, and removable applications form one
compatibility cohort. A public installer must verify and deploy the complete
cohort. Copying only the Precision RX application onto an unrelated Mayhem
installation is not supported.

## Host boundary

Host software has three responsibilities:

1. negotiate a representation explicitly;
2. preserve continuity and receiver-state boundaries; and
3. fail closed when identity, format, accounting, or integrity is unknown.

Public component repositories are linked and pinned by each release manifest.
The first published cohort is recorded in
[`v0.1.0-alpha.1.json`](../manifests/v0.1.0-alpha.1.json). A design
description or moving branch is not an installable distribution.

## Trust boundary

Edge evidence helps determine whether acquisition was internally continuous
and accounted. It does not authenticate RF origin, establish UTC, calibrate
the oscillator, or prevent a party with physical access from replacing
firmware or capture files.
