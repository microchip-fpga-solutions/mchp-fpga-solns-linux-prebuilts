/* SPDX-License-Identifier: MIT */
/*
 * microchip-gponoltmac-omci_attr_table.h
 *
 * Per-ME attribute table (name/size/access per attribute index), used by
 * the dissector to decode message *content* (Create/Set/Get attribute
 * values), not just headers.
 *
 * Copyright (C) 2026 Microchip Technology Inc. and its subsidiaries
 * Author: svc-fpga-sol <svc-fpga-sol@microchip.com>
 */
#ifndef OMCI_ATTR_TABLE_H
#define OMCI_ATTR_TABLE_H

#include <stdint.h>

typedef struct {
    uint8_t     index;         /* attribute index, 1..16 (0 = ManagedEntityID, excluded) */
    uint8_t     size_bytes;    /* fixed size in bytes; for table attributes this is
                                * the size of ONE row (a baseline message content
                                * can only ever carry a single table row) */
    uint8_t     is_table;      /* 1 = table attribute: size_bytes is per-row size,
                                * value shown as raw hex only (semantics unknown) */
    uint8_t     set_by_create; /* 1 = included in Create message content */
    const char *name;
} omci_attr_info_t;

typedef struct {
    uint16_t                  class_id;
    const omci_attr_info_t   *attrs;
    uint8_t                   count;
} omci_class_attrs_t;

static const omci_attr_info_t omci_attrs_0002[] = {
    { 1, 1, 0, 0, "MibDataSync" },
};

static const omci_attr_info_t omci_attrs_0005[] = {
    { 1, 1, 0, 0, "ActualPlugInUnitType" },
    { 2, 1, 0, 0, "ExpectedPlugInUnitType" },
    { 3, 1, 0, 0, "ExpectedPortCount" },
    { 4, 20, 0, 0, "ExpectedEquipmentId" },
    { 5, 20, 0, 0, "ActualEquipmentId" },
    { 6, 1, 0, 0, "ProtectionProfilePointer" },
    { 7, 1, 0, 0, "InvokeProtectionSwitch" },
    { 8, 1, 0, 0, "AlarmReportingControl" },
    { 9, 1, 0, 0, "ArcInterval" },
};

static const omci_attr_info_t omci_attrs_0006[] = {
    { 1, 1, 0, 1, "Type" },
    { 2, 1, 0, 0, "NumberOfPorts" },
    { 3, 8, 0, 0, "SerialNumber" },
    { 4, 14, 0, 0, "Version" },
    { 5, 4, 0, 0, "VendorId" },
    { 6, 1, 0, 0, "AdministrativeState" },
    { 7, 1, 0, 0, "OperationalState" },
    { 8, 1, 0, 0, "BridgedOrIpInd" },
    { 9, 20, 0, 0, "EquipmentId" },
    { 10, 1, 0, 1, "CardConfiguration" },
    { 11, 1, 0, 0, "TotalTContBufferNumber" },
    { 12, 1, 0, 0, "TotalPriorityQueueNumber" },
    { 13, 1, 0, 0, "TotalTrafficSchedulerNumber" },
    { 14, 4, 0, 0, "PowerShedOverride" },
};

static const omci_attr_info_t omci_attrs_0007[] = {
    { 1, 14, 0, 0, "Version" },
    { 2, 1, 0, 0, "IsCommitted" },
    { 3, 1, 0, 0, "IsActive" },
    { 4, 1, 0, 0, "IsValid" },
    { 5, 25, 0, 0, "ProductCode" },
    { 6, 16, 0, 0, "ImageHash" },
};

static const omci_attr_info_t omci_attrs_000b[] = {
    { 1, 1, 0, 0, "ExpectedType" },
    { 2, 1, 0, 0, "SensedType" },
    { 3, 1, 0, 0, "AutoDetectionConfiguration" },
    { 4, 1, 0, 0, "EthernetLoopbackConfiguration" },
    { 5, 1, 0, 0, "AdministrativeState" },
    { 6, 1, 0, 0, "OperationalState" },
    { 7, 1, 0, 0, "ConfigurationInd" },
    { 8, 2, 0, 0, "MaxFrameSize" },
    { 9, 1, 0, 0, "DteOrDceInd" },
    { 10, 2, 0, 0, "PauseTime" },
    { 11, 1, 0, 0, "BridgedOrIpInd" },
    { 12, 1, 0, 0, "Arc" },
    { 13, 1, 0, 0, "ArcInterval" },
    { 14, 1, 0, 0, "PppoeFilter" },
    { 15, 1, 0, 0, "PowerControl" },
};

static const omci_attr_info_t omci_attrs_000c[] = {
    { 1, 1, 0, 0, "ExpectedType" },
    { 2, 1, 0, 0, "SensedType" },
    { 3, 1, 0, 0, "CesLoopbackConfiguration" },
    { 4, 1, 0, 0, "AdministrativeState" },
    { 5, 1, 0, 0, "OperationalState" },
    { 6, 1, 0, 0, "Framing" },
    { 7, 1, 0, 0, "Encoding" },
    { 8, 1, 0, 0, "LineLength" },
    { 9, 1, 0, 0, "Ds1Mode" },
    { 10, 1, 0, 0, "Arc" },
    { 11, 1, 0, 0, "ArcInterval" },
    { 12, 1, 0, 0, "LineType" },
};

static const omci_attr_info_t omci_attrs_000e[] = {
    { 1, 2, 0, 1, "VciValue" },
    { 2, 2, 0, 1, "VpNetworkCtpConnectivityPointer" },
    { 3, 1, 0, 1, "Deprecated1" },
    { 4, 2, 0, 1, "Deprecated2" },
    { 5, 2, 0, 1, "Aal5ProfilePointer" },
    { 6, 2, 0, 1, "Deprecated3" },
    { 7, 1, 0, 0, "AalLoopbackConfiguration" },
    { 8, 1, 0, 0, "PptpCounter" },
    { 9, 1, 0, 0, "OperationalState" },
};

static const omci_attr_info_t omci_attrs_0010[] = {
    { 1, 2, 0, 1, "MaxCpcsPduSize" },
    { 2, 1, 0, 1, "AalMode" },
    { 3, 1, 0, 1, "SscsType" },
};

static const omci_attr_info_t omci_attrs_0012[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "SumOfInvalidCsFieldErrors" },
    { 4, 4, 0, 0, "CrcViolations" },
    { 5, 4, 0, 0, "ReassemblyTimerExpirations" },
    { 6, 4, 0, 0, "BufferOverflows" },
    { 7, 4, 0, 0, "EncapProtocolErrors" },
};

static const omci_attr_info_t omci_attrs_0015[] = {
    { 1, 2, 0, 1, "CesBufferedCdvTolerance" },
    { 2, 1, 0, 1, "ChannelAssociatedSignallingCas" },
};

static const omci_attr_info_t omci_attrs_0018[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "FcsErrors" },
    { 4, 4, 0, 0, "ExcessiveCollisionCounter" },
    { 5, 4, 0, 0, "LateCollisionCounter" },
    { 6, 4, 0, 0, "FramesTooLong" },
    { 7, 4, 0, 0, "BufferOverflowsOnReceive" },
    { 8, 4, 0, 0, "BufferOverflowsOnTransmit" },
    { 9, 4, 0, 0, "SingleCollisionFrameCounter" },
    { 10, 4, 0, 0, "MultipleCollisionsFrameCounter" },
    { 11, 4, 0, 0, "SqeCounter" },
    { 12, 4, 0, 0, "DeferredTransmissionCounter" },
    { 13, 4, 0, 0, "InternalMacTransmitErrorCounter" },
    { 14, 4, 0, 0, "CarrierSenseErrorCounter" },
    { 15, 4, 0, 0, "AlignmentErrorCounter" },
    { 16, 4, 0, 0, "InternalMacReceiveErrorCounter" },
};

static const omci_attr_info_t omci_attrs_002d[] = {
    { 1, 1, 0, 1, "SpanningTreeInd" },
    { 2, 1, 0, 1, "LearningInd" },
    { 3, 1, 0, 1, "PortBridgingInd" },
    { 4, 2, 0, 1, "Priority" },
    { 5, 2, 0, 1, "MaxAge" },
    { 6, 2, 0, 1, "HelloTime" },
    { 7, 2, 0, 1, "ForwardDelay" },
    { 8, 1, 0, 1, "UnknownMacAddressDiscard" },
    { 9, 1, 0, 1, "MacLearningDepth" },
    { 10, 4, 0, 1, "DynamicFilteringAgeingTime" },
};

static const omci_attr_info_t omci_attrs_002e[] = {
    { 1, 6, 0, 0, "BridgeMacAddress" },
    { 2, 2, 0, 0, "BridgePriority" },
    { 3, 8, 0, 0, "DesignatedRoot" },
    { 4, 4, 0, 0, "RootPathCost" },
    { 5, 1, 0, 0, "BridgePortCount" },
    { 6, 2, 0, 0, "RootPortNum" },
    { 7, 2, 0, 0, "HelloTime" },
    { 8, 2, 0, 0, "ForwardDelay" },
};

static const omci_attr_info_t omci_attrs_002f[] = {
    { 1, 2, 0, 1, "BridgeIdPointer" },
    { 2, 1, 0, 1, "PortNum" },
    { 3, 1, 0, 1, "TpType" },
    { 4, 2, 0, 1, "TpPointer" },
    { 5, 2, 0, 1, "PortPriority" },
    { 6, 2, 0, 1, "PortPathCost" },
    { 7, 1, 0, 1, "PortSpanningTreeInd" },
    { 8, 1, 0, 1, "Deprecated1" },
    { 9, 1, 0, 1, "Deprecated2" },
    { 10, 6, 0, 0, "PortMacAddress" },
    { 11, 2, 0, 0, "OutboundTdPointer" },
    { 12, 2, 0, 0, "InboundTdPointer" },
    { 13, 1, 0, 1, "MacLearningDepth" },
    { 14, 2, 0, 1, "LaspIdPointer" },
};

static const omci_attr_info_t omci_attrs_0030[] = {
    { 1, 24, 0, 0, "DesignatedBridgeRootCostPort" },
    { 2, 1, 0, 0, "PortState" },
};

static const omci_attr_info_t omci_attrs_0031[] = {
    { 1, 8, 1, 0, "MacFilterTable" },
};

static const omci_attr_info_t omci_attrs_0032[] = {
    { 1, 8, 1, 0, "BridgeTable" },
};

static const omci_attr_info_t omci_attrs_0033[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "BridgeLearningEntryDiscardCount" },
};

static const omci_attr_info_t omci_attrs_0034[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "ForwardedFrameCounter" },
    { 4, 4, 0, 0, "DelayExceededDiscardCounter" },
    { 5, 4, 0, 0, "MaximumTransmissionUnitMtuExceededDiscardCounter" },
    { 6, 4, 0, 0, "ReceivedFrameCounter" },
    { 7, 4, 0, 0, "ReceivedAndDiscardedCounter" },
};

static const omci_attr_info_t omci_attrs_0035[] = {
    { 1, 1, 0, 0, "AdministrativeState" },
    { 2, 2, 0, 0, "Deprecated" },
    { 3, 1, 0, 0, "Arc" },
    { 4, 1, 0, 0, "ArcInterval" },
    { 5, 1, 0, 0, "Impedance" },
    { 6, 1, 0, 0, "TransmissionPath" },
    { 7, 1, 0, 0, "RxGain" },
    { 8, 1, 0, 0, "TxGain" },
    { 9, 1, 0, 0, "OperationalState" },
    { 10, 1, 0, 0, "HookState" },
    { 11, 2, 0, 0, "PotsHoldoverTime" },
    { 12, 1, 0, 0, "NominalFeedVoltage" },
    { 13, 1, 0, 0, "LossOfSoftswitch" },
};

static const omci_attr_info_t omci_attrs_003a[] = {
    { 1, 1, 0, 1, "AnnouncementType" },
    { 2, 2, 0, 1, "JitterTarget" },
    { 3, 2, 0, 1, "JitterBufferMax" },
    { 4, 1, 0, 1, "EchoCancelInd" },
    { 5, 2, 0, 1, "PstnProtocolVariant" },
    { 6, 2, 0, 1, "DtmfDigitLevels" },
    { 7, 2, 0, 1, "DtmfDigitDuration" },
    { 8, 2, 0, 1, "HookFlashMinimumTime" },
    { 9, 2, 0, 1, "HookFlashMaximumTime" },
    { 10, 20, 1, 0, "TonePatternTable" },
    { 11, 7, 1, 0, "ToneEventTable" },
    { 12, 5, 1, 0, "RingingPatternTable" },
    { 13, 7, 1, 0, "RingingEventTable" },
    { 14, 2, 0, 1, "NetworkSpecificExtensionsPointer" },
};

static const omci_attr_info_t omci_attrs_003e[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 2, 0, 0, "LostC01Cells" },
    { 4, 2, 0, 0, "LostC0Cells" },
    { 5, 2, 0, 0, "MisinsertedCells" },
    { 6, 5, 0, 0, "TransmittedC01Cells" },
    { 7, 5, 0, 0, "TransmittedC0Cells" },
    { 8, 2, 0, 0, "ImpairedBlock" },
};

static const omci_attr_info_t omci_attrs_004e[] = {
    { 1, 1, 0, 1, "UpstreamVlanTaggingOperationMode" },
    { 2, 2, 0, 1, "UpstreamVlanTagTciValue" },
    { 3, 1, 0, 1, "DownstreamVlanTaggingOperationMode" },
    { 4, 1, 0, 1, "AssociationType" },
    { 5, 2, 0, 1, "AssociatedMePointer" },
};

static const omci_attr_info_t omci_attrs_004f[] = {
    { 1, 1, 0, 0, "Ipv4MulticastFiltering" },
    { 2, 1, 0, 0, "Ipv6MulticastFiltering" },
    { 3, 1, 0, 0, "Ipv4BroadcastFiltering" },
    { 4, 1, 0, 0, "RarpFiltering" },
    { 5, 1, 0, 0, "IpxFiltering" },
    { 6, 1, 0, 0, "NetbeuiFiltering" },
    { 7, 1, 0, 0, "AppletalkFiltering" },
    { 8, 1, 0, 0, "BridgeManagementInformationFiltering" },
    { 9, 1, 0, 0, "ArpFiltering" },
    { 10, 1, 0, 0, "PointToPointProtocolOverEthernetPppoeBroadcastFiltering" },
};

static const omci_attr_info_t omci_attrs_0052[] = {
    { 1, 1, 0, 0, "AdministrativeState" },
    { 2, 1, 0, 0, "OperationalState" },
    { 3, 1, 0, 0, "Arc" },
    { 4, 1, 0, 0, "ArcInterval" },
    { 5, 1, 0, 0, "PowerControl" },
};

static const omci_attr_info_t omci_attrs_0053[] = {
    { 1, 1, 0, 0, "AdministrativeState" },
};

static const omci_attr_info_t omci_attrs_0054[] = {
    { 1, 24, 0, 1, "VlanFilterList" },
    { 2, 1, 0, 1, "ForwardOperation" },
    { 3, 1, 0, 1, "NumberOfEntries" },
};

static const omci_attr_info_t omci_attrs_0059[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "PppoeFilteredFrameCounter" },
};

static const omci_attr_info_t omci_attrs_005a[] = {
    { 1, 1, 0, 0, "AdministrativeState" },
    { 2, 1, 0, 0, "OperationalState" },
    { 3, 1, 0, 0, "Arc" },
    { 4, 1, 0, 0, "ArcInterval" },
    { 5, 1, 0, 0, "FrequencyRangeLow" },
    { 6, 1, 0, 0, "FrequencyRangeHigh" },
    { 7, 1, 0, 0, "SignalCapability" },
    { 8, 1, 0, 0, "OpticalSignalLevel" },
    { 9, 1, 0, 0, "PilotSignalLevel" },
    { 10, 1, 0, 0, "SignalLevelMin" },
    { 11, 1, 0, 0, "SignalLevelMax" },
    { 12, 4, 0, 0, "PilotFrequency" },
    { 13, 1, 0, 0, "AgcMode" },
    { 14, 1, 0, 0, "AgcSetting" },
    { 15, 1, 0, 0, "VideoLowerOpticalThreshold" },
    { 16, 1, 0, 0, "VideoUpperOpticalThreshold" },
};

static const omci_attr_info_t omci_attrs_0062[] = {
    { 1, 1, 0, 0, "LoopbackConfiguration" },
    { 2, 1, 0, 0, "AdministrativeState" },
    { 3, 1, 0, 0, "OperationalState" },
    { 4, 2, 0, 0, "XdslLineConfigurationProfile" },
    { 5, 2, 0, 0, "XdslSubcarrierMaskingDownstreamProfile" },
    { 6, 2, 0, 0, "XdslSubcarrierMaskingUpstreamProfile" },
    { 7, 2, 0, 0, "XdslDownstreamPowerSpectralDensityPsdMaskProfile" },
    { 8, 2, 0, 0, "XdslDownstreamRfiBandsProfile" },
    { 9, 1, 0, 0, "Arc" },
    { 10, 1, 0, 0, "ArcInterval" },
    { 11, 1, 0, 0, "ModemType" },
    { 12, 2, 0, 0, "UpstreamPsdMaskProfile" },
    { 13, 2, 0, 0, "NetworkSpecificExtensionsPointer" },
};

