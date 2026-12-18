/* SPDX-License-Identifier: MIT */
/*
 * @file        microchip_polarfire_gpon_api.h
 * @brief       API's for Microchip Polarfire based GPON solution.
 *
 * This file contains the API header interface for the Microchip Polarfire based GPON solution.
 *
 * Copyright (C) 2026 Microchip Technology Inc. and its subsidiaries
 * Author: svc-fpga-sol <svc-fpga-sol@microchip.com>
 */

#ifndef MICROCHIP_GPON_API_H
#define MICROCHIP_GPON_API_H

/*
 * Public API of the Microchip PolarFire GPON OLT stack.
 *
 * Implemented by three shared libraries; applications link the ones they use:
 *   libmchp-gponoltmac-ploam.so  port lifecycle, PLOAM protocol, ONU / alloc-ID / GEM-ID pools,
 *                ranging, SN request, password and key handling, eventfd/RX.
 *   libmchp-gponoltmac-omci.so   OMCI requests (create/set/get/MIB upload/reboot), OMCI GEM
 *                configuration and receive callbacks.
 *   libmchp-gponoltmac-dba.so    DBA scheduler lifecycle (mchp_gpon_olt_dba_start/stop) and the
 *                DBA profile, allocation and scheduler APIs.
 *
 * Every prototype in this file is implemented by one of the libraries above.
 * and are not part of this API.
 */

#include <stdint.h>
#include <stddef.h>

/*
 * MCHP_GPON_RET_VAL
 *
 * All public mchp_gpon_olt_* APIs return a signed 32-bit integer. Status
 * values are encoded as (category << 16) | subcode. The upper 16 bits
 * identify the API functional area; the lower 16 bits identify the
 * specific condition. Category 0 is reserved so legal ID-returning APIs
 * (which produce values in [0, 0xFFFF]) are numerically distinguishable
 * from status codes - callers can test `(ret & 0xFFFF0000) != 0` to
 * detect a status value.
 *
 * Composition macros:
 *   MCHP_GPON_RET_CODE(cat, sub)   compose a status value
 *   MCHP_GPON_RET_CAT(v)           extract the category
 *   MCHP_GPON_RET_SUB(v)           extract the subcode
 *   MCHP_GPON_RET_IS_STATUS(v)     non-zero if v is a status (not an id)
 *
 * Status APIs never return negative values. Success is the category's
 * SUCCESS code (for OMCI: MCHP_GPON_OMCI_SUCCESS, which is non-zero), so
 * callers compare with the success code, not with 0 or -1.
 * Count- or id-returning APIs return the value on success and a status
 * code on failure; test those with MCHP_GPON_RET_IS_STATUS().
 */

#define MCHP_GPON_RET_CAT_SHIFT        16
#define MCHP_GPON_RET_CAT_MASK         ((int32_t)0xFFFF0000)
#define MCHP_GPON_RET_SUB_MASK         ((int32_t)0x0000FFFF)
#define MCHP_GPON_RET_CODE(cat, sub) \
	((int32_t)(((uint32_t)(cat) << MCHP_GPON_RET_CAT_SHIFT) | \
		   ((uint32_t)(sub) & 0xFFFFu)))
#define MCHP_GPON_RET_CAT(v)           (((uint32_t)(v) >> MCHP_GPON_RET_CAT_SHIFT) & 0xFFFFu)
#define MCHP_GPON_RET_SUB(v)           ((uint32_t)(v) & 0xFFFFu)
#define MCHP_GPON_RET_IS_STATUS(v)     (((uint32_t)(v) & 0xFFFF0000u) != 0u)

/* ---------- Categories (upper 16 bits) ---------- */
#define MCHP_GPON_RET_CAT_GENERIC      0x0001
#define MCHP_GPON_RET_CAT_PORT         0x0002
#define MCHP_GPON_RET_CAT_ONU_ID       0x0003
#define MCHP_GPON_RET_CAT_ALLOC_ID     0x0004
#define MCHP_GPON_RET_CAT_GEM_ID       0x0005
#define MCHP_GPON_RET_CAT_ONU          0x0006
#define MCHP_GPON_RET_CAT_UOH          0x0007
#define MCHP_GPON_RET_CAT_EBL          0x0008
#define MCHP_GPON_RET_CAT_DISCOVER     0x0009
#define MCHP_GPON_RET_CAT_RANGING      0x000A
#define MCHP_GPON_RET_CAT_PASSWORD     0x000B
#define MCHP_GPON_RET_CAT_KEY          0x000C
#define MCHP_GPON_RET_CAT_DBA          0x000D
#define MCHP_GPON_RET_CAT_SCHED        0x000E
#define MCHP_GPON_RET_CAT_MIB          0x000F
#define MCHP_GPON_RET_CAT_OMCI         0x0010
#define MCHP_GPON_RET_CAT_MAP          0x0011

/* ---------- Common subcodes (lower 16 bits) ---------- */
#define MCHP_GPON_SUB_SUCCESS          0x0001
#define MCHP_GPON_SUB_FAIL             0x0002
#define MCHP_GPON_SUB_INVALID_ARG      0x0003
#define MCHP_GPON_SUB_INVALID_RANGE    0x0004
#define MCHP_GPON_SUB_OUT_OF_RANGE     0x0005
#define MCHP_GPON_SUB_IN_RANGE         0x0006
#define MCHP_GPON_SUB_NOT_SET          0x0007
#define MCHP_GPON_SUB_NOT_FOUND        0x0008
#define MCHP_GPON_SUB_ALREADY_EXISTS   0x0009
#define MCHP_GPON_SUB_NOT_ALLOCATED    0x000A
#define MCHP_GPON_SUB_IN_USE           0x000B
#define MCHP_GPON_SUB_AVAILABLE        0x000C
#define MCHP_GPON_SUB_NO_FREE          0x000D
#define MCHP_GPON_SUB_FULL             0x000E
#define MCHP_GPON_SUB_OVERLAP          0x000F
#define MCHP_GPON_SUB_PRECONDITION     0x0010
#define MCHP_GPON_SUB_NOT_ACTIVE       0x0011
#define MCHP_GPON_SUB_STILL_ACTIVE     0x0012
#define MCHP_GPON_SUB_STILL_MAPPED     0x0013
#define MCHP_GPON_SUB_NOT_MAPPED       0x0014
#define MCHP_GPON_SUB_MAP_FAILED       0x0015
#define MCHP_GPON_SUB_RESERVED_DEFAULT 0x0016
#define MCHP_GPON_SUB_ENABLED          0x0017
#define MCHP_GPON_SUB_ENABLE_FAILED    0x0018
#define MCHP_GPON_SUB_DISABLED         0x0019
#define MCHP_GPON_SUB_DISABLE_FAILED   0x001A
#define MCHP_GPON_SUB_DISCOVERED       0x001B
#define MCHP_GPON_SUB_ABSENT           0x001C
#define MCHP_GPON_SUB_WAIT             0x001D
#define MCHP_GPON_SUB_TIMEDOUT         0x001E
#define MCHP_GPON_SUB_NOT_RESERVED     0x001F

/* ---------- OMCI category subcodes (CAT_OMCI only) ----------
 * 0x0020..0x002F: local (library) failures.
 * 0x0030..0x003F: ONU Result codes, ITU-T G.988 Table A.1, value + 0x30.
 *                 Result 1 maps to 0x0031, result 9 to 0x0039. */
#define MCHP_GPON_OMCI_SUB_SEND_FAILED       0x0020 /* PLOAM/driver transmit failed */
#define MCHP_GPON_OMCI_SUB_BUILD_FAILED      0x0021 /* request frame could not be built */
#define MCHP_GPON_OMCI_SUB_BAD_RESPONSE      0x0022 /* malformed or unexpected response */
#define MCHP_GPON_OMCI_SUB_BUFFER_TOO_SMALL 0x0023 /* caller buffer smaller than the data */
#define MCHP_GPON_OMCI_SUB_WRONG_TYPE        0x0024 /* frame is not the expected notification */
#define MCHP_GPON_OMCI_SUB_NO_WAITER         0x0025 /* all response waiters in use */
#define MCHP_GPON_OMCI_SUB_ONU_PROCESSING   0x0031 /* ONU result 1: processing error */
#define MCHP_GPON_OMCI_SUB_ONU_NOT_SUPPORTED 0x0032 /* ONU result 2 */
#define MCHP_GPON_OMCI_SUB_ONU_PARAMETER    0x0033 /* ONU result 3: parameter error */
#define MCHP_GPON_OMCI_SUB_ONU_UNKNOWN_ME   0x0034 /* ONU result 4: unknown managed entity */
#define MCHP_GPON_OMCI_SUB_ONU_UNKNOWN_INST 0x0035 /* ONU result 5: unknown instance */
#define MCHP_GPON_OMCI_SUB_ONU_DEVICE_BUSY  0x0036 /* ONU result 6 */
#define MCHP_GPON_OMCI_SUB_ONU_INST_EXISTS  0x0037 /* ONU result 7 */
#define MCHP_GPON_OMCI_SUB_ONU_ATTR_FAILED  0x0039 /* ONU result 9: attribute(s) failed */

/* ONU-ID value meaning "no ONU-ID" (returned by get_available_onuid() when every ID is in use). */
#define MCHP_GPON_ONU_ID_INVALID        255u

/* MIB category subcode (CAT_MIB): a requested attribute is not in the stored entry. */
#define MCHP_GPON_MIB_SUB_ATTR_MISSING      0x0040

