/* SPDX-License-Identifier: MIT */
/*
 * microchip-gponoltmac-omci_table_rows.h
 *
 * Byte-level field layouts for OMCI
 * "table attribute" rows that are safely byte-aligned, used by the
 * dissector to break a table-attribute row's raw hex dump into named
 * sub-fields.
 *
 * Only table attributes with an unambiguous, purely byte-aligned field
 * order (no sub-byte bit-packing spanning field boundaries) are included
 * here. Table attributes whose row layout is bit-packed, has an
 * ambiguous/contradictory field order, or is genuinely variable-length/
 * opaque are intentionally NOT included here - the dissector falls back
 * to a raw hex dump (with a note) for those.
 *
 * For MulticastServicePackageTable and BroadcastKeyTable, the first one
 * or two bytes are themselves bit-packed control fields; this table
 * still lists them as single opaque byte/word fields (correct byte
 * boundary, no bit-level sub-decode) rather than guessing their bit
 * layout.
 *
 * Copyright (C) 2026 Microchip Technology Inc. and its subsidiaries
 * Author: svc-fpga-sol <svc-fpga-sol@microchip.com>
 */
#ifndef OMCI_TABLE_ROWS_H
#define OMCI_TABLE_ROWS_H

#include <stdint.h>

typedef struct {
    const char *name;
    uint8_t     width; /* bytes */
} omci_row_field_t;

typedef struct {
    uint16_t                 class_id;
    uint8_t                  attr_index;
    const omci_row_field_t  *fields;
    uint8_t                  field_count;
} omci_row_layout_t;

/* 0x0031 / idx 1 / MacFilterTable (8 bytes) */
static const omci_row_field_t omci_row_0031_1[] = {
    { "EntryNumber", 1 }, { "FilterByte", 1 }, { "MacAddress", 6 },
};

/* 0x0032 / idx 1 / BridgeTable (8 bytes) */
static const omci_row_field_t omci_row_0032_1[] = {
    { "Information", 2 }, { "MacAddress", 6 },
};

/* 0x003a / idx 10 / TonePatternTable (20 bytes) */
static const omci_row_field_t omci_row_003a_10[] = {
    { "Index", 1 }, { "ToneOn", 1 },
    { "Frequency1", 2 }, { "Power1", 1 },
    { "Frequency2", 2 }, { "Power2", 1 },
    { "Frequency3", 2 }, { "Power3", 1 },
    { "Frequency4", 2 }, { "Power4", 1 },
    { "ModulationFrequency", 2 }, { "ModulationPower", 1 },
    { "Duration", 2 }, { "NextEntry", 1 },
};

/* 0x003a / idx 11 / ToneEventTable (7 bytes) */
static const omci_row_field_t omci_row_003a_11[] = {
    { "Event", 1 }, { "TonePattern", 1 }, { "ToneFile", 2 },
    { "ToneFileRepetitions", 1 }, { "Reserved", 2 },
};

/* 0x003a / idx 12 / RingingPatternTable (5 bytes) */
static const omci_row_field_t omci_row_003a_12[] = {
    { "Index", 1 }, { "RingingOn", 1 }, { "Duration", 2 }, { "NextEntry", 1 },
};

/* 0x003a / idx 13 / RingingEventTable (7 bytes) */
static const omci_row_field_t omci_row_003a_13[] = {
    { "Event", 1 }, { "RingingPattern", 1 }, { "RingingFile", 2 },
    { "RingingFileRepetitions", 1 }, { "RingingText", 2 },
};

/* 0x006e / idx 1 / PsdMaskTable (4 bytes) */
static const omci_row_field_t omci_row_006e_1[] = {
    { "EntryNumber", 1 }, { "SubcarrierIndexT", 2 }, { "PsdMaskLevel", 1 },
};

/* 0x006f / idx 1 / DownstreamRfiBandsTable (5 bytes) */
static const omci_row_field_t omci_row_006f_1[] = {
    { "EntryNumber", 1 }, { "SubcarrierIndex1", 2 }, { "SubcarrierIndex2", 2 },
};

