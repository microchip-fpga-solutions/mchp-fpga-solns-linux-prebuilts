/* SPDX-License-Identifier: MIT */
/*
 * microchip-gponoltmac-omci_msg.h
 *
 * Simple C API to compose ITU-T G.988 OMCI **Baseline** message set frames.
 * Works together with the class-ID / attribute-descriptor macros in
 * microchip-gponoltmac-omci_me.h.
 *
 * Baseline frame layout (48 bytes total):
 *
 *   offset 0..1   Transaction Correlation Identifier (TCI)
 *   offset 2      Message Type byte  = AR|AK|MessageTypeCode
 *   offset 3      Device Identifier  = 0x0A (baseline)
 *   offset 4..5   Managed Entity Class ID
 *   offset 6..7   Managed Entity Instance ID
 *   offset 8..39  Message Contents (32 bytes, zero padded)
 *   offset 40..43 Trailer (fixed value 40 / 0x00000028)
 *   offset 44..47 MIC (Message Integrity Check)
 *
 * About the MIC field
 * --------------------
 * Default (this project's GPON convention): MIC = CRC-32/BZIP2 (poly
 * 0x04C11DB7, init 0xFFFFFFFF, no reflection, final complement) computed
 * over bytes[0:44] (header + content + trailer), stored big-endian. See
 * microchip-gponoltmac-omci_crc32.h.
 *
 * Optional: ITU-T G.988's Enhanced Security Control amendment instead
 * defines this field as the leftmost 4 bytes of an AES-128 CMAC (RFC 4493)
 * over (direction_byte || bytes[0:44]), using a session key from the
 * EnhancedSecurityControl ME key exchange. Call omci_mic_enable() to switch
 * to this mode (only meaningful once that key exchange has actually been
 * negotiated with the ONU); omci_mic_disable() reverts to the CRC32 default.
 *
 * This file intentionally keeps the API minimal:
 *   - One-shot builder functions for all the fixed-format messages
 *     (MIB Reset, MIB Upload, Delete, Reboot, Synchronize Time, ...).
 *   - init / add_attr / finish builder pattern for the three messages that
 *     carry a variable attribute list: Create, Set, and Get.
 *
 * Copyright (C) 2026 Microchip Technology Inc. and its subsidiaries
 * Author: svc-fpga-sol <svc-fpga-sol@microchip.com>
 */
#ifndef OMCI_MSG_H
#define OMCI_MSG_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#include "microchip-gponoltmac-omci_me.h"

/* ===================================================================== */
/* Frame constants                                                       */
/* ===================================================================== */
#define OMCI_FRAME_LEN          48U
#define OMCI_HEADER_LEN          8U
#define OMCI_CONTENT_LEN        32U   /* baseline message content size   */
#define OMCI_TRAILER_VALUE      40U   /* fixed trailer length field      */
#define OMCI_DEVICE_ID_BASELINE 0x0AU

/* Offsets within the 48-byte frame */
#define OMCI_OFF_TCI             0U
#define OMCI_OFF_MSGTYPE         2U
#define OMCI_OFF_DEVICE_ID       3U
#define OMCI_OFF_CLASS_ID        4U
#define OMCI_OFF_INSTANCE_ID     6U
#define OMCI_OFF_CONTENT         8U
#define OMCI_OFF_TRAILER        40U
#define OMCI_OFF_MIC            44U

/* AR / AK bits (combined with the MsgType code to form the Message Type byte) */
#define OMCI_AK   0x20U   /* Acknowledgment             */
#define OMCI_AR   0x40U   /* Acknowledge Request         */

/* Message Type byte = AR|AK|code; the code itself occupies the low 5 bits */
#define OMCI_MSG_TYPE_CODE_MASK  0x1FU

