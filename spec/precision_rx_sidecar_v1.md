# Precision RX sidecar v1

Status: frozen legacy protocol definition. New implementations should write
PRX2; see [`precision_rx_sidecar_v2.md`](precision_rx_sidecar_v2.md). Strict
decoders may continue accepting PRX1 for historical captures and diagnostic
profiles.

The PortaPack Precision RX application writes a raw interleaved signed C8 file
and a same-stem `.PRX` evidence sidecar. The sidecar is a little-endian binary
file containing one 208-byte header followed by zero to sixteen 104-byte
records. The normative field order and byte offsets are in
[`reference/include/precision_rx_sidecar_v1.h`](../reference/include/precision_rx_sidecar_v1.h).

## Integrity and length

- `magic` is `PRX1` (`0x31585250` as a little-endian integer).
- `version` is 1, `header_bytes` is 208, and `record_bytes` is 104.
- Exact file length is `header_bytes + retained_record_count * record_bytes`.
- CRCs use CRC-32C/Castagnoli, reflected polynomial `0x82f63b78`, initial
  value `0xffffffff`, and final XOR `0xffffffff`.
- `header_crc32c` covers all 208 header bytes with `header_crc32c` set to zero.
- `records_crc32c` covers the concatenated retained records in file order. The
  CRC of an empty record region is zero.

Consumers must reject unsupported versions, inconsistent sizes, invalid CRCs,
impossible accounting, truncated files, and unexpected trailing bytes.

## Capture accounting

The header preserves separate loss domains rather than collapsing them:

- `start/stop_dropped_input_samples` are exact known M4 DMA-loss counters at
  the capture boundaries.
- `input_bytes_offered` is the number of C8 bytes offered to the SD FIFO.
- `stream_fifo_bytes_dropped` is the number rejected because no producer
  buffer was available.
- `stream_bytes_accepted = input_bytes_offered - stream_fifo_bytes_dropped`.
- `file_bytes_written` counts successful FatFs writes and is committed with an
  explicit `f_sync` before success is reported.
- `accepted_bytes_not_written = stream_bytes_accepted - file_bytes_written`.

All subtractions are saturating in firmware. A conforming file must satisfy
the equalities without needing saturation. The C8 file's actual length should
equal `file_bytes_written`.

`capture_start_input_tick` is inclusive and `capture_stop_input_tick` is
exclusive in the device-relative raw-input timebase. This timebase is not UTC
and is not oscillator-calibrated.

## Metric evidence

The M4 starts a fresh evidence interval at capture open and forces a final
partial report at capture close. `status_reports_generated`, the aggregate
fields, `final_stream_epoch`, and `final_report_sequence` therefore come from
the M4 and do not depend on UI message delivery. `status_reports_missing`
counts generated reports that the M0 UI did not observe while building the
retained record ring.

Records are stored oldest-to-newest and contain at most the last sixteen
UI-observed reports. They are useful for recent trend inspection, but the
header aggregates—not the bounded record ring—are the full-capture evidence.
Every retained record must have `final_stream_epoch`, lie within the inclusive
start/exclusive stop tick interval, and belong to the M4-generated sequence
window: the unsigned 32-bit distance from `final_report_sequence` back to the
record sequence is less than `status_reports_generated`. This comparison is
wrap-aware. Records outside that exact interval are invalid, including delayed
post-capture telemetry that happened to reach the M0 event queue before the
capture-complete notification.

Metrics are reported at approximately 10 Hz. Analysis selects at most one
million samples per second with
`analysis_stride = ceil(input_sample_rate_hz / 1,000,000)`. Consequently:

- RMS, robust RMS, peak, DC, coherence, carrier, and clipping describe the
  selected sample sequence.
- `sampled_clip_count` is not a full-rate ADC clipping count when stride > 1.
- Robust RMS retains the lowest 95% of selected energy using a deterministic
  32-bin approximation.
- Carrier is a DC-removed one-lag covariance estimate. It is valid only when
  coherence and sample-count gates pass and is modulo the selected analysis
  sample rate.
- Drift is absent until two consecutive valid carrier estimates exist.

Metric quality flags are:

| Bit | Name | Meaning |
| ---: | --- | --- |
| 0 | `CARRIER_VALID` | Carrier estimate passed coherence/count gates |
| 1 | `DRIFT_VALID` | Carrier drift has two valid estimates |
| 2 | `SAMPLED_CLIPPING` | A selected C8 component reached the 0.98 rail threshold |
| 3 | `ALIAS_LIMITED` | Digital sample selection aliases carrier modulo analysis rate |
| 4 | `ANALOG_ALIAS_RISK` | Requested rate is below the MAX2837 minimum analog filter width |

Both continuity fields reuse the canonical Edge frame flag bits. In
particular, bit 0 is stream start, bit 2 is discontinuity, bit 3 is dropped
input, bit 7 is configuration changed, and bit 9 is clock reset.

## Advisory gain policy

Precision RX does not change gain automatically. It exposes an advisory
policy: sampled rail contact above 0.1% or robust RMS above -10.5 dBFS requests
immediate reduction; non-zero robust RMS below -21.9 dBFS must persist for 0.5
seconds before an increase is advised. The interval between those thresholds
is the hysteresis region. Any discontinuity resets release dwell.

## Scope

The application permits raw SD capture only through 2 MS/s. Higher rates are
available for live health telemetry but remain subject to measured M4 timing
and sampling-alias gates. The sidecar does not claim additional ADC bits,
absolute frequency calibration, UTC, alias-free 1 MS/s operation, or complete
clipping visibility above the selected analysis rate.