typedef enum {
	/* ------------------------------------------------------------
	 * Generic category - shared success / failure codes.
	 * ------------------------------------------------------------ */
	MCHP_GPON_SUCCESS                   = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GENERIC, MCHP_GPON_SUB_SUCCESS),       /* 0x00010001 */
	MCHP_GPON_FAIL                      = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GENERIC, MCHP_GPON_SUB_FAIL),          /* 0x00010002 */
	MCHP_GPON_INVALID_ARG               = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GENERIC, MCHP_GPON_SUB_INVALID_ARG),   /* 0x00010003 */

	/* ------------------------------------------------------------
	 * Port category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_INVALID_PORT_ID           = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_PORT, MCHP_GPON_SUB_NOT_FOUND),        /* 0x00020008 */
	MCHP_GPON_PORT_ENABLED              = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_PORT, MCHP_GPON_SUB_ENABLED),          /* 0x00020017 */
	MCHP_GPON_PORT_ENABLE_FAILED        = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_PORT, MCHP_GPON_SUB_ENABLE_FAILED),    /* 0x00020018 */
	MCHP_GPON_PORT_DISABLED             = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_PORT, MCHP_GPON_SUB_DISABLED),         /* 0x00020019 */
	MCHP_GPON_PORT_DISABLE_FAILED       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_PORT, MCHP_GPON_SUB_DISABLE_FAILED),   /* 0x0002001A */

	/* ------------------------------------------------------------
	 * ONU-ID pool category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_ONU_ID_RANGE_SET_SUCCESS  = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU_ID, MCHP_GPON_SUB_SUCCESS),         /* 0x00030001 */
	MCHP_GPON_INVALID_ONU_ID_RANGE      = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU_ID, MCHP_GPON_SUB_INVALID_RANGE),  /* 0x00030004 */
	MCHP_GPON_ONU_ID_OUT_OF_RANGE       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU_ID, MCHP_GPON_SUB_OUT_OF_RANGE),   /* 0x00030005 */
	MCHP_GPON_ONU_ID_IN_RANGE           = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU_ID, MCHP_GPON_SUB_IN_RANGE),       /* 0x00030006 */
	MCHP_GPON_ONU_ID_RANGE_NOT_SET      = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU_ID, MCHP_GPON_SUB_NOT_SET),        /* 0x00030007 */
	MCHP_GPON_ONU_ID_NOT_ALLOCATED      = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU_ID, MCHP_GPON_SUB_NOT_ALLOCATED),  /* 0x0003000A */
	MCHP_GPON_ONU_ID_IN_USE             = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU_ID, MCHP_GPON_SUB_IN_USE),         /* 0x0003000B */
	MCHP_GPON_ONU_ID_AVAILABLE          = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU_ID, MCHP_GPON_SUB_AVAILABLE),      /* 0x0003000C */
	MCHP_GPON_ONU_ID_NO_FREE            = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU_ID, MCHP_GPON_SUB_NO_FREE),        /* 0x0003000D */
	MCHP_GPON_ONU_ID_NOT_RESERVED       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU_ID, MCHP_GPON_SUB_NOT_RESERVED),   /* 0x0003001F */
	MCHP_GPON_ONU_ID_STILL_ACTIVE       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU_ID, MCHP_GPON_SUB_STILL_ACTIVE),   /* 0x00030012 */

	/* ------------------------------------------------------------
	 * Alloc-ID pool category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_ALLOC_ID_RANGE_SET_SUCCESS = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_SUCCESS),      /* 0x00040001 */
	MCHP_GPON_INVALID_ALLOC_ID_RANGE    = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_INVALID_RANGE),/* 0x00040004 */
	MCHP_GPON_ALLOC_ID_RANGE_NOT_SET    = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_NOT_SET),       /* 0x00040007 */
	MCHP_GPON_ALLOC_ID_RANGE_FULL       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_FULL),          /* 0x0004000E */
	MCHP_GPON_ALLOC_ID_RANGE_OVERLAP    = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_OVERLAP),       /* 0x0004000F */
	MCHP_GPON_ALLOC_ID_RESERVED_DEFAULT = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_RESERVED_DEFAULT),/* 0x00040016 */
	MCHP_GPON_ALLOC_ID_NOT_RESERVED     = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_NOT_RESERVED),  /* 0x0004001F */
	MCHP_GPON_ALLOC_ID_IN_USE           = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_IN_USE),        /* 0x0004000B */
	MCHP_GPON_ALLOC_ID_NO_FREE          = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_NO_FREE),       /* 0x0004000D */
	MCHP_GPON_ALLOC_ID_STILL_ACTIVE     = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_STILL_ACTIVE),  /* 0x00040012 */
	MCHP_GPON_ALLOC_ID_NOT_ACTIVE       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_NOT_ACTIVE),    /* 0x00040011 */
	MCHP_GPON_ALLOC_ID_MAP_FAILED       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_MAP_FAILED),    /* 0x00040015 */
	MCHP_GPON_ALLOC_ID_NOT_MAPPED       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ALLOC_ID, MCHP_GPON_SUB_NOT_MAPPED),    /* 0x00040014 */

	/* ------------------------------------------------------------
	 * GEM-ID pool category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_GEM_ID_RANGE_SET_SUCCESS  = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GEM_ID, MCHP_GPON_SUB_SUCCESS),         /* 0x00050001 */
	MCHP_GPON_INVALID_GEM_ID_RANGE      = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GEM_ID, MCHP_GPON_SUB_INVALID_RANGE),  /* 0x00050004 */
	MCHP_GPON_GEM_ID_RANGE_FULL         = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GEM_ID, MCHP_GPON_SUB_FULL),           /* 0x0005000E */
	MCHP_GPON_GEM_ID_RANGE_OVERLAP      = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GEM_ID, MCHP_GPON_SUB_OVERLAP),        /* 0x0005000F */
	MCHP_GPON_GEM_ID_NOT_RESERVED       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GEM_ID, MCHP_GPON_SUB_NOT_RESERVED),   /* 0x0005001F */
	MCHP_GPON_GEM_ID_IN_USE             = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GEM_ID, MCHP_GPON_SUB_IN_USE),         /* 0x0005000B */
	MCHP_GPON_GEM_ID_NO_FREE            = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GEM_ID, MCHP_GPON_SUB_NO_FREE),        /* 0x0005000D */
	MCHP_GPON_GEM_ID_ALREADY_MAPPED     = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GEM_ID, MCHP_GPON_SUB_STILL_MAPPED),   /* 0x00050013 */
	MCHP_GPON_GEM_ID_NOT_MAPPED         = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GEM_ID, MCHP_GPON_SUB_NOT_MAPPED),     /* 0x00050014 */
	MCHP_GPON_GEM_ID_MAP_FAILED         = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_GEM_ID, MCHP_GPON_SUB_MAP_FAILED),     /* 0x00050015 */

	/* ------------------------------------------------------------
	 * ONU state category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_ONU_NOT_ACTIVE            = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_ONU, MCHP_GPON_SUB_NOT_ACTIVE),         /* 0x00060011 */

	/* ------------------------------------------------------------
	 * Upstream overhead (UOH) category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_UOH_SET_SUCCESS           = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_UOH, MCHP_GPON_SUB_SUCCESS),            /* 0x00070001 */
	MCHP_GPON_UOH_SET_FAILED            = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_UOH, MCHP_GPON_SUB_FAIL),               /* 0x00070002 */

	/* ------------------------------------------------------------
	 * Extended burst length (EBL) category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_EBL_SET_SUCCESS           = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_EBL, MCHP_GPON_SUB_SUCCESS),            /* 0x00080001 */
	MCHP_GPON_EBL_SET_FAILED            = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_EBL, MCHP_GPON_SUB_FAIL),               /* 0x00080002 */

	/* ------------------------------------------------------------
	 * ONU discovery category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_DISCOVER_ONU_AVAILABLE    = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_DISCOVER, MCHP_GPON_SUB_DISCOVERED),    /* 0x0009001B */
	MCHP_GPON_DISCOVER_ONU_ABSENT       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_DISCOVER, MCHP_GPON_SUB_ABSENT),        /* 0x0009001C */

	/* ------------------------------------------------------------
	 * Ranging category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_RANGING_RESPONSE_SUCCESS  = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_RANGING, MCHP_GPON_SUB_SUCCESS),        /* 0x000A0001 */
	MCHP_GPON_RANGING_RESPONSE_FAILED   = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_RANGING, MCHP_GPON_SUB_FAIL),           /* 0x000A0002 */
	MCHP_GPON_RANGING_RESPONSE_WAIT     = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_RANGING, MCHP_GPON_SUB_WAIT),           /* 0x000A001D */

	/* ------------------------------------------------------------
	 * Password-verify category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_PASSWORD_VERIFY_SUCCESS   = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_PASSWORD, MCHP_GPON_SUB_SUCCESS),       /* 0x000B0001 */
	MCHP_GPON_PASSWORD_VERIFY_FAILED    = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_PASSWORD, MCHP_GPON_SUB_FAIL),          /* 0x000B0002 */
	MCHP_GPON_PASSWORD_VERIFY_TIMEDOUT  = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_PASSWORD, MCHP_GPON_SUB_TIMEDOUT),      /* 0x000B001E */

	/* ------------------------------------------------------------
	 * Downstream encryption-key category. Moved out of the password
	 * category to resolve the 0x6000/0x6001 value collision.
	 * ------------------------------------------------------------ */
	MCHP_GPON_KEY_GET_SUCCESS           = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_KEY, MCHP_GPON_SUB_SUCCESS),            /* 0x000C0001 */
	MCHP_GPON_KEY_GET_TIMEDOUT          = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_KEY, MCHP_GPON_SUB_TIMEDOUT),           /* 0x000C001E */

	/* ------------------------------------------------------------
	 * DBA profile category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_DBA_PROFILE_SUCCESS       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_DBA, MCHP_GPON_SUB_SUCCESS),            /* 0x000D0001 */
	MCHP_GPON_DBA_PROFILE_FAIL          = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_DBA, MCHP_GPON_SUB_FAIL),               /* 0x000D0002 */
	MCHP_GPON_DBA_PROFILE_INVALID_ARG   = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_DBA, MCHP_GPON_SUB_INVALID_ARG),        /* 0x000D0003 */
	MCHP_GPON_DBA_PROFILE_NOT_FOUND     = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_DBA, MCHP_GPON_SUB_NOT_FOUND),          /* 0x000D0008 */
	MCHP_GPON_DBA_PROFILE_EXISTS        = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_DBA, MCHP_GPON_SUB_ALREADY_EXISTS),     /* 0x000D0009 */
	MCHP_GPON_DBA_PROFILE_FULL          = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_DBA, MCHP_GPON_SUB_FULL),               /* 0x000D000E */
	MCHP_GPON_DBA_PROFILE_MAP_FAILED    = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_DBA, MCHP_GPON_SUB_MAP_FAILED),         /* 0x000D0015 */
	MCHP_GPON_DBA_PROFILE_IN_USE        = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_DBA, MCHP_GPON_SUB_IN_USE),            /* 0x000D000B */

	/* ------------------------------------------------------------
	 * DBA scheduler category.
	 * ------------------------------------------------------------ */
	MCHP_GPON_SCHED_SUCCESS             = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_SCHED, MCHP_GPON_SUB_SUCCESS),          /* 0x000E0001 */
	MCHP_GPON_SCHED_INVALID_ARG         = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_SCHED, MCHP_GPON_SUB_INVALID_ARG),      /* 0x000E0003 */

	/* ------------------------------------------------------------
	 * MIB category - stored MIB (application buffer) state.
	 * ------------------------------------------------------------ */
	MCHP_GPON_MIB_STORAGE_NOT_SET       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_MIB, MCHP_GPON_SUB_NOT_SET),           /* 0x000F0007 */
	MCHP_GPON_MIB_NO_SPACE              = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_MIB, MCHP_GPON_SUB_NO_FREE),           /* 0x000F000D */
	MCHP_GPON_MIB_ENTRY_NOT_FOUND       = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_MIB, MCHP_GPON_SUB_NOT_FOUND),         /* 0x000F0008 */
	MCHP_GPON_MAP_FAILED                = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_MAP, MCHP_GPON_SUB_FAIL),              /* 0x00110002 */
	MCHP_GPON_MIB_ATTR_MISSING          = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_MIB, MCHP_GPON_MIB_SUB_ATTR_MISSING),  /* 0x000F0040 */

	/* ------------------------------------------------------------
	 * OMCI category - status of the mchp_gpon_olt_omci_* APIs.
	 * Success is MCHP_GPON_OMCI_SUCCESS (non-zero), so callers test
	 * for it explicitly. Failures are never negative.
	 * ------------------------------------------------------------ */
	MCHP_GPON_OMCI_SUCCESS              = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_SUB_SUCCESS),          /* 0x00100001 */
	MCHP_GPON_OMCI_FAIL                 = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_SUB_FAIL),             /* 0x00100002 */
	MCHP_GPON_OMCI_INVALID_ARG          = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_SUB_INVALID_ARG),      /* 0x00100003 */
	MCHP_GPON_OMCI_NO_FREE_TCI          = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_SUB_NO_FREE),          /* 0x0010000D */
	MCHP_GPON_OMCI_TIMEDOUT             = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_SUB_TIMEDOUT),         /* 0x0010001E */
	MCHP_GPON_OMCI_SEND_FAILED          = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_SEND_FAILED), /* 0x00100020 */
	MCHP_GPON_OMCI_BUILD_FAILED         = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_BUILD_FAILED),/* 0x00100021 */
	MCHP_GPON_OMCI_BAD_RESPONSE         = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_BAD_RESPONSE),/* 0x00100022 */
	MCHP_GPON_OMCI_BUFFER_TOO_SMALL     = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_BUFFER_TOO_SMALL),/* 0x00100023 */
	MCHP_GPON_OMCI_WRONG_TYPE           = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_WRONG_TYPE), /* 0x00100024 */
	MCHP_GPON_OMCI_NO_WAITER            = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_NO_WAITER),  /* 0x00100025 */

	/* ONU Result codes (ITU-T G.988 Table A.1). */
	MCHP_GPON_OMCI_ONU_PROCESSING_ERROR = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_ONU_PROCESSING),   /* 0x00100031 */
	MCHP_GPON_OMCI_ONU_NOT_SUPPORTED    = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_ONU_NOT_SUPPORTED), /* 0x00100032 */
	MCHP_GPON_OMCI_ONU_PARAMETER_ERROR  = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_ONU_PARAMETER),   /* 0x00100033 */
	MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY   = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_ONU_UNKNOWN_ME),   /* 0x00100034 */
	MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_ONU_UNKNOWN_INST), /* 0x00100035 */
	MCHP_GPON_OMCI_ONU_DEVICE_BUSY      = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_ONU_DEVICE_BUSY),   /* 0x00100036 */
	MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS  = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_ONU_INST_EXISTS),   /* 0x00100037 */
	MCHP_GPON_OMCI_ONU_ATTR_FAILED      = MCHP_GPON_RET_CODE(MCHP_GPON_RET_CAT_OMCI, MCHP_GPON_OMCI_SUB_ONU_ATTR_FAILED),    /* 0x00100039 */

} MCHP_GPON_RET_VAL;