static const omci_attr_info_t omci_attrs_0063[] = {
    { 1, 2, 0, 0, "XdslChannelConfigurationProfileForBearerChannel0Downstream" },
    { 2, 2, 0, 0, "XdslChannelConfigurationProfileForBearerChannel1Downstream" },
    { 3, 2, 0, 0, "XdslChannelConfigurationProfileForBearerChannel2Downstream" },
    { 4, 2, 0, 0, "XdslChannelConfigurationProfileForBearerChannel3Downstream" },
    { 5, 2, 0, 0, "XdslChannelConfigurationProfileForBearerChannel0Upstream" },
    { 6, 2, 0, 0, "XdslChannelConfigurationProfileForBearerChannel1Upstream" },
    { 7, 2, 0, 0, "XdslChannelConfigurationProfileForBearerChannel2Upstream" },
    { 8, 2, 0, 0, "XdslChannelConfigurationProfileForBearerChannel3Upstream" },
};

static const omci_attr_info_t omci_attrs_0064[] = {
    { 1, 8, 0, 0, "XtuCG9941VendorId" },
    { 2, 8, 0, 0, "XtuRG9941VendorId" },
    { 3, 8, 0, 0, "XtuCSystemVendorId" },
    { 4, 8, 0, 0, "XtuRSystemVendorId" },
    { 5, 16, 0, 0, "XtuCVersionNumber" },
    { 6, 16, 0, 0, "XtuRVersionNumber" },
    { 7, 16, 0, 0, "XtuCSerialNumberPart1" },
    { 8, 16, 0, 0, "XtuCSerialNumberPart2" },
    { 9, 16, 0, 0, "XtuRSerialNumberPart1" },
    { 10, 16, 0, 0, "XtuRSerialNumberPart2" },
    { 11, 4, 0, 0, "XtuCSelfTestResults" },
    { 12, 4, 0, 0, "XtuRSelfTestResults" },
    { 13, 7, 0, 0, "XtuCTransmissionSystemCapability" },
    { 14, 7, 0, 0, "XtuRTransmissionSystemCapability" },
    { 15, 1, 0, 0, "InitializationSuccessFailureCause" },
};

static const omci_attr_info_t omci_attrs_0065[] = {
    { 1, 7, 0, 0, "XdslTransmissionSystem" },
    { 2, 1, 0, 0, "LinePowerManagementState" },
    { 3, 2, 0, 0, "DownstreamLineAttenuation" },
    { 4, 2, 0, 0, "UpstreamLineAttenuation" },
    { 5, 2, 0, 0, "DownstreamSignalAttenuation" },
    { 6, 2, 0, 0, "UpstreamSignalAttenuation" },
    { 7, 2, 0, 0, "DownstreamSnrRatioMargin" },
    { 8, 2, 0, 0, "UpstreamSnrMargin" },
    { 9, 4, 0, 0, "DownstreamMaximumAttainableDataRate" },
    { 10, 4, 0, 0, "UpstreamMaximumAttainableDataRate" },
    { 11, 2, 0, 0, "DownstreamActualPowerSpectrumDensity" },
    { 12, 2, 0, 0, "UpstreamActualPowerSpectrumDensity" },
    { 13, 2, 0, 0, "DownstreamActualAggregateTransmitPower" },
    { 14, 2, 0, 0, "UpstreamActualAggregateTransmitPower" },
    { 15, 1, 0, 0, "InitializationLastStateTransmittedDownstream" },
    { 16, 1, 0, 0, "InitializationLastStateTransmittedUpstream" },
};

static const omci_attr_info_t omci_attrs_0066[] = {
    { 1, 1, 0, 0, "ActualInterleavingDelay" },
    { 2, 4, 0, 0, "ActualDataRate" },
    { 3, 4, 0, 0, "PreviousDataRate" },
    { 4, 1, 0, 0, "ActualImpulseNoiseProtection" },
    { 5, 1, 0, 0, "ActualSizeOfReedSolomonCodeword" },
    { 6, 1, 0, 0, "ActualNumberOfReedSolomonRedundancyBytes" },
    { 7, 2, 0, 0, "ActualNumberOfBitsPerSymbol" },
    { 8, 2, 0, 0, "ActualInterleavingDepth" },
    { 9, 1, 0, 0, "ActualInterleavingBlockLength" },
    { 10, 1, 0, 0, "ActualLatencyPath" },
    { 11, 1, 0, 0, "ActualImpulseNoiseProtectionAgainstRepetitiveElectricalImpulseNoiseActinpRein" },
};

static const omci_attr_info_t omci_attrs_0067[] = {
    { 1, 1, 0, 0, "ActualInterleavingDelay" },
    { 2, 4, 0, 0, "ActualDataRate" },
    { 3, 4, 0, 0, "PreviousDataRate" },
    { 4, 1, 0, 0, "ActualImpulseNoiseProtection" },
    { 5, 1, 0, 0, "ImpulseNoiseProtectionReportingMode" },
    { 6, 1, 0, 0, "ActualSizeOfReedSolomonCodeword" },
    { 7, 1, 0, 0, "ActualNumberOfReedSolomonRedundancyBytes" },
    { 8, 2, 0, 0, "ActualNumberOfBitsPerSymbol" },
    { 9, 2, 0, 0, "ActualInterleavingDepth" },
    { 10, 1, 0, 0, "ActualInterleavingBlockLength" },
    { 11, 1, 0, 0, "ActualLatencyPath" },
};

static const omci_attr_info_t omci_attrs_0069[] = {
    { 1, 2, 0, 1, "DownstreamMinimumTimeIntervalForUpshiftRateAdaptation" },
    { 2, 2, 0, 1, "UpstreamMinimumTimeIntervalForUpshiftRateAdaptation" },
    { 3, 2, 0, 1, "DownstreamDownshiftNoiseMargin" },
    { 4, 2, 0, 1, "UpstreamDownshiftNoiseMargin" },
    { 5, 2, 0, 1, "DownstreamMinimumTimeIntervalForDownshiftRateAdaptation" },
    { 6, 2, 0, 1, "UpstreamMinimumTimeIntervalForDownshiftRateAdaptation" },
    { 7, 1, 0, 1, "XtuImpedanceStateForced" },
    { 8, 1, 0, 1, "L0Time" },
    { 9, 1, 0, 1, "L2Time" },
    { 10, 2, 0, 1, "DownstreamMaximumNominalPowerSpectralDensity" },
    { 11, 2, 0, 1, "UpstreamMaximumNominalPowerSpectralDensity" },
    { 12, 1, 0, 1, "DownstreamMaximumNominalAggregateTransmitPower" },
    { 13, 1, 0, 1, "UpstreamMaximumNominalAggregateTransmitPower" },
    { 14, 2, 0, 1, "UpstreamMaximumAggregateReceivePower" },
    { 15, 1, 0, 1, "Vdsl2TransmissionSystemEnabling" },
};

static const omci_attr_info_t omci_attrs_006a[] = {
    { 1, 1, 0, 1, "LoopDiagnosticsModeForcedLdsf" },
    { 2, 1, 0, 1, "AutomodeColdStartForced" },
    { 3, 1, 0, 1, "L2Atpr" },
    { 4, 1, 0, 1, "L2Atprt" },
    { 5, 1, 0, 0, "ForceInpDownstream" },
    { 6, 1, 0, 0, "ForceInpUpstream" },
    { 7, 1, 0, 0, "UpdateRequestFlagForNearEndTestParameters" },
    { 8, 1, 0, 0, "UpdateRequestFlagForFarEndTestParameters" },
    { 9, 2, 0, 0, "InmInterArrivalTimeOffsetUpstream" },
    { 10, 1, 0, 0, "InmInterArrivalTimeStepUpstream" },
    { 11, 1, 0, 0, "InmClusterContinuationValueUpstream" },
    { 12, 1, 0, 0, "InmEquivalentInpModeUpstream" },
    { 13, 2, 0, 0, "InmInterArrivalTimeOffsetDownstream" },
    { 14, 1, 0, 0, "InmInterArrivalTimeStepDownstream" },
    { 15, 1, 0, 0, "InmClusterContinuationValueDownstream" },
    { 16, 1, 0, 0, "InmEquivalentInpModeDownstream" },
};

static const omci_attr_info_t omci_attrs_006b[] = {
    { 1, 4, 0, 1, "MinimumDataRate" },
    { 2, 4, 0, 1, "MaximumDataRate" },
    { 3, 1, 0, 1, "RateAdaptationRatio" },
    { 4, 1, 0, 1, "MaximumInterleavingDelay" },
    { 5, 4, 0, 1, "DataRateThresholdUpshift" },
    { 6, 4, 0, 1, "DataRateThresholdDownshift" },
    { 7, 4, 0, 1, "MinimumReservedDataRate" },
    { 8, 4, 0, 1, "MinimumDataRateInLowPowerState" },
    { 9, 1, 0, 1, "MinimumImpulseNoiseProtection" },
    { 10, 1, 0, 1, "MaximumBitErrorRatio" },
    { 11, 1, 0, 0, "MinimumImpulseNoiseProtection8Khz" },
    { 12, 1, 0, 0, "MaximumDelayVariation" },
    { 13, 1, 0, 0, "ChannelInitializationPolicySelection" },
    { 14, 4, 0, 0, "MinimumSosBitRateDownstream" },
    { 15, 4, 0, 0, "MinimumSosBitRateUpstream" },
};

static const omci_attr_info_t omci_attrs_006c[] = {
    { 1, 16, 0, 1, "DownstreamSubcarrierMask1" },
    { 2, 16, 0, 0, "DownstreamSubcarrierMask2" },
    { 3, 16, 0, 0, "DownstreamSubcarrierMask3" },
    { 4, 16, 0, 0, "DownstreamSubcarrierMask4" },
    { 5, 1, 0, 0, "MaskValid" },
};

static const omci_attr_info_t omci_attrs_006d[] = {
    { 1, 8, 0, 1, "UpstreamSubcarrierMask" },
};

static const omci_attr_info_t omci_attrs_006e[] = {
    { 1, 4, 1, 0, "PsdMaskTable" },
    { 2, 1, 0, 0, "MaskValid" },
};

static const omci_attr_info_t omci_attrs_006f[] = {
    { 1, 5, 1, 0, "DownstreamRfiBandsTable" },
    { 2, 1, 0, 0, "BandsValid" },
};

static const omci_attr_info_t omci_attrs_0070[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 2, 0, 0, "LossOfFrameSeconds" },
    { 4, 2, 0, 0, "LossOfSignalSeconds" },
    { 5, 2, 0, 0, "LossOfLinkSeconds" },
    { 6, 2, 0, 0, "LossOfPowerSeconds" },
    { 7, 2, 0, 0, "ErroredSecondsEs" },
    { 8, 2, 0, 0, "SeverelyErroredSeconds" },
    { 9, 2, 0, 0, "LineInitializations" },
    { 10, 2, 0, 0, "FailedLineInitializations" },
    { 11, 2, 0, 0, "ShortInitializations" },
    { 12, 2, 0, 0, "FailedShortInitializations" },
    { 13, 2, 0, 0, "FecSeconds" },
    { 14, 2, 0, 0, "UnavailableSeconds" },
    { 15, 2, 0, 0, "SosSuccessCountNearEnd" },
    { 16, 2, 0, 0, "SosSuccessCountFarEnd" },
};

static const omci_attr_info_t omci_attrs_0071[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 2, 0, 0, "LossOfFrameSeconds" },
    { 4, 2, 0, 0, "LossOfSignalSeconds" },
    { 5, 2, 0, 0, "LossOfPowerSeconds" },
    { 6, 2, 0, 0, "ErroredSeconds" },
    { 7, 2, 0, 0, "SeverelyErroredSeconds" },
    { 8, 2, 0, 0, "FecSeconds" },
    { 9, 2, 0, 0, "UnavailableSeconds" },
    { 10, 2, 0, 0, "LeftrDefectSeconds" },
    { 11, 4, 0, 0, "ErrorFreeBitsCounter" },
    { 12, 4, 0, 0, "MinimumErrorFreeThroughputMineftr" },
};

static const omci_attr_info_t omci_attrs_0072[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "CorrectedBlocks" },
    { 4, 4, 0, 0, "UncorrectedBlocks" },
    { 5, 4, 0, 0, "TransmittedBlocks" },
    { 6, 4, 0, 0, "ReceivedBlocks" },
    { 7, 2, 0, 0, "CodeViolations" },
    { 8, 2, 0, 0, "ForwardErrorCorrections" },
};

static const omci_attr_info_t omci_attrs_0073[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "CorrectedBlocks" },
    { 4, 4, 0, 0, "UncorrectedBlocks" },
    { 5, 4, 0, 0, "TransmittedBlocks" },
    { 6, 4, 0, 0, "ReceivedBlocks" },
    { 7, 2, 0, 0, "CodeViolations" },
    { 8, 2, 0, 0, "ForwardErrorCorrections" },
};

static const omci_attr_info_t omci_attrs_0074[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 2, 0, 0, "NearEndHecViolationCount" },
    { 4, 4, 0, 0, "NearEndDelineatedTotalCellCountCdP" },
    { 5, 4, 0, 0, "NearEndUserTotalCellCountCuP" },
    { 6, 2, 0, 0, "NearEndIdleCellBitErrorCount" },
    { 7, 2, 0, 0, "FarEndHecViolationCount" },
    { 8, 4, 0, 0, "FarEndDelineatedTotalCellCountCdPfe" },
    { 9, 4, 0, 0, "FarEndUserTotalCellCountCuPfe" },
    { 10, 2, 0, 0, "FarEndIdleCellBitErrorCount" },
};

static const omci_attr_info_t omci_attrs_0082[] = {
    { 1, 2, 0, 1, "TpPointer" },
    { 2, 2, 0, 1, "InterworkTpPointerForPBitPriority0" },
    { 3, 2, 0, 1, "InterworkTpPointerForPBitPriority1" },
    { 4, 2, 0, 1, "InterworkTpPointerForPBitPriority2" },
    { 5, 2, 0, 1, "InterworkTpPointerForPBitPriority3" },
    { 6, 2, 0, 1, "InterworkTpPointerForPBitPriority4" },
    { 7, 2, 0, 1, "InterworkTpPointerForPBitPriority5" },
    { 8, 2, 0, 1, "InterworkTpPointerForPBitPriority6" },
    { 9, 2, 0, 1, "InterworkTpPointerForPBitPriority7" },
    { 10, 1, 0, 1, "UnmarkedFrameOption" },
    { 11, 24, 0, 0, "DscpToPBitMapping" },
    { 12, 1, 0, 1, "DefaultPBitAssumption" },
    { 13, 1, 0, 1, "TpType" },
};

static const omci_attr_info_t omci_attrs_0083[] = {
    { 1, 4, 0, 0, "OltVendorId" },
    { 2, 20, 0, 0, "EquipmentId" },
    { 3, 14, 0, 0, "Version" },
    { 4, 14, 0, 0, "TimeOfDayInformation" },
};

static const omci_attr_info_t omci_attrs_0085[] = {
    { 1, 2, 0, 0, "RestorePowerTimerResetInterval" },
    { 2, 2, 0, 0, "DataClassSheddingInterval" },
    { 3, 2, 0, 0, "VoiceClassSheddingInterval" },
    { 4, 2, 0, 0, "VideoOverlayClassSheddingInterval" },
    { 5, 2, 0, 0, "VideoReturnClassSheddingInterval" },
    { 6, 2, 0, 0, "DigitalSubscriberLineClassSheddingInterval" },
    { 7, 2, 0, 0, "AtmClassSheddingInterval" },
    { 8, 2, 0, 0, "CesClassSheddingInterval" },
    { 9, 2, 0, 0, "FrameClassSheddingInterval" },
    { 10, 2, 0, 0, "SdhSonetClassSheddingInterval" },
    { 11, 2, 0, 0, "SheddingStatus" },
};

static const omci_attr_info_t omci_attrs_0086[] = {
    { 1, 1, 0, 0, "IpOptions" },
    { 2, 6, 0, 0, "MacAddress" },
    { 3, 25, 0, 0, "OnuIdentifier" },
    { 4, 4, 0, 0, "IpAddress" },
    { 5, 4, 0, 0, "Mask" },
    { 6, 4, 0, 0, "Gateway" },
    { 7, 4, 0, 0, "PrimaryDns" },
    { 8, 4, 0, 0, "SecondaryDns" },
    { 9, 4, 0, 0, "CurrentAddress" },
    { 10, 4, 0, 0, "CurrentMask" },
    { 11, 4, 0, 0, "CurrentGateway" },
    { 12, 4, 0, 0, "CurrentPrimaryDns" },
    { 13, 4, 0, 0, "CurrentSecondaryDns" },
    { 14, 25, 0, 0, "DomainName" },
    { 15, 25, 0, 0, "HostName" },
    { 16, 2, 0, 0, "RelayAgentOptions" },
};

static const omci_attr_info_t omci_attrs_0087[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "IcmpErrors" },
    { 4, 4, 0, 0, "DnsErrors" },
    { 5, 2, 0, 0, "DhcpTimeouts" },
    { 6, 2, 0, 0, "IpAddressConflict" },
    { 7, 2, 0, 0, "OutOfMemory" },
    { 8, 2, 0, 0, "InternalError" },
};

