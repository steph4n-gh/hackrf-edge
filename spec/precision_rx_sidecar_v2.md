# Precision RX sidecar v2

Status: frozen public protocol definition.

PRX2 is the sidecar version identified by the public, metadata-only
`prxq0016` qualification summary. That summary does not publish capture
payloads or grant firmware-distribution authority.

The PortaPack Precision RX application writes raw interleaved signed C8 and a
same-stem `.PRX` evidence sidecar. PRX2 adds an explicit terminal reason and
exact capture target to PRX1 while preserving the existing accounting,
telemetry-record, and CRC contracts.

The normative field order and byte offsets are in
[`reference/include/precision_rx_sidecar_v2.h`](../reference/include/precision_rx_sidecar_v2.h).

## Encoding and integrity

- All integers are little-endian.
- `magic` is `PRX2` (`0x32585250` as a little-endian integer).
- `version` is 2, `header_bytes` is 216, and `record_bytes` is 104.
- `retained_record_capacity` is 16.
- Exact length is `216 + retained_record_count * 104`, at most 1,880 bytes.
- `sample_format` 1 is interleaved signed C8: I then Q, two bytes per complex
  sample.
- CRCs use CRC-32C/Castagnoli, reflected polynomial `0x82f63b78`, initial
  value `0xffffffff`, and final XOR `0xffffffff`.
- `header_crc32c` covers all 216 header bytes with bytes 212–215 zeroed.
- `records_crc32c` covers the concatenated retained records in file order. The
  CRC of an empty record region is zero.

Consumers must reject unknown versions or terminal reasons, inconsistent
sizes, invalid CRCs, impossible accounting, truncated input, and trailing
bytes.

## Header evolution from PRX1

Offsets 0–199 are identical to PRX1 through
`valid_carrier_report_count`. PRX2 replaces the two trailing CRC words with
four words:

| Offset | Type | Field |
| ---: | --- | --- |
| 200 | `uint32_t` | `terminal_reason` |
| 204 | `uint32_t` | `capture_target_input_samples` |
| 208 | `uint32_t` | `records_crc32c` |
| 212 | `uint32_t` | `header_crc32c` |

The 104-byte record layout is unchanged from PRX1.

## Terminal reasons and exact target

| Value | Name | Meaning |
| ---: | --- | --- |
| 0 | `unspecified` | No stronger terminal classification is available |
| 1 | `target_reached` | The exact automatic-capture target was reached |
| 2 | `storage_pressure` | Storage could not sustain the complete target |
| 3 | `requested_stop` | The operator requested an early stop |
| 4 | `consumer_error` | The capture consumer failed |
| 5 | `invariant_failure` | A firmware capture invariant failed |

`capture_target_input_samples` must be nonzero and must equal
`input_sample_rate_hz * 16`. For `target_reached`,
`input_bytes_offered` must equal `capture_target_input_samples * 2`. All other
terminal reasons must not exceed that byte target.

## Accounting and record rules

PRX2 retains the PRX1 capture-accounting equalities:

```text
stream_bytes_accepted =
    input_bytes_offered - stream_fifo_bytes_dropped

accepted_bytes_not_written =
    stream_bytes_accepted - file_bytes_written
```

The input-tick interval is inclusive at
`capture_start_input_tick` and exclusive at `capture_stop_input_tick`.
`stop_dropped_input_samples` may not precede
`start_dropped_input_samples`. Every C8 byte count must be complex-sample
aligned, and a supplied C8 file must have exactly `file_bytes_written` bytes.

Records are stored oldest to newest. Every record must:

- belong to `final_stream_epoch`;
- lie inside the capture tick interval;
- belong to the wrap-aware generated-report sequence window;
- have increasing time and report sequence;
- contain a positive analysis stride and analyzed-sample count; and
- satisfy the PRX1 capture and metric accounting bounds.

Continuity and metric flags retain the meanings in
[`precision_rx_sidecar_v1.md`](precision_rx_sidecar_v1.md) and
[`edge_wire_v1.md`](edge_wire_v1.md).

## Three distinct acceptance layers

Structural validity, clean-prefix acceptance, and full zero-loss conformance
are not interchangeable.

1. A structurally valid PRX2 file has valid lengths, CRCs, field values, and
   accounting. This alone does not claim a useful or loss-free capture.
2. A clean-prefix predicate additionally requires nonzero reports, retained
   records, and data; a nonempty tick interval; offered bytes equal written
   bytes; zero FIFO and DMA loss; no missing reports; and both aggregate
   continuity words limited to the benign mask `0x281`
   (`stream_start | config_changed | clock_reset`).
3. Full zero-loss conformance additionally requires `target_reached`, the
   exact 16-second sample and byte targets, an exact target-length tick
   interval, no file error, RF amplifier off, every loss and unknown bit
   rejected in both aggregates and every retained record, and an authoritative
   retained final record.

A strict decoder's zero-loss mode should implement the third layer. Plain
structural decoding is appropriate when inspecting a clean `.SHORT` prefix;
it must not be described as full zero-loss conformance.

## UI and filename mapping

| UI result | Terminal reason | Files | Claim |
| --- | --- | --- | --- |
| `SAVED` | `target_reached` | `.C8` + `.PRX` | Full capture, subject to strict decoding |
| `CARD SLOW` | `storage_pressure` | `.SHORT.C8` + `.SHORT.PRX` | Clean experimental prefix, never full standalone success |
| `STOPPED` | `requested_stop` | `.STOP.C8` + `.STOP.PRX` | Manual, nonqualifying prefix |
| `LOSS` or error | Consumer/invariant/other failure | `.LOSS.*` or unpublished partials | Terminal failure |

`CARD SLOW` is an explicit storage-limited outcome. It does not authorize
renaming `.SHORT` files to the full-capture names and does not pass strict
zero-loss validation.

## Provenance limit

PRX2 binds the capture by byte count, timing, stream epoch, loss accounting,
and same-stem publication. It does not embed a cryptographic digest of the C8
payload. A same-length C8 replacement is therefore outside the sidecar's
adversary-resistant detection boundary; archival evidence should hash both
files independently.

The input-tick timebase remains device-relative. PRX2 does not claim UTC,
oscillator calibration, additional ADC resolution, or broad SD-card
performance.
