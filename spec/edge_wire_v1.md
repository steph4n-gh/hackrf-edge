# HackRF Edge wire protocol v1.0

Status: frozen public protocol definition

Date: 2026-07-15
Reference layout:
[`reference/include/edge_wire_v1.h`](../reference/include/edge_wire_v1.h)

## 1. Design boundary

Edge v1 is an opt-in receive protocol layered on the existing HackRF USB
interface. It does not change the USB VID/PID, endpoint addresses, legacy
vendor requests, transmit format, or default receive stream.

The compatibility invariant is strict: after boot, USB reset, configuration
loss, or an Edge reset, receive data is the existing headerless interleaved
signed complex-8 stream. A host must successfully discover capabilities and
arm a non-legacy profile before framed bytes may appear. Non-legacy profiles
are one-shot and revert to legacy when that receive activation stops.

All multi-byte wire integers are little-endian. Hosts must decode bytewise;
the packed reference structures define offsets, not a license to cast an
unaligned or untrusted USB buffer.

Edge v1 is RX-only. No Edge request changes TX behavior.

## 2. Control namespace

Edge uses vendor request `bRequest = 0xe0`, deliberately outside the
sequential request range known when this ABI was frozen. `wValue` is `0x0100`
for ABI 1.0 and `wIndex` selects a command:

| `wIndex` | Command | Direction | Exact data length |
| ---: | --- | --- | ---: |
| 0 | `GET_CAPABILITIES` | device-to-host | 64 |
| 1 | `GET_STATUS` | device-to-host | 128 |
| 2 | `GET_CONFIG` | device-to-host | 32 |
| 3 | `SET_CONFIG` | host-to-device | 32 |
| 4 | `RESET` | host-to-device | 0 |

The request recipient is the device. A wrong direction, value, index, or
length stalls the control transfer. A stall from `GET_CAPABILITIES` is the
normal indication that stock firmware does not implement Edge; it must not be
treated as device damage.

Every returned structure has a CRC32C in its final four bytes. `SET_CONFIG`
must be rejected atomically if its magic, version, length, reserved bits,
profile, requested rate, requested payload size, scheduling semantics, or CRC
is invalid. Rejection leaves the prior configuration untouched and latches a
specific `last_error` when possible.

`RESET` cancels pending Edge configuration, selects `LEGACY_C8`, clears Edge
latches and event queues, and resets Edge stream-local counters. It does not
reset RF tuning, gains, the MCU, or the existing HackRF API.

## 3. CRC32C

Every Edge CRC is CRC-32C/Castagnoli with reflected polynomial `0x82f63b78`,
initial value `0xffffffff`, and final XOR `0xffffffff`. The check value for
ASCII `123456789` is `0xe3069283`.

- Frame-header CRC covers bytes 0 through 59.
- Capability CRC covers bytes 0 through 59.
- Config CRC covers bytes 0 through 27.
- Status CRC covers bytes 0 through 123.
- Event CRC covers bytes 0 through 27.

USB already provides link-layer integrity. v1 intentionally has no sample
payload CRC so the firmware does not add a full-rate memory pass. Captures
that require archival integrity should hash chunks or the completed file on
the host.

## 4. Profiles

| Value | Name | Bulk-IN representation | Decimation | `sample_bytes` |
| ---: | --- | --- | ---: | ---: |
| 0 | `LEGACY_C8` | existing raw signed I8,Q8 | 1 | 2 |
| 1 | `FRAMED_C8` | Edge frames, signed I8,Q8 | 1 | 2 |
| 2 | `FRAMED_C16_D4` | Edge frames, signed LE I16,Q16 | 4 | 4 |
| 3 | `FRAMED_C16_D8` | Edge frames, signed LE I16,Q16 | 8 | 4 |

`LEGACY_C8` never carries an Edge header. A profile number appearing in the
capability mask is a promise that the current firmware/build and hardware
combination implements it; hosts must not assume every named v1 profile is
advertised. In particular, firmware may advertise only legacy and framed C8
while precision decimators remain behind performance gates.

For C8, normalized floating point is `int8 / 128`. For C16, it is
`int16 * 2^scale_exp2 / 32768`. I precedes Q in both formats. C16 values and
all protocol integers are little-endian.