static const omci_attr_info_t omci_attrs_0088[] = {
    { 1, 2, 0, 1, "PortId" },
    { 2, 1, 0, 1, "Protocol" },
    { 3, 1, 0, 1, "TosDiffservField" },
    { 4, 2, 0, 1, "IpHostPointer" },
};

static const omci_attr_info_t omci_attrs_0089[] = {
    { 1, 2, 0, 1, "SecurityPointer" },
    { 2, 2, 0, 1, "AddressPointer" },
};

static const omci_attr_info_t omci_attrs_008a[] = {
    { 1, 1, 0, 0, "AvailableSignallingProtocols" },
    { 2, 1, 0, 0, "SignallingProtocolUsed" },
    { 3, 4, 0, 0, "AvailableVoipConfigurationMethods" },
    { 4, 1, 0, 0, "VoipConfigurationMethodUsed" },
    { 5, 2, 0, 0, "VoipConfigurationAddressPointer" },
    { 6, 1, 0, 0, "VoipConfigurationState" },
    { 7, 1, 0, 0, "RetrieveProfile" },
    { 8, 25, 0, 0, "ProfileVersion" },
};

static const omci_attr_info_t omci_attrs_008b[] = {
    { 1, 2, 0, 1, "UserProtocolPointer" },
    { 2, 2, 0, 1, "PptpPointer" },
    { 3, 2, 0, 1, "VOIpMediaProfilePointer" },
    { 4, 1, 0, 1, "SignallingCode" },
};

static const omci_attr_info_t omci_attrs_008c[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "CallSetupFailures" },
    { 4, 4, 0, 0, "CallSetupTimer" },
    { 5, 4, 0, 0, "CallTerminateFailures" },
    { 6, 4, 0, 0, "AnalogPortReleases" },
    { 7, 4, 0, 0, "AnalogPortOffHookTimer" },
};

static const omci_attr_info_t omci_attrs_008d[] = {
    { 1, 2, 0, 0, "VoipCodecUsed" },
    { 2, 1, 0, 0, "VoipVoiceServerStatus" },
    { 3, 1, 0, 0, "VoipPortSessionType" },
    { 4, 2, 0, 0, "VoipCall1PacketPeriod" },
    { 5, 2, 0, 0, "VoipCall2PacketPeriod" },
    { 6, 25, 0, 0, "VoipCall1DestAddr" },
    { 7, 25, 0, 0, "VoipCall2DestAddr" },
    { 8, 1, 0, 0, "VoipLineState" },
    { 9, 1, 0, 0, "EmergencyCallStatus" },
};

static const omci_attr_info_t omci_attrs_008e[] = {
    { 1, 1, 0, 1, "FaxMode" },
    { 2, 2, 0, 1, "VoiceServiceProfilePointer" },
    { 3, 1, 0, 1, "CodecSelection1StOrder" },
    { 4, 1, 0, 1, "PacketPeriodSelection1StOrder" },
    { 5, 1, 0, 1, "SilenceSuppression1StOrder" },
    { 6, 1, 0, 1, "CodecSelection2NdOrder" },
    { 7, 1, 0, 1, "PacketPeriodSelection2NdOrder" },
    { 8, 1, 0, 1, "SilenceSuppression2NdOrder" },
    { 9, 1, 0, 1, "CodecSelection3RdOrder" },
    { 10, 1, 0, 1, "PacketPeriodSelection3RdOrder" },
    { 11, 1, 0, 1, "SilenceSuppression3RdOrder" },
    { 12, 1, 0, 1, "CodecSelection4ThOrder" },
    { 13, 1, 0, 1, "PacketPeriodSelection4ThOrder" },
    { 14, 1, 0, 1, "SilenceSuppression4ThOrder" },
    { 15, 1, 0, 1, "OobDtmf" },
    { 16, 2, 0, 1, "RtpProfilePointer" },
};

static const omci_attr_info_t omci_attrs_008f[] = {
    { 1, 2, 0, 1, "LocalPortMin" },
    { 2, 2, 0, 1, "LocalPortMax" },
    { 3, 1, 0, 1, "DscpMark" },
    { 4, 1, 0, 1, "PiggybackEvents" },
    { 5, 1, 0, 1, "ToneEvents" },
    { 6, 1, 0, 1, "DtmfEvents" },
    { 7, 1, 0, 1, "CasEvents" },
    { 8, 2, 0, 0, "IpHostConfigPointer" },
};

static const omci_attr_info_t omci_attrs_0090[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "RtpErrors" },
    { 4, 4, 0, 0, "PacketLoss" },
    { 5, 4, 0, 0, "MaximumJitter" },
    { 6, 4, 0, 0, "MaximumTimeBetweenRealTimeTransportControlProtocolRtcpPackets" },
    { 7, 4, 0, 0, "BufferUnderflows" },
    { 8, 4, 0, 0, "BufferOverflows" },
};

static const omci_attr_info_t omci_attrs_0091[] = {
    { 1, 2, 0, 0, "DialPlanNumber" },
    { 2, 2, 0, 1, "DialPlanTableMaxSize" },
    { 3, 2, 0, 1, "CriticalDialTimeout" },
    { 4, 2, 0, 1, "PartialDialTimeout" },
    { 5, 1, 0, 1, "DialPlanFormat" },
    { 6, 30, 1, 0, "DialPlanTable" },
};

static const omci_attr_info_t omci_attrs_0092[] = {
    { 1, 1, 0, 1, "CidFeatures" },
    { 2, 1, 0, 1, "CallWaitingFeatures" },
    { 3, 2, 0, 1, "CallProgressOrTransferFeatures" },
    { 4, 2, 0, 1, "CallPresentationFeatures" },
    { 5, 1, 0, 1, "DirectConnectFeature" },
    { 6, 2, 0, 1, "DirectConnectUriPointer" },
    { 7, 2, 0, 1, "BridgedLineAgentUriPointer" },
    { 8, 2, 0, 1, "ConferenceFactoryUriPointer" },
    { 9, 2, 0, 0, "DialToneFeatureDelayWarmlineTimerNew" },
    { 10, 2, 0, 0, "IpHostPointer" },
};

static const omci_attr_info_t omci_attrs_0093[] = {
    { 1, 5, 0, 0, "CancelCallWaiting" },
    { 2, 5, 0, 0, "CallHold" },
    { 3, 5, 0, 0, "CallPark" },
    { 4, 5, 0, 0, "CallerIdActivate" },
    { 5, 5, 0, 0, "CallerIdDeactivate" },
    { 6, 5, 0, 0, "DoNotDisturbActivation" },
    { 7, 5, 0, 0, "DoNotDisturbDeactivation" },
    { 8, 5, 0, 0, "DoNotDisturbPinChange" },
    { 9, 5, 0, 0, "EmergencyServiceNumber" },
    { 10, 5, 0, 0, "IntercomService" },
    { 11, 5, 0, 0, "UnattendedBlindCallTransfer" },
    { 12, 5, 0, 0, "AttendedCallTransfer" },
};

static const omci_attr_info_t omci_attrs_0094[] = {
    { 1, 1, 0, 0, "ValidationScheme" },
    { 2, 25, 0, 0, "Username1" },
    { 3, 25, 0, 0, "Password" },
    { 4, 25, 0, 0, "Realm" },
    { 5, 25, 0, 0, "Username2" },
};

static const omci_attr_info_t omci_attrs_0095[] = {
    { 1, 25, 1, 0, "ConfigurationTextTable" },
};

static const omci_attr_info_t omci_attrs_0096[] = {
    { 1, 2, 0, 1, "ProxyServerAddressPointer" },
    { 2, 2, 0, 1, "OutboundProxyAddressPointer" },
    { 3, 4, 0, 1, "PrimarySipDns" },
    { 4, 4, 0, 1, "SecondarySipDns" },
    { 5, 2, 0, 0, "TcpUdpPointer" },
    { 6, 4, 0, 0, "SipRegExpTime" },
    { 7, 4, 0, 0, "SipReregHeadStartTime" },
    { 8, 2, 0, 1, "HostPartUri" },
    { 9, 1, 0, 0, "SipStatus" },
    { 10, 2, 0, 1, "SipRegistrar" },
    { 11, 4, 0, 1, "Softswitch" },
    { 12, 5, 1, 0, "SipResponseTable" },
    { 13, 1, 0, 1, "SipOptionTransmitControl" },
    { 14, 1, 0, 1, "SipUriFormat" },
    { 15, 2, 0, 1, "RedundantSipAgentPointer" },
};

static const omci_attr_info_t omci_attrs_0097[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "Transactions" },
    { 4, 4, 0, 0, "RxInviteReqs" },
    { 5, 4, 0, 0, "RxInviteRetrans" },
    { 6, 4, 0, 0, "RxNoninviteReqs" },
    { 7, 4, 0, 0, "RxNoninviteRetrans" },
    { 8, 4, 0, 0, "RxResponse" },
    { 9, 4, 0, 0, "RxResponseRetransmissions" },
    { 10, 4, 0, 0, "TxInviteReqs" },
    { 11, 4, 0, 0, "TxInviteRetrans" },
    { 12, 4, 0, 0, "TxNoninviteReqs" },
    { 13, 4, 0, 0, "TxNoninviteRetrans" },
    { 14, 4, 0, 0, "TxResponse" },
    { 15, 4, 0, 0, "TxResponseRetransmissions" },
};

static const omci_attr_info_t omci_attrs_0098[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "FailedToConnectCounter" },
    { 4, 4, 0, 0, "FailedToValidateCounter" },
    { 5, 4, 0, 0, "TimeoutCounter" },
    { 6, 4, 0, 0, "FailureReceivedCounter" },
    { 7, 4, 0, 0, "FailedToAuthenticateCounter" },
};

static const omci_attr_info_t omci_attrs_0099[] = {
    { 1, 2, 0, 1, "SipAgentPointer" },
    { 2, 2, 0, 1, "UserPartAor" },
    { 3, 25, 0, 0, "SipDisplayName" },
    { 4, 2, 0, 1, "UsernameAndPassword" },
    { 5, 2, 0, 1, "VoicemailServerSipUri" },
    { 6, 4, 0, 1, "VoicemailSubscriptionExpirationTime" },
    { 7, 2, 0, 1, "NetworkDialPlanPointer" },
    { 8, 2, 0, 1, "ApplicationServicesProfilePointer" },
    { 9, 2, 0, 1, "FeatureCodePointer" },
    { 10, 2, 0, 1, "PptpPointer" },
    { 11, 1, 0, 0, "ReleaseTimer" },
    { 12, 1, 0, 0, "ReceiverOffHookRohTimer" },
};

static const omci_attr_info_t omci_attrs_009a[] = {
    { 1, 25, 1, 0, "ConfigurationTextTable" },
};

static const omci_attr_info_t omci_attrs_009b[] = {
    { 1, 2, 0, 1, "PrimaryMgc" },
    { 2, 2, 0, 1, "SecondaryMgc" },
    { 3, 2, 0, 1, "TcpUdpPointer" },
    { 4, 1, 0, 1, "Version" },
    { 5, 1, 0, 1, "MessageFormat" },
    { 6, 2, 0, 0, "MaximumRetryTime" },
    { 7, 2, 0, 1, "MaximumRetryAttempts" },
    { 8, 2, 0, 0, "ServiceChangeDelay" },
    { 9, 25, 0, 0, "TerminationIdBase" },
    { 10, 4, 0, 1, "Softswitch" },
    { 11, 2, 0, 1, "MessageIdPointer" },
};

static const omci_attr_info_t omci_attrs_009c[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "ReceivedMessages" },
    { 4, 4, 0, 0, "ReceivedOctets" },
    { 5, 4, 0, 0, "SentMessages" },
    { 6, 4, 0, 0, "SentOctets" },
    { 7, 4, 0, 0, "ProtocolErrors" },
    { 8, 4, 0, 0, "TransportLosses" },
    { 9, 1, 0, 0, "LastDetectedEvent" },
    { 10, 4, 0, 0, "LastDetectedEventTime" },
    { 11, 4, 0, 0, "LastDetectedResetTime" },
};

static const omci_attr_info_t omci_attrs_009d[] = {
    { 1, 1, 0, 0, "NumberOfParts" },
    { 2, 25, 0, 0, "Part1" },
    { 3, 25, 0, 0, "Part2" },
    { 4, 25, 0, 0, "Part3" },
    { 5, 25, 0, 0, "Part4" },
    { 6, 25, 0, 0, "Part5" },
    { 7, 25, 0, 0, "Part6" },
    { 8, 25, 0, 0, "Part7" },
    { 9, 25, 0, 0, "Part8" },
    { 10, 25, 0, 0, "Part9" },
    { 11, 25, 0, 0, "Part10" },
    { 12, 25, 0, 0, "Part11" },
    { 13, 25, 0, 0, "Part12" },
    { 14, 25, 0, 0, "Part13" },
    { 15, 25, 0, 0, "Part14" },
    { 16, 25, 0, 0, "Part15" },
};

static const omci_attr_info_t omci_attrs_009e[] = {
    { 1, 1, 0, 0, "CommandFormat" },
    { 2, 25, 0, 0, "Command" },
    { 3, 0, 1, 0, "ReplyTable" },
};

static const omci_attr_info_t omci_attrs_00a0[] = {
    { 1, 2, 0, 0, "EnvironmentalSense" },
    { 2, 2, 0, 0, "ContactClosureOutput" },
};

static const omci_attr_info_t omci_attrs_00a2[] = {
    { 1, 1, 0, 0, "LoopbackConfiguration" },
    { 2, 1, 0, 0, "AdministrativeState" },
    { 3, 1, 0, 0, "OperationalState" },
    { 4, 2, 0, 0, "MaxFrameSize" },
    { 5, 1, 0, 0, "Arc" },
    { 6, 1, 0, 0, "ArcInterval" },
    { 7, 1, 0, 0, "PppoeFilter" },
    { 8, 1, 0, 0, "NetworkStatus" },
    { 9, 17, 0, 0, "Password" },
    { 10, 1, 0, 0, "PrivacyEnabled" },
    { 11, 2, 0, 0, "MinimumBandwidthAlarmThreshold" },
    { 12, 4, 0, 0, "FrequencyMask" },
    { 13, 2, 0, 0, "RfChannel" },
    { 14, 2, 0, 0, "LastOperationalFrequency" },
};

static const omci_attr_info_t omci_attrs_00a3[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "IncomingUnicastPackets" },
    { 4, 4, 0, 0, "IncomingDiscardedPackets" },
    { 5, 4, 0, 0, "IncomingErroredPackets" },
    { 6, 4, 0, 0, "IncomingUnknownPackets" },
    { 7, 4, 0, 0, "IncomingMulticastPackets" },
    { 8, 4, 0, 0, "IncomingBroadcastPackets" },
    { 9, 4, 0, 0, "IncomingOctets" },
    { 10, 4, 0, 0, "OutgoingUnicastPackets" },
    { 11, 4, 0, 0, "OutgoingDiscardedPackets" },
    { 12, 4, 0, 0, "OutgoingErroredPackets" },
    { 13, 4, 0, 0, "OutgoingUnknownPackets" },
    { 14, 4, 0, 0, "OutgoingMulticastPackets" },
    { 15, 4, 0, 0, "OutgoingBroadcastPackets" },
    { 16, 4, 0, 0, "OutgoingOctets" },
};

static const omci_attr_info_t omci_attrs_00a4[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "PhyTXBroadcastRate" },
    { 4, 37, 1, 0, "NodeTable" },
};

static const omci_attr_info_t omci_attrs_00a5[] = {
    { 1, 1, 0, 1, "Vdsl2ProfilesEnabling" },
    { 2, 1, 0, 1, "Vdsl2PsdMaskClassSelectionClassmask" },
    { 3, 8, 0, 1, "Vdsl2LimitPsdMasks" },
    { 4, 8, 0, 1, "Vdsl2Us0Disabling" },
    { 5, 4, 0, 1, "Vdsl2Us0PsdMasks" },
    { 6, 5, 1, 0, "Vdsl2CarmaskTable" },
    { 7, 1, 0, 0, "CarmaskValid" },
    { 8, 23, 0, 0, "Upboshaped" },
    { 9, 1, 0, 0, "CyclicExtension" },
    { 10, 1, 0, 0, "DownstreamSignalToNoiseRatioSnrMode" },
    { 11, 1, 0, 0, "UpstreamSnrMode" },
    { 12, 3, 1, 0, "TransmitterReferredVirtualNoiseDownstreamTable" },
    { 13, 3, 1, 0, "TransmitterReferredVirtualNoiseUpstreamTable" },
    { 14, 15, 0, 0, "Dpboshaped" },
    { 15, 2, 0, 0, "UpboklrefPb" },
    { 16, 1, 0, 0, "UpboshapedAeleModeUpboelmt" },
};

static const omci_attr_info_t omci_attrs_00a8[] = {
    { 1, 1, 0, 0, "Vdsl2TransmissionSystemCapabilityXtuC" },
    { 2, 1, 0, 0, "Vdsl2TransmissionSystem" },
    { 3, 1, 0, 0, "Vdsl2Profile" },
    { 4, 8, 0, 0, "Vdsl2LimitPsdMaskAndBandplan" },
    { 5, 4, 0, 0, "Vdsl2Us0PsdMask" },
    { 6, 1, 0, 0, "Actsnrmodeds" },
    { 7, 1, 0, 0, "Hlingds" },
    { 8, 1, 0, 0, "Hloggds" },
    { 9, 1, 0, 0, "Qlngds" },
    { 10, 1, 0, 0, "Snrgds" },
    { 11, 3, 1, 0, "MrefpsddsTable" },
    { 12, 1, 0, 0, "Trellisds" },
    { 13, 1, 0, 0, "ActualRateAdaptationModeDownstream" },
    { 14, 1, 0, 0, "ActualImpulseNoiseProtectionRobustOperationsChannelRocDownstream" },
    { 15, 2, 0, 0, "SnrMarginRocDownstream" },
};

