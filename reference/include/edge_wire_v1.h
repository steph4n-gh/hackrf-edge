/*
 * HackRF Edge wire ABI v1
 * SPDX-FileCopyrightText: Copyright 2026 HackRF Edge contributors
 * SPDX-License-Identifier: MIT OR Apache-2.0
 *
 * These packed structures document byte offsets only. Wire integers are
 * little-endian. Never dereference multi-byte members directly from an
 * untrusted or potentially unaligned USB buffer; decode them bytewise.
 */
#ifndef HACKRF_EDGE_WIRE_V1_H
#define HACKRF_EDGE_WIRE_V1_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define EDGE_ABI_MAJOR 1u
#define EDGE_ABI_MINOR 0u
#define EDGE_ABI_WVALUE ((EDGE_ABI_MAJOR << 8) | EDGE_ABI_MINOR)

#define EDGE_VENDOR_REQUEST 0xe0u

#define EDGE_MAGIC_FRAME 0x45474445u /* "EDGE" */
#define EDGE_MAGIC_CAPABILITIES 0x43474445u /* "EDGC" */
#define EDGE_MAGIC_CONFIG 0x51474445u /* "EDGQ" */
#define EDGE_MAGIC_STATUS 0x53474445u /* "EDGS" */

#define EDGE_FRAME_HEADER_BYTES 64u
#define EDGE_CAPABILITIES_BYTES 64u
#define EDGE_CONFIG_BYTES 32u
#define EDGE_STATUS_BYTES 128u
#define EDGE_EVENT_BYTES 32u

#define EDGE_CRC32C_INIT 0xffffffffu
#define EDGE_CRC32C_XOROUT 0xffffffffu
#define EDGE_CRC32C_REFLECTED_POLYNOMIAL 0x82f63b78u

enum edge_control_command_v1 {
	EDGE_CONTROL_GET_CAPABILITIES = 0,
	EDGE_CONTROL_GET_STATUS = 1,
	EDGE_CONTROL_GET_CONFIG = 2,
	EDGE_CONTROL_SET_CONFIG = 3,
	EDGE_CONTROL_RESET = 4,
};

enum edge_profile_v1 {
	EDGE_PROFILE_LEGACY_C8 = 0,
	EDGE_PROFILE_FRAMED_C8 = 1,
	EDGE_PROFILE_FRAMED_C16_D4 = 2,
	EDGE_PROFILE_FRAMED_C16_D8 = 3,
	EDGE_PROFILE_COUNT = 4,
};

enum edge_capability_flag_v1 {
	EDGE_CAP_CONTROL = UINT32_C(1) << 0,
	EDGE_CAP_STATUS = UINT32_C(1) << 1,
	EDGE_CAP_FRAMED_RX = UINT32_C(1) << 2,
	EDGE_CAP_EMBEDDED_EVENTS = UINT32_C(1) << 3,
	EDGE_CAP_SCHEDULED_CONFIG = UINT32_C(1) << 4,
	EDGE_CAP_C16 = UINT32_C(1) << 5,
	EDGE_CAP_EXACT_LOSS_COUNT = UINT32_C(1) << 6,
};

enum edge_config_flag_v1 {
	EDGE_CONFIG_ONE_SHOT = UINT32_C(1) << 0,
	EDGE_CONFIG_RESET_COUNTERS = UINT32_C(1) << 1,
	EDGE_CONFIG_EMIT_EVENTS = UINT32_C(1) << 2,
	EDGE_CONFIG_SCHEDULED = UINT32_C(1) << 3,
	EDGE_CONFIG_STRICT_RATE = UINT32_C(1) << 4,
};