/* 0x0096 / idx 12 / SipResponseTable (5 bytes) */
static const omci_row_field_t omci_row_0096_12[] = {
    { "SipResponseCode", 2 }, { "Tone", 1 }, { "TextMessage", 2 },
};

/* 0x00a5 / idx 6 / Vdsl2CarmaskTable (5 bytes) */
static const omci_row_field_t omci_row_00a5_6[] = {
    { "EntryNumber", 1 }, { "BandStartSubcarrierIndex", 2 }, { "BandStopSubcarrierIndex", 2 },
};

/* 0x00a5 / idx 12 / TransmitterReferredVirtualNoiseDownstreamTable (3 bytes) */
static const omci_row_field_t omci_row_00a5_12[] = {
    { "SubcarrierIndexT", 2 }, { "NoisePsdLevel", 1 },
};

/* 0x00a5 / idx 13 / TransmitterReferredVirtualNoiseUpstreamTable (3 bytes) */
static const omci_row_field_t omci_row_00a5_13[] = {
    { "SubcarrierIndexT", 2 }, { "NoisePsdLevel", 1 },
};

/* 0x0143 / idx 13 / FextDownstreamTransmitterReferredVirtualNoiseTable (3 bytes)
 * same layout as the VDSL2 line config extensions TXREFVNds table, per spec text. */
static const omci_row_field_t omci_row_0143_13[] = {
    { "SubcarrierIndexT", 2 }, { "NoisePsdLevel", 1 },
};

/* 0x0143 / idx 14 / NextDownstreamTransmitterReferredVirtualNoiseTable (3 bytes) */
static const omci_row_field_t omci_row_0143_14[] = {
    { "SubcarrierIndexT", 2 }, { "NoisePsdLevel", 1 },
};

/* 0x0119 / idx 9 / Ipv4MulticastAddressTable (12 bytes) */
static const omci_row_field_t omci_row_0119_9[] = {
    { "GemPortId", 2 }, { "SecondaryKey", 2 },
    { "IpMulticastDaRangeStart", 4 }, { "IpMulticastDaRangeStop", 4 },
};

/* 0x012d / idx 5 / DefaultMdLevelTable (29 bytes) */
static const omci_row_field_t omci_row_012d_5[] = {
    { "PrimaryVlanId", 2 }, { "TableControl", 1 }, { "Status", 1 },
    { "Level", 1 }, { "MhfCreation", 1 }, { "SenderIdPermission", 1 },
    { "AssociatedVlansList", 22 },
};

/* 0x0131 / idx 2 / MpStatusTable (18 bytes) */
static const omci_row_field_t omci_row_0131_2[] = {
    { "PortId", 2 }, { "Level", 1 }, { "Direction", 1 }, { "VlanId", 2 },
    { "MD", 2 }, { "MA", 2 }, { "MepId", 2 }, { "MacAddress", 6 },
};

/* 0x0131 / idx 3 / ConfigurationErrorListTable (5 bytes) */
static const omci_row_field_t omci_row_0131_3[] = {
    { "VlanId", 2 }, { "PortId", 2 }, { "DetectedConfigurationError", 1 },
};

/* 0x0135 / idx 9 / LostGroupsListTable (10 bytes) */
static const omci_row_field_t omci_row_0135_9[] = {
    { "VlanId", 2 }, { "SourceIpAddress", 4 }, { "MulticastDestinationIpAddress", 4 },
};

/* 0x0136 / idx 6 / MulticastServicePackageTable (20 bytes)
 * TableControl is itself bit-packed (2 ctrl bits + 4 reserved + 10 row-key
 * bits) but is shown here as a single opaque 2-byte field; byte boundary
 * is unambiguous. */
static const omci_row_field_t omci_row_0136_6[] = {
    { "TableControl", 2 }, { "VidUni", 2 }, { "MaxSimultaneousGroups", 2 },
    { "MaxMulticastBandwidth", 4 }, { "MulticastOperationsProfilePointer", 2 },
    { "Reserved", 8 },
};

/* 0x013a / idx 6 / TotalOpticalReceiveSignalLevelTable (4 bytes) */
static const omci_row_field_t omci_row_013a_6[] = {
    { "FrameCounter", 2 }, { "PowerMeasurement", 2 },
};