/* ===================================================================== */
/* OMCI Message Type codes (ITU-T G.988 Table A.2)                       */
/* ===================================================================== */
#define OMCI_MT_CREATE                  4U
#define OMCI_MT_DELETE                  6U
#define OMCI_MT_SET                     8U
#define OMCI_MT_GET                     9U
#define OMCI_MT_GET_ALL_ALARMS         11U
#define OMCI_MT_GET_ALL_ALARMS_NEXT    12U
#define OMCI_MT_MIB_UPLOAD             13U
#define OMCI_MT_MIB_UPLOAD_NEXT        14U
#define OMCI_MT_MIB_RESET              15U
#define OMCI_MT_ALARM_NOTIFICATION     16U  /* ONU -> OLT autonomous       */
#define OMCI_MT_ATTR_VALUE_CHANGE      17U  /* ONU -> OLT autonomous       */
#define OMCI_MT_TEST                   18U
#define OMCI_MT_START_SW_DOWNLOAD      19U
#define OMCI_MT_DOWNLOAD_SECTION       20U
#define OMCI_MT_END_SW_DOWNLOAD        21U
#define OMCI_MT_ACTIVATE_SOFTWARE      22U
#define OMCI_MT_COMMIT_SOFTWARE        23U
#define OMCI_MT_SYNCHRONIZE_TIME       24U
#define OMCI_MT_REBOOT                 25U
#define OMCI_MT_GET_NEXT               26U
#define OMCI_MT_TEST_RESULT            27U  /* ONU -> OLT autonomous       */
#define OMCI_MT_GET_CURRENT_DATA       28U

/* ===================================================================== */
/* Shared attribute-mask bit helper                                       */
/* ===================================================================== */
/*
 * OMCI attribute masks pack attribute #1 into the MSB and attribute #16
 * into the LSB of a 16-bit mask: bit = 1 << (16 - attribute_index).
 * Attribute index 0 (ManagedEntityID) is never part of the mask.
 */
#define OMCI_ATTR_MASK_BIT(attr_index)   ((uint16_t)(1U << (16U - (attr_index))))

/* ===================================================================== */
/* Baseline-specific size limits                                         */
/* ===================================================================== */
#define OMCI_SYNC_TIME_PAYLOAD_LEN        7U  /* year(2)+month+day+hour+min+sec */
#define OMCI_DOWNLOAD_SECTION_MAX_DATA   31U  /* 32-byte content - 1 section# byte */
#define OMCI_SW_MAX_CIRCUIT_PACKS        9U   /* baseline Start/EndSoftwareDownload limit */
#define OMCI_SW_CP_RESULT_ENTRY_LEN       3U  /* per circuit-pack: instance(2) + result(1) */

/* ===================================================================== */
/* Generic frame type                                                    */
/* ===================================================================== */
typedef struct {
    uint8_t buf[OMCI_FRAME_LEN];
} omci_frame_t;

/*
 * Low level helpers - used internally and available if you need to roll
 * your own message types.
 */
void     omci_frame_init(omci_frame_t *f, uint16_t tci, uint8_t msg_type_code,
                          bool ar, bool ak, uint16_t class_id, uint16_t instance_id);
bool     omci_frame_set_content(omci_frame_t *f, const uint8_t *data, size_t len);
void     omci_frame_finalize(omci_frame_t *f);   /* writes trailer + MIC (see MIC modes below) */
void     omci_frame_set_mic(omci_frame_t *f, uint32_t mic); /* manual override, rarely needed */

/*
 * MIC mode switch - CRC32 (default) vs AES-128-CMAC (Enhanced Security
 * Control, opt-in). Only call omci_mic_enable() if message-integrity
 * protection has actually been negotiated with the ONU (EnhancedSecurity
 * Control ME key exchange); otherwise leave the default CRC32 mode active.
 *
 *   ik : 128-bit session integrity key from the security key exchange.
 */
void omci_mic_enable(const uint8_t ik[16]);   /* switch to AES-128-CMAC mode */
void omci_mic_disable(void);                  /* revert to CRC32 mode (default) */

/* Internal (not public API): true when AES-CMAC MIC mode is active. Used by
 * omci_request() to decide whether a MIC mismatch must drop the response. */
bool omci_mic_is_aes_enabled_(void);

/* ===================================================================== */
/* Fixed-format message builders (no attribute payload, or simple fixed
 * fields). Each returns false on bad input (e.g. buffer too long).      */
/* ===================================================================== */

/* MIB Reset Request - ME is always OnuData (class 2), instance 0 */
void omci_mib_reset(omci_frame_t *out, uint16_t tci);