enum edge_frame_flag_v1 {
	EDGE_FRAME_STREAM_START = UINT32_C(1) << 0,
	EDGE_FRAME_END_OF_STREAM = UINT32_C(1) << 1,
	EDGE_FRAME_DISCONTINUITY = UINT32_C(1) << 2,
	EDGE_FRAME_DROPPED_INPUT = UINT32_C(1) << 3,
	EDGE_FRAME_LOSS_COUNT_UNCERTAIN = UINT32_C(1) << 4,
	EDGE_FRAME_RETUNE = UINT32_C(1) << 5,
	EDGE_FRAME_SETTLING = UINT32_C(1) << 6,
	EDGE_FRAME_CONFIG_CHANGED = UINT32_C(1) << 7,
	EDGE_FRAME_GAIN_CHANGED = UINT32_C(1) << 8,
	EDGE_FRAME_CLOCK_RESET = UINT32_C(1) << 9,
	EDGE_FRAME_SATURATION = UINT32_C(1) << 10,
	EDGE_FRAME_EVENT_LOSS = UINT32_C(1) << 11,
};

enum edge_status_flag_v1 {
	EDGE_STATUS_CONFIG_ARMED = UINT32_C(1) << 0,
	EDGE_STATUS_STREAM_ACTIVE = UINT32_C(1) << 1,
	EDGE_STATUS_TRANSITION_PENDING = UINT32_C(1) << 2,
	EDGE_STATUS_DISCONTINUITY_LATCHED = UINT32_C(1) << 3,
	EDGE_STATUS_EVENT_LOSS_LATCHED = UINT32_C(1) << 4,
	EDGE_STATUS_RX_OVERRUN_LATCHED = UINT32_C(1) << 5,
	EDGE_STATUS_SATURATION_LATCHED = UINT32_C(1) << 6,
	EDGE_STATUS_LEGACY_FALLBACK = UINT32_C(1) << 7,
};

enum edge_error_v1 {
	EDGE_ERROR_NONE = 0,
	EDGE_ERROR_BAD_COMMAND = 1,
	EDGE_ERROR_BAD_LENGTH = 2,
	EDGE_ERROR_BAD_VERSION = 3,
	EDGE_ERROR_BAD_CRC = 4,
	EDGE_ERROR_BAD_PROFILE = 5,
	EDGE_ERROR_BAD_RATE = 6,
	EDGE_ERROR_BAD_PAYLOAD = 7,
	EDGE_ERROR_BUSY = 8,
	EDGE_ERROR_UNSUPPORTED = 9,
	EDGE_ERROR_INTERNAL = 10,
};

enum edge_event_type_v1 {
	EDGE_EVENT_STREAM_START = 1,
	EDGE_EVENT_STREAM_STOP = 2,
	EDGE_EVENT_INPUT_DROP = 3,
	EDGE_EVENT_RETUNE_BEGIN = 4,
	EDGE_EVENT_RETUNE_APPLIED = 5,
	EDGE_EVENT_SETTLING_END = 6,
	EDGE_EVENT_CONFIG_APPLIED = 7,
	EDGE_EVENT_GAIN_APPLIED = 8,
	EDGE_EVENT_CLOCK_RESET = 9,
	EDGE_EVENT_SATURATION = 10,
	EDGE_EVENT_EVENT_LOSS = 11,
};

#if defined(_MSC_VER)
#pragma pack(push, 1)
#define EDGE_WIRE_PACKED
#elif defined(__GNUC__) || defined(__clang__)
#define EDGE_WIRE_PACKED __attribute__((packed))
#else
#define EDGE_WIRE_PACKED
#endif

typedef struct EDGE_WIRE_PACKED edge_frame_header_v1 {
	uint32_t magic;
	uint8_t abi_major;
	uint8_t abi_minor;
	uint8_t header_bytes;
	uint8_t profile;
	uint32_t flags;
	uint32_t frame_sequence;
	uint32_t stream_epoch;
	uint32_t config_epoch;
	uint64_t first_input_tick;
	uint64_t dropped_input_samples;
	uint32_t input_sample_rate_hz;
	uint32_t output_sample_count;
	uint16_t decimation;
	uint16_t group_delay_input_q8_8;
	int8_t scale_exp2;
	uint8_t sample_bytes;
	uint16_t event_count;
	uint32_t payload_bytes;
	uint32_t header_crc32c;
} edge_frame_header_v1_t;

