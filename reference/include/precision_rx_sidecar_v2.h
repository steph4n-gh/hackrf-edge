/*
 * PortaPack Precision RX sidecar ABI v2
 * SPDX-FileCopyrightText: Copyright 2026 HackRF Edge contributors
 * SPDX-License-Identifier: MIT OR Apache-2.0
 *
 * These packed structures document byte offsets only. Integers are
 * little-endian. Decode untrusted files bytewise instead of dereferencing a
 * potentially unaligned instance.
 */
#ifndef PRECISION_RX_SIDECAR_V2_H
#define PRECISION_RX_SIDECAR_V2_H

#include "precision_rx_sidecar_v1.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PRX2_MAGIC UINT32_C(0x32585250) /* "PRX2" */
#define PRX2_VERSION UINT32_C(2)
#define PRX2_HEADER_BYTES UINT32_C(216)
#define PRX2_RECORD_BYTES PRX1_RECORD_BYTES
#define PRX2_RETAINED_RECORD_CAPACITY PRX1_RETAINED_RECORD_CAPACITY
#define PRX2_CAPTURE_DURATION_SECONDS UINT32_C(16)

enum prx2_terminal_reason {
	PRX2_TERMINAL_UNSPECIFIED = 0,
	PRX2_TERMINAL_TARGET_REACHED = 1,
	PRX2_TERMINAL_STORAGE_PRESSURE = 2,
	PRX2_TERMINAL_REQUESTED_STOP = 3,
	PRX2_TERMINAL_CONSUMER_ERROR = 4,
	PRX2_TERMINAL_INVARIANT_FAILURE = 5,
};

#if defined(_MSC_VER)
#pragma pack(push, 1)
#define PRX2_WIRE_PACKED
#elif defined(__GNUC__) || defined(__clang__)
#define PRX2_WIRE_PACKED __attribute__((packed))
#else
#define PRX2_WIRE_PACKED
#endif

typedef struct PRX2_WIRE_PACKED prx2_header {
	uint64_t center_frequency_hz;
	uint64_t capture_start_input_tick;
	uint64_t capture_stop_input_tick;
	uint64_t start_dropped_input_samples;
	uint64_t stop_dropped_input_samples;
	uint64_t input_bytes_offered;
	uint64_t stream_fifo_bytes_dropped;
	uint64_t stream_bytes_accepted;
	uint64_t file_bytes_written;
	uint64_t accepted_bytes_not_written;
	uint64_t status_reports_generated;
	uint64_t status_reports_missing;
	uint32_t magic;
	uint32_t version;
	uint32_t header_bytes;
	uint32_t record_bytes;
	uint32_t sample_format;
	uint32_t input_sample_rate_hz;
	uint32_t lna_gain_db;
	uint32_t vga_gain_db;
	uint32_t rf_amp_enabled;
	uint32_t file_write_error;
	uint32_t file_error_code;
	uint32_t aggregate_continuity_flags;
	uint32_t aggregate_capture_continuity_flags;
	uint32_t aggregate_metric_quality_flags;
	uint32_t retained_record_count;
	uint32_t retained_record_capacity;
	uint32_t final_stream_epoch;
	uint32_t final_report_sequence;
	int32_t minimum_rms_dbfs_x10;
	int32_t minimum_robust_rms_dbfs_x10;
	int32_t maximum_robust_rms_dbfs_x10;
	int32_t maximum_peak_dbfs_x10;
	int32_t minimum_carrier_mod_hz_x10;
	int32_t maximum_carrier_mod_hz_x10;
	uint32_t minimum_coherence_ppm;
	uint32_t valid_carrier_report_count;
	uint32_t terminal_reason;
	uint32_t capture_target_input_samples;
	uint32_t records_crc32c;
	uint32_t header_crc32c;
} prx2_header_t;

typedef prx1_record_t prx2_record_t;

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#undef PRX2_WIRE_PACKED

#if defined(__cplusplus)
#define PRX2_STATIC_ASSERT(condition, message) static_assert(condition, message)
#else
#define PRX2_STATIC_ASSERT(condition, message) _Static_assert(condition, message)
#endif

PRX2_STATIC_ASSERT(sizeof(prx2_header_t) == PRX2_HEADER_BYTES,
	"PRX2 header must be 216 bytes");
PRX2_STATIC_ASSERT(sizeof(prx2_record_t) == PRX2_RECORD_BYTES,
	"PRX2 record must be 104 bytes");

#undef PRX2_STATIC_ASSERT

#ifdef __cplusplus
}
#endif

#endif /* PRECISION_RX_SIDECAR_V2_H */