/* MIB Upload Request - ME is always OnuData (class 2), instance 0 */
void omci_mib_upload(omci_frame_t *out, uint16_t tci);

/* MIB Upload Next Request - command_sequence selects which MIB entry to return */
void omci_mib_upload_next(omci_frame_t *out, uint16_t tci, uint16_t command_sequence);

/* Get All Alarms Request - alarm_retrieval_mode: 0 = all, 1 = only active since last MIB upload */
void omci_get_all_alarms(omci_frame_t *out, uint16_t tci, uint8_t alarm_retrieval_mode);

/* Get All Alarms Next Request */
void omci_get_all_alarms_next(omci_frame_t *out, uint16_t tci, uint16_t command_sequence);

/* Delete Request - deletes the ME instance identified by class_id/instance_id */
void omci_delete(omci_frame_t *out, uint16_t tci, uint16_t class_id, uint16_t instance_id);

/* Reboot Request - reboot_condition: 0=reboot uncond., 1=reboot if no reboot in progress, 2=cancel reboot */
void omci_reboot(omci_frame_t *out, uint16_t tci, uint16_t class_id, uint16_t instance_id,
                  uint8_t reboot_condition);

/* Synchronize Time Request - bcd_time must point to 10 bytes: YYYY(2 BCD bytes as binary y/m/d/h/m/s)
 * Layout per G.988: year(2 bytes binary), month(1), day(1), hour(1), minute(1), second(1) = 7 bytes used,
 * pass a 7-byte buffer; remaining content is zero padded automatically. */
void omci_synchronize_time(omci_frame_t *out, uint16_t tci, uint16_t class_id, uint16_t instance_id,
                            const uint8_t time7[7]);

/* Test Request - ME specific payload, passed through as raw bytes (max 27 bytes baseline: 8 hdr + 1 test-type) */
bool omci_test(omci_frame_t *out, uint16_t tci, uint16_t class_id, uint16_t instance_id,
               const uint8_t *data, size_t len);

/* Activate Software Request - instance_id selects the SoftwareImage ME instance to activate */
void omci_activate_software(omci_frame_t *out, uint16_t tci, uint16_t instance_id);

/* Commit Software Request - instance_id selects the SoftwareImage ME instance to commit */
void omci_commit_software(omci_frame_t *out, uint16_t tci, uint16_t instance_id);

/* Start Software Download Request (baseline: up to 9 circuit-pack instances) */
bool omci_start_software_download(omci_frame_t *out, uint16_t tci, uint16_t instance_id,
                                   uint8_t window_size, uint32_t image_size,
                                   const uint16_t *circuit_packs, uint8_t num_circuit_packs);

/* Download Section Request - section_data must be <= 31 bytes (baseline) */
bool omci_download_section(omci_frame_t *out, uint16_t tci, uint16_t instance_id,
                            bool with_response, uint8_t section_number,
                            const uint8_t *section_data, size_t section_len);

/* End Software Download Request (baseline: up to 9 circuit-pack instances) */
bool omci_end_software_download(omci_frame_t *out, uint16_t tci, uint16_t instance_id,
                                 uint32_t crc32, uint32_t image_size,
                                 const uint16_t *circuit_packs, uint8_t num_circuit_packs);

/* Get Current Data Request - attr_desc selects one attribute (from microchip-gponoltmac-omci_me.h) */
void omci_get_current_data(omci_frame_t *out, uint16_t tci, uint16_t instance_id, uint32_t attr_desc);

/*
 * Get Next Request - attr_desc selects one table attribute, command_sequence
 * (0-based) selects which OMCI_GET_NEXT_DATA_LEN-byte chunk of that
 * attribute's raw concatenated data to fetch.
 *
 * Typical sequence to read a whole table attribute:
 *   1. Use omci_attr_builder_t (OMCI_BUILD_GET mode) to send a plain Get for
 *      attr_desc, then omci_attr_reader_get_table_size() (microchip-gponoltmac-omci_resp.h) on the
 *      response to learn the total size in bytes.
 *   2. Call omci_get_next() with command_sequence = 0, 1, 2, ... and use
 *      omci_get_next_append() (microchip-gponoltmac-omci_resp.h) on each response to assemble the
 *      bytes into your own buffer, until the total size from step 1 has been
 *      collected.
 *   3. Walk the assembled buffer one row at a time with omci_table_row_next()
 *      (microchip-gponoltmac-omci_resp.h).
 */
