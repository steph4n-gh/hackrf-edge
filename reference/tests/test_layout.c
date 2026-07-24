/* SPDX-FileCopyrightText: Copyright 2026 HackRF Edge contributors
 * SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "edge_wire_v1.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define CHECK_OFFSET(type, member, expected) \
	_Static_assert(offsetof(type, member) == (expected), #type "." #member)

CHECK_OFFSET(edge_frame_header_v1_t, magic, 0);
CHECK_OFFSET(edge_frame_header_v1_t, flags, 8);
CHECK_OFFSET(edge_frame_header_v1_t, frame_sequence, 12);
CHECK_OFFSET(edge_frame_header_v1_t, stream_epoch, 16);
CHECK_OFFSET(edge_frame_header_v1_t, config_epoch, 20);
CHECK_OFFSET(edge_frame_header_v1_t, first_input_tick, 24);
CHECK_OFFSET(edge_frame_header_v1_t, dropped_input_samples, 32);
CHECK_OFFSET(edge_frame_header_v1_t, input_sample_rate_hz, 40);
CHECK_OFFSET(edge_frame_header_v1_t, output_sample_count, 44);
CHECK_OFFSET(edge_frame_header_v1_t, decimation, 48);
CHECK_OFFSET(edge_frame_header_v1_t, scale_exp2, 52);
CHECK_OFFSET(edge_frame_header_v1_t, event_count, 54);
CHECK_OFFSET(edge_frame_header_v1_t, payload_bytes, 56);
CHECK_OFFSET(edge_frame_header_v1_t, header_crc32c, 60);

CHECK_OFFSET(edge_capabilities_v1_t, capability_flags, 8);
CHECK_OFFSET(edge_capabilities_v1_t, build_id, 44);
CHECK_OFFSET(edge_capabilities_v1_t, crc32c, 60);

CHECK_OFFSET(edge_config_v1_t, flags, 8);
CHECK_OFFSET(edge_config_v1_t, input_sample_rate_hz, 12);
CHECK_OFFSET(edge_config_v1_t, target_payload_bytes, 16);
CHECK_OFFSET(edge_config_v1_t, apply_at_input_tick, 20);
CHECK_OFFSET(edge_config_v1_t, crc32c, 28);

CHECK_OFFSET(edge_status_v1_t, snapshot_sequence, 8);
CHECK_OFFSET(edge_status_v1_t, stream_epoch, 24);
CHECK_OFFSET(edge_status_v1_t, input_sample_rate_hz, 40);
CHECK_OFFSET(edge_status_v1_t, input_tick, 56);
CHECK_OFFSET(edge_status_v1_t, m0_count_bytes, 80);
CHECK_OFFSET(edge_status_v1_t, shortfall_count, 104);
CHECK_OFFSET(edge_status_v1_t, last_transition_input_tick, 112);
CHECK_OFFSET(edge_status_v1_t, crc32c, 124);

CHECK_OFFSET(edge_event_v1_t, input_tick, 0);
CHECK_OFFSET(edge_event_v1_t, type, 16);
CHECK_OFFSET(edge_event_v1_t, value0, 20);
CHECK_OFFSET(edge_event_v1_t, crc32c, 28);

static uint32_t crc32c(const uint8_t* data, size_t length)
{
	uint32_t crc = EDGE_CRC32C_INIT;
	for (size_t i = 0; i < length; ++i) {
		crc ^= data[i];
		for (unsigned bit = 0; bit < 8; ++bit) {
			const uint32_t mask = (uint32_t) -(int32_t) (crc & 1u);
			crc = (crc >> 1) ^ (EDGE_CRC32C_REFLECTED_POLYNOMIAL & mask);
		}
	}
	return crc ^ EDGE_CRC32C_XOROUT;
}

int main(void)
{
	static const uint8_t check[] = "123456789";
	assert(EDGE_ABI_WVALUE == 0x0100u);
	assert(EDGE_MAGIC_FRAME == 0x45474445u);
	assert(crc32c(check, sizeof(check) - 1u) == 0xe3069283u);
	puts("HackRF Edge wire v1 layout and CRC32C checks passed");
	return 0;
}