/* 0x013a / idx 7 / PerBurstReceiveSignalLevelTable (4 bytes) */
static const omci_row_field_t omci_row_013a_7[] = {
    { "OnuId", 2 }, { "PowerMeasurement", 2 },
};

/* 0x013a / idx 15 / ConnectedOnusTable (2 bytes) */
static const omci_row_field_t omci_row_013a_15[] = {
    { "OnuId", 2 },
};

/* 0x013a / idx 16 / ClearOnuTable (1 byte, trivial scalar) */
static const omci_row_field_t omci_row_013a_16[] = {
    { "ClearFlag", 1 },
};

/* 0x013b / idx 7 / TotalOpticalReceiveSignalLevelTable (4 bytes) - same layout as 0x013a/6 */
static const omci_row_field_t omci_row_013b_7[] = {
    { "FrameCounter", 2 }, { "PowerMeasurement", 2 },
};

/* 0x013b / idx 8 / PerBurstReceiveSignalLevelTable (4 bytes) - same layout as 0x013a/7 */
static const omci_row_field_t omci_row_013b_8[] = {
    { "OnuId", 2 }, { "PowerMeasurement", 2 },
};

/* 0x0144 / idx 3 / InmInpeqHistogramTable (2 bytes, single counter) */
static const omci_row_field_t omci_row_0144_3[] = {
    { "Count", 2 },
};

/* 0x0144 / idx 6 / InmInpeqHistogramLfeTable (2 bytes, single counter) */
static const omci_row_field_t omci_row_0144_6[] = {
    { "Count", 2 },
};

/* 0x014c / idx 2 / OltRandomChallengeTable (17 bytes) */
static const omci_row_field_t omci_row_014c_2[] = {
    { "RowNumber", 1 }, { "Content", 16 },
};

/* 0x014c / idx 5 / OnuRandomChallengeTable (16 bytes) */
static const omci_row_field_t omci_row_014c_5[] = {
    { "Content", 16 },
};

/* 0x014c / idx 6 / OnuAuthenticationResultTable (16 bytes) */
static const omci_row_field_t omci_row_014c_6[] = {
    { "Content", 16 },
};

/* 0x014c / idx 7 / OltAuthenticationResultTable (17 bytes) */
static const omci_row_field_t omci_row_014c_7[] = {
    { "RowNumber", 1 }, { "Content", 16 },
};

/* 0x014c / idx 11 / BroadcastKeyTable (18 bytes)
 * RowControl and RowIdentifier are each bit-packed internally, shown here
 * as opaque single bytes; byte boundaries (1+1+16=18) are unambiguous. */
static const omci_row_field_t omci_row_014c_11[] = {
    { "RowControl", 1 }, { "RowIdentifier", 1 }, { "KeyFragment", 16 },
};

/* 0x0151 / idx 8 / PwAtmMappingTable (21 bytes) */
static const omci_row_field_t omci_row_0151_8[] = {
    { "EntryNumber", 1 },
    { "UpstreamVpi", 2 }, { "UpstreamVci", 2 },
    { "UpstreamTrafficDescriptorProfilePointer", 2 },
    { "UpstreamMappedVpi", 2 }, { "UpstreamMappedVci", 2 },
    { "DownstreamVpi", 2 }, { "DownstreamVci", 2 },
    { "DownstreamTrafficDescriptorProfilePointer", 2 },
    { "DownstreamMappedVpi", 2 }, { "DownstreamMappedVci", 2 },
};

/* 0x019d / idx 1 / LoggingDepthEventPercentage...Oi...Table (2 bytes) */
static const omci_row_field_t omci_row_019d_1[] = {
    { "EventType", 1 }, { "Percentage", 1 },
};

/* 0x019d / idx 2 / LoggingDepthEventPercentage...Ri...Table (2 bytes) */
static const omci_row_field_t omci_row_019d_2[] = {
    { "EventType", 1 }, { "Percentage", 1 },
};

#define OMCI_ROW_LAYOUT(cid, idx, arr) { (cid), (idx), (arr), (uint8_t)(sizeof(arr) / sizeof((arr)[0])) }

