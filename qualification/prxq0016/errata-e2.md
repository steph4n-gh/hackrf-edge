# P16 procedural erratum E2

Status: procedurally resolved.

No firmware, capture, or installed artifact changed as part of this erratum.

## Original problem

The qualification procedure initially required a full-stream continuity
aggregate to be literal zero for a `CARD SLOW` outcome. P16 deliberately
records benign boundary state, including `stream_start`, when capture begins.
The literal-zero rule therefore rejected a clean storage-limited prefix for
the wrong reason.

## Corrected interpretation

E2 independently reapplied the strict decoder and required:

- exact C8 and PRX byte accounting;
- valid sidecar and retained-record integrity;
- a nonempty capture interval and telemetry record set;
- zero DMA, capture-FIFO, file, and missing-report loss;
- no unknown or loss-bearing continuity state; and
- only benign boundary state in the permitted mask
  `stream_start | config_changed | clock_reset`.

Every actual loss indication remained disqualifying.

## Result

The P16 standalone trial is classified as
`CLEAN_EXPERIMENTAL_PREFIX`:

- terminal UI state: `CARD SLOW`;
- terminal reason: `storage_pressure`;
- clean prefix: 9,187,328 complex samples; and
- standalone full success: false.

E2 does not convert `CARD SLOW` into `SAVED`, permit a loss flag, change the
firmware, or create a broad media-support claim.

## Publication boundary

This is a sanitized public explanation of the procedural correction. Private
evidence and device-specific qualification material remain outside this
repository. The qualified private package remains non-distributable; the
separately reviewed `v0.1.0-alpha.1` package is authorized by its own release
manifest.