static const omci_attr_info_t omci_attrs_00a9[] = {
    { 1, 1, 0, 0, "Vdsl2TransmissionSystemCapabilityXtuR" },
    { 2, 1, 0, 0, "Actsnrmodeus" },
    { 3, 2, 0, 0, "Upbokle" },
    { 4, 1, 0, 0, "Hlingus" },
    { 5, 1, 0, 0, "Hloggus" },
    { 6, 1, 0, 0, "Qlngus" },
    { 7, 1, 0, 0, "Snrgus" },
    { 8, 3, 1, 0, "MrefpsdusTable" },
    { 9, 1, 0, 0, "Trellisus" },
    { 10, 1, 0, 0, "Actualce" },
    { 11, 2, 0, 0, "UpbokleR" },
    { 12, 1, 0, 0, "ActualRateAdaptationModeUpstream" },
    { 13, 1, 0, 0, "ActualImpulseNoiseProtectionRocUpstream" },
    { 14, 2, 0, 0, "SnrMarginRocUpstream" },
};

static const omci_attr_info_t omci_attrs_00aa[] = {
    { 1, 1, 0, 0, "UpstreamBandsCount" },
    { 2, 1, 0, 0, "DownstreamBandsCount" },
    { 3, 3, 0, 0, "DownstreamLineAttenuationPerBand" },
    { 4, 4, 0, 0, "UpstreamLineAttenuationPerBand" },
    { 5, 3, 0, 0, "DownstreamSignalAttenuationPerBand" },
    { 6, 4, 0, 0, "UpstreamSignalAttenuationPerBand" },
    { 7, 3, 0, 0, "DownstreamSnrMarginPerBand" },
    { 8, 4, 0, 0, "UpstreamSnrMarginPerBand" },
    { 9, 2, 0, 0, "DownstreamLineAttenuationExtension" },
    { 10, 1, 0, 0, "UpstreamLineAttenuationExtension" },
    { 11, 2, 0, 0, "DownstreamSignalAttenuationExtension" },
    { 12, 1, 0, 0, "UpstreamSignalAttenuationExtension" },
    { 13, 2, 0, 0, "DownstreamSnrMarginExtension" },
    { 14, 1, 0, 0, "UpstreamSnrMarginExtension" },
};

static const omci_attr_info_t omci_attrs_00ab[] = {
    { 1, 1, 0, 1, "AssociationType" },
    { 2, 2, 0, 0, "ReceivedFrameVlanTaggingOperationTableMaxSize" },
    { 3, 2, 0, 0, "InputTpid" },
    { 4, 2, 0, 0, "OutputTpid" },
    { 5, 1, 0, 0, "DownstreamMode" },
    { 6, 16, 1, 0, "ReceivedFrameVlanTaggingOperationTable" },
    { 7, 2, 0, 1, "AssociatedMePointer" },
    { 8, 24, 0, 0, "DscpToPBitMapping" },
    { 9, 1, 0, 1, "EnhancedMode" },
    { 10, 28, 1, 0, "EnhancedReceivedFrameClassificationAndProcessingTable" },
};

static const omci_attr_info_t omci_attrs_0100[] = {
    { 1, 4, 0, 0, "VendorId" },
    { 2, 14, 0, 0, "Version" },
    { 3, 8, 0, 0, "SerialNumber" },
    { 4, 1, 0, 0, "TrafficManagementOption" },
    { 5, 1, 0, 0, "Deprecated" },
    { 6, 1, 0, 0, "BatteryBackup" },
    { 7, 1, 0, 0, "AdministrativeState" },
    { 8, 1, 0, 0, "OperationalState" },
    { 9, 1, 0, 0, "OnuSurvivalTime" },
    { 10, 24, 0, 0, "LogicalOnuId" },
    { 11, 12, 0, 0, "LogicalPassword" },
    { 12, 1, 0, 0, "CredentialsStatus" },
    { 13, 2, 0, 0, "ExtendedTcLayerOptions" },
};

static const omci_attr_info_t omci_attrs_0101[] = {
    { 1, 20, 0, 0, "EquipmentId" },
    { 2, 1, 0, 0, "OpticalNetworkUnitManagementAndControlChannelOmccVersion" },
    { 3, 2, 0, 0, "VendorProductCode" },
    { 4, 1, 0, 0, "SecurityCapability" },
    { 5, 1, 0, 0, "SecurityMode" },
    { 6, 2, 0, 0, "TotalPriorityQueueNumber" },
    { 7, 1, 0, 0, "TotalTrafficSchedulerNumber" },
    { 8, 1, 0, 0, "Deprecated" },
    { 9, 2, 0, 0, "TotalGemPortIdNumber" },
    { 10, 4, 0, 0, "Sysuptime" },
    { 11, 2, 0, 0, "ConnectivityCapability" },
    { 12, 1, 0, 0, "CurrentConnectivityMode" },
    { 13, 2, 0, 0, "QualityOfServiceQosConfigurationFlexibility" },
    { 14, 2, 0, 0, "PriorityQueueScaleFactor" },
};

static const omci_attr_info_t omci_attrs_0106[] = {
    { 1, 2, 0, 0, "AllocId" },
    { 2, 1, 0, 0, "Deprecated" },
    { 3, 1, 0, 0, "Policy" },
};

static const omci_attr_info_t omci_attrs_0107[] = {
    { 1, 1, 0, 0, "SrIndication" },
    { 2, 2, 0, 0, "TotalTcontNumber" },
    { 3, 2, 0, 0, "GemBlockLength" },
    { 4, 1, 0, 0, "PiggybackDbaReporting" },
    { 5, 1, 0, 0, "Deprecated" },
    { 6, 1, 0, 0, "SignalFailThreshold" },
    { 7, 1, 0, 0, "SignalDegradeThreshold" },
    { 8, 1, 0, 0, "Arc" },
    { 9, 1, 0, 0, "ArcInterval" },
    { 10, 2, 0, 0, "OpticalSignalLevel" },
    { 11, 1, 0, 0, "LowerOpticalThreshold" },
    { 12, 1, 0, 0, "UpperOpticalThreshold" },
    { 13, 2, 0, 0, "OnuResponseTime" },
    { 14, 2, 0, 0, "TransmitOpticalLevel" },
    { 15, 1, 0, 0, "LowerTransmitPowerThreshold" },
    { 16, 1, 0, 0, "UpperTransmitPowerThreshold" },
};

static const omci_attr_info_t omci_attrs_0108[] = {
    { 1, 2, 0, 0, "Deprecated" },
    { 2, 1, 0, 0, "AdministrativeState" },
    { 3, 1, 0, 0, "ManagementCapability" },
    { 4, 2, 0, 0, "NonOmciManagementIdentifier" },
    { 5, 2, 0, 0, "RelayAgentOptions" },
};

static const omci_attr_info_t omci_attrs_010a[] = {
    { 1, 2, 0, 1, "GemPortNetworkCtpConnectivityPointer" },
    { 2, 1, 0, 1, "InterworkingOption" },
    { 3, 2, 0, 1, "ServiceProfilePointer" },
    { 4, 2, 0, 1, "InterworkingTerminationPointPointer" },
    { 5, 1, 0, 0, "PptpCounter" },
    { 6, 1, 0, 0, "OperationalState" },
    { 7, 2, 0, 1, "GalProfilePointer" },
    { 8, 1, 0, 0, "GalLoopbackConfiguration" },
};

static const omci_attr_info_t omci_attrs_010c[] = {
    { 1, 2, 0, 1, "PortId" },
    { 2, 2, 0, 1, "TContPointer" },
    { 3, 1, 0, 1, "Direction" },
    { 4, 2, 0, 1, "TrafficManagementPointerForUpstream" },
    { 5, 2, 0, 1, "TrafficDescriptorProfilePointerForUpstream" },
    { 6, 1, 0, 0, "UniCounter" },
    { 7, 2, 0, 1, "PriorityQueuePointerForDownStream" },
    { 8, 1, 0, 0, "EncryptionState" },
    { 9, 2, 0, 1, "TrafficDescriptorProfilePointerForDownstream" },
    { 10, 1, 0, 1, "EncryptionKeyRing" },
};

static const omci_attr_info_t omci_attrs_010d[] = {
    { 1, 2, 0, 1, "VpiValue" },
    { 2, 2, 0, 1, "UniPointer" },
    { 3, 1, 0, 1, "Direction" },
    { 4, 2, 0, 1, "Deprecated1" },
    { 5, 2, 0, 1, "Deprecated2" },
    { 6, 2, 0, 1, "Deprecated3" },
    { 7, 1, 0, 0, "Deprecated4" },
};

static const omci_attr_info_t omci_attrs_0110[] = {
    { 1, 2, 0, 1, "MaximumGemPayloadSize" },
};

static const omci_attr_info_t omci_attrs_0111[] = {
    { 1, 4, 0, 1, "ThresholdValue1" },
    { 2, 4, 0, 1, "ThresholdValue2" },
    { 3, 4, 0, 1, "ThresholdValue3" },
    { 4, 4, 0, 1, "ThresholdValue4" },
    { 5, 4, 0, 1, "ThresholdValue5" },
    { 6, 4, 0, 1, "ThresholdValue6" },
    { 7, 4, 0, 1, "ThresholdValue7" },
};

static const omci_attr_info_t omci_attrs_0112[] = {
    { 1, 4, 0, 1, "ThresholdValue8" },
    { 2, 4, 0, 1, "ThresholdValue9" },
    { 3, 4, 0, 1, "ThresholdValue10" },
    { 4, 4, 0, 1, "ThresholdValue11" },
    { 5, 4, 0, 1, "ThresholdValue12" },
    { 6, 4, 0, 1, "ThresholdValue13" },
    { 7, 4, 0, 1, "ThresholdValue14" },
};

static const omci_attr_info_t omci_attrs_0114[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "DiscardedFrames" },
};

static const omci_attr_info_t omci_attrs_0115[] = {
    { 1, 1, 0, 0, "QueueConfigurationOption" },
    { 2, 2, 0, 0, "MaximumQueueSize" },
    { 3, 2, 0, 0, "AllocatedQueueSize" },
    { 4, 2, 0, 0, "DiscardBlockCounterResetInterval" },
    { 5, 2, 0, 0, "ThresholdValueForDiscardedBlocksDueToBufferOverflow" },
    { 6, 4, 0, 0, "RelatedPort" },
    { 7, 2, 0, 0, "TrafficSchedulerPointer" },
    { 8, 1, 0, 0, "Weight" },
    { 9, 2, 0, 0, "BackPressureOperation" },
    { 10, 4, 0, 0, "BackPressureTime" },
    { 11, 2, 0, 0, "BackPressureOccurQueueThreshold" },
    { 12, 2, 0, 0, "BackPressureClearQueueThreshold" },
    { 13, 8, 0, 0, "PacketDropQueueThresholds" },
    { 14, 2, 0, 0, "PacketDropMaxP" },
    { 15, 1, 0, 0, "QueueDropWQ" },
    { 16, 1, 0, 0, "DropPrecedenceColourMarking" },
};

static const omci_attr_info_t omci_attrs_0116[] = {
    { 1, 2, 0, 0, "TContPointer" },
    { 2, 2, 0, 0, "TrafficSchedulerPointer" },
    { 3, 1, 0, 0, "Policy" },
    { 4, 1, 0, 0, "PriorityWeight" },
};

static const omci_attr_info_t omci_attrs_0118[] = {
    { 1, 4, 0, 1, "Cir" },
    { 2, 4, 0, 1, "Pir" },
    { 3, 4, 0, 1, "Cbs" },
    { 4, 4, 0, 1, "Pbs" },
    { 5, 1, 0, 1, "ColourMode" },
    { 6, 1, 0, 1, "IngressColourMarking" },
    { 7, 1, 0, 1, "EgressColourMarking" },
    { 8, 1, 0, 1, "MeterType" },
};

static const omci_attr_info_t omci_attrs_0119[] = {
    { 1, 2, 0, 1, "GemPortNetworkCtpConnectivityPointer" },
    { 2, 1, 0, 1, "InterworkingOption" },
    { 3, 2, 0, 1, "ServiceProfilePointer" },
    { 4, 2, 0, 1, "NotUsed1" },
    { 5, 1, 0, 0, "PptpCounter" },
    { 6, 1, 0, 0, "OperationalState" },
    { 7, 2, 0, 1, "GalProfilePointer" },
    { 8, 1, 0, 1, "NotUsed2" },
    { 9, 12, 1, 0, "Ipv4MulticastAddressTable" },
    { 10, 24, 1, 0, "Ipv6MulticastAddressTable" },
};

static const omci_attr_info_t omci_attrs_011a[] = {
    { 1, 1, 0, 1, "UnderlyingTransport" },
    { 2, 1, 0, 1, "ServiceType" },
    { 3, 1, 0, 1, "Signalling" },
    { 4, 2, 0, 1, "TdmUniPointer" },
    { 5, 2, 0, 1, "NorthSidePointer" },
    { 6, 2, 0, 1, "FarEndIpInfo" },
    { 7, 2, 0, 1, "PayloadSize" },
    { 8, 1, 0, 1, "PayloadEncapsulationDelay" },
    { 9, 1, 0, 0, "TimingMode" },
    { 10, 8, 0, 0, "TransmitCircuitId" },
    { 11, 8, 0, 0, "ExpectedCircuitId" },
    { 12, 8, 0, 0, "ReceivedCircuitId" },
    { 13, 2, 0, 0, "ExceptionPolicy" },
    { 14, 1, 0, 0, "Arc" },
    { 15, 1, 0, 0, "ArcInterval" },
};

static const omci_attr_info_t omci_attrs_011b[] = {
    { 1, 2, 0, 1, "ClockReference" },
    { 2, 1, 0, 1, "RtpTimestampMode" },
    { 3, 2, 0, 1, "Ptype" },
    { 4, 8, 0, 1, "Ssrc" },
    { 5, 2, 0, 1, "ExpectedPtype" },
    { 6, 8, 0, 1, "ExpectedSsrc" },
};

static const omci_attr_info_t omci_attrs_011c[] = {
    { 1, 2, 0, 1, "JitterBufferMaximumDepth" },
    { 2, 2, 0, 1, "JitterBufferDesiredDepth" },
    { 3, 1, 0, 1, "FillPolicy" },
    { 4, 1, 0, 1, "MisconnectedPacketsDeclarationPolicy" },
    { 5, 1, 0, 1, "MisconnectedPacketsClearPolicy" },
    { 6, 1, 0, 1, "LossOfPacketsDeclarationPolicy" },
    { 7, 1, 0, 1, "LossOfPacketsClearPolicy" },
    { 8, 1, 0, 1, "BufferOverrunUnderrunDeclarationPolicy" },
    { 9, 1, 0, 1, "BufferOverrunUnderrunClearPolicy" },
    { 10, 1, 0, 1, "MalformedPacketsDeclarationPolicy" },
    { 11, 1, 0, 1, "MalformedPacketsClearPolicy" },
    { 12, 1, 0, 1, "RBitTransmitSetPolicy" },
    { 13, 1, 0, 1, "RBitTransmitClearPolicy" },
    { 14, 1, 0, 1, "RBitReceivePolicy" },
    { 15, 1, 0, 1, "LBitReceivePolicy" },
    { 16, 2, 0, 1, "SesThreshold" },
};

static const omci_attr_info_t omci_attrs_011d[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "ReceivedPackets" },
    { 4, 4, 0, 0, "TransmittedPackets" },
    { 5, 4, 0, 0, "MissingPackets" },
    { 6, 4, 0, 0, "MisorderedPacketsUsable" },
    { 7, 4, 0, 0, "MisorderedPacketsDropped" },
    { 8, 4, 0, 0, "PlayoutBufferUnderrunsOverruns" },
    { 9, 4, 0, 0, "MalformedPackets" },
    { 10, 4, 0, 0, "StrayPackets" },
    { 11, 4, 0, 0, "RemotePacketLoss" },
    { 12, 4, 0, 0, "TdmLBitPacketsTransmitted" },
    { 13, 4, 0, 0, "Es" },
    { 14, 4, 0, 0, "Ses" },
    { 15, 4, 0, 0, "Uas" },
};

static const omci_attr_info_t omci_attrs_011e[] = {
    { 1, 6, 0, 1, "DestinationMac" },
    { 2, 6, 0, 0, "SourceMac" },
    { 3, 1, 0, 1, "TagPolicy" },
    { 4, 2, 0, 0, "Tci" },
    { 5, 1, 0, 0, "Loopback" },
};

