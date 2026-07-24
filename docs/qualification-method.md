# Qualification method

HackRF Edge separates deterministic software verification, hardware
qualification, and public release authorization. Passing one layer does not
silently satisfy another.

## 1. Source and protocol checks

Source checks cover:

- strict parsing of valid, malformed, truncated, and trailing data;
- overflow-safe wire accounting;
- C ABI size and offset assertions;
- configuration and compatibility invariants;
- failure and timeout behavior;
- recovery-state handling; and
- privacy, license, and public-tree policy.

Protocol checks are deterministic and must not require attached hardware.

## 2. Reproducible build check

The candidate firmware is built in two isolated lanes from the same pinned
source and toolchain. Mapped outputs must be byte-identical.

A retained private build environment can establish candidate reproducibility,
but it does not establish public reproducibility. A public release must
provide an immutable, obtainable build environment or a complete
reconstruction recipe.

## 3. Artifact and cohort verification

Qualification binds:

- the HackRF USB firmware;
- the Mayhem aggregate;
- baseband and application images;
- the complete removable-app cohort;
- host validation tools; and
- corresponding source.

An application is not qualified independently of its matching aggregate and
cohort.

## 4. Hardware-in-the-loop exercise

The hardware procedure verifies:

- expected candidate identity;
- supported rate transitions and round trips;
- a sustained high-rate soak;
- transition, queue, DMA, reuse, error, and boundary counters;
- fail-closed behavior after an unexpected condition; and
- a safe final antenna-bias state.

The public P16 result completed 246 rate transitions, 20 round trips, and a
600.861338-second 20 MS/s soak with zero final loss/error counters.

## 5. Persistence

Persistent installation is verified by reading back the complete aggregate
and comparing its length and cryptographic digest with the qualified
candidate. A boot splash or version string is not enough.

## 6. Capture outcomes

Precision RX distinguishes:

- `SAVED` — exact target reached, subject to strict decode;
- `CARD SLOW` — storage-limited prefix;
- `STOPPED` — manual, nonqualifying prefix; and
- `LOSS` or error — terminal failure.

Structural validity, clean-prefix acceptance, and full zero-loss
qualification are separate predicates.

P16's standalone trial produced a clean storage-limited prefix. That result is
useful evidence but is not full standalone-SD success.

## 7. Adjudication and errata

A qualification result is derived from immutable candidate evidence. A
procedural error may be corrected with a separately reviewed erratum that
does not rewrite firmware, captures, or the original record.

P16's E2 erratum corrected an overly strict interpretation of a benign
capture-boundary flag. See
[qualification/prxq0016/errata-e2.md](../qualification/prxq0016/errata-e2.md).

## 8. Scope and promotion

Every conclusion states its board count, card count, RF/calibration boundary,
and missing comparisons. New community reports extend the evidence set but do
not automatically broaden project support.

Finally, qualification does not authorize distribution. A public release
also needs exact public source pins, license compliance, recovery material,
portable installation guidance, checksums, and explicit maintainer approval.