/**
 * @brief Return a human-readable string for a MCHP_GPON_RET_VAL code.
 *
 * Similar in spirit to strerror(). The returned pointer is a string
 * literal with static storage; the caller must NOT free it. Thread-safe.
 * Unknown values yield a generic "Unknown MCHP_GPON return value" string.
 *
 * @param ret_val A value returned by a mchp_gpon_olt_* API (typically a
 *                MCHP_GPON_RET_VAL enum constant).
 * @return const char * pointer to a NUL-terminated description.
 */
const char *mchp_gpon_olt_strerror(int ret_val);

/**
 * @brief Get the GPON OLT ports.
 * 
 * @param portid Pointer to store the port ID.
 * @param numports Number of ports.
 * @return Number of ports filled in (0 or more).
 */
int mchp_gpon_olt_get_ports(uint32_t *portid, int numports);

/**
 * @brief Set the ONU ID range for a specific port.
 * 
 * @param portid Port ID.
 * @param first_onuid First ONU ID.
 * @param num_onus Number of ONUs.
 * @return One of:
 *         - MCHP_GPON_INVALID_ONU_ID_RANGE: Invalid ONU-ID range
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_RANGE_SET_SUCCESS: ONU-ID range set successfully
 */
int mchp_gpon_olt_port_set_onuid_range(uint32_t portid, uint8_t first_onuid, uint8_t num_onus);

/**
 * @brief Clear all registered allocation ID ranges for a port.
 *        After this call, the port has zero alloc-id ranges registered and
 *        add_allocid_range() may be used to install new ones.
 *
 * @param portid Port ID.
 * @return One of:
 *         - MCHP_GPON_ALLOC_ID_RANGE_SET_SUCCESS: Alloc-ID range set successfully
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_port_clear_allocid_ranges(uint32_t portid);

/**
 * @brief Add an allocation ID range to the port pool.
 *        Multiple non-contiguous ranges may be registered (up to MAX_ID_RANGES=32).
 *        Fails if the new range overlaps any already-registered range or the
 *        table is full.  Does not clear previously added ranges.
 *        Use port_clear_allocid_ranges() to wipe the table before installing
 *        a fresh set of ranges.
 *
 * @param portid        Port ID.
 * @param first_allocid First allocation ID in the range.
 * @param num_allocids  Number of allocation IDs.
 * @return One of:
 *         - MCHP_GPON_ALLOC_ID_RANGE_FULL: Alloc-ID range table is full
 *         - MCHP_GPON_ALLOC_ID_RANGE_OVERLAP: Alloc-ID range overlaps an existing range
 *         - MCHP_GPON_ALLOC_ID_RANGE_SET_SUCCESS: Alloc-ID range set successfully
 *         - MCHP_GPON_INVALID_ALLOC_ID_RANGE: Invalid Alloc-ID range
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_RANGE_NOT_SET: ONU-ID range not set
 */
int mchp_gpon_olt_port_add_allocid_range(uint32_t portid, uint16_t first_allocid, uint16_t num_allocids);

/**
 * @brief Clear all registered GEM port ID ranges for a port.
 *        After this call, the port has zero gem-id ranges registered and
 *        add_gem_port_id_range() may be used to install new ones.
 *
 * @param portid Port ID.
 * @return One of:
 *         - MCHP_GPON_GEM_ID_RANGE_SET_SUCCESS: GEM port-ID range set successfully
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_port_clear_gem_port_id_ranges(uint32_t portid);

/**
 * @brief Add a GEM port ID range to the port pool.
 *        Multiple non-contiguous ranges may be registered (up to MAX_ID_RANGES=32).
 *        Fails if the new range overlaps any already-registered range or the
 *        table is full.
 *
 * @param portid      Port ID.
 * @param first_gemid First GEM port ID in the range.
 * @param num_gemids  Number of GEM port IDs.
 * @return One of:
 *         - MCHP_GPON_GEM_ID_RANGE_FULL: GEM port-ID range table is full
 *         - MCHP_GPON_GEM_ID_RANGE_OVERLAP: GEM port-ID range overlaps an existing range
 *         - MCHP_GPON_GEM_ID_RANGE_SET_SUCCESS: GEM port-ID range set successfully
 *         - MCHP_GPON_INVALID_GEM_ID_RANGE: Invalid GEM port-ID range
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_port_add_gem_port_id_range(uint32_t portid, uint16_t first_gemid, uint16_t num_gemids);

/**
 * @brief Enable a specific port.
 * 
 * @param portid Port ID.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_PORT_ENABLED: Port enabled
 *         - MCHP_GPON_PORT_ENABLE_FAILED: Port enable failed
 */
int mchp_gpon_olt_port_enable(uint32_t portid);

/**
 * @brief Disable a specific port.
 * 
 * @param portid Port ID.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_PORT_DISABLED: Port disabled
 *         - MCHP_GPON_PORT_DISABLE_FAILED: Port disable failed
 * 	MCHP_GPON_INVALID_PORT_ID
 *	MCHP_GPON_PORT_DISABLED
 *	MCHP_GPON_PORT_DISABLE_FAILED
 */
int mchp_gpon_olt_port_disable(uint32_t portid);

/**
 * @brief Set upstream overhead parameters for a specific port.
 * 
 * @param portid Port ID.
 * @param num_guardbits Number of guard bits.
 * @param num_type1_pbits Number of type 1 preamble bits.
 * @param num_type2_pbits Number of type 2 preamble bits.
 * @param type3_pbits_pattern Type 3 preamble bits pattern.
 * @param delimiter Delimiter.
 * @param status_delay_preeq Status delay pre-equalization.
 * @param status_sn_mask Status SN mask.
 * @param num_sn_transmissions Number of SN transmissions.
 * @param default_onu_transmit_power Default ONU transmit power.
 * @Param preassigned_delay in 32 bytes units
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_UOH_SET_SUCCESS: Upstream overhead parameters set successfully
 * 	MCHP_GPON_INVALID_PORT_ID
 *	MCHP_GPON_UOH_SET_SUCCESS
 */
int mchp_gpon_olt_set_upstream_overhead_params(uint32_t portid, uint8_t num_guardbits,
                                               uint8_t num_type1_pbits, uint8_t num_type2_pbits,
                                               uint8_t type3_pbits_pattern, uint32_t delimiter,
                                               uint8_t status_delay_preeq, uint8_t status_sn_mask,
                                               uint8_t num_sn_transmissions, uint8_t default_onu_transmit_power,
					       uint16_t preassigned_delay);

/**
 * @brief Set extended burst overhead parameters for a specific port.
 * 
 * @param portid Port ID.
 * @param preranged_type3_preamble_bits Pre-ranged type 3 preamble bits.
 * @param operstate_type3_preamble_bits Operational state type 3 preamble bits.
 * @return One of:
 *         - MCHP_GPON_EBL_SET_SUCCESS: Extended-burst parameters set successfully
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_set_extended_burst_overhead_params(uint32_t portid, uint8_t preranged_type3_preamble_bits,
                                                     uint8_t operstate_type3_preamble_bits);

/**
 * @brief Get the serial number of an discovered ONU.
 * 
 * @param portid The port ID.
 * @param serialno Pointer to store the serial number.
 * @return One of:
 *         - MCHP_GPON_DISCOVER_ONU_ABSENT: ONU not discovered (absent / timed out)
 *         - MCHP_GPON_DISCOVER_ONU_AVAILABLE: ONU discovered and available
 *         - MCHP_GPON_EBL_SET_FAILED: Extended-burst parameters set failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_UOH_SET_FAILED: Upstream overhead parameters set failed
 */
int mchp_gpon_olt_get_discovered_onu(uint32_t portid, uint8_t *serialno);

/**
 * @brief ONU state (GPON ONU state machine, one value per ONU slot).
 *
 * ONU_STATE_INITIAL      slot free, no downstream frames seen.
 * ONU_STATE_STANDBY      ONU deactivated by the OLT (Deactivate-ONU).
 * ONU_STATE_SERIAL_NUM   serial number learned (reserved; see discovery).
 * ONU_STATE_RANGING      Assign-ONU-ID sent, ranging in progress.
 * ONU_STATE_OPERATION    ranged and in service, or after a directed POPUP.
 * ONU_STATE_POPUP        broadcast POPUP sent to all active ONUs.
 * ONU_STATE_EMERGENCY_STOP upstream access denied (Disable_Serial_Number 0xFF).
 */
typedef enum {
	ONU_STATE_INITIAL = 0x01, // When OLT does not send any downstream frames
	ONU_STATE_STANDBY = 0x02, // When OLT sends deactivate, ONU moves to standby
	ONU_STATE_SERIAL_NUM = 0x03, // When ONU receives UOH and EBL in STANDBY state
	ONU_STATE_RANGING = 0x04,// When ONU receives assign onu id
	ONU_STATE_OPERATION = 0x05, // After ranging or when ONU detects directed POPUP or swift POPUP message when in POPUP state
	ONU_STATE_POPUP = 0x06, // When ONU detects LOS/LOF or ONU receives broadcast POPUP message
	ONU_STATE_EMERGENCY_STOP = 0x07, // When ONU receives disable request
} ONU_STATE;

/**
 * @brief Get the serial number of an activated ONU by its ONU ID.
 *
 * Returns the serial number recorded when the ONU was activated with
 * mchp_gpon_olt_activate_onu(). Use mchp_gpon_olt_get_discovered_onu() to
 * read the serial of an ONU that has not been activated yet.
 *
 * @param portid The port ID.
 * @param onuid  The ONU ID (as returned by mchp_gpon_olt_activate_onu()).
 * @param serial Buffer of 8 bytes that receives the serial number.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_ARG: Invalid argument
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 *         - MCHP_GPON_ONU_NOT_ACTIVE: ONU is not active
 */
int mchp_gpon_olt_get_onu_serialno(uint32_t portid, uint8_t onuid, uint8_t *serial);

/**
 * @brief Get the version string of libmchp-gponoltmac-ploam.
 *
 * The string is "version: <version>  Build: <date> <time>", for example
 * "version: 0.0.0  Build: Nov 17 2026 11:00:00". The date and time are the
 * compile time of libmchp-gponoltmac-ploam. The returned pointer refers to a static string
 * and must not be freed or modified.
 *
 * @return Pointer to the version string.
 */
const char *mchp_gpon_olt_get_version(void);

/**
 * @brief Get the kernel module version string, read from the driver.
 *
 * The port must be enabled.
 * The returned pointer refers to a static buffer that is overwritten by the
 * next call.
 *
 * @param portid The port ID.
 * @return Version string, or NULL if the port is not enabled or the driver request fails.
 */
const char *mchp_gpon_olt_get_kernel_version(uint32_t portid);

/**
 * @brief Get the version string of libmchp-gponoltmac-omci ("version: <v>  Build: <date> <time>").
 *
 * The returned pointer refers to a static string and must not be freed.
 */
const char *mchp_gpon_olt_omci_get_version(void);

/**
 * @brief Get the version string of libmchp-gponoltmac-dba ("version: <v>  Build: <date> <time>").
 *
 * The returned pointer refers to a static string and must not be freed.
 */
const char *mchp_gpon_olt_dba_get_version(void);