static const omci_attr_info_t omci_attrs_0122[] = {
    { 1, 1, 0, 0, "Dot1XEnable" },
    { 2, 1, 0, 0, "ActionRegister" },
    { 3, 1, 0, 0, "AuthenticatorPaeState" },
    { 4, 1, 0, 0, "BackendAuthenticationState" },
    { 5, 1, 0, 0, "AdminControlledDirections" },
    { 6, 1, 0, 0, "OperationalControlledDirections" },
    { 7, 1, 0, 0, "AuthenticatorControlledPortStatus" },
    { 8, 2, 0, 0, "QuietPeriod" },
    { 9, 2, 0, 0, "ServerTimeoutPeriod" },
    { 10, 2, 0, 0, "ReAuthenticationPeriod" },
    { 11, 1, 0, 0, "ReAuthenticationEnabled" },
    { 12, 1, 0, 0, "KeyTransmissionEnabled" },
};

static const omci_attr_info_t omci_attrs_0123[] = {
    { 1, 2, 0, 0, "CircuitIdPrefix" },
    { 2, 1, 0, 0, "FallbackPolicy" },
    { 3, 2, 0, 0, "AuthServer1" },
    { 4, 25, 0, 0, "SharedSecretAuth1" },
    { 5, 2, 0, 0, "AuthServer2" },
    { 6, 25, 0, 0, "SharedSecretAuth2" },
    { 7, 2, 0, 0, "AuthServer3" },
    { 8, 25, 0, 0, "SharedSecretAuth3" },
    { 9, 4, 0, 0, "OltProxyAddress" },
    { 10, 2, 0, 0, "CallingStationIdFormat" },
};

static const omci_attr_info_t omci_attrs_0124[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "EapolFramesReceived" },
    { 4, 4, 0, 0, "EapolFramesTransmitted" },
    { 5, 4, 0, 0, "EapolStartFramesReceived" },
    { 6, 4, 0, 0, "EapolLogoffFramesReceived" },
    { 7, 4, 0, 0, "InvalidEapolFramesReceived" },
    { 8, 4, 0, 0, "EapRespIdFramesReceived" },
    { 9, 4, 0, 0, "EapResponseFramesReceived" },
    { 10, 4, 0, 0, "EapInitialRequestFramesTransmitted" },
    { 11, 4, 0, 0, "EapRequestFramesTransmitted" },
    { 12, 4, 0, 0, "EapLengthErrorFramesReceived" },
    { 13, 4, 0, 0, "EapSuccessFramesGeneratedAutonomously" },
    { 14, 4, 0, 0, "EapFailureFramesGeneratedAutonomously" },
};

static const omci_attr_info_t omci_attrs_0125[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "AccessRequestPacketsTransmitted" },
    { 4, 4, 0, 0, "AccessRequestRetransmissionCount" },
    { 5, 4, 0, 0, "AccessChallengePacketsReceived" },
    { 6, 4, 0, 0, "AccessAcceptPacketsReceived" },
    { 7, 4, 0, 0, "AccessRejectPacketsReceived" },
    { 8, 4, 0, 0, "InvalidRadiusPacketsReceived" },
};

static const omci_attr_info_t omci_attrs_0128[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "DropEvents" },
    { 4, 4, 0, 0, "Octets" },
    { 5, 4, 0, 0, "Packets" },
    { 6, 4, 0, 0, "BroadcastPackets" },
    { 7, 4, 0, 0, "MulticastPackets" },
    { 8, 4, 0, 0, "UndersizePackets" },
    { 9, 4, 0, 0, "Fragments" },
    { 10, 4, 0, 0, "Jabbers" },
    { 11, 4, 0, 0, "Packets64Octets" },
    { 12, 4, 0, 0, "Packets65To127Octets" },
    { 13, 4, 0, 0, "Packets128To255Octets" },
    { 14, 4, 0, 0, "Packets256To511Octets" },
    { 15, 4, 0, 0, "Packets512To1023Octets" },
    { 16, 4, 0, 0, "Packets1024To1518Octets" },
};

static const omci_attr_info_t omci_attrs_012a[] = {
    { 1, 2, 0, 1, "ParentMePointer" },
    { 2, 1, 0, 1, "TpType" },
    { 3, 2, 0, 1, "UpstreamUnicastFloodRatePointer" },
    { 4, 2, 0, 1, "UpstreamBroadcastRatePointer" },
    { 5, 2, 0, 1, "UpstreamMulticastPayloadRatePointer" },
};

static const omci_attr_info_t omci_attrs_012b[] = {
    { 1, 1, 0, 1, "MdLevel" },
    { 2, 1, 0, 1, "MdNameFormat" },
    { 3, 25, 0, 0, "MdName1" },
    { 4, 25, 0, 0, "MdName2" },
    { 5, 1, 0, 1, "MaintenanceDomainIntermediatePointHalfFunctionMhfCreation" },
    { 6, 1, 0, 1, "SenderIdPermission" },
};

static const omci_attr_info_t omci_attrs_012c[] = {
    { 1, 2, 0, 1, "MdPointer" },
    { 2, 1, 0, 1, "ShortMaNameFormat" },
    { 3, 25, 0, 0, "ShortMaName1" },
    { 4, 25, 0, 0, "ShortMaName2" },
    { 5, 1, 0, 1, "ContinuityCheckMessageCcmInterval" },
    { 6, 2, 0, 0, "AssociatedVlans" },
    { 7, 1, 0, 1, "MhfCreation" },
};

static const omci_attr_info_t omci_attrs_012d[] = {
    { 1, 1, 0, 0, "Layer2Type" },
    { 2, 1, 0, 0, "CatchallLevel" },
    { 3, 1, 0, 0, "CatchallMhfCreation" },
    { 4, 1, 0, 0, "CatchallSenderIdPermission" },
    { 5, 29, 1, 0, "DefaultMdLevelTable" },
};

static const omci_attr_info_t omci_attrs_012e[] = {
    { 1, 2, 0, 1, "Layer2EntityPointer" },
    { 2, 1, 0, 1, "Layer2Type" },
    { 3, 2, 0, 1, "MaPointer" },
    { 4, 2, 0, 1, "MepId" },
    { 5, 1, 0, 1, "MepControl" },
    { 6, 2, 0, 1, "PrimaryVlan" },
    { 7, 1, 0, 1, "AdministrativeState" },
    { 8, 1, 0, 1, "CcmAndLtmPriority" },
    { 9, 8, 0, 1, "EgressIdentifier" },
    { 10, 24, 0, 0, "PeerMepIds" },
    { 11, 1, 0, 1, "EthAisControl" },
    { 12, 1, 0, 1, "FaultAlarmThreshold" },
    { 13, 2, 0, 0, "AlarmDeclarationSoakTime" },
    { 14, 2, 0, 0, "AlarmClearSoakTime" },
};

static const omci_attr_info_t omci_attrs_0131[] = {
    { 1, 1, 0, 0, "Layer2Type" },
    { 2, 18, 1, 0, "MpStatusTable" },
    { 3, 5, 1, 0, "ConfigurationErrorListTable" },
};

static const omci_attr_info_t omci_attrs_0132[] = {
    { 1, 1, 0, 0, "ChassisIdLength" },
    { 2, 1, 0, 0, "ChassisIdSubtype" },
    { 3, 25, 0, 0, "ChassisIdPart1" },
    { 4, 25, 0, 0, "ChassisIdPart2" },
    { 5, 1, 0, 0, "ManagementAddressDomainLength" },
    { 6, 25, 0, 0, "ManagementAddressDomain1" },
    { 7, 25, 0, 0, "ManagementAddressDomain2" },
    { 8, 1, 0, 0, "ManagementAddressLength" },
    { 9, 25, 0, 0, "ManagementAddress1" },
    { 10, 25, 0, 0, "ManagementAddress2" },
};

static const omci_attr_info_t omci_attrs_0133[] = {
    { 1, 2, 0, 0, "Length" },
    { 2, 25, 0, 0, "Part1" },
    { 3, 25, 0, 0, "Part2" },
    { 4, 25, 0, 0, "Part3" },
    { 5, 25, 0, 0, "Part4" },
    { 6, 25, 0, 0, "Part5" },
    { 7, 25, 0, 0, "Part6" },
    { 8, 25, 0, 0, "Part7" },
    { 9, 25, 0, 0, "Part8" },
    { 10, 25, 0, 0, "Part9" },
    { 11, 25, 0, 0, "Part10" },
    { 12, 25, 0, 0, "Part11" },
    { 13, 25, 0, 0, "Part12" },
    { 14, 25, 0, 0, "Part13" },
    { 15, 25, 0, 0, "Part14" },
    { 16, 25, 0, 0, "Part15" },
};

static const omci_attr_info_t omci_attrs_0134[] = {
    { 1, 4, 0, 1, "MaximumSize" },
    { 2, 0, 1, 0, "BufferTable" },
};

static const omci_attr_info_t omci_attrs_0135[] = {
    { 1, 1, 0, 1, "IgmpVersion" },
    { 2, 1, 0, 1, "IgmpFunction" },
    { 3, 1, 0, 1, "ImmediateLeave" },
    { 4, 2, 0, 1, "UpstreamIgmpTci" },
    { 5, 1, 0, 1, "UpstreamIgmpTagControl" },
    { 6, 4, 0, 1, "UpstreamIgmpRate" },
    { 7, 24, 1, 0, "DynamicAccessControlListTable" },
    { 8, 24, 1, 0, "StaticAccessControlListTable" },
    { 9, 10, 1, 0, "LostGroupsListTable" },
    { 10, 1, 0, 1, "Robustness" },
    { 11, 4, 0, 1, "QuerierIpAddress" },
    { 12, 4, 0, 1, "QueryInterval" },
    { 13, 4, 0, 1, "QueryMaxResponseTime" },
    { 14, 4, 0, 0, "LastMemberQueryInterval" },
    { 15, 1, 0, 0, "UnauthorizedJoinRequestBehaviour" },
    { 16, 3, 0, 1, "DownstreamIgmpAndMulticastTci" },
};

static const omci_attr_info_t omci_attrs_0136[] = {
    { 1, 1, 0, 1, "MeType" },
    { 2, 2, 0, 1, "MulticastOperationsProfilePointer" },
    { 3, 2, 0, 1, "MaxSimultaneousGroups" },
    { 4, 4, 0, 1, "MaxMulticastBandwidth" },
    { 5, 1, 0, 1, "BandwidthEnforcement" },
    { 6, 20, 1, 0, "MulticastServicePackageTable" },
    { 7, 22, 1, 0, "AllowedPreviewGroupsTable" },
};

static const omci_attr_info_t omci_attrs_0137[] = {
    { 1, 1, 0, 1, "MeType" },
    { 2, 4, 0, 0, "CurrentMulticastBandwidth" },
    { 3, 4, 0, 0, "JoinMessagesCounter" },
    { 4, 4, 0, 0, "BandwidthExceededCounter" },
    { 5, 24, 1, 0, "Ipv4ActiveGroupListTable" },
    { 6, 58, 1, 0, "Ipv6ActiveGroupListTable" },
};

static const omci_attr_info_t omci_attrs_0138[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "CorrectedBytes" },
    { 4, 4, 0, 0, "CorrectedCodeWords" },
    { 5, 4, 0, 0, "UncorrectableCodeWords" },
    { 6, 4, 0, 0, "TotalCodeWords" },
    { 7, 2, 0, 0, "FecSeconds" },
};

static const omci_attr_info_t omci_attrs_0139[] = {
    { 1, 1, 0, 0, "AdministrativeState" },
    { 2, 1, 0, 0, "OperationalState" },
    { 3, 1, 0, 0, "Arc" },
    { 4, 1, 0, 0, "ArcInterval" },
    { 5, 2, 0, 0, "OpticalSignalLevel" },
    { 6, 1, 0, 0, "LowerOpticalThreshold" },
    { 7, 1, 0, 0, "UpperOpticalThreshold" },
    { 8, 2, 0, 0, "TransmitOpticalLevel" },
    { 9, 1, 0, 0, "LowerTransmitPowerThreshold" },
    { 10, 1, 0, 0, "UpperTransmitPowerThreshold" },
    { 11, 1, 0, 0, "UsageMode" },
    { 12, 4, 0, 0, "TargetUpstreamFrequency" },
    { 13, 4, 0, 0, "TargetDownstreamFrequency" },
    { 14, 1, 0, 0, "UpstreamSignalTransmissionMode" },
};

static const omci_attr_info_t omci_attrs_013a[] = {
    { 1, 1, 0, 0, "AdministrativeState" },
    { 2, 1, 0, 0, "OperationalState" },
    { 3, 1, 0, 0, "Arc" },
    { 4, 1, 0, 0, "ArcInterval" },
    { 5, 2, 0, 0, "ReAniGPointer" },
    { 6, 4, 1, 0, "TotalOpticalReceiveSignalLevelTable" },
    { 7, 4, 1, 0, "PerBurstReceiveSignalLevelTable" },
    { 8, 1, 0, 0, "LowerReceiveOpticalThreshold" },
    { 9, 1, 0, 0, "UpperReceiveOpticalThreshold" },
    { 10, 2, 0, 0, "TransmitOpticalLevel" },
    { 11, 1, 0, 0, "LowerTransmitPowerThreshold" },
    { 12, 1, 0, 0, "UpperTransmitPowerThreshold" },
    { 13, 1, 0, 0, "AdditionalPreamble" },
    { 14, 1, 0, 0, "AdditionalGuardTime" },
    { 15, 2, 1, 0, "ConnectedOnusTable" },
    { 16, 1, 1, 0, "ClearOnuTable" },
};

static const omci_attr_info_t omci_attrs_013b[] = {
    { 1, 1, 0, 0, "AdministrativeState" },
    { 2, 1, 0, 0, "OperationalState" },
    { 3, 1, 0, 0, "OperationalMode" },
    { 4, 1, 0, 0, "Arc" },
    { 5, 1, 0, 0, "ArcInterval" },
    { 6, 2, 0, 0, "ReDownstreamAmplifierPointer" },
    { 7, 4, 1, 0, "TotalOpticalReceiveSignalLevelTable" },
    { 8, 4, 1, 0, "PerBurstReceiveSignalLevelTable" },
    { 9, 1, 0, 0, "LowerReceiveOpticalThreshold" },
    { 10, 1, 0, 0, "UpperReceiveOpticalThreshold" },
    { 11, 2, 0, 0, "TransmitOpticalSignalLevel" },
    { 12, 1, 0, 0, "LowerTransmitOpticalThreshold" },
    { 13, 1, 0, 0, "UpperTransmitOpticalThreshold" },
};

static const omci_attr_info_t omci_attrs_013c[] = {
    { 1, 1, 0, 0, "AdministrativeState" },
    { 2, 1, 0, 0, "OperationalState" },
    { 3, 1, 0, 0, "Arc" },
    { 4, 1, 0, 0, "ArcInterval" },
    { 5, 1, 0, 0, "OperationalMode" },
    { 6, 2, 0, 0, "InputOpticalSignalLevel" },
    { 7, 1, 0, 0, "LowerInputOpticalThreshold" },
    { 8, 1, 0, 0, "UpperInputOpticalThreshold" },
    { 9, 2, 0, 0, "OutputOpticalSignalLevel" },
    { 10, 1, 0, 0, "LowerOutputOpticalThreshold" },
    { 11, 1, 0, 0, "UpperOutputOpticalThreshold" },
    { 12, 1, 0, 0, "RSSplitterCouplingRatio" },
};

static const omci_attr_info_t omci_attrs_0141[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "DropEvents" },
    { 4, 4, 0, 0, "Octets" },
    { 5, 4, 0, 0, "Packets" },
    { 6, 4, 0, 0, "BroadcastPackets" },
    { 7, 4, 0, 0, "MulticastPackets" },
    { 8, 4, 0, 0, "CrcErroredPackets" },
    { 9, 4, 0, 0, "UndersizePackets" },
    { 10, 4, 0, 0, "OversizePackets" },
    { 11, 4, 0, 0, "Packets64Octets" },
    { 12, 4, 0, 0, "Packets65To127Octets" },
    { 13, 4, 0, 0, "Packets128To255Octets" },
    { 14, 4, 0, 0, "Packets256To511Octets" },
    { 15, 4, 0, 0, "Packets512To1023Octets" },
    { 16, 4, 0, 0, "Packets1024To1518Octets" },
};

static const omci_attr_info_t omci_attrs_0142[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "DropEvents" },
    { 4, 4, 0, 0, "Octets" },
    { 5, 4, 0, 0, "Packets" },
    { 6, 4, 0, 0, "BroadcastPackets" },
    { 7, 4, 0, 0, "MulticastPackets" },
    { 8, 4, 0, 0, "CrcErroredPackets" },
    { 9, 4, 0, 0, "UndersizePackets" },
    { 10, 4, 0, 0, "OversizePackets" },
    { 11, 4, 0, 0, "Packets64Octets" },
    { 12, 4, 0, 0, "Packets65To127Octets" },
    { 13, 4, 0, 0, "Packets128To255Octets" },
    { 14, 4, 0, 0, "Packets256To511Octets" },
    { 15, 4, 0, 0, "Packets512To1023Octets" },
    { 16, 4, 0, 0, "Packets1024To1518Octets" },
};