The decimated profiles must use a deterministic, documented filter. The
header reports its group delay in raw-input complex-sample units as Q8.8.
Filter identity and coefficient hashes belong in build/release metadata; the
wire ABI deliberately does not pretend that a profile name identifies an
unversioned coefficient set.

## 5. Capability structure (64 bytes)

Magic is the byte string `EDGC`.

| Offset | Type | Field |
| ---: | --- | --- |
| 0 | u32 | magic |
| 4 | u8 | ABI major |
| 5 | u8 | ABI minor |
| 6 | u8 | structure bytes (64) |
| 7 | u8 | vendor request (`0xe0`) |
| 8 | u32 | capability flags |
| 12 | u32 | profile mask, bit `n` = profile `n` |
| 16 | u32 | maximum frame bytes, header included |
| 20 | u32 | maximum payload bytes |
| 24 | u32 | minimum accepted raw-input rate |
| 28 | u32 | maximum accepted raw-input rate |
| 32 | u32 | input-rate granularity; zero means query/known-set only |
| 36 | u16 | frame-header bytes (64) |
| 38 | u16 | config bytes (32) |
| 40 | u16 | status bytes (128) |
| 42 | u16 | event bytes (32) |
| 44 | u8[16] | opaque build ID |
| 60 | u32 | CRC32C |

Capability flags independently identify control, status, framed RX, embedded
events, scheduled configuration, C16 output, and exact loss accounting.
Profile bits remain authoritative: `EDGE_CAP_C16` without a C16 profile bit
does not enable a profile.

## 6. Configuration structure (32 bytes)

Magic is `EDGQ`.

| Offset | Type | Field |
| ---: | --- | --- |
| 0 | u32 | magic |
| 4 | u8 | ABI major |
| 5 | u8 | ABI minor |
| 6 | u8 | structure bytes (32) |
| 7 | u8 | requested profile |
| 8 | u32 | config flags |
| 12 | u32 | requested raw-input sample rate in Hz; 0 = current rate |
| 16 | u32 | target payload bytes; 0 = firmware default |
| 20 | u64 | apply-at input tick |
| 28 | u32 | CRC32C |

`ONE_SHOT` is mandatory for every non-legacy v1 request. `EMIT_EVENTS` asks
the device to place event records at the start of frame payloads. `STRICT_RATE`
rejects the request rather than selecting a nearby supported rate.

`SCHEDULED` is legal only when the capability is advertised. Without it,
`apply_at_input_tick` must be zero and a non-legacy config may be armed only
while RX is off. The config becomes active atomically at the next RX start.
With it, the requested tick must be in the active stream's future and the
firmware reports the actual transition tick; a scheduled transition must not
silently occur early.

`GET_CONFIG` returns the requested/armed configuration, or a canonical legacy
configuration when none is armed. On successful `SET_CONFIG`, `config_epoch`
increments. It increments again only when a distinct accepted configuration
is applied, not once per frame.

## 7. Frame header (64 bytes)

Magic is the byte string `EDGE`. A frame is exactly one 64-byte header followed
by `payload_bytes` bytes. The abstract byte-stream parser accepts arbitrary
input chunks, including split or coalesced frames. The v1 HackRF transport,
however, submits exactly one complete 16,384-byte frame in each device-side
bulk-IN request. A host USB request may coalesce multiple device requests. A
host adapter that receives a completed USB request whose length is not an
integer multiple of 16,384 bytes must therefore:

1. deliver each complete 16,384-byte prefix frame independently;
2. discard the trailing partial device frame rather than feed it to the
   abstract parser; and
3. report an abrupt-end discontinuity before delivering the next valid frame.

This transport rule is required because v1 deliberately has no payload CRC.
Blindly concatenating a partial payload with a subsequent valid header could
otherwise turn header bytes into apparently valid samples. Chunk boundaries
above this transport adapter have no protocol meaning.

| Offset | Type | Field |
| ---: | --- | --- |
| 0 | u32 | magic |
| 4 | u8 | ABI major |
| 5 | u8 | ABI minor |
| 6 | u8 | header bytes (64) |
| 7 | u8 | active framed profile |
| 8 | u32 | frame flags |
| 12 | u32 | frame sequence |
| 16 | u32 | stream epoch |
| 20 | u32 | config epoch |
| 24 | u64 | first input tick |
| 32 | u64 | cumulative dropped raw-input complex samples |
| 40 | u32 | raw-input sample rate in Hz |
| 44 | u32 | complex output sample count |
| 48 | u16 | decimation |
| 50 | u16 | group delay in raw-input samples, Q8.8 |
| 52 | i8 | output scale exponent |
| 53 | u8 | bytes per complex output sample |
| 54 | u16 | embedded event count |
| 56 | u32 | payload bytes |
| 60 | u32 | header CRC32C |