/**
 * @brief Get the state of an ONU.
 *
 * @param portid The port ID.
 * @param onuid  The ONU ID.
 * @param state  Receives one of the ONU_STATE values.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_ARG: Invalid argument
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_get_onu_state(uint32_t portid, uint8_t onuid, uint8_t *state);

/**
 * @brief Find a free ONU ID and reserve it.
 *
 * The first free ONU ID in the port's range is marked reserved by this call.
 *
 * @param portid The port ID.
 * @return The ONU-ID reserved by this call, or MCHP_GPON_ONU_ID_INVALID (255) if no ONU-ID
 *         is free, or MCHP_GPON_INVALID_PORT_ID if the port is unknown.
 */
int mchp_gpon_olt_get_available_onuid(uint32_t portid);

/**
 * @brief Reserve a specific ONU ID if it is available (not yet allocated).
 *
 * @param portid The port ID.
 * @param onuid  The ONU ID to reserve.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_IN_USE: ONU-ID is already in use
 *         - MCHP_GPON_ONU_ID_OUT_OF_RANGE: ONU-ID is out of range
 */
int mchp_gpon_olt_reserve_onuid(uint32_t portid, uint8_t onuid);

/**
 * @brief Reserve any available ONU ID from the configured range.
 *
 * Equivalent to mchp_gpon_olt_get_available_onuid() but with explicit
 * reserve naming and bounded to [first_onu_id, first_onu_id + num_onus).
 *
 * @param portid The port ID.
 * @return The ID on success, or one of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NO_FREE: No free ONU-ID available
 */
int mchp_gpon_olt_reserve_available_onuid(uint32_t portid);

/**
 * @brief Release a reserved ONU ID back to the pool.
 *
 * Symmetric counterpart to mchp_gpon_olt_reserve_onuid() /
 * mchp_gpon_olt_reserve_available_onuid() /
 * mchp_gpon_olt_get_available_onuid().
 *
 * Fails if the ONU is still active (ranging done); the caller must
 * call mchp_gpon_olt_deactivate_onu() first to clear the active bit.
 * deactivate_onu() does NOT by itself drop the pool reservation.
 *
 * @param portid The port ID.
 * @param onuid  The ONU ID to release.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 *         - MCHP_GPON_ONU_ID_NOT_RESERVED: ONU-ID is not reserved
 *         - MCHP_GPON_ONU_ID_OUT_OF_RANGE: ONU-ID is out of range
 *         - MCHP_GPON_ONU_ID_STILL_ACTIVE: ONU-ID is still active (deactivate first)
 */
int mchp_gpon_olt_release_onuid(uint32_t portid, uint8_t onuid);

/**
 * @brief Reserve a specific allocation ID if it is available (not yet allocated).
 *
 * @param portid  The port ID.
 * @param allocid The allocation ID to reserve.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_ALLOC_ID_IN_USE: Alloc-ID is already in use
 *         - MCHP_GPON_ALLOC_ID_RESERVED_DEFAULT: Alloc-ID is a reserved default-mgmt id (== ONU-ID)
 *         - MCHP_GPON_INVALID_ALLOC_ID_RANGE: Invalid Alloc-ID range
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_reserve_allocid(uint32_t portid, uint16_t allocid);

/**
 * @brief Reserve a specific GEM port ID if it is available (not yet allocated).
 *
 * @param portid The port ID.
 * @param gemid  The GEM port ID to reserve.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_GEM_ID_IN_USE: GEM port-ID is already in use
 *         - MCHP_GPON_INVALID_GEM_ID_RANGE: Invalid GEM port-ID range
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_reserve_gem_port_id(uint32_t portid, uint16_t gemid);

/**
 * @brief Release a previously reserved alloc_id back to the pool.
 *
 * Fails if the alloc_id is still mapped to an ONU; call
 * mchp_gpon_olt_deassign_allocid() first.
 *
 * @param portid   The port ID.
 * @param alloc_id The allocation ID to release.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_ALLOC_ID_NOT_RESERVED: Alloc-ID is not reserved
 *         - MCHP_GPON_ALLOC_ID_RESERVED_DEFAULT: Alloc-ID is a reserved default-mgmt id (== ONU-ID)
 *         - MCHP_GPON_ALLOC_ID_STILL_ACTIVE: Alloc-ID is still active (deassign first)
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_release_allocid(uint32_t portid, uint16_t alloc_id);

/**
 * @brief Release a previously reserved GEM port ID back to the pool.
 *
 * Fails if the GEM port ID is still mapped; call
 * mchp_gpon_olt_deassign_gem_port_id() first.
 *
 * @param portid      The port ID.
 * @param gem_port_id The GEM port ID to release.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_GEM_ID_ALREADY_MAPPED: GEM port-ID is already mapped (deassign first)
 *         - MCHP_GPON_GEM_ID_NOT_RESERVED: GEM port-ID is not reserved
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_release_gem_port_id(uint32_t portid, uint16_t gem_port_id);

/**
 * @brief Get an available allocation ID.
 * 
 * @param portid The port ID.
 * @return The ID on success, or one of:
 *         - MCHP_GPON_ALLOC_ID_NO_FREE: No free Alloc-ID available
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *	MCHP_GPON_INVALID_PORT_ID
 *	MCHP_GPON_ONU_ID_NOT_ALLOCATED
 */
int mchp_gpon_olt_get_available_allocid(uint32_t portid);

/**
 * @brief Get an available GEM ID.
 * 
 * @param portid The port ID.
 * @return The ID on success, or one of:
 *         - MCHP_GPON_GEM_ID_NO_FREE: No free GEM port-ID available
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_get_available_gemid(uint32_t portid);

/**
 * @brief Activate an ONU with a given serial number.
 * 
 * @param portid The port ID.
 * @param assign_onuid The ONU ID to assign.
 * @param serialno The serial number of the ONU.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_ALLOC_ID_MAP_FAILED: Alloc-ID mapping failed
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_activate_onu(uint32_t portid, uint8_t assign_onuid, uint8_t *serialno);

/**
 * @brief Deactivate an ONU.
 *
 * Sends PLOAM Deactivate_ONU, disables mgmt-path alloc-id receive,
 * unmaps the default alloc-id, and clears the ONU's active bit. The
 * ONU-ID remains reserved in the pool so it stays owned by the caller;
 * call mchp_gpon_olt_release_onuid() to return it to the free pool.
 *
 * @param portid The port ID.
 * @param onuid The ONU ID to deactivate.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 * 	0 on success
 *	MCHP_GPON_INVALID_PORT_ID
 */
int mchp_gpon_olt_deactivate_onu(uint32_t portid, uint8_t onuid);

/**
 * @brief Verify the password of an ONU.
 * 
 * @param portid The port ID.
 * @param onuid The ONU ID.
 * @param password The password to verify.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 *         - MCHP_GPON_PASSWORD_VERIFY_FAILED: Password verification failed (mismatch)
 *         - MCHP_GPON_PASSWORD_VERIFY_SUCCESS: Password verified successfully
 *         - MCHP_GPON_PASSWORD_VERIFY_TIMEDOUT: Password verification timed out
 * 	0 on success
 * 	MCHP_GPON_INVALID_PORT_ID
 */
int mchp_gpon_olt_verify_password(uint32_t portid, uint8_t onuid, uint8_t *password);

/**
 * @brief Perform ranging on an ONU.
 * 
 * @param portid The port ID.
 * @param onuid The ONU ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 *         - MCHP_GPON_RANGING_RESPONSE_FAILED: Ranging response failed
 *         - MCHP_GPON_RANGING_RESPONSE_SUCCESS: Ranging response received (success)
 */
int mchp_gpon_olt_perform_ranging(uint32_t portid, uint8_t onuid);

/**
 * @brief Get the round-trip delay (RTD) of an ONU.
 * 
 * @param portid The port ID.
 * @param onuid The ONU ID.
 * @param rtd Pointer to store the round-trip delay.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_get_rtd(uint32_t portid, uint8_t onuid, uint32_t *rtd);

/**
 * @brief Get the equalization delay (EQD) of an ONU.
 * 
 * @param portid The port ID.
 * @param onuid The ONU ID.
 * @param eqd The equalization delay.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 * 	0 on success
 * 	MCHP_GPON_INVALID_PORT_ID
 */
int mchp_gpon_olt_get_eqd(uint32_t portid, uint8_t onuid, uint32_t *eqd);

/** Number of counter slots per message table (PLOAM msg ID 0..31, OMCI MT 0..31). */
#define MCHP_GPON_STAT_MSG_MAX 32

/**
 * @brief Per-ONU PLOAM and OMCI message counters.
 *
 * PLOAM: tx counts downstream PLOAMs sent to the ONU (indexed by message ID),
 *        rx counts upstream PLOAMs received from the ONU (indexed by message ID).
 * OMCI:  tx counts requests sent to the ONU (indexed by message type, MT),
 *        rx counts every frame received from the ONU (indexed by MT). Responses
 *        are counted under the MT of the response, so "get" is in tx and
 *        "get response" is in rx. Alarm (MT 16) and AVC (MT 17) are ONU
 *        autonomous, so they only appear in rx.
 * Counters count from the start of the port's shared-memory lifetime.
 */
struct mchp_gpon_msg_stats {
	uint32_t ploam_tx[MCHP_GPON_STAT_MSG_MAX];
	uint32_t ploam_rx[MCHP_GPON_STAT_MSG_MAX];
	/* Upstream Acknowledge (ploam_rx[0x09]) split by DM_ID: index is the
	 * downstream message ID the ONU acknowledges. */
	uint32_t ploam_ack_rx[MCHP_GPON_STAT_MSG_MAX];
	uint32_t omci_tx[MCHP_GPON_STAT_MSG_MAX];
	uint32_t omci_rx[MCHP_GPON_STAT_MSG_MAX];
};

/**
 * @brief Read the PLOAM and OMCI message counters of an ONU.
 *
 * @param portid The port ID.
 * @param onuid The ONU ID.
 * @param stats Output: counters copied from the ONU info.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_get_msg_stats(uint32_t portid, uint8_t onuid, struct mchp_gpon_msg_stats *stats);

/**
 * @brief Name of a PLOAM message ID.
 *
 * IDs are reused between directions, so the direction is needed:
 * downstream (OLT -> ONU, counted in ploam_tx) and upstream (ONU -> OLT,
 * counted in ploam_rx).
 *
 * @param downstream 1 for a downstream message, 0 for an upstream message.
 * @param msg_id The PLOAM message ID (0..31).
 * @return const char* Printable name, "unknown" if not defined.
 */
const char *mchp_gpon_olt_ploam_msg_name(int downstream, uint8_t msg_id);