typedef struct EDGE_WIRE_PACKED edge_capabilities_v1 {
	uint32_t magic;
	uint8_t abi_major;
	uint8_t abi_minor;
	uint8_t struct_bytes;
	uint8_t vendor_request;
	uint32_t capability_flags;
	uint32_t profile_mask;
	uint32_t max_frame_bytes;
	uint32_t max_payload_bytes;
	uint32_t min_input_sample_rate_hz;
	uint32_t max_input_sample_rate_hz;
	uint32_t input_rate_granularity_hz;
	uint16_t frame_header_bytes;
	uint16_t config_bytes;
	uint16_t status_bytes;
	uint16_t event_bytes;
	uint8_t build_id[16];
	uint32_t crc32c;
} edge_capabilities_v1_t;

typedef struct EDGE_WIRE_PACKED edge_config_v1 {
	uint32_t magic;
	uint8_t abi_major;
	uint8_t abi_minor;
	uint8_t struct_bytes;
	uint8_t profile;
	uint32_t flags;
	uint32_t input_sample_rate_hz;
	uint32_t target_payload_bytes;
	uint64_t apply_at_input_tick;
	uint32_t crc32c;
} edge_config_v1_t;

typedef struct EDGE_WIRE_PACKED edge_status_v1 {
	uint32_t magic;
	uint8_t abi_major;
	uint8_t abi_minor;
	uint8_t struct_bytes;
	uint8_t active_profile;
	uint32_t snapshot_sequence;
	uint32_t flags;
	uint32_t last_error;
	uint8_t requested_profile;
	uint8_t transceiver_mode;
	uint8_t sample_bytes;
	uint8_t rf_amp_enabled;
	uint32_t stream_epoch;
	uint32_t config_epoch;
	uint32_t gain_epoch;
	uint32_t next_frame_sequence;
	uint32_t input_sample_rate_hz;
	uint32_t output_sample_rate_hz;
	uint16_t decimation;
	uint16_t group_delay_input_q8_8;
	uint8_t lna_gain_db;
	uint8_t vga_gain_db;
	uint8_t txvga_gain_db;
	uint8_t reserved0;
	uint64_t input_tick;
	uint64_t dropped_input_samples;
	uint64_t emitted_output_samples;
	uint64_t m0_count_bytes;
	uint64_t m4_count_bytes;
	uint64_t usb_completed_bytes;
	uint32_t shortfall_count;
	uint32_t longest_shortfall_bytes;
	uint64_t last_transition_input_tick;
	uint32_t event_loss_count;
	uint32_t crc32c;
} edge_status_v1_t;

typedef struct EDGE_WIRE_PACKED edge_event_v1 {
	uint64_t input_tick;
	uint32_t stream_epoch;
	uint32_t config_epoch;
	uint16_t type;
	uint16_t flags;
	uint32_t value0;
	uint32_t value1;
	uint32_t crc32c;
} edge_event_v1_t;

#if defined(_MSC_VER)
#pragma pack(pop)
#endif

#undef EDGE_WIRE_PACKED

#if defined(__cplusplus)
#define EDGE_STATIC_ASSERT(condition, message) static_assert(condition, message)
#else
#define EDGE_STATIC_ASSERT(condition, message) _Static_assert(condition, message)
#endif

EDGE_STATIC_ASSERT(sizeof(edge_frame_header_v1_t) == EDGE_FRAME_HEADER_BYTES,
	"edge frame header must be 64 bytes");
EDGE_STATIC_ASSERT(sizeof(edge_capabilities_v1_t) == EDGE_CAPABILITIES_BYTES,
	"edge capabilities must be 64 bytes");
EDGE_STATIC_ASSERT(sizeof(edge_config_v1_t) == EDGE_CONFIG_BYTES,
	"edge config must be 32 bytes");
EDGE_STATIC_ASSERT(sizeof(edge_status_v1_t) == EDGE_STATUS_BYTES,
	"edge status must be 128 bytes");
EDGE_STATIC_ASSERT(sizeof(edge_event_v1_t) == EDGE_EVENT_BYTES,
	"edge event must be 32 bytes");

#undef EDGE_STATIC_ASSERT

#ifdef __cplusplus
}
#endif

#endif /* HACKRF_EDGE_WIRE_V1_H */