The payload is `event_count * 32` event bytes followed by
`output_sample_count * sample_bytes` sample bytes. The sum must equal
`payload_bytes`, using overflow-safe arithmetic. Profile, decimation, and
sample width must match the profile table.

Frame sequence starts at zero for each stream epoch and increments modulo
2^32. A change of epoch resets sequence expectations; a sequence jump inside
an epoch is a frame-loss discontinuity even if ticks look plausible.

`first_input_tick` is the raw ADC complex-sample coordinate assigned to output
sample zero before group-delay correction. Subsequent output samples advance
by `decimation` ticks. The physical center time of output sample `k` is:

```text
(first_input_tick + k * decimation - group_delay_input_q8_8 / 256) / input_rate
```

The tick and dropped-sample counters are logical: they advance across known
input loss. `dropped_input_samples` is cumulative within a stream epoch and
never decreases. If hardware can detect loss but not determine its exact
length, it sets both `DROPPED_INPUT` and `LOSS_COUNT_UNCERTAIN`; it must not
invent an exact number.

At least the first frame of an activation sets `STREAM_START` and
`CLOCK_RESET`. Retune, gain, and configuration transitions set their flag on
the first affected frame and, when events are enabled, carry the corresponding
event. Samples known to be within the RF/PLL settling interval set `SETTLING`.
Host algorithms must reset or quarantine state on discontinuity, clock reset,
epoch change, or an unquantified loss.

## 8. Event structure (32 bytes)

Events are ordered by `(input_tick, payload order)` and precede samples in a
frame. An event may describe a tick before the first sample tick when it was
queued after the prior frame had already been committed.

| Offset | Type | Field |
| ---: | --- | --- |
| 0 | u64 | input tick |
| 8 | u32 | stream epoch |
| 12 | u32 | config epoch |
| 16 | u16 | event type |
| 18 | u16 | type-specific flags |
| 20 | u32 | value 0 |
| 24 | u32 | value 1 |
| 28 | u32 | CRC32C |

v1 types cover stream start/stop, input drop, retune begin/applied, settling
end, configuration applied, gain applied, clock reset, saturation, and event
queue loss. Values are type-specific and must be documented with the firmware
feature that emits them. Unknown event types are skipped by size, not fatal to
the containing frame. A lost event latches status and sets `EVENT_LOSS` on the
next frame; loss of event metadata is itself a discontinuity for consumers
that require deterministic transitions.

## 9. Status structure (128 bytes)

Magic is `EDGS`. Status is a best-effort coherent snapshot taken in the control
request handler. `snapshot_sequence` increments for each returned snapshot.

| Offset | Type | Field |
| ---: | --- | --- |
| 0 | u32 | magic |
| 4 | u8 | ABI major |
| 5 | u8 | ABI minor |
| 6 | u8 | structure bytes (128) |
| 7 | u8 | active profile |
| 8 | u32 | snapshot sequence |
| 12 | u32 | status/latch flags |
| 16 | u32 | last Edge error |
| 20 | u8 | requested profile |
| 21 | u8 | existing HackRF transceiver mode |
| 22 | u8 | active sample bytes |
| 23 | u8 | RF amplifier enabled |
| 24 | u32 | stream epoch |
| 28 | u32 | config epoch |
| 32 | u32 | gain epoch |
| 36 | u32 | next frame sequence |
| 40 | u32 | input sample rate in Hz |
| 44 | u32 | output sample rate in Hz |
| 48 | u16 | decimation |
| 50 | u16 | group delay Q8.8 |
| 52 | u8 | LNA gain dB |
| 53 | u8 | VGA gain dB |
| 54 | u8 | TX VGA gain dB |
| 55 | u8 | reserved, zero |
| 56 | u64 | next/current input tick |
| 64 | u64 | cumulative dropped input samples |
| 72 | u64 | emitted output complex samples |
| 80 | u64 | unwrapped M0 byte count |
| 88 | u64 | unwrapped M4 byte count |
| 96 | u64 | unwrapped completed USB byte count |
| 104 | u32 | M0 shortfall event count |
| 108 | u32 | longest M0 shortfall in bytes |
| 112 | u64 | most recent transition input tick |
| 120 | u32 | lost-event count |
| 124 | u32 | CRC32C |