/**
 * @brief Set OMCI GEM Port ID.
 * 
 * @param portid Port ID.
 * @param onuid ONU ID.
 * @param omci_gem_port_id OMCI GEM Port ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_GEM_ID_ALREADY_MAPPED: GEM port-ID is already mapped (deassign first)
 *         - MCHP_GPON_GEM_ID_MAP_FAILED: GEM port-ID mapping failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_assign_omci_gem_port_id(uint32_t portid, uint8_t onuid, uint16_t omci_gem_port_id);

/**
 * @brief Deassign the OMCI GEM Port ID of an ONU over PLOAM.
 *
 * Sends Configure Port-ID with activate_port = 0 to the ONU and waits for its
 * ACK. On ACK the OMCI GEM mapping is removed and the ONU's OMCI GEM is
 * cleared. On timeout or NACK the mapping is kept so the call can be retried.
 * Disable OMCI receive (mchp_gpon_olt_omci_recv_enable(.., 0)) before calling.
 *
 * @param portid Port ID.
 * @param onuid ONU ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_GEM_ID_NOT_MAPPED: GEM port-ID is not mapped
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_deassign_omci_gem_port_id(uint32_t portid, uint8_t onuid);

/**
 * @brief Assign gem port id to an alloc id
 *
 * @param portid Port ID.
 * @param alloc_id Allocation ID the GEM port belongs to.
 * @param gem_port_id GEM port ID to assign.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_ALLOC_ID_NOT_ACTIVE: Alloc-ID is not active
 *         - MCHP_GPON_GEM_ID_ALREADY_MAPPED: GEM port-ID is already mapped (deassign first)
 *         - MCHP_GPON_GEM_ID_MAP_FAILED: GEM port-ID mapping failed
 *         - MCHP_GPON_GEM_ID_NOT_RESERVED: GEM port-ID is not reserved
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_assign_gem_port_id(uint32_t portid, uint16_t alloc_id, uint16_t gem_port_id);

/**
 * @brief De-assign a GEM port ID previously assigned with
 *        mchp_gpon_olt_assign_gem_port_id().
 *
 * Clears the ONU's GEM port-ID mapping and removes the GEM port from the ONU's per-ONU
 * GEM table. The gem_id_pool reservation bit is NOT cleared here; call
 * mchp_gpon_olt_release_gem_port_id() to return the ID to the pool.
 *
 * @param portid     Port ID.
 * @param gem_port_id GEM port ID to de-assign.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_GEM_ID_NOT_MAPPED: GEM port-ID is not mapped
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_deassign_gem_port_id(uint32_t portid, uint16_t gem_port_id);

/**
 * @brief Assign allocation ID for services related to TCONT in OMCI.
 *
 * Sends a PLOAM Assign-Alloc-ID message (type=1, GEM-encapsulated) to the
 * ONU, waits for the ONU's ACK PLOAM, and — on success — records the
 * alloc_id → onu_id mapping and enables upstream alloc-id receive
 * in hardware.
 *
 * Must be called AFTER mchp_gpon_olt_reserve_allocid() has marked the pool
 * bit for the same alloc_id.
 *
 * @param portid  Port ID.
 * @param onuid   ONU ID to assign the alloc-ID to.
 * @param allocid Allocation ID (must be in a registered range and reserved).
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_ALLOC_ID_MAP_FAILED: Alloc-ID mapping failed
 *         - MCHP_GPON_ALLOC_ID_NOT_RESERVED: Alloc-ID is not reserved
 *         - MCHP_GPON_ALLOC_ID_RESERVED_DEFAULT: Alloc-ID is a reserved default-mgmt id (== ONU-ID)
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 *         - MCHP_GPON_ONU_NOT_ACTIVE: ONU is not active
 */
int mchp_gpon_olt_assign_allocid(uint32_t portid, uint8_t onuid, uint16_t allocid);

/**
 * @brief De-assign an allocation ID previously assigned with
 *        mchp_gpon_olt_assign_allocid().
 *
 * Disables upstream alloc-id receive, sends a PLOAM Assign-Alloc-ID with
 * alloc_id_type=255 (de-allocate) to the ONU and clears the alloc-ID mapping.
 * The alloc_id_pool reservation bit is NOT cleared here; call
 * mchp_gpon_olt_release_allocid() to return the ID to the pool.
 *
 * @param portid   Port ID.
 * @param alloc_id Allocation ID to de-assign (must be currently assigned).
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_ALLOC_ID_NOT_ACTIVE: Alloc-ID is not active
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_deassign_allocid(uint32_t portid, uint16_t alloc_id);

#if 0 /* AES to be handled later */
/**
 * @brief Request downstream encryption key.
 * 
 * @param portid Port ID.
 * @param onuid ONU ID.
 * @return One of:
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_KEY_GET_SUCCESS: Downstream encryption key retrieved
 *         - MCHP_GPON_KEY_GET_TIMEDOUT: Downstream encryption key retrieval timed out
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_request_downstream_encryption_key(uint32_t portid, uint8_t onuid);
#endif /* AES to be handled later */

/**
 * @brief Set BER interval.
 * 
 * @param portid Port ID.
 * @param onuid ONU ID.
 * @param ber_interval BER interval.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_set_ber_interval(uint32_t portid, uint8_t onuid, uint32_t ber_interval);

/**
 * @brief Change power level.
 * 
 * @param portid Port ID.
 * @param onuid ONU ID.
 * @param power_action Power action.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_change_power_level(uint32_t portid, uint8_t onuid, uint8_t power_action);

/**
 * @brief Popup ONU.
 * 
 * @param portid Port ID.
 * @param onuid ONU ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_popup(uint32_t portid, uint8_t onuid);

/**
 * @brief Reboot the ONU with an OMCI ONU-G Reboot request and wait for the
 *        ONU's Reboot Response.
 *
 * Sends Reboot (MT 25) on ME ONU-G (class 0x0100, instance 0) on the ONU's
 * OMCI GEM port, then polls for the response with the matching TCI until
 * timeout_ms elapses.
 *
 * @param portid           Port ID.
 * @param onuid            Target ONU-ID.
 * @param reboot_condition 0 = reboot unconditionally, 1 = reboot if no reboot
 *                         is in progress, 2 = cancel a pending reboot.
 * @param timeout_ms       Time to wait for the Reboot Response.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_reboot(uint32_t portid, uint8_t onuid,
			      uint8_t reboot_condition, uint16_t timeout_ms);

/**
 * @brief One attribute for mchp_gpon_olt_omci_set() / mchp_gpon_olt_omci_get().
 *
 * attr_desc is an OMCI_ATTR_<ME>_<ATTR> descriptor from microchip-gponoltmac-omci_me.h. Its class
 * id selects the ME class and must be the same for all entries in one call.
 */
struct mchp_gpon_omci_attr {
	uint32_t attr_desc;   /**< OMCI_ATTR_<ME>_<ATTR> descriptor. */
	uint8_t *value;       /**< Set: value bytes to send (wire format, big-endian).
			           Get: buffer that receives the value bytes. */
	uint8_t  value_len;   /**< Get only: capacity of value; must be at least the
			           attribute size. Ignored by Set (the descriptor size is used). */
};

/**
 * @brief Sends an OMCI Create Request for one ME instance and waits for the
 *        Create Response.
 *
 * The TCI is allocated internally, so the caller never supplies one. Attributes
 * are packed in the order given, which must be ascending attribute index, and
 * are all of one ME class. Table and variable-size attributes are not supported.
 *
 * @param portid      Port ID.
 * @param onuid       Target ONU-ID.
 * @param instance_id ME instance ID to create.
 * @param attrs       Attribute values for the new instance (Set-style value bytes).
 * @param num_attrs   Number of entries in attrs (at least 1).
 * @param timeout_ms  Time to wait for the Create Response.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_BUILD_FAILED: OMCI request frame could not be built
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_create(uint32_t portid, uint8_t onuid, uint16_t instance_id,
			      const struct mchp_gpon_omci_attr *attrs, uint8_t num_attrs,
			      uint16_t timeout_ms);

/**
 * @brief Sends an OMCI Set Request for one or more attributes of one ME
 *        instance and waits for the Set Response.
 *
 * Attributes are packed in the order given, which must be ascending attribute
 * index. Table and variable-size attributes are not supported.
 *
 * @param portid      Port ID.
 * @param onuid       Target ONU-ID.
 * @param instance_id ME instance ID.
 * @param attrs       Attributes to set.
 * @param num_attrs   Number of entries in attrs (at least 1).
 * @param timeout_ms  Time to wait for the Set Response.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_BUILD_FAILED: OMCI request frame could not be built
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_set(uint32_t portid, uint8_t onuid, uint16_t instance_id,
			   const struct mchp_gpon_omci_attr *attrs, uint8_t num_attrs,
			   uint16_t timeout_ms);

/**
 * @brief Sends an OMCI Get Request for one or more attributes of one ME
 *        instance and waits for the Get Response.
 *
 * On success each attrs[i].value holds the attribute's value bytes. Table and
 * variable-size attributes are not supported.
 *
 * @param portid      Port ID.
 * @param onuid       Target ONU-ID.
 * @param instance_id ME instance ID.
 * @param attrs       Attributes to read; value buffers are filled on success.
 * @param num_attrs   Number of entries in attrs (at least 1).
 * @param timeout_ms  Time to wait for the Get Response.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_BUFFER_TOO_SMALL: OMCI caller buffer too small
 *         - MCHP_GPON_OMCI_BUILD_FAILED: OMCI request frame could not be built
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_get(uint32_t portid, uint8_t onuid, uint16_t instance_id,
			   struct mchp_gpon_omci_attr *attrs, uint8_t num_attrs,
			   uint16_t timeout_ms);

/** Size of an alarm bitmap in bytes (224 alarm bits). */
#define MCHP_GPON_OMCI_ALARM_BITMAP_BYTES 28

/**
 * @brief Alarm entry returned by mchp_gpon_olt_omci_get_all_alarms().
 */
struct mchp_gpon_omci_alarm_entry {
	uint16_t class_id;                                 /**< ME class with active alarms. */
	uint16_t instance_id;                              /**< ME instance. */
	uint8_t  bitmap[MCHP_GPON_OMCI_ALARM_BITMAP_BYTES]; /**< 224-bit alarm bitmap. */
};

/**
 * @brief Alarm Notification decoded by mchp_gpon_olt_omci_decode_alarm().
 */
struct mchp_gpon_omci_alarm_ntf {
	uint16_t class_id;
	uint16_t instance_id;
	uint8_t  bitmap[MCHP_GPON_OMCI_ALARM_BITMAP_BYTES];
	uint8_t  sequence_number;
};

/**
 * @brief Attribute Value Change notification decoded by mchp_gpon_olt_omci_decode_avc().
 */
struct mchp_gpon_omci_avc_ntf {
	uint16_t class_id;
	uint16_t instance_id;
	uint16_t attr_mask;   /**< Changed attributes, bit = 1 << (16 - attribute index). */
	uint8_t  data[30];    /**< Packed values of the changed attributes. */
	uint8_t  data_len;
};

/**
 * @brief Test Result notification decoded by mchp_gpon_olt_omci_decode_test_result().
 */
struct mchp_gpon_omci_test_result_ntf {
	uint16_t class_id;
	uint16_t instance_id;
	uint8_t  data[32];    /**< Test-type specific result bytes. */
};

/**
 * @brief Deletes an ME instance and waits for the Delete Response.
 *
 * @param portid      Port ID.
 * @param onuid       Target ONU-ID.
 * @param class_id    ME class of the instance to delete.
 * @param instance_id ME instance to delete.
 * @param timeout_ms  Time to wait for the Delete Response.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_BUILD_FAILED: OMCI request frame could not be built
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_delete(uint32_t portid, uint8_t onuid, uint16_t class_id,
			      uint16_t instance_id, uint16_t timeout_ms);

/**
 * @brief Reads a table attribute with Get followed by Get Next requests.
 *
 * The table's total size is taken from the Get Response. Get Next requests are
 * sent one at a time, each waited for, until the whole table is in buf.
 *
 * @param portid      Port ID.
 * @param onuid       Target ONU-ID.
 * @param instance_id ME instance ID.
 * @param attr_desc   Table attribute descriptor (OMCI_ATTR_<ME>_<ATTR>, TABLE flag set).
 * @param buf         Receives the concatenated table rows.
 * @param buf_cap     Capacity of buf. The call fails if the table does not fit.
 * @param out_len     Receives the number of bytes stored in buf.
 * @param timeout_ms  Time to wait for each response.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_BUFFER_TOO_SMALL: OMCI caller buffer too small
 *         - MCHP_GPON_OMCI_BUILD_FAILED: OMCI request frame could not be built
 *         - MCHP_GPON_OMCI_FAIL: OMCI operation failed
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_get_table(uint32_t portid, uint8_t onuid, uint16_t instance_id,
				 uint32_t attr_desc, uint8_t *buf, size_t buf_cap,
				 size_t *out_len, uint16_t timeout_ms);

/**
 * @brief Walks a table buffer one row at a time.
 *
 * @param data      Table bytes, e.g. from mchp_gpon_olt_omci_get_table().
 * @param data_len  Number of valid bytes in data.
 * @param offset    In/out byte offset, 0 at the start.
 * @param attr_desc Table attribute descriptor (gives the fixed row size).
 * @param row       Receives a pointer to the next row inside data.
 * @return 1 if a row was returned, 0 when no complete row remains or the
 *         descriptor is not a fixed-row-size table attribute.
 */
