/*
 * PortaPack Precision RX sidecar ABI v1
 * SPDX-FileCopyrightText: Copyright 2026 HackRF Edge contributors
 * SPDX-License-Identifier: MIT OR Apache-2.0
 *
 * These packed structures document byte offsets only. Integers are
 * little-endian. Decode untrusted files bytewise instead of dereferencing a
 * potentially unaligned instance of either structure.
 */
#ifndef PRECISION_RX_SIDECAR_V1_H
#define PRECISION_RX_SIDECAR_V1_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PRX1_MAGIC UINT32_C(0x31585250) /* "PRX1" */
#define PRX1_VERSION UINT32_C(1)
#define PRX1_HEADER_BYTES UINT32_C(208)
#define PRX1_RECORD_BYTES UINT32_C(104)
#define PRX1_RETAINED_RECORD_CAPACITY UINT32_C(16)

enum prx1_sample_format {
	PRX1_SAMPLE_FORMAT_C8 = 1,
};

enum prx1_metric_quality_flag {
	PRX1_CARRIER_VALID = UINT32_C(1) << 0,
	PRX1_DRIFT_VALID = UINT32_C(1) << 1,
	PRX1_SAMPLED_CLIPPING = UINT32_C(1) << 2,
	PRX1_ALIAS_LIMITED = UINT32_C(1) << 3,
	PRX1_ANALOG_ALIAS_RISK = UINT32_C(1) << 4,
};

#if defined(_MSC_VER)
#pragma pack(push, 1)
#define PRX1_WIRE_PACKED
#elif defined(__GNUC__) || defined(__clang__)
#define PRX1_WIRE_PACKED __attribute__((packed))
#else
#define PRX1_WIRE_PACKED
#endif

typedef struct PRX1_WIRE_PACKED prx1_header {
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
	uint32_t records_crc32c;
	uint32_t header_crc32c;
} prx1_header_t;

typedef struct PRX1_WIRE_PACKED prx1_record {
	uint64_t first_input_tick;
	uint64_t next_input_tick;
	uint64_t dropped_input_samples;
	uint64_t capture_bytes_received;
	uint64_t capture_bytes_dropped;
	uint32_t stream_epoch;
	uint32_t report_sequence;
	uint32_t continuity_flags;
	uint32_t capture_continuity_flags;
	uint32_t metric_quality_flags;
	uint32_t analysis_stride;
	uint32_t analyzed_sample_count;
	uint32_t sampled_clip_count;
	int32_t mean_i_q8;
	int32_t mean_q_q8;
	int32_t rms_dbfs_x10;
	int32_t robust_rms_dbfs_x10;
	int32_t peak_dbfs_x10;
	int32_t carrier_offset_hz_x10;
	int32_t carrier_delta_hz_per_s_x10;
	uint32_t coherence_ppm;
} prx1_record_t;

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#undef PRX1_WIRE_PACKED

#if defined(__cplusplus)
#define PRX1_STATIC_ASSERT(condition, message) static_assert(condition, message)
#else
#define PRX1_STATIC_ASSERT(condition, message) _Static_assert(condition, message)
#endif

PRX1_STATIC_ASSERT(sizeof(prx1_header_t) == PRX1_HEADER_BYTES,
	"PRX1 header must be 208 bytes");
PRX1_STATIC_ASSERT(sizeof(prx1_record_t) == PRX1_RECORD_BYTES,
	"PRX1 record must be 104 bytes");

#undef PRX1_STATIC_ASSERT

#ifdef __cplusplus
}
#endif

#endif /* PRECISION_RX_SIDECAR_V1_H */