void omci_get_next(omci_frame_t *out, uint16_t tci, uint16_t instance_id,
                    uint32_t attr_desc, uint16_t command_sequence);

/* ===================================================================== */
/* Attribute-list builder: used for Create, Set, and Get                 */
/* ===================================================================== */
typedef enum {
    OMCI_BUILD_CREATE,   /* content = attribute values, in ascending index order, no mask field */
    OMCI_BUILD_SET,      /* content = 2-byte attribute mask + attribute values                  */
    OMCI_BUILD_GET,      /* content = 2-byte attribute mask only (no values)                    */
} omci_build_mode_t;

typedef struct {
    omci_build_mode_t mode;
    uint16_t          tci;
    uint16_t          class_id;
    uint16_t          instance_id;
    uint16_t          attr_mask;               /* accumulated as attributes are added            */
    uint8_t           payload[OMCI_CONTENT_LEN];
    uint8_t           payload_len;             /* bytes used in payload so far                   */
    int               last_index;              /* last attribute index added (-1 = none yet)     */
    bool              error;                   /* set if any add_attr call failed                */
} omci_attr_builder_t;

/* Start building a Create / Set / Get message for the given ME instance. */
void omci_attr_builder_init(omci_attr_builder_t *b, omci_build_mode_t mode,
                             uint16_t tci, uint16_t class_id, uint16_t instance_id);

/*
 * Add one attribute to the message being built.
 *
 *   attr_desc : one of the OMCI_ATTR_<ME>_<ATTR> macros from microchip-gponoltmac-omci_me.h
 *   value     : pointer to the attribute's raw (big-endian / wire-format) bytes.
 *               Ignored (may be NULL) when mode == OMCI_BUILD_GET.
 *
 * Attributes MUST be added in ascending attribute-index order (matches the
 * wire format requirement).
 *
 * Table attributes (TABLE flag set in attr_desc) ARE supported, with one
 * caveat per mode:
 *   - OMCI_BUILD_GET  : behaves exactly like a scalar attribute - only the
 *                       mask bit is set, value is ignored. The Get Response
 *                       for a table attribute does NOT carry table data; it
 *                       carries a 4-byte total-size-in-bytes indicator. Use
 *                       omci_attr_reader_get_table_size() (microchip-gponoltmac-omci_resp.h) to
 *                       read it, then fetch the actual rows with repeated
 *                       omci_get_next() requests.
 *   - OMCI_BUILD_CREATE / OMCI_BUILD_SET : value must point to exactly ONE
 *                       table row, i.e. OMCI_ATTR_GET_SIZE(attr_desc) bytes
 *                       (the per-row size baked into the descriptor). The
 *                       baseline message format can only carry a single row
 *                       per Create/Set - there is no way to set/create
 *                       multiple rows in one baseline PDU (that requires the
 *                       Extended message set, not supported by this builder).
 *
 * Attributes whose size is unknown/variable/opaque (encoded as the
 * OMCI_ATTR_SIZE_VARIABLE sentinel - this includes a handful of table
 * attributes with no fixed row layout, e.g. ReplyTable, BufferTable) remain
 * unsupported in CREATE/SET mode, since there is no way to know how many
 * bytes to pack generically.
 *
 * Returns false (and marks the builder as errored) if:
 *   - it is added out of ascending-index order,
 *   - it belongs to a different ME class than the one passed to init(),
 *   - in CREATE/SET mode, the attribute size is unknown (OMCI_ATTR_SIZE_VARIABLE),
 *   - there is no room left in the 32-byte baseline content area.
 */
bool omci_attr_builder_add(omci_attr_builder_t *b, uint32_t attr_desc, const uint8_t *value);

/*
 * Finish building the message, writing the resulting frame into *out*.
 * Returns false if the builder is in an error state (see omci_attr_builder_add).
 */
bool omci_attr_builder_finish(omci_attr_builder_t *b, omci_frame_t *out);

#endif /* OMCI_MSG_H */
