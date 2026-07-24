# P16 (`prxq0016`) qualification record

## Status

| Field | Value |
| --- | --- |
| Qualification result | `PASS_WITH_PROCEDURAL_ERRATUM` |
| Qualified-package status | Retained private evidence; distribution not authorized |
| Public distribution | `v0.1.0-alpha.1` separately reviewed and authorized |
| Qualification mode | Receive-only |
| Hardware scope | One regular pre-r6/MAX2837 HackRF One with PortaPack H2+ |

P16 is a technically meaningful experimental candidate. The qualified
private package remains evidence and does not itself authorize
redistribution. A separate distribution review established public source
pins, artifact checksums, corresponding source, installation and recovery
instructions, and explicit authority for
[`v0.1.0-alpha.1`](../../docs/releases/v0.1.0-alpha.1.md).

## Public result

| Check | Observed |
| --- | ---: |
| Required rate transitions | 246/246 |
| Round trips | 20/20 |
| 20 MS/s soak | 600.861338 seconds |
| Transition failures | 0 |
| Queue drops | 0 |
| Missed DMA notifications | 0 |
| Reuse, error, and boundary drops | 0 |
| Persistent Mayhem aggregate | Exact 1 MiB readback match |
| Final antenna-bias state | Off |

The candidate combined:

- custom HackRF USB firmware with opt-in Edge framed C8;
- custom Mayhem firmware and a compatibility-bound app cohort;
- Precision RX and the PRX2 evidence sidecar;
- strict host decoding and control contracts; and
- recovery and fail-closed qualification gates.

## Standalone SD outcome

The standalone-SD trial ended `CARD SLOW` with terminal reason
`storage_pressure`. Strict accounting established a clean
9,187,328-complex-sample prefix:

- offered bytes equaled written bytes;
- DMA, capture FIFO, and file-loss counts were zero;
- no reports were missing; and
- continuity contained only permitted capture-boundary state.

The files are valid clean-prefix evidence. They are not a completed
standalone capture and do not establish broad SD-card performance.

See [errata-e2.md](errata-e2.md) for the procedural correction.

## Limits

P16 does not establish:

- support for additional HackRF or PortaPack revisions;
- HackRF Pro support;
- broad SD-card compatibility;
- calibrated sensitivity, amplitude, oscillator, frequency, or UTC accuracy;
- performance relative to a second receiver;
- a passive-radar system from one receiver;
- automatic signal identification;
- a general-purpose public USB recorder; or
- a new transmit feature.

The result applies to one device and one card. It is not a statistical
reliability study.

## Public evidence boundary

This public record intentionally omits device identity, personal paths, raw
captures, recovery images, and private runbooks. It reports aggregate,
reviewed outcomes without pretending that unavailable private evidence is
independently reproducible from this repository.

The qualification method is described in
[docs/qualification-method.md](../../docs/qualification-method.md).
The same public result is available as
[machine-readable JSON](summary.json); its component publication boundary is
recorded in the
[`prxq0016` candidate manifest](../../manifests/prxq0016-candidate.json).
The separate public distribution is authorized by the
[`v0.1.0-alpha.1` release manifest](../../manifests/v0.1.0-alpha.1.json).