int mchp_gpon_olt_omci_table_row_next(const uint8_t *data, size_t data_len, size_t *offset,
				  uint32_t attr_desc, const uint8_t **row);

/**
 * @brief Retrieves the active alarms of an ONU.
 *
 * Sends Get All Alarms, then one Get All Alarms Next per command reported,
 * waiting for each response before the next request.
 *
 * @param portid         Port ID.
 * @param onuid          Target ONU-ID.
 * @param retrieval_mode 0 = all alarms, 1 = only those raised since the last MIB upload.
 * @param entries        Array that receives the alarm entries.
 * @param max_entries    Capacity of entries. Entries beyond it are dropped and reported.
 * @param num_entries    Receives the number of entries stored.
 * @param timeout_ms     Time to wait for each response.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_BUILD_FAILED: OMCI request frame could not be built
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_get_all_alarms(uint32_t portid, uint8_t onuid, uint8_t retrieval_mode,
				      struct mchp_gpon_omci_alarm_entry *entries,
				      uint8_t max_entries, uint8_t *num_entries,
				      uint16_t timeout_ms);

/**
 * @brief Downloads a software image to a SoftwareImage ME instance.
 *
 * Sends Start Software Download, then Download Section messages of up to 31
 * bytes each (every section is acknowledged before the next is sent), then
 * End Software Download with the image CRC-32 and size. Section numbers cycle
 * through the window size reported in the Start Response.
 *
 * @param portid           Port ID.
 * @param onuid            Target ONU-ID.
 * @param instance_id      SoftwareImage ME instance.
 * @param circuit_packs    Circuit-pack instance IDs the image is for (1..9 entries).
 * @param num_circuit_packs Number of entries in circuit_packs.
 * @param window_size      Window size requested in Start Software Download.
 * @param image            Image bytes; must hold image_size bytes.
 * @param image_size       Image size in bytes (non-zero).
 * @param image_crc32      CRC-32 of the image, sent in End Software Download.
 * @param timeout_ms       Time to wait for each response.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_BUILD_FAILED: OMCI request frame could not be built
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_sw_download(uint32_t portid, uint8_t onuid, uint16_t instance_id,
				   const uint16_t *circuit_packs, uint8_t num_circuit_packs,
				   uint8_t window_size, const uint8_t *image, uint32_t image_size,
				   uint32_t image_crc32, uint16_t timeout_ms);

/**
 * @brief Activates a downloaded software image.
 *
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_BUILD_FAILED: OMCI request frame could not be built
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_activate_software(uint32_t portid, uint8_t onuid,
					 uint16_t instance_id, uint16_t timeout_ms);

/**
 * @brief Commits an activated software image.
 *
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_BUILD_FAILED: OMCI request frame could not be built
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_commit_software(uint32_t portid, uint8_t onuid,
				       uint16_t instance_id, uint16_t timeout_ms);

/**
 * @brief Sends an OMCI Test request for one ME instance.
 *
 * The test result itself arrives later as a Test Result notification; decode
 * it with mchp_gpon_olt_omci_decode_test_result() from the raw RX callback.
 *
 * @param data  Test-type specific payload (may be NULL when len is 0).
 * @param len   Payload length in bytes.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_BUILD_FAILED: OMCI request frame could not be built
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_test(uint32_t portid, uint8_t onuid, uint16_t class_id,
			    uint16_t instance_id, const uint8_t *data, size_t len,
			    uint16_t timeout_ms);

/**
 * @brief Sends the current time to the ONU (Synchronize Time request).
 *
 * @param time7 Year (2 bytes, big-endian), month, day, hour, minute, second.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_BUILD_FAILED: OMCI request frame could not be built
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_sync_time(uint32_t portid, uint8_t onuid, uint16_t class_id,
				 uint16_t instance_id, const uint8_t time7[7],
				 uint16_t timeout_ms);

/**
 * @brief Decodes an Alarm Notification frame received from an ONU.
 *
 * @param frame 48-byte frame as passed to the RX callback.
 * @param len   Length of frame (must be at least 48).
 * @return One of:
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_WRONG_TYPE: OMCI frame is not the expected notification
 */
int mchp_gpon_olt_omci_decode_alarm(const uint8_t *frame, uint16_t len,
				struct mchp_gpon_omci_alarm_ntf *out);

/**
 * @brief Decodes an Attribute Value Change notification frame.
 *
 * @return One of:
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_WRONG_TYPE: OMCI frame is not the expected notification
 */
int mchp_gpon_olt_omci_decode_avc(const uint8_t *frame, uint16_t len,
			      struct mchp_gpon_omci_avc_ntf *out);

/**
 * @brief Decodes a Test Result notification frame.
 *
 * @return One of:
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_WRONG_TYPE: OMCI frame is not the expected notification
 */
int mchp_gpon_olt_omci_decode_test_result(const uint8_t *frame, uint16_t len,
				      struct mchp_gpon_omci_test_result_ntf *out);

/**
 * @brief Tests one alarm bit in an alarm bitmap.
 *
 * @param bitmap       Bitmap from an alarm entry or notification.
 * @param alarm_number Alarm number, 0..223.
 * @return 1 if the alarm is set, 0 otherwise.
 */
int mchp_gpon_olt_omci_alarm_is_set(const uint8_t bitmap[MCHP_GPON_OMCI_ALARM_BITMAP_BYTES],
				uint8_t alarm_number);

/**
 * @brief Resets the MIB of the specified ONU.
 *
 * @param portid The port ID.
 * @param onuid The ONU ID.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_ONU_ATTR_FAILED: ONU: attribute(s) failed or unknown
 *         - MCHP_GPON_OMCI_ONU_DEVICE_BUSY: ONU: device busy
 *         - MCHP_GPON_OMCI_ONU_INSTANCE_EXISTS: ONU: managed entity instance already exists
 *         - MCHP_GPON_OMCI_ONU_NOT_SUPPORTED: ONU: not supported
 *         - MCHP_GPON_OMCI_ONU_PARAMETER_ERROR: ONU: parameter error
 *         - MCHP_GPON_OMCI_ONU_PROCESSING_ERROR: ONU: processing error
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_ENTITY: ONU: unknown managed entity
 *         - MCHP_GPON_OMCI_ONU_UNKNOWN_INSTANCE: ONU: unknown managed entity instance
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_mib_reset(uint32_t portid, uint8_t onuid);

/**
 * @brief Performs a MIB upload for the specified ONU into the stored MIB.
 *
 * @param portid The port ID.
 * @param onuid The ONU ID.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_MIB_NO_SPACE: MIB storage full, no space for the entry
 *         - MCHP_GPON_MIB_STORAGE_NOT_SET: MIB storage not set (no application buffer)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_perform_mib_upload(uint32_t portid, uint8_t onuid);

/**
 * @brief Get the instance count for a specific entity class on a given port from MIB.
 *
 * This function retrieves the number of instances for a specified entity class
 * on the given port ID.
 *
 * @param portid The port ID to query.
 * @param onuid The ONU ID.
 * @param entity_class The entity class to query.
 * @return Number of stored instances of the class (0 or more), or an MCHP_GPON_* status code
 *         (test with MCHP_GPON_RET_IS_STATUS()).
 */
int mchp_gpon_olt_omci_mib_get_instance_count(uint32_t portid, uint8_t onuid, uint16_t entity_class);

/**
 * @brief Get the instance numbers for a specific entity class on a given port from MIB.
 *
 * This function retrieves the instance numbers for a specified entity class
 * on the given port ID and stores them in the provided instance array.
 *
 * @param portid The port ID to query.
 * @param onuid The ONU ID.
 * @param entity_class The entity class to query.
 * Instances come from the ONU's last MIB upload (mchp_gpon_olt_omci_perform_mib_upload).
 *
 * @param instance Array that receives the instance numbers; it must hold at least
 *                 mchp_gpon_olt_omci_mib_get_instance_count() entries.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_MIB_STORAGE_NOT_SET: MIB storage not set (no application buffer)
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 */
int mchp_gpon_olt_omci_mib_get_instance_numbers(uint32_t portid, uint8_t onuid, uint16_t entity_class, uint16_t *instance);

/**
 * @brief Gets a specified entity from MIB.
 *
 * @param portid The port ID.
 * @param onuid The ONU ID.
 * @param entity_class The entity class.
 * @param entity_instance The entity instance.
 * @param attr_mask The attribute mask.
 * @param attr_data Pointer to the attribute data.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_MIB_ATTR_MISSING: Requested attribute not in stored MIB entry
 *         - MCHP_GPON_MIB_ENTRY_NOT_FOUND: MIB entry not found
 *         - MCHP_GPON_MIB_STORAGE_NOT_SET: MIB storage not set (no application buffer)
 *         - MCHP_GPON_OMCI_BUFFER_TOO_SMALL: OMCI caller buffer too small
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 */
int mchp_gpon_olt_omci_mib_get(uint32_t portid, uint8_t onuid,  uint16_t entity_class, uint16_t entity_instance, uint16_t attr_mask, uint8_t *attr_data);

/* ------------------------------------------------------------------------ */
/* MIB storage in application memory                                        */
/*                                                                          */
/* The application owns the memory that holds an ONU's MIB. It passes a      */
/* region with mchp_gpon_olt_omci_mib_storage_set(); the library lays out a  */
/* header and fixed-size entries (one per ME instance) in that region and    */
/* never allocates it. Entries are filled by the application from            */
/* mchp_gpon_olt_omci_mib_upload_next() and read back with the               */
/* retrieve/get_instance functions.                                          */
/* ------------------------------------------------------------------------ */

/** Maximum attribute bytes stored per ME instance (MIB Upload Next data field). */
#define MCHP_GPON_MIB_DATA_MAX 26

/**
 * @brief One ME instance from the MIB, as stored in application memory and as
 *        returned by mchp_gpon_olt_omci_mib_upload_next().
 */
struct mchp_gpon_mib_entry {
	uint16_t class_id;                    /**< ME class ID. */
	uint16_t instance_id;                 /**< ME instance ID. */
	uint16_t attr_mask;                   /**< OMCI attribute mask (attribute 1 = bit 15). */
	uint16_t data_len;                    /**< Valid bytes in data. */
	uint8_t  data[MCHP_GPON_MIB_DATA_MAX]; /**< Packed attribute values, ascending index. */
};

/**
 * @brief Gives the library a memory region to hold the MIB of one ONU.
 *
 * The region is cleared (no entries). Passing mem = NULL detaches the region.
 * The memory must stay valid until it is detached or the process exits.
 *
 * @param portid Port ID.
 * @param onuid  ONU-ID.
 * @param mem    Application memory for this ONU's MIB, or NULL to detach.
 * @param len    Size of mem in bytes (at least one entry plus the header).
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BUFFER_TOO_SMALL: OMCI caller buffer too small
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 */
int mchp_gpon_olt_omci_mib_storage_set(uint32_t portid, uint8_t onuid, void *mem, size_t len);

/**
 * @brief Inserts or updates the entry for (class_id, instance_id).
 *
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_MIB_NO_SPACE: MIB storage full, no space for the entry
 *         - MCHP_GPON_MIB_STORAGE_NOT_SET: MIB storage not set (no application buffer)
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 */
int mchp_gpon_olt_omci_mib_store_entry(uint32_t portid, uint8_t onuid, uint16_t class_id,
				       uint16_t instance_id, uint16_t attr_mask,
				       const uint8_t *data, uint16_t data_len);

/**
 * @brief Reads the stored entry for (class_id, instance_id).
 *
 * @param attr_mask Receives the stored attribute mask (may be NULL).
 * @param data      Receives the stored attribute bytes.
 * @param data_cap  Capacity of data; must be at least the stored data length.
 * @return Number of data bytes stored for the entry (0 or more), or an MCHP_GPON_* status code
 *         (test with MCHP_GPON_RET_IS_STATUS()).
 */
int mchp_gpon_olt_omci_mib_retrieve_entry(uint32_t portid, uint8_t onuid, uint16_t class_id,
					  uint16_t instance_id, uint16_t *attr_mask,
					  uint8_t *data, uint16_t data_cap);