static const omci_attr_info_t omci_attrs_0143[] = {
    { 1, 1, 0, 1, "SosTimeDownstream" },
    { 2, 1, 0, 1, "SosTimeUpstream" },
    { 3, 1, 0, 1, "SosDegradedTonesThresholdDownstream" },
    { 4, 1, 0, 1, "SosDegradedTonesThresholdUpstream" },
    { 5, 2, 0, 1, "SosCrcThresholdDownstream" },
    { 6, 2, 0, 1, "SosCrcThresholdUpstream" },
    { 7, 1, 0, 1, "MaxSosDownstream" },
    { 8, 1, 0, 1, "MaxSosUpstream" },
    { 9, 2, 0, 1, "SnrMaxOffsetDownstream" },
    { 10, 2, 0, 1, "SnrMaxOffsetUpstream" },
    { 11, 1, 0, 1, "RocMinimumImpulseNoiseProtectionDownstream" },
    { 12, 1, 0, 1, "RocMinimumImpulseNoiseProtectionUpstream" },
    { 13, 3, 1, 0, "FextDownstreamTransmitterReferredVirtualNoiseTable" },
    { 14, 3, 1, 0, "NextDownstreamTransmitterReferredVirtualNoiseTable" },
};

static const omci_attr_info_t omci_attrs_0144[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 2, 1, 0, "InmInpeqHistogramTable" },
    { 4, 2, 0, 0, "InmTotalMeasurement" },
    { 5, 2, 0, 0, "InmIatHistogram" },
    { 6, 2, 1, 0, "InmInpeqHistogramLfeTable" },
    { 7, 2, 0, 0, "InmTotalMeasurementLfe" },
    { 8, 2, 0, 0, "InmIatHistogramLfe" },
};

static const omci_attr_info_t omci_attrs_0145[] = {
    { 1, 2, 0, 0, "FextDownstreamSnrMargin" },
    { 2, 2, 0, 0, "NextDownstreamSnrMargin" },
    { 3, 2, 0, 0, "FextUpstreamSnrMargin" },
    { 4, 2, 0, 0, "NextUpstreamSnrMargin" },
    { 5, 4, 0, 0, "FextDownstreamMaximumAttainableDataRate" },
    { 6, 4, 0, 0, "NextDownstreamMaximumAttainableDataRate" },
    { 7, 4, 0, 0, "FextUpstreamMaximumAttainableDataRate" },
    { 8, 4, 0, 0, "NextUpstreamMaximumAttainableDataRate" },
    { 9, 2, 0, 0, "FextDownstreamActualPowerSpectralDensity" },
    { 10, 2, 0, 0, "NextDownstreamActualPowerSpectralDensity" },
    { 11, 2, 0, 0, "FextUpstreamActualPowerSpectralDensity" },
    { 12, 2, 0, 0, "NextUpstreamActualPowerSpectralDensity" },
    { 13, 2, 0, 0, "FextDownstreamActualAggregateTransmitPower" },
    { 14, 2, 0, 0, "NextDownstreamActualAggregateTransmitPower" },
    { 15, 2, 0, 0, "FextUpstreamActualAggregateTransmitPower" },
    { 16, 2, 0, 0, "NextUpstreamActualAggregateTransmitPower" },
};

static const omci_attr_info_t omci_attrs_0148[] = {
    { 1, 1, 0, 0, "Gain" },
    { 2, 1, 0, 0, "LowerGainThreshold" },
    { 3, 1, 0, 0, "UpperGainThreshold" },
    { 4, 1, 0, 0, "TargetGain" },
    { 5, 2, 0, 0, "DeviceTemperature" },
    { 6, 1, 0, 0, "LowerDeviceTemperatureThreshold" },
    { 7, 1, 0, 0, "UpperDeviceTemperatureThreshold" },
    { 8, 1, 0, 0, "DeviceBiasCurrent" },
    { 9, 2, 0, 0, "AmplifierSaturationOutputPower" },
    { 10, 1, 0, 0, "AmplifierNoiseFigure" },
    { 11, 1, 0, 0, "AmplifierSaturationGain" },
};

static const omci_attr_info_t omci_attrs_0149[] = {
    { 1, 1, 0, 0, "AdministrativeState" },
    { 2, 1, 0, 0, "OperationalState" },
    { 3, 25, 0, 0, "InterdomainName" },
    { 4, 2, 0, 0, "TcpUdpPointer" },
    { 5, 2, 0, 0, "IanaAssignedPort" },
};

static const omci_attr_info_t omci_attrs_014c[] = {
    { 1, 16, 0, 0, "OltCryptoCapabilities" },
    { 2, 17, 1, 0, "OltRandomChallengeTable" },
    { 3, 1, 0, 0, "OltChallengeStatus" },
    { 4, 1, 0, 0, "OnuSelectedCryptoCapabilities" },
    { 5, 16, 1, 0, "OnuRandomChallengeTable" },
    { 6, 16, 1, 0, "OnuAuthenticationResultTable" },
    { 7, 17, 1, 0, "OltAuthenticationResultTable" },
    { 8, 1, 0, 0, "OltResultStatus" },
    { 9, 1, 0, 0, "OnuAuthenticationStatus" },
    { 10, 16, 0, 0, "MasterSessionKeyName" },
    { 11, 18, 1, 0, "BroadcastKeyTable" },
    { 12, 2, 0, 0, "EffectiveKeyLength" },
};

static const omci_attr_info_t omci_attrs_014d[] = {
    { 1, 1, 0, 1, "TpType" },
    { 2, 2, 0, 1, "TpPointer" },
    { 3, 1, 0, 1, "MplsLabelIndicator" },
    { 4, 1, 0, 1, "MplsPwDirection" },
    { 5, 4, 0, 1, "MplsPwUplinkLabel" },
    { 6, 4, 0, 1, "MplsPwDownlinkLabel" },
    { 7, 1, 0, 1, "MplsPwTc" },
    { 8, 1, 0, 1, "MplsTunnelDirection" },
    { 9, 4, 0, 1, "MplsTunnelUplinkLabel" },
    { 10, 4, 0, 1, "MplsTunnelDownlinkLabel" },
    { 11, 1, 0, 1, "MplsTunnelTc" },
    { 12, 2, 0, 1, "PseudowireType" },
    { 13, 1, 0, 1, "PseudowireControlWordPreference" },
    { 14, 1, 0, 0, "AdministrativeState" },
    { 15, 1, 0, 0, "OperationalState" },
};

static const omci_attr_info_t omci_attrs_014e[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 16, 0, 1, "ControlBlock" },
    { 3, 4, 0, 0, "DropEvents" },
    { 4, 4, 0, 0, "Octets" },
    { 5, 4, 0, 0, "Frames" },
    { 6, 4, 0, 0, "BroadcastFrames" },
    { 7, 4, 0, 0, "MulticastFrames" },
    { 8, 4, 0, 0, "CrcErroredFrames" },
    { 9, 4, 0, 0, "UndersizeFrames" },
    { 10, 4, 0, 0, "OversizeFrames" },
    { 11, 4, 0, 0, "Frames64Octets" },
    { 12, 4, 0, 0, "Frames65To127Octets" },
    { 13, 4, 0, 0, "Frames128To255Octets" },
    { 14, 4, 0, 0, "Frames256To511Octets" },
    { 15, 4, 0, 0, "Frames512To1023Octets" },
    { 16, 4, 0, 0, "Frames1024To1518Octets" },
};

static const omci_attr_info_t omci_attrs_014f[] = {
    { 1, 2, 0, 1, "SnmpVersion" },
    { 2, 2, 0, 1, "SnmpAgentAddress" },
    { 3, 4, 0, 1, "SnmpServerAddress" },
    { 4, 2, 0, 1, "SnmpServerPort" },
    { 5, 2, 0, 1, "SecurityNamePointer" },
    { 6, 2, 0, 1, "CommunityForRead" },
    { 7, 2, 0, 1, "CommunityForWrite" },
    { 8, 2, 0, 1, "SysNamePointer" },
};

static const omci_attr_info_t omci_attrs_0150[] = {
    { 1, 1, 0, 0, "PowerReductionManagementCapability" },
    { 2, 1, 0, 0, "PowerReductionManagementMode" },
    { 3, 2, 0, 0, "Itransinit" },
    { 4, 2, 0, 0, "Itxinit" },
    { 5, 4, 0, 0, "MaximumSleepInterval" },
    { 6, 4, 0, 0, "MaximumReceiverOffInterval" },
    { 7, 4, 0, 0, "MinimumAwareInterval" },
    { 8, 2, 0, 0, "MinimumActiveHeldInterval" },
    { 9, 8, 0, 0, "MaximumSleepIntervalExtension" },
    { 10, 1, 0, 0, "EthernetPassiveOpticalNetworkEponCapabilityExtension" },
    { 11, 1, 0, 0, "EponSetupExtension" },
    { 12, 4, 0, 0, "MissingConsecutiveBurstsThreshold" },
};

static const omci_attr_info_t omci_attrs_0151[] = {
    { 1, 1, 0, 1, "TpType" },
    { 2, 2, 0, 1, "TransportTpPointer" },
    { 3, 2, 0, 1, "PptpAtmUniPointer" },
    { 4, 2, 0, 1, "MaxCEllCOncatenation" },
    { 5, 2, 0, 1, "FarEndMAxCEllCOncatenation" },
    { 6, 1, 0, 1, "AtmCellLossPriorityClpQosMapping" },
    { 7, 1, 0, 1, "TimeoutMode" },
    { 8, 21, 1, 0, "PwAtmMappingTable" },
};

static const omci_attr_info_t omci_attrs_0152[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "DownstreamMissingPacketsCounter" },
    { 4, 4, 0, 0, "DownstreamReorderedPacketsCounter" },
    { 5, 4, 0, 0, "DownstreamMisorderedPacketsCounter" },
    { 6, 4, 0, 0, "UpstreamTimeoutPacketsCounter" },
    { 7, 4, 0, 0, "UpstreamTransmittedCellsCounter" },
    { 8, 4, 0, 0, "UpstreamDroppedCellsCounter" },
    { 9, 4, 0, 0, "UpstreamReceivedCellsCounter" },
};

static const omci_attr_info_t omci_attrs_0153[] = {
    { 1, 2, 0, 1, "MplsPseudowireTpPointer" },
    { 2, 1, 0, 1, "TpType" },
    { 3, 2, 0, 1, "UniPointer" },
};

static const omci_attr_info_t omci_attrs_0154[] = {
    { 1, 1, 0, 0, "AdministrativeState" },
    { 2, 2, 0, 0, "AcsNetworkAddress" },
    { 3, 2, 0, 0, "AssociatedTag" },
};

static const omci_attr_info_t omci_attrs_0155[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "TransmittedGemFrames" },
    { 4, 4, 0, 0, "ReceivedGemFrames" },
    { 5, 8, 0, 0, "ReceivedPayloadBytes" },
    { 6, 8, 0, 0, "TransmittedPayloadBytes" },
    { 7, 4, 0, 0, "EncryptionKeyErrors" },
};

static const omci_attr_info_t omci_attrs_0156[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 2, 0, 0, "SocketFailed" },
    { 4, 2, 0, 0, "ListenFailed" },
    { 5, 2, 0, 0, "BindFailed" },
    { 6, 2, 0, 0, "AcceptFailed" },
    { 7, 2, 0, 0, "SelectFailed" },
};

static const omci_attr_info_t omci_attrs_0157[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "DozeTime" },
    { 4, 4, 0, 0, "CyclicSleepTime" },
    { 5, 4, 0, 0, "WatchfulSleepTime" },
    { 6, 4, 0, 0, "EnergyConsumed" },
};

static const omci_attr_info_t omci_attrs_0158[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "PsbdHecErrorCount" },
    { 4, 4, 0, 0, "XgtcHecErrorCount" },
    { 5, 4, 0, 0, "UnknownProfileCount" },
    { 6, 4, 0, 0, "TransmittedXgPonEncapsulationMethodXgemFrames" },
    { 7, 4, 0, 0, "FragmentXgemFrames" },
    { 8, 4, 0, 0, "XgemHecLostWordsCount" },
    { 9, 4, 0, 0, "XgemKeyErrors" },
    { 10, 4, 0, 0, "XgemHecErrorCount" },
    { 11, 8, 0, 0, "TransmittedBytesInNonIdleXgemFrames" },
    { 12, 8, 0, 0, "ReceivedBytesInNonIdleXgemFrames" },
    { 13, 4, 0, 0, "LossOfDownstreamSynchronizationLodsEventCount" },
    { 14, 4, 0, 0, "LodsEventRestoredCount" },
    { 15, 4, 0, 0, "OnuReactivationByLodsEvents" },
};

static const omci_attr_info_t omci_attrs_0159[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "PloamMessageIntegrityCheckMicErrorCount" },
    { 4, 4, 0, 0, "DownstreamPloamMessagesCount" },
    { 5, 4, 0, 0, "ProfileMessagesReceived" },
    { 6, 4, 0, 0, "RangingTimeMessagesReceived" },
    { 7, 4, 0, 0, "DeactivateOnuIdMessagesReceived" },
    { 8, 4, 0, 0, "DisableSerialNumberMessagesReceived" },
    { 9, 4, 0, 0, "RequestRegistrationMessagesReceived" },
    { 10, 4, 0, 0, "AssignAllocIdMessagesReceived" },
    { 11, 4, 0, 0, "KeyControlMessagesReceived" },
    { 12, 4, 0, 0, "SleepAllowMessagesReceived" },
    { 13, 4, 0, 0, "BaselineOmciMessagesReceivedCount" },
    { 14, 4, 0, 0, "ExtendedOmciMessagesReceivedCount" },
    { 15, 4, 0, 0, "AssignOnuIdMessagesReceived" },
    { 16, 4, 0, 0, "OmciMicErrorCount" },
};

static const omci_attr_info_t omci_attrs_015a[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "UpstreamPloamMessageCount" },
    { 4, 4, 0, 0, "SerialNumberOnuMessageCount" },
    { 5, 4, 0, 0, "RegistrationMessageCount" },
    { 6, 4, 0, 0, "KeyReportMessageCount" },
    { 7, 4, 0, 0, "AcknowledgeMessageCount" },
    { 8, 4, 0, 0, "SleepRequestMessageCount" },
};

static const omci_attr_info_t omci_attrs_015c[] = {
    { 1, 1, 0, 0, "Icmpv6ErrorMessagesProcessing" },
    { 2, 1, 0, 0, "Icmpv6InformationalMessagesProcessing" },
    { 3, 1, 0, 0, "RouterSolicitationProcessing" },
    { 4, 1, 0, 0, "RouterAdvertisementProcessing" },
    { 5, 1, 0, 0, "NeighbourSolicitationProcessing" },
    { 6, 1, 0, 0, "NeighbourAdvertisementProcessing" },
    { 7, 1, 0, 0, "RedirectProcessing" },
    { 8, 1, 0, 0, "MulticastListenerQueryProcessing" },
    { 9, 1, 0, 0, "UnknownIcmpv6Processing" },
};

static const omci_attr_info_t omci_attrs_0190[] = {
    { 1, 2, 0, 1, "Mtu" },
};

static const omci_attr_info_t omci_attrs_0196[] = {
    { 1, 8, 0, 0, "ErroredSymbolPeriodWindow" },
    { 2, 8, 0, 0, "ErroredSymbolPeriodThreshold" },
    { 3, 2, 0, 0, "ErroredFrameWindow" },
    { 4, 4, 0, 0, "ErroredFrameThreshold" },
    { 5, 4, 0, 0, "ErroredFramePeriodWindow" },
    { 6, 4, 0, 0, "ErroredFramePeriodThreshold" },
    { 7, 2, 0, 0, "ErroredFrameSecondsSummaryWindow" },
    { 8, 2, 0, 0, "ErroredFrameSecondsSummaryThreshold" },
};

static const omci_attr_info_t omci_attrs_0197[] = {
    { 1, 2, 0, 1, "InUseOptionsTimer" },
    { 2, 2, 0, 1, "AlternateOptionsTimer" },
    { 3, 1, 0, 1, "Revertive" },
    { 4, 4, 0, 0, "CurrentProxyServerResolvedAddress" },
    { 5, 2, 0, 0, "CurrentProxyServerResolvedName" },
    { 6, 4, 0, 0, "AlternateProxyServerResolvedAddress" },
    { 7, 2, 0, 0, "AlternateProxyServerResolvedName" },
};

static const omci_attr_info_t omci_attrs_0198[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 2, 0, 0, "LeftrDefectSeconds" },
    { 4, 4, 0, 0, "ErrorFreeBitsCounter" },
    { 5, 4, 0, 0, "MinimumErrorFreeThroughputMineftr" },
};

static const omci_attr_info_t omci_attrs_019a[] = {
    { 1, 1, 0, 0, "Ripolicyds" },
    { 2, 1, 0, 0, "Ripolicyus" },
    { 3, 1, 0, 0, "ReinitTimeThresholdds" },
    { 4, 1, 0, 0, "ReinitTimeThresholdus" },
    { 5, 1, 0, 0, "Rxrefvnsfus" },
    { 6, 1, 0, 0, "Txrefvnsfds" },
    { 7, 1, 0, 0, "RtxModeds" },
    { 8, 1, 0, 0, "RtxModeus" },
    { 9, 1, 0, 0, "LeftrThresh" },
    { 10, 1, 0, 0, "MaxdelayoctetSplitParameterMdosplit" },
    { 11, 1, 0, 0, "AttndrMethodAttndrMethod" },
    { 12, 1, 0, 0, "AttndrMaxdelayoctetSplitParameterAttndrMdosplit" },
};