static const omci_row_layout_t omci_row_layouts[] = {
    OMCI_ROW_LAYOUT(0x0031, 1,  omci_row_0031_1),
    OMCI_ROW_LAYOUT(0x0032, 1,  omci_row_0032_1),
    OMCI_ROW_LAYOUT(0x003a, 10, omci_row_003a_10),
    OMCI_ROW_LAYOUT(0x003a, 11, omci_row_003a_11),
    OMCI_ROW_LAYOUT(0x003a, 12, omci_row_003a_12),
    OMCI_ROW_LAYOUT(0x003a, 13, omci_row_003a_13),
    OMCI_ROW_LAYOUT(0x006e, 1,  omci_row_006e_1),
    OMCI_ROW_LAYOUT(0x006f, 1,  omci_row_006f_1),
    OMCI_ROW_LAYOUT(0x0096, 12, omci_row_0096_12),
    OMCI_ROW_LAYOUT(0x00a5, 6,  omci_row_00a5_6),
    OMCI_ROW_LAYOUT(0x00a5, 12, omci_row_00a5_12),
    OMCI_ROW_LAYOUT(0x00a5, 13, omci_row_00a5_13),
    OMCI_ROW_LAYOUT(0x0143, 13, omci_row_0143_13),
    OMCI_ROW_LAYOUT(0x0143, 14, omci_row_0143_14),
    OMCI_ROW_LAYOUT(0x0119, 9,  omci_row_0119_9),
    OMCI_ROW_LAYOUT(0x012d, 5,  omci_row_012d_5),
    OMCI_ROW_LAYOUT(0x0131, 2,  omci_row_0131_2),
    OMCI_ROW_LAYOUT(0x0131, 3,  omci_row_0131_3),
    OMCI_ROW_LAYOUT(0x0135, 9,  omci_row_0135_9),
    OMCI_ROW_LAYOUT(0x0136, 6,  omci_row_0136_6),
    OMCI_ROW_LAYOUT(0x013a, 6,  omci_row_013a_6),
    OMCI_ROW_LAYOUT(0x013a, 7,  omci_row_013a_7),
    OMCI_ROW_LAYOUT(0x013a, 15, omci_row_013a_15),
    OMCI_ROW_LAYOUT(0x013a, 16, omci_row_013a_16),
    OMCI_ROW_LAYOUT(0x013b, 7,  omci_row_013b_7),
    OMCI_ROW_LAYOUT(0x013b, 8,  omci_row_013b_8),
    OMCI_ROW_LAYOUT(0x0144, 3,  omci_row_0144_3),
    OMCI_ROW_LAYOUT(0x0144, 6,  omci_row_0144_6),
    OMCI_ROW_LAYOUT(0x014c, 2,  omci_row_014c_2),
    OMCI_ROW_LAYOUT(0x014c, 5,  omci_row_014c_5),
    OMCI_ROW_LAYOUT(0x014c, 6,  omci_row_014c_6),
    OMCI_ROW_LAYOUT(0x014c, 7,  omci_row_014c_7),
    OMCI_ROW_LAYOUT(0x014c, 11, omci_row_014c_11),
    OMCI_ROW_LAYOUT(0x0151, 8,  omci_row_0151_8),
    OMCI_ROW_LAYOUT(0x019d, 1,  omci_row_019d_1),
    OMCI_ROW_LAYOUT(0x019d, 2,  omci_row_019d_2),
};

#define OMCI_ROW_LAYOUT_COUNT (sizeof(omci_row_layouts) / sizeof(omci_row_layouts[0]))

/* Linear search (small table) - returns NULL if no layout is known. */
static inline const omci_row_layout_t *omci_get_row_layout(uint16_t class_id, uint8_t attr_index)
{
    for (size_t i = 0; i < OMCI_ROW_LAYOUT_COUNT; i++) {
        if (omci_row_layouts[i].class_id == class_id &&
            omci_row_layouts[i].attr_index == attr_index) {
            return &omci_row_layouts[i];
        }
    }
    return NULL;
}

#endif /* OMCI_TABLE_ROWS_H */