The M0/M4/USB counters are diagnostic domains, not interchangeable sample
coordinates. Firmware unwraps their native 32-bit counters into 64-bit values
before publishing them. A wrap must never appear to a host as a backward jump.

Gain epoch increments when an RF amp, LNA, or VGA change is applied. Config
epoch increments for accepted/applied stream-shape changes. Stream epoch
increments at every RX activation and whenever stream time is reset. Epoch
wrap is legal; equality and modular sequence rules apply only within a live
connection.

## 10. Reset, stop, and failure semantics

- Power-on, MCU reset, USB bus reset, configuration 0, and `EDGE RESET` select
  legacy mode and cancel an armed precision profile.
- A non-legacy v1 profile is one-shot. Leaving RX reverts requested and active
  profiles to legacy before another RX activation can begin.
- An armed non-legacy profile applies only to the next ordinary RX activation.
  Selecting TX, sweep RX, CPLD update, or any other transceiver mode cancels
  the arm and restores the canonical legacy configuration.
- A host crash therefore cannot permanently leave the device emitting framed
  bytes. Interface teardown/reset provides an additional fallback.
- An overrun never silently compresses time. The next emitted frame reports a
  discontinuity and advances logical tick by the known loss. Unknown loss is
  explicitly marked uncertain.
- Retunes are not represented as seamless. They create transition metadata,
  and settling samples are marked rather than silently treated as valid.
- A firmware build that cannot meet its advertised profile's timing gate must
  reject arming it or fall back before RX starts; it must not change sample
  representation midstream without a scheduled config event and epoch rules.

## 11. Parser requirements

A conforming incremental parser:

1. accepts arbitrary chunk boundaries, including one byte at a time and
   multiple frames in one chunk;
2. searches for the four literal bytes `EDGE` while out of sync;
3. waits for all 64 header bytes, then validates major version, exact header
   size, framed profile, profile invariants, bounded length, event/sample
   arithmetic, and CRC before trusting `payload_bytes`;
4. on an invalid candidate discards only its first byte and resumes the magic
   search, so overlapping candidates are not skipped;
5. never allocates based solely on a wire length and never buffers more than
   the caller-configured maximum frame;
6. decodes little-endian fields without unaligned loads;
7. treats an incomplete final header/payload as truncation only when the caller
   explicitly ends the stream;
8. exposes bad-header, bad-CRC, oversized-frame, discarded-byte, resync, epoch,
   frame-gap, tick-gap, dropped-sample, and uncertain-loss observations;
9. resets downstream DSP state on epoch changes and discontinuities rather
   than bridging them with fabricated contiguous samples.

A transport adapter may impose stronger framing knowledge than the abstract
parser. In particular, the v1 HackRF adapter must enforce the 16,384-byte
device-request rule in section 7, process coalesced complete frames one at a
time, and never preserve a partial device-frame suffix across completed host
USB requests. A header failure in one coalesced frame must be surfaced before
a later valid frame from the same host request is delivered.

Minor versions are backward-compatible only when the major version, fixed v1
header size, and all v1 invariants remain valid. A parser may accept a newer
minor version but must ignore only defined reserved bits/unknown events; it
must reject a changed fixed layout.

## 12. Golden-vector and conformance gates

Before an implementation advertises a profile on hardware, it must have:

- byte-exact golden structures and CRCs generated independently of firmware;
- a scalar DSP oracle and coefficient hash for decimated profiles;
- parser fault tests for corruption, garbage insertion, truncation, length
  overflow, unsupported versions/profiles, sequence gaps, and tick gaps;
- untouched legacy C8 regression tests;
- RAM-loaded hardware tests for capability discovery, reset fallback, stream
  start/stop, loss injection, and counter-wrap simulation; and
- measured CPU, buffer, USB, spectral, and continuity headroom at each claimed
  input rate.

Passing a build alone is not permission to advertise an unmeasured profile.