static const omci_attr_info_t omci_attrs_019c[] = {
    { 1, 4, 0, 0, "MinimumExpectedThroughputForRetransmissionMinetrRtx" },
    { 2, 4, 0, 0, "MaximumExpectedThroughputForRetransmissionMaxetrRtx" },
    { 3, 4, 0, 0, "MaximumNetDataRateForRetransmissionMaxndrRtx" },
    { 4, 1, 0, 0, "MaximumDelayForRetransmissionDelaymaxRtx" },
    { 5, 1, 0, 0, "MinimumDelayForRetransmissionDelayminRtx" },
    { 6, 1, 0, 0, "MinimumImpulseNoiseProtectionAgainstSingleHighImpulseNoiseEventShineForRetransmissionInpminShineRtx" },
    { 7, 1, 0, 0, "MinimumImpulseNoiseProtectionAgainstShineForRetransmissionForSystemsUsing8625KhzSubcarrierSpacingInpmin8ShineRtx" },
    { 8, 1, 0, 0, "ShineratioRtx" },
    { 9, 1, 0, 0, "MinimumImpulseNoiseProtectionAgainstReinForRetransmissionInpminReinRtx" },
    { 10, 1, 0, 0, "MinimumImpulseNoiseProtectionAgainstReinForRetransmissionForSystemsUsing8625KhzSubcarrierSpacingInpmin8ReinRtx" },
    { 11, 1, 0, 0, "ReinInterArrivalTimeForRetransmissionIatReinRtx" },
    { 12, 4, 0, 0, "TargetNetDataRateTargetNdr" },
    { 13, 4, 0, 0, "TargetExpectedThroughputForRetransmissionTargetEtr" },
};

static const omci_attr_info_t omci_attrs_019d[] = {
    { 1, 2, 1, 0, "LoggingDepthEventPercentagePerEventVtuOLoggingDepthEventPercentageOiTable" },
    { 2, 2, 1, 0, "LoggingDepthEventPercentagePerEventVtuRLoggingDepthEventPercentageRiTable" },
    { 3, 2, 0, 0, "LoggingDepthForVtuOReportingVtuRLoggingDepthReportingO" },
    { 4, 2, 0, 0, "LoggingDepthForVtuRReportingVtuRLoggingDepthReportingR" },
    { 5, 1, 0, 0, "LoggingDataReportNewerEventsFirstVtuRLoggingReportNewerFirst" },
};

static const omci_attr_info_t omci_attrs_019e[] = {
    { 1, 1, 0, 0, "RetransmissionUsedDownstreamRtxUsedds" },
    { 2, 1, 0, 0, "RetransmissionUsedUpstreamRtxUsedus" },
    { 3, 7, 0, 0, "DateTimeStampingOfNearEndTestParametersStampTestNe" },
    { 4, 7, 0, 0, "DateTimeStampingOfFarEndTestParametersStampTestFe" },
    { 5, 7, 0, 0, "DateTimeStampingOfLastSuccessfulDownstreamOlrOperationStampOlrDs" },
    { 6, 7, 0, 0, "DateTimeStampingOfLastSuccessfulUpstreamOlrOperationStampOlrUs" },
};

static const omci_attr_info_t omci_attrs_019f[] = {
    { 1, 4, 0, 0, "VtuOEstimatedUpstreamPowerBackOffElectricalLengthPerBandUpboklePb" },
    { 2, 3, 0, 0, "VtuREstimatedUpstreamPowerBackOffElectricalLengthPerBandUpbokleRPb" },
    { 3, 1, 0, 0, "UpboDownstreamReceiverSignalLevelThresholdRxthrshds" },
    { 4, 1, 0, 0, "UpboUpstreamReceiverSignalLevelThresholdRxthrshus" },
    { 5, 1, 0, 0, "ActualAlternativeElectricalLengthEstimationModEActAeleMode" },
    { 6, 1, 0, 0, "ActualDownstreamRipolicyActripolicyds" },
    { 7, 1, 0, 0, "ActualUpstreamRipolicyActripolicyus" },
    { 8, 1, 0, 0, "AttndrActualMEthodAttndrActmethod" },
    { 9, 1, 0, 0, "AttndrDownstreamACtualImpulseNoiseProtectionAttndrActinpds" },
    { 10, 1, 0, 0, "AttndrUpstreamACtualImpulseNoiseProtectionAttndrActinpus" },
    { 11, 1, 0, 0, "AttndrDownstreamACtualImpulseNoiseProtectionAgainstReinAttndrActinpReinds" },
    { 12, 1, 0, 0, "AttndrUpstreamACtualImpulseNoiseProtectionAgainstReinAttndrActinpReinus" },
    { 13, 1, 0, 0, "AttndrDownstreamActualDelayAttndrActdelayds" },
    { 14, 1, 0, 0, "AttndrUpstreamACtualDelayAttndrActdelayus" },
    { 15, 4, 0, 0, "NearEndAGgregateAchievableNetDataRateAggachndrNe" },
    { 16, 4, 0, 0, "FarEndAggregateAchievableNetDataRateAggachndrFe" },
};

static const omci_attr_info_t omci_attrs_01a2[] = {
    { 1, 6, 0, 1, "GroupId" },
    { 2, 4, 0, 0, "MinimumUpstreamGroupRate" },
    { 3, 4, 0, 0, "MinimumDownstreamGroupRate" },
    { 4, 1, 0, 1, "GroupAlarmEnable" },
};

static const omci_attr_info_t omci_attrs_01a3[] = {
    { 1, 2, 0, 1, "AssociatedGroupMeId" },
    { 2, 1, 0, 1, "LinkAlarmEnable" },
};

static const omci_attr_info_t omci_attrs_01a4[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "RxBadFragments" },
    { 4, 4, 0, 0, "RxLostFragments" },
    { 5, 4, 0, 0, "RxLostStarts" },
    { 6, 4, 0, 0, "RxLostEnds" },
    { 7, 4, 0, 0, "RxFrames" },
    { 8, 4, 0, 0, "TxFrames" },
    { 9, 8, 0, 0, "RxBytes" },
    { 10, 8, 0, 0, "TxBytes" },
    { 11, 4, 0, 0, "TxDiscardedFrames" },
    { 12, 4, 0, 0, "TxDiscardedBytes" },
};

static const omci_attr_info_t omci_attrs_01a5[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "RxUnicastFrames" },
    { 4, 4, 0, 0, "TxUnicastFrames" },
    { 5, 8, 0, 0, "RxUnicastBytes" },
    { 6, 8, 0, 0, "TxUnicastBytes" },
    { 7, 4, 0, 0, "RxBroadcastFrames" },
    { 8, 4, 0, 0, "TxBroadcastFrames" },
    { 9, 8, 0, 0, "RxBroadcastBytes" },
    { 10, 8, 0, 0, "TxBroadcastBytes" },
    { 11, 4, 0, 0, "RxMulticastFrames" },
    { 12, 4, 0, 0, "TxMulticastFrames" },
    { 13, 8, 0, 0, "RxMulticastBytes" },
    { 14, 8, 0, 0, "TxMulticastBytes" },
};

static const omci_attr_info_t omci_attrs_01a6[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "RxErroredFragments" },
    { 4, 4, 0, 0, "RxSmallFragments" },
    { 5, 4, 0, 0, "RxLargeFragments" },
    { 6, 4, 0, 0, "RxDiscardedFragments" },
    { 7, 4, 0, 0, "RxFcsErrors" },
    { 8, 4, 0, 0, "RxCodingErrors" },
    { 9, 4, 0, 0, "RxFragments" },
    { 10, 4, 0, 0, "TxFragments" },
};

static const omci_attr_info_t omci_attrs_01a7[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "RxFrames" },
    { 4, 4, 0, 0, "TxFrames" },
    { 5, 4, 0, 0, "RxBytes" },
    { 6, 4, 0, 0, "TxBytes" },
    { 7, 4, 0, 0, "TxDiscardedFrames" },
    { 8, 4, 0, 0, "TxDiscardedBytes" },
};

static const omci_attr_info_t omci_attrs_01a8[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "RxUnicastFrames" },
    { 4, 4, 0, 0, "TxUnicastFrames" },
    { 5, 4, 0, 0, "RxUnicastBytes" },
    { 6, 4, 0, 0, "TxUnicastBytes" },
    { 7, 4, 0, 0, "RxBroadcastFrames" },
    { 8, 4, 0, 0, "TxBroadcastFrames" },
    { 9, 4, 0, 0, "RxBroadcastBytes" },
    { 10, 4, 0, 0, "TxBroadcastBytes" },
    { 11, 4, 0, 0, "RxMulticastFrames" },
    { 12, 4, 0, 0, "TxMulticastFrames" },
    { 13, 4, 0, 0, "RxMulticastBytes" },
    { 14, 4, 0, 0, "TxMulticastBytes" },
};

static const omci_attr_info_t omci_attrs_01a9[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 16, 0, 1, "ControlBlock" },
    { 3, 8, 0, 0, "DropEvents" },
    { 4, 8, 0, 0, "Octets" },
    { 5, 8, 0, 0, "Frames" },
    { 6, 8, 0, 0, "BroadcastFrames" },
    { 7, 8, 0, 0, "MulticastFrames" },
    { 8, 8, 0, 0, "CrcErroredFrames" },
    { 9, 8, 0, 0, "UndersizeFrames" },
    { 10, 8, 0, 0, "OversizeFrames" },
    { 11, 8, 0, 0, "Frames64Octets" },
    { 12, 8, 0, 0, "Frames65To127Octets" },
    { 13, 8, 0, 0, "Frames128To255Octets" },
    { 14, 8, 0, 0, "Frames256To511Octets" },
    { 15, 8, 0, 0, "Frames512To1023Octets" },
    { 16, 8, 0, 0, "Frames1024To1518Octets" },
};

static const omci_attr_info_t omci_attrs_01ab[] = {
    { 1, 2, 0, 0, "FastLineConfigurationProfile" },
    { 2, 2, 0, 0, "FastDataPathConfigurationProfile" },
    { 3, 2, 0, 0, "FastChannelConfigurationProfileForBearerChannel0Downstream" },
    { 4, 2, 0, 0, "FastXdslChannelConfigurationProfileForBearerChannel0Upstream" },
};

static const omci_attr_info_t omci_attrs_01b0[] = {
    { 1, 4, 0, 0, "MaximumNetDataRateMaxndr" },
    { 2, 4, 0, 0, "MinimumExpectedThroughputMinetr" },
    { 3, 4, 0, 0, "MaximumGammaDataRateMaxgdr" },
    { 4, 4, 0, 0, "MinimumGammaDataRateMingdr" },
    { 5, 4, 0, 0, "MaximumDelayDelaymax" },
    { 6, 2, 0, 0, "MinimumImpulseNoiseProtectionAgainstShineInpminShine" },
    { 7, 1, 0, 0, "ShineRatioShineratio" },
    { 8, 1, 0, 0, "MinimumImpulseNoiseProtectionAgainstReinInpminRein" },
    { 9, 1, 0, 0, "ReinInterArrivalTimeIatRein" },
    { 10, 1, 0, 0, "MinimumReedSolomonRfecNfecRatioRnratio" },
    { 11, 1, 0, 0, "RtxTcTestmodeRtxTestmode" },
};

static const omci_attr_info_t omci_attrs_01b1[] = {
    { 1, 1, 0, 0, "TpsTcTestmodeTpsTestmode" },
};

static const omci_attr_info_t omci_attrs_01b2[] = {
    { 1, 1, 0, 0, "FextCancellationEnablingDisablingUpstreamFextToCancelEnableus" },
    { 2, 1, 0, 0, "FextCancellationEnablingDisablingDownstreamFextToCancelEnableds" },
};

static const omci_attr_info_t omci_attrs_01b4[] = {
    { 1, 7, 0, 0, "DateTimeStampingOfLastSuccessfulDownstreamFraOperationStampFrads" },
    { 2, 7, 0, 0, "DateTimeStampingOfLastSuccessfulUpstreamFraOperationStampFraus" },
    { 3, 7, 0, 0, "DateTimeStampingOfLastSuccessfulDownstreamRpaOperationStampRpads" },
    { 4, 7, 0, 0, "DateTimeStampingOfLastSuccessfulUpstreamRpaOperationStampRpaus" },
    { 5, 7, 0, 0, "DateTimeStampingOfLastSuccessfulDownstreamTigaOperationStampTiga" },
};

static const omci_attr_info_t omci_attrs_01b5[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "SuccessfulFraCounter" },
    { 4, 4, 0, 0, "SuccessfulRpaCounter" },
    { 5, 4, 0, 0, "SuccessfulTigaCounter" },
};

static const omci_attr_info_t omci_attrs_01b6[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "SuccessfulFraCounter" },
    { 4, 4, 0, 0, "SuccessfulRpaCounter" },
};

static const omci_attr_info_t omci_attrs_01b8[] = {
    { 1, 1, 0, 0, "DomainNumber" },
    { 2, 1, 0, 0, "FlagField" },
    { 3, 2, 0, 0, "Currentutcoffset" },
    { 4, 1, 0, 0, "Priority1" },
    { 5, 1, 0, 0, "Clockclass" },
    { 6, 1, 0, 0, "Accuracy" },
    { 7, 2, 0, 0, "Offsetscaledlogvariance" },
    { 8, 1, 0, 0, "Priority2" },
};

static const omci_attr_info_t omci_attrs_01b9[] = {
    { 1, 1, 0, 0, "FlashMemoryPerformanceValue" },
    { 2, 1, 0, 0, "LatestRestartReason" },
    { 3, 2, 0, 0, "TotalNumberOfStatusSnapshots" },
    { 4, 2, 0, 0, "NumberOfValidStatusSnapshots" },
    { 5, 2, 0, 0, "NextStatusSnapshotIndex" },
    { 6, 25, 0, 0, "StatusSnapshotRecordTable" },
    { 7, 1, 0, 0, "SnapAction" },
    { 8, 25, 0, 0, "MostRecentStatusSnapshot" },
    { 9, 1, 0, 0, "ResetAction" },
    { 10, 1, 0, 0, "EnhancedMode" },
};

static const omci_attr_info_t omci_attrs_01bb[] = {
    { 1, 1, 0, 0, "ActiveChannelIndication" },
    { 2, 1, 0, 0, "OperationalChannelIndication" },
    { 3, 1, 0, 0, "DownstreamWavelengthChannel" },
    { 4, 1, 0, 0, "UpstreamWavelengthChannel" },
};

static const omci_attr_info_t omci_attrs_01bc[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 8, 0, 0, "TotalReceivedWordsProtectedByBitInterleavedParity32Bip32" },
    { 4, 4, 0, 0, "Bip32BitErrorCount" },
    { 5, 4, 0, 0, "CorrectedPsbdHecErrorCount" },
    { 6, 4, 0, 0, "UncorrectablePsbdHecErrorCount" },
    { 7, 4, 0, 0, "CorrectedDownstreamFsHeaderHecErrorCount" },
    { 8, 4, 0, 0, "UncorrectableDownstreamFsHeaderHecErrorCount" },
    { 9, 4, 0, 0, "TotalNumberOfLodsEvents" },
    { 10, 4, 0, 0, "LodsEventsRestoredInOperatingTwdmChannel" },
    { 11, 4, 0, 0, "LodsEventsRestoredInProtectionTwdmChannel" },
    { 12, 4, 0, 0, "LodsEventsRestoredInDiscretionaryTwdmChannel" },
    { 13, 4, 0, 0, "LodsEventsResultingInReactivation" },
    { 14, 4, 0, 0, "LodsEventsResultingInReactivationAfterRetuningToProtectionTwdmChannel" },
    { 15, 4, 0, 0, "LodsEventsResultingInReactivationAfterRetuningToDiscretionaryTwdmChannel" },
};

static const omci_attr_info_t omci_attrs_01bd[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData64BitId" },
    { 3, 8, 0, 0, "TotalTransmittedXgemFrames" },
    { 4, 8, 0, 0, "TransmittedXgemFramesWithLfBitNotSet" },
    { 5, 8, 0, 0, "TotalReceivedXgemFrames" },
    { 6, 8, 0, 0, "ReceivedXgemFramesWithXgemHeaderHecErrors" },
    { 7, 8, 0, 0, "FsWordsLostToXgemHeaderHecErrors" },
    { 8, 8, 0, 0, "XgemEncryptionKeyErrors" },
    { 9, 8, 0, 0, "TotalTransmittedBytesInNonIdleXgemFrames" },
    { 10, 8, 0, 0, "TotalReceivedBytesInNonIdleXgemFrames" },
};

static const omci_attr_info_t omci_attrs_01be[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "PloamMicErrors" },
    { 4, 4, 0, 0, "DownstreamPloamMessageCount" },
    { 5, 4, 0, 0, "RangingTimeMessageCount" },
    { 6, 4, 0, 0, "ProtectionControlMessageCount" },
    { 7, 4, 0, 0, "AdjustTxWavelengthMessageCount" },
    { 8, 4, 0, 0, "AdjustTxWavelengthAdjustmentAmplitude" },
};

static const omci_attr_info_t omci_attrs_01bf[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "SystemProfileMessageCount" },
    { 4, 4, 0, 0, "ChannelProfileMessageCount" },
    { 5, 4, 0, 0, "BurstProfileMessageCount" },
    { 6, 4, 0, 0, "AssignOnuIdMessageCount" },
    { 7, 4, 0, 0, "UnsatisfiedAdjustTxWavelengthRequests" },
    { 8, 4, 0, 0, "DeactivateOnuIdMessageCount" },
    { 9, 4, 0, 0, "DisableSerialNumberMessageCount" },
    { 10, 4, 0, 0, "RequestRegistrationMessageCount" },
    { 11, 4, 0, 0, "AssignAllocIdMessageCount" },
    { 12, 4, 0, 0, "KeyControlMessageCount" },
    { 13, 4, 0, 0, "SleepAllowMessageCount" },
    { 14, 4, 0, 0, "TuningControlRequestMessageCount" },
    { 15, 4, 0, 0, "TuningControlCompleteDMessageCount" },
    { 16, 4, 0, 0, "CalibrationRequestMessageCount" },
};