/**
 * @brief Starts a MIB upload: sends MIB Upload, waits for the count, and
 *        clears the stored entries of the ONU.
 *
 * The application then calls mchp_gpon_olt_omci_mib_upload_next() for
 * seq = 0 .. number_of_commands-1, stores each entry, and finally calls
 * mchp_gpon_olt_omci_mib_upload_finish().
 *
 * @param number_of_commands Receives the number of MIB Upload Next requests.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_MIB_STORAGE_NOT_SET: MIB storage not set (no application buffer)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_mib_upload_start(uint32_t portid, uint8_t onuid, uint16_t *number_of_commands);

/**
 * @brief Fetches one MIB entry with MIB Upload Next (sequence seq).
 *
 * Retries until the ONU answers or about 2 s pass. The entry is returned to the
 * caller and is not stored by the library.
 *
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_BAD_RESPONSE: OMCI response malformed or unexpected
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_NO_WAITER: OMCI all response waiters in use
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_OMCI_TIMEDOUT: OMCI no response from ONU within timeout
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_mib_upload_next(uint32_t portid, uint8_t onuid, uint16_t seq,
				       struct mchp_gpon_mib_entry *entry);

/**
 * @brief Ends a MIB upload started with mchp_gpon_olt_omci_mib_upload_start().
 *
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_mib_upload_finish(uint32_t portid, uint8_t onuid);

/**
 * @brief Claims a free OMCI transaction ID (TCI) for an ONU.
 *
 * Each ONU has a 64K-bit bitmap; the TCI is claimed by an atomic test-and-set,
 * so callers in other threads or processes never get the same value. The search
 * starts after the last TCI handed out, wraps around, and never returns 0.
 * The caller must release the TCI with mchp_gpon_olt_release_tci() once the response
 * has arrived or the wait has timed out.
 *
 * @param portid Port ID.
 * @param onuid  ONU-ID.
 * @param tci    Receives the claimed TCI.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_INVALID_ARG: OMCI invalid argument
 *         - MCHP_GPON_OMCI_NO_FREE_TCI: OMCI no free transaction ID (too many requests in flight)
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_get_tci(uint32_t portid, uint8_t onuid, uint16_t *tci);

/**
 * @brief Releases a TCI claimed with mchp_gpon_olt_get_tci().
 *
 * Releasing a TCI that is not in use is harmless.
 *
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_release_tci(uint32_t portid, uint8_t onuid, uint16_t tci);

/**
 * @brief Transmit an OMCI message.
 *
 * @param portid The port ID.
 * @param onuid The ONU ID.
 * @param omci_msg Pointer to the OMCI message.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_SEND_FAILED: OMCI frame could not be sent
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_xmit_omci_msg(uint32_t portid, uint8_t onuid, uint8_t *omci_msg);

/**
 * @brief Enable or disable delivery of OMCI RX frames of an ONU to userspace.
 *
 * Can be called at any time for an ONU. The OMCI GEM port-ID is taken from
 * the ONU state set by mchp_gpon_olt_assign_omci_gem_port_id(); it is not passed.
 * The library does not change receive state on its own (MIB reset and MIB
 * upload do not enable or disable it); the application controls it.
 *
 * @param portid  The port ID.
 * @param onuid   The ONU ID.
 * @param enable  1 to enable, 0 to disable.
 * @return One of:
 *         - MCHP_GPON_GEM_ID_NOT_MAPPED: GEM port-ID is not mapped
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_FAIL: OMCI operation failed
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_omci_recv_enable(uint32_t portid, uint8_t onuid, uint16_t enable);

/** One alloc-ID mapped to an ONU. */
struct mchp_gpon_map_alloc {
	uint8_t  onu_id;     /**< ONU the alloc-ID belongs to. */
	uint16_t alloc_id;   /**< Alloc-ID (equals onu_id for the default alloc-ID). */
};

/** One GEM port-ID mapping. */
struct mchp_gpon_map_gem {
	uint8_t  onu_id;     /**< ONU the GEM port belongs to. */
	uint16_t alloc_id;   /**< Alloc-ID of a datapath GEM; default alloc-ID (= onu_id) for the OMCI GEM. */
	uint16_t gem_id;     /**< GEM port-ID. */
	uint8_t  is_omci;    /**< 1 if this is the ONU's OMCI GEM port. */
};

/**
 * @brief ONU / alloc-ID / GEM-ID mapping of a port.
 *
 * Entries are not sorted. Group them in the application as needed.
 * Array sizes are the maximum possible: 4096 alloc-IDs and 4096 GEM
 * port-IDs.
 */
struct mchp_gpon_map {
	int n_alloc;                             /**< Valid entries in alloc[]. */
	struct mchp_gpon_map_alloc alloc[4096];  /**< Mapped alloc-IDs, in alloc-ID order. */
	int n_gem;                               /**< Valid entries in gem[]. */
	struct mchp_gpon_map_gem gem[4096];      /**< Mapped GEM port-IDs, in GEM-ID order. */
};

/**
 * @brief Read the ONU / alloc-ID / GEM-ID mapping of a port.
 *
 * Returns the complete ONU / alloc-ID / GEM-ID mapping in one call.
 *
 * @param portid Port ID.
 * @param map    Caller-provided structure to fill (large: about 40 KB; use
 *               static or heap storage).
 * @return MCHP_GPON_SUCCESS on success, MCHP_GPON_INVALID_PORT_ID if the port is not mapped,
 *         or MCHP_GPON_MAP_FAILED if map is NULL.
 */
int mchp_gpon_olt_get_map(uint32_t portid, struct mchp_gpon_map *map);

/**
 * @brief Register a per-ONU callback invoked whenever an OMCI frame is received.
 *
 * The callback fires in the library's receive context immediately after
 * the frame is stored in the ring.  It must be short and non-blocking.
 * Passing cb=NULL is equivalent to unregistering.
 *
 * Callback prototype:
 *   void cb(uint8_t onu_id, const uint8_t *frame, uint16_t len);
 *
 * @param portid The port ID.
 * @param onuid  The ONU ID.
 * @param cb     Callback function pointer, or NULL to unregister.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_register_omci_rx_cb(uint32_t portid, uint8_t onuid,
                                       void (*cb)(uint8_t onu_id,
                                                  const uint8_t *frame,
                                                  uint16_t len));

/**
 * @brief Unregister the per-ONU OMCI RX callback.
 *
 * @param portid The port ID.
 * @param onuid  The ONU ID.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_unregister_omci_rx_cb(uint32_t portid, uint8_t onuid);

/**
 * @brief Registers the per-ONU callback for OMCI Alarm Notifications (MT 16).
 *
 * Called on the RX thread for each alarm frame of the ONU. Alarm frames are
 * not stored by the library.
 *
 * @param cb NULL to unregister, or a function receiving the 48-byte frame.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_register_omci_alarm_cb(uint32_t portid, uint8_t onuid,
					 void (*cb)(uint8_t onu_id, const uint8_t *frame, uint16_t len));
/**
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_unregister_omci_alarm_cb(uint32_t portid, uint8_t onuid);

/**
 * @brief Registers the per-ONU callback for OMCI Attribute Value Change (MT 17).
 *
 * Called on the RX thread for each AVC frame of the ONU. AVC frames are not
 * stored by the library.
 *
 * @param cb NULL to unregister, or a function receiving the 48-byte frame.
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_register_omci_avc_cb(uint32_t portid, uint8_t onuid,
				       void (*cb)(uint8_t onu_id, const uint8_t *frame, uint16_t len));
/**
 * @return One of:
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_OMCI_SUCCESS: OMCI request succeeded
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_unregister_omci_avc_cb(uint32_t portid, uint8_t onuid);

/**
 * @name PLOAM notification callbacks
 *
 * Per-ONU callbacks invoked by the library's receive context for every
 * upstream PLOAM in the NOTIFICATION / autonomous class (i.e. messages
 * the ONU emits without a matching DS request). One register/unregister
 * pair per message type:
 *
 *   dying_gasp  -> 0x03 Dying_Gasp
 *   no_message  -> 0x04 No_message
 *   pee         -> 0x06 Physical Equipment Error
 *   pst         -> 0x07 PST
 *   rei         -> 0x08 REI
 *
 * Response/ACK class PLOAMs (0x02 Password, 0x05 Encryption_Key,
 * 0x09 Acknowledge) do NOT fire these callbacks — they are consumed via
 * the fixed response slots and the matching wait path.
 *
 * All callbacks share the prototype:
 *   void cb(uint8_t onu_id, const uint8_t *frame, uint16_t len);
 * where @frame points at the 20-byte PLOAM and @len == 20.
 *
 * The callbacks run in the library's receive context; they must be
 * re-entrant and non-blocking. Passing cb=NULL is equivalent to
 * unregistering.
 * @{
 */
int mchp_gpon_olt_register_ploam_dying_gasp_cb(uint32_t portid, uint8_t onuid,
	void (*cb)(uint8_t onu_id, const uint8_t *frame, uint16_t len));
/**
 * @brief Unregister the Dying_Gasp (0x03) PLOAM callback of an ONU.
 *
 * Same as registering with a NULL callback.
 *
 * @param portid Port ID.
 * @param onuid  ONU ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_unregister_ploam_dying_gasp_cb(uint32_t portid, uint8_t onuid);

/**
 * @brief Register the No-message PLOAM PLOAM callback of an ONU.
 *
 * Use mchp_gpon_olt_unregister_ploam_no_message_cb() to remove the callback.
 *
 * @param portid Port ID.
 * @param onuid  ONU ID.
 * @param cb     Callback invoked with the ONU ID, the frame and its length.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_register_ploam_no_message_cb(uint32_t portid, uint8_t onuid,
	void (*cb)(uint8_t onu_id, const uint8_t *frame, uint16_t len));
/**
 * @brief Unregister the No-message PLOAM PLOAM callback of an ONU.
 *
 * Same as registering with a NULL callback.
 *
 * @param portid Port ID.
 * @param onuid  ONU ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_unregister_ploam_no_message_cb(uint32_t portid, uint8_t onuid);

/**
 * @brief Register the Parameter Error Event (PEE) PLOAM callback of an ONU.
 *
 * Use mchp_gpon_olt_unregister_ploam_pee_cb() to remove the callback.
 *
 * @param portid Port ID.
 * @param onuid  ONU ID.
 * @param cb     Callback invoked with the ONU ID, the frame and its length.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_register_ploam_pee_cb(uint32_t portid, uint8_t onuid,
	void (*cb)(uint8_t onu_id, const uint8_t *frame, uint16_t len));
/**
 * @brief Unregister the Parameter Error Event (PEE) PLOAM callback of an ONU.
 *
 * Same as registering with a NULL callback.
 *
 * @param portid Port ID.
 * @param onuid  ONU ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_unregister_ploam_pee_cb(uint32_t portid, uint8_t onuid);

/**
 * @brief Register the Power Status (PST) PLOAM callback of an ONU.
 *
 * Use mchp_gpon_olt_unregister_ploam_pst_cb() to remove the callback.
 *
 * @param portid Port ID.
 * @param onuid  ONU ID.
 * @param cb     Callback invoked with the ONU ID, the frame and its length.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_register_ploam_pst_cb(uint32_t portid, uint8_t onuid,
	void (*cb)(uint8_t onu_id, const uint8_t *frame, uint16_t len));
/**
 * @brief Unregister the Power Status (PST) PLOAM callback of an ONU.
 *
 * Same as registering with a NULL callback.
 *
 * @param portid Port ID.
 * @param onuid  ONU ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_unregister_ploam_pst_cb(uint32_t portid, uint8_t onuid);

/**
 * @brief Register the Remote Error Indication (REI) PLOAM callback of an ONU.
 *
 * Use mchp_gpon_olt_unregister_ploam_rei_cb() to remove the callback.
 *
 * @param portid Port ID.
 * @param onuid  ONU ID.
 * @param cb     Callback invoked with the ONU ID, the frame and its length.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_register_ploam_rei_cb(uint32_t portid, uint8_t onuid,
	void (*cb)(uint8_t onu_id, const uint8_t *frame, uint16_t len));
/**
 * @brief Unregister the Remote Error Indication (REI) PLOAM callback of an ONU.
 *
 * Same as registering with a NULL callback.
 *
 * @param portid Port ID.
 * @param onuid  ONU ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_unregister_ploam_rei_cb(uint32_t portid, uint8_t onuid);
/** @} */