static const omci_attr_info_t omci_attrs_01c0[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "UpstreamPloamMessageCount" },
    { 4, 4, 0, 0, "SerialNumberOnuInBandMessageCount" },
    { 5, 4, 0, 0, "SerialNumberOnuAmccMessageCount" },
    { 6, 4, 0, 0, "RegistrationMessageCount" },
    { 7, 4, 0, 0, "KeyReportMessageCount" },
    { 8, 4, 0, 0, "AcknowledgementMessageCount" },
    { 9, 4, 0, 0, "SleepRequestMessageCount" },
    { 10, 4, 0, 0, "TuningResponseAckNackMessageCount" },
    { 11, 4, 0, 0, "TuningResponseCompleteURollbackMessageCount" },
    { 12, 4, 0, 0, "PowerConsumptionReportMessageCount" },
    { 13, 4, 0, 0, "ChangePowerLevelParameterErrorCount" },
};

static const omci_attr_info_t omci_attrs_01c1[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "TuningControlRequestsForRxOnlyOrRxAndTx" },
    { 4, 4, 0, 0, "TuningControlRequestsForTxOnly" },
    { 5, 4, 0, 0, "TuningControlRequestsRejectedIntSfc" },
    { 6, 4, 0, 0, "TuningControlRequestsRejectedDsXxx" },
    { 7, 4, 0, 0, "TuningControlRequestsRejectedUsXxx" },
    { 8, 4, 0, 0, "TuningControlRequestsFulfilledWithOnuReacquiredAtTargetChannel" },
    { 9, 4, 0, 0, "TuningControlRequestsFailedDueToTargetDsWavelengthChannelNotFound" },
    { 10, 4, 0, 0, "TuningControlRequestsFailedDueToNoFeedbackInTargetDsWavelengthChannel" },
    { 11, 4, 0, 0, "TuningControlRequestsResolvedWithOnuReacquiredAtDiscretionaryChannel" },
    { 12, 4, 0, 0, "TuningControlRequestsRollbackComDs" },
    { 13, 4, 0, 0, "TuningControlRequestsRollbackDsXxx" },
    { 14, 4, 0, 0, "TuningControlRequestsRollbackUsXxx" },
    { 15, 4, 0, 0, "TuningControlRequestsFailedWithOnuReactivation" },
};

static const omci_attr_info_t omci_attrs_01c2[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "TuningControlRequestsRejectedDsAlbl" },
    { 4, 4, 0, 0, "TuningControlRequestsRejectedDsVoid" },
    { 5, 4, 0, 0, "TuningControlRequestsRejectedDsPart" },
    { 6, 4, 0, 0, "TuningControlRequestsRejectedDsTunr" },
    { 7, 4, 0, 0, "TuningControlRequestsRejectedDsLnrt" },
    { 8, 4, 0, 0, "TuningControlRequestsRejectedDsLncd" },
    { 9, 4, 0, 0, "TuningControlRequestsRejectedUsAlbl" },
    { 10, 4, 0, 0, "TuningControlRequestsRejectedUsVoid" },
    { 11, 4, 0, 0, "TuningControlRequestsRejectedUsTunr" },
    { 12, 4, 0, 0, "TuningControlRequestsRejectedUsClbr" },
    { 13, 4, 0, 0, "TuningControlRequestsRejectedUsLktp" },
    { 14, 4, 0, 0, "TuningControlRequestsRejectedUsLnrt" },
    { 15, 4, 0, 0, "TuningControlRequestsRejectedUsLncd" },
};

static const omci_attr_info_t omci_attrs_01c3[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "TuningControlRequestsRollbackDsAlbl" },
    { 4, 4, 0, 0, "TuningControlRequestsRollbackDsLktp" },
    { 5, 4, 0, 0, "TuningControlRequestsRollbackUsAlbl" },
    { 6, 4, 0, 0, "TuningControlRequestsRollbackUsVoid" },
    { 7, 4, 0, 0, "TuningControlRequestsRollbackUsTunr" },
    { 8, 4, 0, 0, "TuningControlRequestsRollbackUsLktp" },
    { 9, 4, 0, 0, "TuningControlRequestsRollbackUsLnrt" },
    { 10, 4, 0, 0, "TuningControlRequestsRollbackUsLncd" },
};

static const omci_attr_info_t omci_attrs_01c4[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData12Id" },
    { 3, 4, 0, 0, "OmciBaselineMessageCount" },
    { 4, 4, 0, 0, "OmciExtendedMessageCount" },
    { 5, 4, 0, 0, "OmciMicErrorCount" },
};

static const omci_attr_info_t omci_attrs_01c5[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData64BitId" },
    { 3, 8, 0, 0, "CorrectedBytes" },
    { 4, 8, 0, 0, "CorrectedCodeWords" },
    { 5, 8, 0, 0, "UncorrectableCodeWords" },
    { 6, 8, 0, 0, "TotalCodeWords" },
    { 7, 2, 0, 0, "FecSeconds" },
};

static const omci_attr_info_t omci_attrs_01c6[] = {
    { 1, 1, 0, 0, "IntervalEndTime" },
    { 2, 2, 0, 1, "ThresholdData64BitId" },
    { 3, 4, 0, 0, "PsbdHecErrorCount" },
    { 4, 4, 0, 0, "XgtcHecErrorCount" },
    { 5, 4, 0, 0, "UnknownProfileCount" },
    { 6, 8, 0, 0, "TransmittedXgemFrames" },
    { 7, 8, 0, 0, "FragmentXgemFrames" },
    { 8, 8, 0, 0, "XgemHecLostWordsCount" },
    { 9, 8, 0, 0, "XgemKeyErrors" },
    { 10, 8, 0, 0, "XgemHecErrorCount" },
    { 11, 8, 0, 0, "TransmittedBytesInNonIdleXgemFrames" },
    { 12, 8, 0, 0, "ReceivedBytesInNonIdleXgemFrames" },
    { 13, 4, 0, 0, "LodsEventCount" },
    { 14, 4, 0, 0, "LodsEventRestoredCount" },
    { 15, 4, 0, 0, "OnuReactivationByLodsEvents" },
};

static const omci_attr_info_t omci_attrs_01c8[] = {
    { 1, 25, 0, 0, "ManufacturerName" },
    { 2, 25, 0, 0, "SerialNumber1" },
    { 3, 25, 0, 0, "SerialNumber2" },
    { 4, 25, 0, 0, "ModelName" },
    { 5, 25, 0, 0, "ManufacturingDate" },
    { 6, 25, 0, 0, "HardwareRevision" },
    { 7, 25, 0, 0, "FirmwareRevision" },
};

static const omci_attr_info_t omci_attrs_01c9[] = {
    { 1, 7, 0, 0, "CurrentLocalOnuTime" },
    { 2, 2, 0, 0, "TimeQualificationBlock" },
};

#define OMCI_CLASS_ATTR_TABLE_COUNT 190

static const omci_class_attrs_t omci_class_attr_table[OMCI_CLASS_ATTR_TABLE_COUNT] = {
    { 2, omci_attrs_0002, 1 },
    { 5, omci_attrs_0005, 9 },
    { 6, omci_attrs_0006, 14 },
    { 7, omci_attrs_0007, 6 },
    { 11, omci_attrs_000b, 15 },
    { 12, omci_attrs_000c, 12 },
    { 14, omci_attrs_000e, 9 },
    { 16, omci_attrs_0010, 3 },
    { 18, omci_attrs_0012, 7 },
    { 21, omci_attrs_0015, 2 },
    { 24, omci_attrs_0018, 16 },
    { 45, omci_attrs_002d, 10 },
    { 46, omci_attrs_002e, 8 },
    { 47, omci_attrs_002f, 14 },
    { 48, omci_attrs_0030, 2 },
    { 49, omci_attrs_0031, 1 },
    { 50, omci_attrs_0032, 1 },
    { 51, omci_attrs_0033, 3 },
    { 52, omci_attrs_0034, 7 },
    { 53, omci_attrs_0035, 13 },
    { 58, omci_attrs_003a, 14 },
    { 62, omci_attrs_003e, 8 },
    { 78, omci_attrs_004e, 5 },
    { 79, omci_attrs_004f, 10 },
    { 82, omci_attrs_0052, 5 },
    { 83, omci_attrs_0053, 1 },
    { 84, omci_attrs_0054, 3 },
    { 89, omci_attrs_0059, 3 },
    { 90, omci_attrs_005a, 16 },
    { 98, omci_attrs_0062, 13 },
    { 99, omci_attrs_0063, 8 },
    { 100, omci_attrs_0064, 15 },
    { 101, omci_attrs_0065, 16 },
    { 102, omci_attrs_0066, 11 },
    { 103, omci_attrs_0067, 11 },
    { 105, omci_attrs_0069, 15 },
    { 106, omci_attrs_006a, 16 },
    { 107, omci_attrs_006b, 15 },
    { 108, omci_attrs_006c, 5 },
    { 109, omci_attrs_006d, 1 },
    { 110, omci_attrs_006e, 2 },
    { 111, omci_attrs_006f, 2 },
    { 112, omci_attrs_0070, 16 },
    { 113, omci_attrs_0071, 12 },
    { 114, omci_attrs_0072, 8 },
    { 115, omci_attrs_0073, 8 },
    { 116, omci_attrs_0074, 10 },
    { 130, omci_attrs_0082, 13 },
    { 131, omci_attrs_0083, 4 },
    { 133, omci_attrs_0085, 11 },
    { 134, omci_attrs_0086, 16 },
    { 135, omci_attrs_0087, 8 },
    { 136, omci_attrs_0088, 4 },
    { 137, omci_attrs_0089, 2 },
    { 138, omci_attrs_008a, 8 },
    { 139, omci_attrs_008b, 4 },
    { 140, omci_attrs_008c, 7 },
    { 141, omci_attrs_008d, 9 },
    { 142, omci_attrs_008e, 16 },
    { 143, omci_attrs_008f, 8 },
    { 144, omci_attrs_0090, 8 },
    { 145, omci_attrs_0091, 6 },
    { 146, omci_attrs_0092, 10 },
    { 147, omci_attrs_0093, 12 },
    { 148, omci_attrs_0094, 5 },
    { 149, omci_attrs_0095, 1 },
    { 150, omci_attrs_0096, 15 },
    { 151, omci_attrs_0097, 15 },
    { 152, omci_attrs_0098, 7 },
    { 153, omci_attrs_0099, 12 },
    { 154, omci_attrs_009a, 1 },
    { 155, omci_attrs_009b, 11 },
    { 156, omci_attrs_009c, 11 },
    { 157, omci_attrs_009d, 16 },
    { 158, omci_attrs_009e, 3 },
    { 160, omci_attrs_00a0, 2 },
    { 162, omci_attrs_00a2, 14 },
    { 163, omci_attrs_00a3, 16 },
    { 164, omci_attrs_00a4, 4 },
    { 165, omci_attrs_00a5, 16 },
    { 168, omci_attrs_00a8, 15 },
    { 169, omci_attrs_00a9, 14 },
    { 170, omci_attrs_00aa, 14 },
    { 171, omci_attrs_00ab, 10 },
    { 256, omci_attrs_0100, 13 },
    { 257, omci_attrs_0101, 14 },
    { 262, omci_attrs_0106, 3 },
    { 263, omci_attrs_0107, 16 },
    { 264, omci_attrs_0108, 5 },
    { 266, omci_attrs_010a, 8 },
    { 268, omci_attrs_010c, 10 },
    { 269, omci_attrs_010d, 7 },
    { 272, omci_attrs_0110, 1 },
    { 273, omci_attrs_0111, 7 },
    { 274, omci_attrs_0112, 7 },
    { 276, omci_attrs_0114, 3 },
    { 277, omci_attrs_0115, 16 },
    { 278, omci_attrs_0116, 4 },
    { 280, omci_attrs_0118, 8 },
    { 281, omci_attrs_0119, 10 },
    { 282, omci_attrs_011a, 15 },
    { 283, omci_attrs_011b, 6 },
    { 284, omci_attrs_011c, 16 },
    { 285, omci_attrs_011d, 15 },
    { 286, omci_attrs_011e, 5 },
    { 290, omci_attrs_0122, 12 },
    { 291, omci_attrs_0123, 10 },
    { 292, omci_attrs_0124, 14 },
    { 293, omci_attrs_0125, 8 },
    { 296, omci_attrs_0128, 16 },
    { 298, omci_attrs_012a, 5 },
    { 299, omci_attrs_012b, 6 },
    { 300, omci_attrs_012c, 7 },
    { 301, omci_attrs_012d, 5 },
    { 302, omci_attrs_012e, 14 },
    { 305, omci_attrs_0131, 3 },
    { 306, omci_attrs_0132, 10 },
    { 307, omci_attrs_0133, 16 },
    { 308, omci_attrs_0134, 2 },
    { 309, omci_attrs_0135, 16 },
    { 310, omci_attrs_0136, 7 },
    { 311, omci_attrs_0137, 6 },
    { 312, omci_attrs_0138, 7 },
    { 313, omci_attrs_0139, 14 },
    { 314, omci_attrs_013a, 16 },
    { 315, omci_attrs_013b, 13 },
    { 316, omci_attrs_013c, 12 },
    { 321, omci_attrs_0141, 16 },
    { 322, omci_attrs_0142, 16 },
    { 323, omci_attrs_0143, 14 },
    { 324, omci_attrs_0144, 8 },
    { 325, omci_attrs_0145, 16 },
    { 328, omci_attrs_0148, 11 },
    { 329, omci_attrs_0149, 5 },
    { 332, omci_attrs_014c, 12 },
    { 333, omci_attrs_014d, 15 },
    { 334, omci_attrs_014e, 16 },
    { 335, omci_attrs_014f, 8 },
    { 336, omci_attrs_0150, 12 },
    { 337, omci_attrs_0151, 8 },
    { 338, omci_attrs_0152, 9 },
    { 339, omci_attrs_0153, 3 },
    { 340, omci_attrs_0154, 3 },
    { 341, omci_attrs_0155, 7 },
    { 342, omci_attrs_0156, 7 },
    { 343, omci_attrs_0157, 6 },
    { 344, omci_attrs_0158, 15 },
    { 345, omci_attrs_0159, 16 },
    { 346, omci_attrs_015a, 8 },
    { 348, omci_attrs_015c, 9 },
    { 400, omci_attrs_0190, 1 },
    { 406, omci_attrs_0196, 8 },
    { 407, omci_attrs_0197, 7 },
    { 408, omci_attrs_0198, 5 },
    { 410, omci_attrs_019a, 12 },
    { 412, omci_attrs_019c, 13 },
    { 413, omci_attrs_019d, 5 },
    { 414, omci_attrs_019e, 6 },
    { 415, omci_attrs_019f, 16 },
    { 418, omci_attrs_01a2, 4 },
    { 419, omci_attrs_01a3, 2 },
    { 420, omci_attrs_01a4, 12 },
    { 421, omci_attrs_01a5, 14 },
    { 422, omci_attrs_01a6, 10 },
    { 423, omci_attrs_01a7, 8 },
    { 424, omci_attrs_01a8, 14 },
    { 425, omci_attrs_01a9, 16 },
    { 427, omci_attrs_01ab, 4 },
    { 432, omci_attrs_01b0, 11 },
    { 433, omci_attrs_01b1, 1 },
    { 434, omci_attrs_01b2, 2 },
    { 436, omci_attrs_01b4, 5 },
    { 437, omci_attrs_01b5, 5 },
    { 438, omci_attrs_01b6, 4 },
    { 440, omci_attrs_01b8, 8 },
    { 441, omci_attrs_01b9, 10 },
    { 443, omci_attrs_01bb, 4 },
    { 444, omci_attrs_01bc, 15 },
    { 445, omci_attrs_01bd, 10 },
    { 446, omci_attrs_01be, 8 },
    { 447, omci_attrs_01bf, 16 },
    { 448, omci_attrs_01c0, 13 },
    { 449, omci_attrs_01c1, 15 },
    { 450, omci_attrs_01c2, 15 },
    { 451, omci_attrs_01c3, 10 },
    { 452, omci_attrs_01c4, 5 },
    { 453, omci_attrs_01c5, 7 },
    { 454, omci_attrs_01c6, 15 },
    { 456, omci_attrs_01c8, 7 },
    { 457, omci_attrs_01c9, 2 },
};

/* Binary search (table is sorted by class_id). Returns NULL if unknown
 * or if the class has no non-ManagedEntityID attributes. */
static inline const omci_class_attrs_t *omci_get_class_attrs(uint16_t class_id)
{
    int lo = 0, hi = OMCI_CLASS_ATTR_TABLE_COUNT - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        uint16_t v = omci_class_attr_table[mid].class_id;
        if (v == class_id) {
            return &omci_class_attr_table[mid];
        } else if (v < class_id) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return NULL;
}

#endif /* OMCI_ATTR_TABLE_H */