/**
 * @struct dba_profile
 * @brief Structure to hold DBA profile information.
 */
struct dba_profile {
    int dba_profile_id; /**< Unique identifier for the DBA profile */
    char name[16]; /**< Name of the DBA profile */
    uint8_t type; /**< Type of the DBA profile */
    uint32_t fbw; /**< Fixed bandwidth */
    uint32_t abw; /**< Assured bandwidth */
    uint32_t maxbw; /**< Maximum bandwidth */
    uint32_t cbs; /**< Committed burst size */
    uint32_t ebs; /**< Extended burst size */
    /* Special case latency and Jitter may be taken later */
};

/**
 * @def DBA_PROFILE_ID
 * @brief Macro to get the DBA profile ID.
 * @param dbaprof Pointer to a dba_profile structure.
 */
#define DBA_PROFILE_ID(dbaprof) dbaprof->dba_profile_id

/**
 * @brief Start the DBA scheduler for a port.
 *
 * Starts the hardware DBA and the DBA scheduler thread for the port. Call
 * after mchp_gpon_olt_port_enable() and before any DBA profile or
 * allocation use. Calling it while the scheduler is already running has no
 * effect.
 *
 * @param portid The port ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_dba_start(uint32_t portid);

/**
 * @brief Stop the DBA scheduler for a port.
 *
 * Stops the DBA scheduler thread (joined before returning) and the hardware
 * DBA. Call before mchp_gpon_olt_port_disable(); the port cannot be disabled
 * while the scheduler is running. Calling it when the scheduler is not
 * running has no effect.
 *
 * @param portid The port ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_dba_stop(uint32_t portid);

/**
 * @brief Create a DBA profile.
 * @param portid Port ID.
 * @param type Type of the DBA profile.
 * @param fbw Fixed bandwidth (Type 1 and 5).
 * @param abw Assured bandwidth (Type 2,3 and 5).
 * @param maxbw Maximum bandwidth (Type 3,4 and 5)
 * @param cbs Committed burst size.
 * @param ebs Extended burst size.
 * @param name Name of the DBA profile.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_DBA_PROFILE_EXISTS: DBA profile already exists
 *         - MCHP_GPON_DBA_PROFILE_FULL: DBA profile pool is full
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_create_dba_profile(uint32_t portid, uint8_t type, uint32_t fbw, uint32_t abw, uint32_t maxbw, uint32_t cbs, uint32_t ebs, char *name, int *dba_profile_id);

/**
 * @brief Delete a DBA profile.
 * @param portid Port ID.
 * @param dba_profile DBA profile ID to delete.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_DBA_PROFILE_NOT_FOUND: DBA profile not found
 *         - MCHP_GPON_DBA_PROFILE_IN_USE: an alloc-id is still bound to this profile; unbind it first
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_delete_dba_profile(uint32_t portid, int dba_profile_id);

/**
 * @brief Change the parameters of an existing DBA profile.
 *
 * @param portid         The port ID.
 * @param type           DBA profile type (1..5).
 * @param dba_profile_id Profile ID returned by mchp_gpon_olt_create_dba_profile().
 * @param fbw            Fixed bandwidth.
 * @param abw            Assured bandwidth.
 * @param maxbw          Maximum bandwidth.
 * @param cbs            Committed burst size.
 * @param ebs            Extended burst size.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_DBA_PROFILE_NOT_FOUND: DBA profile not found
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_modify_dba_profile(uint32_t portid, uint8_t type, int dba_profile_id,
				     uint32_t fbw, uint32_t abw, uint32_t maxbw,
				     uint32_t cbs, uint32_t ebs);

/**
 * @brief Assign a DBA profile to an allocation ID.
 * @param portid Port ID.
 * @param allocid Allocation ID.
 * @param dba_profile DBA profile ID to assign.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_ALLOC_ID_NOT_MAPPED: Alloc-ID is not mapped
 *         - MCHP_GPON_DBA_PROFILE_MAP_FAILED: DBA profile mapping failed
 *         - MCHP_GPON_DBA_PROFILE_NOT_FOUND: DBA profile not found
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_assign_dba_profile(uint32_t portid, uint16_t allocid, int dba_profile_id);

/**
 * @brief Remove a DBA profile from an allocation ID.
 * @param portid Port ID.
 * @param allocid Allocation ID.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_ALLOC_ID_NOT_MAPPED: Alloc-ID is not mapped
 *         - MCHP_GPON_DBA_PROFILE_NOT_FOUND: DBA profile not found
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_remove_dba_profile(uint32_t portid, uint16_t allocid);

/**
 * @brief Get the number of DBA profiles.
 * @param portid Port ID.
 * @return Number of DBA profiles (0 or more).
 */
int mchp_gpon_olt_get_num_dba_profiles(uint32_t portid);

/**
 * @brief Get all DBA profiles.
 * @param portid Port ID.
 * @param dp Pointer to an array of dba_profile structures to store the profiles.
 * @param max_dba_profiles Maximum number of DBA profiles to retrieve.
 * @return Number of DBA profiles returned (0 or more).
 */
int mchp_gpon_olt_get_all_dba_profiles(uint32_t portid, struct dba_profile *dp, int max_dba_profiles);

/**
 * @brief Get a specific DBA profile by name.
 * @param portid Port ID.
 * @param dba_profile_name Name of the DBA profile.
 * @param dp Pointer to a dba_profile structure to store the profile.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_DBA_PROFILE_NOT_FOUND: DBA profile not found
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_get_dba_profile(uint32_t portid, char *dba_profile_name, struct dba_profile *dp);

/**
 * @brief Get allocation IDs for a specific DBA profile.
 * @param portid Port ID.
 * @param dba_profile DBA profile ID.
 * @param allocids Pointer to an array to store allocation IDs.
 * @param max_allocids Maximum number of allocation IDs to retrieve.
 * @return Number of alloc-IDs returned (0 or more), or an MCHP_GPON_* status code.
 */
int mchp_gpon_olt_get_allocids_for_dba_profile(uint32_t portid, int dba_profile_id, uint16_t *allocids, int max_allocids);

/**
 * @brief Send Disable_Serial_Number PLOAM (broadcast, no ACK).
 *
 * @param portid         Port ID.
 * @param disable_enable 0xFF: deny ONU with @serial upstream access.
 *                       0x0F: re-enable all previously disabled ONUs.
 *                       0x00: allow ONU with @serial to participate in ranging.
 * @param serial         8-byte serial number (ignored when @disable_enable == 0x0F).
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 */
int mchp_gpon_olt_disable_serial_number(uint32_t portid, uint8_t disable_enable, uint8_t *serial);

#if 0 /* AES to be handled later */
/**
 * @brief Send Encrypted_Port-ID PLOAM to an ONU and wait for ACK.
 *
 * @param portid    Port ID.
 * @param onuid     Target ONU-ID.
 * @param port_id   12-bit Port-ID.
 * @param encrypted 1 = encrypted, 0 = not encrypted.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_encrypted_port_id(uint32_t portid, uint8_t onuid, uint16_t port_id, uint8_t encrypted);
#endif /* AES to be handled later */

/**
 * @brief Send POPUP PLOAM. Directed variants wait for ACK; broadcast (@onuid=0xFF) is fire-and-forget.
 *
 * @param portid Port ID.
 * @param onuid  Target ONU-ID or 0xFF for broadcast.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_popup(uint32_t portid, uint8_t onuid);

/**
 * @brief Send Change_Power_Level PLOAM and wait for ACK.
 *
 * @param portid  Port ID.
 * @param onuid   Target ONU-ID.
 * @param id_bits 0b10: increase, 0b01: decrease, 0b00/0b11: no action.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_change_power_level(uint32_t portid, uint8_t onuid, uint8_t id_bits);

/**
 * @brief Send PST PLOAM and wait for ACK.
 *
 * @param portid      Port ID.
 * @param onuid       Target ONU-ID.
 * @param line_number Line number (0 or 1).
 * @param k1          K1 byte per ITU-T G.841.
 * @param k2          K2 byte per ITU-T G.841.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_pst(uint32_t portid, uint8_t onuid, uint8_t line_number, uint8_t k1, uint8_t k2);

/**
 * @brief Send BER_Interval PLOAM and wait for ACK.
 *
 * @param portid   Port ID.
 * @param onuid    Target ONU-ID.
 * @param interval 32-bit BER interval in units of downstream frames.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_set_ber_interval(uint32_t portid, uint8_t onuid, uint32_t interval);

#if 0 /* AES to be handled later */
/**
 * @brief Send Key_Switching_Time PLOAM and wait for ACK.
 *
 * @param portid        Port ID.
 * @param onuid         Target ONU-ID.
 * @param frame_counter 30-bit superframe counter of the first frame to use the new key.
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_FAIL: Operation failed
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_key_switching_time(uint32_t portid, uint8_t onuid, uint32_t frame_counter);
#endif /* AES to be handled later */

#if 0 /* AES to be handled later */
/**
 * @brief Get the stored downstream AES-128 encryption key state for an ONU.
 *
 * The key is captured by mchp_gpon_olt_request_downstream_encryption_key().
 * It is marked "applied" once a Key_Switching_Time message has been ACKed by
 * the ONU (mchp_gpon_olt_key_switching_time()), and @switch_sfc records the
 * 30-bit superframe counter that was programmed for the transition.
 *
 * @param portid     Port ID.
 * @param onuid      Target ONU-ID.
 * @param key        Optional out buffer for the 16-byte AES-128 key
 *                   (written only when the key is fully reassembled).
 * @param key_index  Optional out for the ONU-reported Key_Index.
 * @param present    Optional out: 1 if both fragments captured, else 0.
 * @param applied    Optional out: 1 if Key_Switching_Time has been ACKed
 *                   after the key was captured, else 0.
 * @param switch_sfc Optional out: 30-bit superframe counter at which the ONU
 *                   begins using the key (valid only when *applied == 1).
 * @return One of:
 *         - MCHP_GPON_SUCCESS: Success
 *         - MCHP_GPON_INVALID_PORT_ID: Invalid port id (port not found)
 *         - MCHP_GPON_ONU_ID_NOT_ALLOCATED: ONU-ID is not allocated
 */
int mchp_gpon_olt_get_encryption_key_status(uint32_t portid, uint8_t onuid,
					    uint8_t *key, uint8_t *key_index,
					    uint8_t *present, uint8_t *applied,
					    uint32_t *switch_sfc);
#endif /* AES to be handled later */

/*
 * Message trace redirection.
 *
 * mchp_gpon_olt_log_set_fd() sends the PLOAM or OMCI message trace to fd:
 *   MCHP_GPON_LOG_PLOAM: every PLOAM frame sent (TX) and received (RX)
 *   MCHP_GPON_LOG_OMCI : every OMCI frame sent (TX) and received (RX)
 * Other library output is unaffected and stays on stdout/stderr.
 *
 *  - The library dup()s fd, so the caller keeps and closes its own copy.
 *  - Setting a category again replaces the previous fd.
 *  - Writes to a pipe or socket with no reader raise SIGPIPE.
 */
enum mchp_gpon_log_cat {
	MCHP_GPON_LOG_PLOAM = 0,
	MCHP_GPON_LOG_OMCI  = 1,
};

/* Returns MCHP_GPON_SUCCESS or MCHP_GPON_INVALID_ARG. */
int mchp_gpon_olt_log_set_fd(enum mchp_gpon_log_cat cat, int fd);

/* Restores console output for the category. Succeeds if none was set. */
int mchp_gpon_olt_log_clear_fd(enum mchp_gpon_log_cat cat);

#endif /* MICROCHIP_GPON_API_H */
