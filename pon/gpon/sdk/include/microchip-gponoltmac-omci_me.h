/* SPDX-License-Identifier: MIT */
/*
 * microchip-gponoltmac-omci_me.h
 *
 * ITU-T G.988 OMCI Managed Entity / Attribute macro table.
 *
 * ---------------------------------------------------------------------
 * 32-bit attribute descriptor layout:
 *
 *   bits [31:16]  Managed Entity Class ID
 *   bits [15:11]  Attribute index (0..16)
 *   bit  [10]     READ access flag
 *   bit  [ 9]     WRITE access flag
 *   bit  [ 8]     SET-BY-CREATE access flag
 *   bit  [ 7]     TABLE attribute flag
 *   bits [ 6: 2]  Attribute size in bytes (0..30, 31 = variable/>=31 bytes)
 *   bits [ 1: 0]  Reserved (0)
 * ---------------------------------------------------------------------
 *
 * Copyright (C) 2026 Microchip Technology Inc. and its subsidiaries
 * Author: svc-fpga-sol <svc-fpga-sol@microchip.com>
 */

#ifndef OMCI_ME_H
#define OMCI_ME_H

#include <stdint.h>

/* ---- Bit-field positions & widths ------------------------------- */
#define OMCI_CLASSID_SHIFT        16U
#define OMCI_CLASSID_MASK         0xFFFFU

#define OMCI_ATTR_INDEX_SHIFT      11U
#define OMCI_ATTR_INDEX_MASK       0x1FU   /* 5 bits: 0..31 */

#define OMCI_ATTR_READ_BIT         10U
#define OMCI_ATTR_WRITE_BIT         9U
#define OMCI_ATTR_SETBYCREATE_BIT   8U
#define OMCI_ATTR_TABLE_BIT         7U

#define OMCI_ATTR_SIZE_SHIFT        2U
#define OMCI_ATTR_SIZE_MASK        0x1FU   /* 5 bits: 0..31 */
#define OMCI_ATTR_SIZE_VARIABLE    0x1FU   /* sentinel: variable or >=31 bytes */

#define OMCI_ATTR_READ_FLAG        (1U << OMCI_ATTR_READ_BIT)
#define OMCI_ATTR_WRITE_FLAG       (1U << OMCI_ATTR_WRITE_BIT)
#define OMCI_ATTR_SETBYCREATE_FLAG (1U << OMCI_ATTR_SETBYCREATE_BIT)
#define OMCI_ATTR_TABLE_FLAG       (1U << OMCI_ATTR_TABLE_BIT)

/* ---- Descriptor builder ------------------------------------------- */
/*
 * class_id : 16-bit OMCI Managed Entity class ID
 * index    : attribute index/number within the ME (0..16)
 * r,w,sbc  : 1/0 READ, WRITE, SET-BY-CREATE access flags
 * tbl      : 1/0 whether this is a table attribute
 * size     : attribute size in bytes (use OMCI_ATTR_SIZE_VARIABLE if >=31 or variable)
 */
#define OMCI_MAKE_ATTR(class_id, index, r, w, sbc, tbl, size)           \
    ((uint32_t)(((uint32_t)(class_id)  & OMCI_CLASSID_MASK)   << OMCI_CLASSID_SHIFT)   | \
                (((uint32_t)(index)    & OMCI_ATTR_INDEX_MASK) << OMCI_ATTR_INDEX_SHIFT) | \
                (((uint32_t)(r)   & 0x1U) << OMCI_ATTR_READ_BIT)       | \
                (((uint32_t)(w)   & 0x1U) << OMCI_ATTR_WRITE_BIT)      | \
                (((uint32_t)(sbc) & 0x1U) << OMCI_ATTR_SETBYCREATE_BIT)| \
                (((uint32_t)(tbl) & 0x1U) << OMCI_ATTR_TABLE_BIT)      | \
                (((uint32_t)(size) & OMCI_ATTR_SIZE_MASK) << OMCI_ATTR_SIZE_SHIFT))

/* ---- Decoder helper macros ----------------------------------------- */
#define OMCI_ATTR_GET_CLASSID(desc)   (((uint32_t)(desc) >> OMCI_CLASSID_SHIFT) & OMCI_CLASSID_MASK)
#define OMCI_ATTR_GET_INDEX(desc)     (((uint32_t)(desc) >> OMCI_ATTR_INDEX_SHIFT) & OMCI_ATTR_INDEX_MASK)
#define OMCI_ATTR_GET_READ(desc)      ((((uint32_t)(desc)) >> OMCI_ATTR_READ_BIT) & 0x1U)
#define OMCI_ATTR_GET_WRITE(desc)     ((((uint32_t)(desc)) >> OMCI_ATTR_WRITE_BIT) & 0x1U)
#define OMCI_ATTR_GET_SETBYCREATE(desc) ((((uint32_t)(desc)) >> OMCI_ATTR_SETBYCREATE_BIT) & 0x1U)
#define OMCI_ATTR_GET_TABLE(desc)     ((((uint32_t)(desc)) >> OMCI_ATTR_TABLE_BIT) & 0x1U)
#define OMCI_ATTR_GET_SIZE(desc)      (((uint32_t)(desc) >> OMCI_ATTR_SIZE_SHIFT) & OMCI_ATTR_SIZE_MASK)

/* ================================================================= */
/* Managed Entity Class IDs (16-bit)                                  */
/* ================================================================= */
#define OMCI_CLASSID_ONUDATA                                    ((uint16_t)0x0002)  /* OnuData */
#define OMCI_CLASSID_CARDHOLDER                                 ((uint16_t)0x0005)  /* Cardholder */
#define OMCI_CLASSID_CIRCUITPACK                                ((uint16_t)0x0006)  /* CircuitPack */
#define OMCI_CLASSID_SOFTWAREIMAGE                              ((uint16_t)0x0007)  /* SoftwareImage */
#define OMCI_CLASSID_PHYSICALPATHTERMINATIONPOINTETHERNETUNI    ((uint16_t)0x000b)  /* PhysicalPathTerminationPointEthernetUni */
#define OMCI_CLASSID_PHYSICALPATHTERMINATIONPOINTCESUNI         ((uint16_t)0x000c)  /* PhysicalPathTerminationPointCesUni */
#define OMCI_CLASSID_INTERWORKINGVCCTERMINATIONPOINT            ((uint16_t)0x000e)  /* InterworkingVccTerminationPoint */
#define OMCI_CLASSID_AAL5PROFILE                                ((uint16_t)0x0010)  /* Aal5Profile */
#define OMCI_CLASSID_AAL5PERFORMANCEMONITORINGHISTORYDATA       ((uint16_t)0x0012)  /* Aal5PerformanceMonitoringHistoryData */
#define OMCI_CLASSID_CESSERVICEPROFILE                          ((uint16_t)0x0015)  /* CesServiceProfile */
#define OMCI_CLASSID_ETHERNETPERFORMANCEMONITORINGHISTORYDATA   ((uint16_t)0x0018)  /* EthernetPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_MACBRIDGESERVICEPROFILE                    ((uint16_t)0x002d)  /* MacBridgeServiceProfile */
#define OMCI_CLASSID_MACBRIDGECONFIGURATIONDATA                 ((uint16_t)0x002e)  /* MacBridgeConfigurationData */
#define OMCI_CLASSID_MACBRIDGEPORTCONFIGURATIONDATA             ((uint16_t)0x002f)  /* MacBridgePortConfigurationData */
#define OMCI_CLASSID_MACBRIDGEPORTDESIGNATIONDATA               ((uint16_t)0x0030)  /* MacBridgePortDesignationData */
#define OMCI_CLASSID_MACBRIDGEPORTFILTERTABLEDATA               ((uint16_t)0x0031)  /* MacBridgePortFilterTableData */
#define OMCI_CLASSID_MACBRIDGEPORTBRIDGETABLEDATA               ((uint16_t)0x0032)  /* MacBridgePortBridgeTableData */
#define OMCI_CLASSID_MACBRIDGEPERFORMANCEMONITORINGHISTORYDATA  ((uint16_t)0x0033)  /* MacBridgePerformanceMonitoringHistoryData */
#define OMCI_CLASSID_MACBRIDGEPORTPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x0034)  /* MacBridgePortPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_PHYSICALPATHTERMINATIONPOINTPOTSUNI        ((uint16_t)0x0035)  /* PhysicalPathTerminationPointPotsUni */
#define OMCI_CLASSID_VOICESERVICEPROFILE                        ((uint16_t)0x003a)  /* VoiceServiceProfile */
#define OMCI_CLASSID_VPPERFORMANCEMONITORINGHISTORYDATA         ((uint16_t)0x003e)  /* VpPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_VLANTAGGINGOPERATIONCONFIGURATIONDATA      ((uint16_t)0x004e)  /* VlanTaggingOperationConfigurationData */
#define OMCI_CLASSID_MACBRIDGEPORTFILTERPREASSIGNTABLE          ((uint16_t)0x004f)  /* MacBridgePortFilterPreAssignTable */
#define OMCI_CLASSID_PHYSICALPATHTERMINATIONPOINTVIDEOUNI       ((uint16_t)0x0052)  /* PhysicalPathTerminationPointVideoUni */
#define OMCI_CLASSID_PHYSICALPATHTERMINATIONPOINTLCTUNI         ((uint16_t)0x0053)  /* PhysicalPathTerminationPointLctUni */
#define OMCI_CLASSID_VLANTAGGINGFILTERDATA                      ((uint16_t)0x0054)  /* VlanTaggingFilterData */
#define OMCI_CLASSID_ETHERNETPERFORMANCEMONITORINGHISTORYDATA2  ((uint16_t)0x0059)  /* EthernetPerformanceMonitoringHistoryData2 */
#define OMCI_CLASSID_PHYSICALPATHTERMINATIONPOINTVIDEOANI       ((uint16_t)0x005a)  /* PhysicalPathTerminationPointVideoAni */
#define OMCI_CLASSID_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1   ((uint16_t)0x0062)  /* PhysicalPathTerminationPointXdslUniPart1 */
#define OMCI_CLASSID_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART2   ((uint16_t)0x0063)  /* PhysicalPathTerminationPointXdslUniPart2 */
#define OMCI_CLASSID_XDSLLINEINVENTORYANDSTATUSDATAPART1        ((uint16_t)0x0064)  /* XdslLineInventoryAndStatusDataPart1 */
#define OMCI_CLASSID_XDSLLINEINVENTORYANDSTATUSDATAPART2        ((uint16_t)0x0065)  /* XdslLineInventoryAndStatusDataPart2 */
#define OMCI_CLASSID_XDSLCHANNELDOWNSTREAMSTATUSDATA            ((uint16_t)0x0066)  /* XdslChannelDownstreamStatusData */
#define OMCI_CLASSID_XDSLCHANNELUPSTREAMSTATUSDATA              ((uint16_t)0x0067)  /* XdslChannelUpstreamStatusData */
#define OMCI_CLASSID_XDSLLINECONFIGURATIONPROFILEPART2          ((uint16_t)0x0069)  /* XdslLineConfigurationProfilePart2 */
#define OMCI_CLASSID_XDSLLINECONFIGURATIONPROFILEPART3          ((uint16_t)0x006a)  /* XdslLineConfigurationProfilePart3 */
#define OMCI_CLASSID_XDSLCHANNELCONFIGURATIONPROFILE            ((uint16_t)0x006b)  /* XdslChannelConfigurationProfile */
#define OMCI_CLASSID_XDSLSUBCARRIERMASKINGDOWNSTREAMPROFILE     ((uint16_t)0x006c)  /* XdslSubcarrierMaskingDownstreamProfile */
#define OMCI_CLASSID_XDSLSUBCARRIERMASKINGUPSTREAMPROFILE       ((uint16_t)0x006d)  /* XdslSubcarrierMaskingUpstreamProfile */
#define OMCI_CLASSID_XDSLPSDMASKPROFILE                         ((uint16_t)0x006e)  /* XdslPsdMaskProfile */
#define OMCI_CLASSID_XDSLDOWNSTREAMRFIBANDSPROFILE              ((uint16_t)0x006f)  /* XdslDownstreamRfiBandsProfile */
#define OMCI_CLASSID_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA   ((uint16_t)0x0070)  /* XdslXtuCPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA   ((uint16_t)0x0071)  /* XdslXtuRPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_XDSLXTUCCHANNELPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x0072)  /* XdslXtuCChannelPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_XDSLXTURCHANNELPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x0073)  /* XdslXtuRChannelPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL ((uint16_t)0x0074)  /* TcAdaptorPerformanceMonitoringHistoryDataXdsl */
#define OMCI_CLASSID_IEEE8021PMAPPERSERVICEPROFILE              ((uint16_t)0x0082)  /* Ieee8021PMapperServiceProfile */
#define OMCI_CLASSID_OLTG                                       ((uint16_t)0x0083)  /* OltG */
#define OMCI_CLASSID_ONUPOWERSHEDDING                           ((uint16_t)0x0085)  /* OnuPowerShedding */
#define OMCI_CLASSID_IPHOSTCONFIGDATA                           ((uint16_t)0x0086)  /* IpHostConfigData */
#define OMCI_CLASSID_IPHOSTPERFORMANCEMONITORINGHISTORYDATA     ((uint16_t)0x0087)  /* IpHostPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_TCPUDPCONFIGDATA                           ((uint16_t)0x0088)  /* TcpUdpConfigData */
#define OMCI_CLASSID_NETWORKADDRESS                             ((uint16_t)0x0089)  /* NetworkAddress */
#define OMCI_CLASSID_VOIPCONFIGDATA                             ((uint16_t)0x008a)  /* VoipConfigData */
#define OMCI_CLASSID_VOIPVOICECTP                               ((uint16_t)0x008b)  /* VoipVoiceCtp */
#define OMCI_CLASSID_CALLCONTROLPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x008c)  /* CallControlPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_VOIPLINESTATUS                             ((uint16_t)0x008d)  /* VoipLineStatus */
#define OMCI_CLASSID_VOIPMEDIAPROFILE                           ((uint16_t)0x008e)  /* VoipMediaProfile */
#define OMCI_CLASSID_RTPPROFILEDATA                             ((uint16_t)0x008f)  /* RtpProfileData */
#define OMCI_CLASSID_RTPPERFORMANCEMONITORINGHISTORYDATA        ((uint16_t)0x0090)  /* RtpPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_NETWORKDIALPLANTABLE                       ((uint16_t)0x0091)  /* NetworkDialPlanTable */
#define OMCI_CLASSID_VOIPAPPLICATIONSERVICEPROFILE              ((uint16_t)0x0092)  /* VoipApplicationServiceProfile */
#define OMCI_CLASSID_VOIPFEATUREACCESSCODES                     ((uint16_t)0x0093)  /* VoipFeatureAccessCodes */
#define OMCI_CLASSID_AUTHENTICATIONSECURITYMETHOD               ((uint16_t)0x0094)  /* AuthenticationSecurityMethod */
#define OMCI_CLASSID_SIPCONFIGPORTAL                            ((uint16_t)0x0095)  /* SipConfigPortal */
#define OMCI_CLASSID_SIPAGENTCONFIGDATA                         ((uint16_t)0x0096)  /* SipAgentConfigData */
#define OMCI_CLASSID_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA   ((uint16_t)0x0097)  /* SipAgentPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_SIPCALLINITIATIONPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x0098)  /* SipCallInitiationPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_SIPUSERDATA                                ((uint16_t)0x0099)  /* SipUserData */
#define OMCI_CLASSID_MGCCONFIGPORTAL                            ((uint16_t)0x009a)  /* MgcConfigPortal */
#define OMCI_CLASSID_MGCCONFIGDATA                              ((uint16_t)0x009b)  /* MgcConfigData */
#define OMCI_CLASSID_MGCPERFORMANCEMONITORINGHISTORYDATA        ((uint16_t)0x009c)  /* MgcPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_LARGESTRING                                ((uint16_t)0x009d)  /* LargeString */
#define OMCI_CLASSID_ONUREMOTEDEBUG                             ((uint16_t)0x009e)  /* OnuRemoteDebug */
#define OMCI_CLASSID_EQUIPMENTEXTENSIONPACKAGE                  ((uint16_t)0x00a0)  /* EquipmentExtensionPackage */
#define OMCI_CLASSID_PHYSICALPATHTERMINATIONPOINTMOCAUNI        ((uint16_t)0x00a2)  /* PhysicalPathTerminationPointMocaUni */
#define OMCI_CLASSID_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x00a3)  /* MocaEthernetPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_MOCAINTERFACEPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x00a4)  /* MocaInterfacePerformanceMonitoringHistoryData */
#define OMCI_CLASSID_VDSL2LINECONFIGURATIONEXTENSIONS           ((uint16_t)0x00a5)  /* Vdsl2LineConfigurationExtensions */
#define OMCI_CLASSID_VDSL2LINEINVENTORYANDSTATUSDATAPART1       ((uint16_t)0x00a8)  /* Vdsl2LineInventoryAndStatusDataPart1 */
#define OMCI_CLASSID_VDSL2LINEINVENTORYANDSTATUSDATAPART2       ((uint16_t)0x00a9)  /* Vdsl2LineInventoryAndStatusDataPart2 */
#define OMCI_CLASSID_VDSL2LINEINVENTORYANDSTATUSDATAPART3       ((uint16_t)0x00aa)  /* Vdsl2LineInventoryAndStatusDataPart3 */
#define OMCI_CLASSID_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA ((uint16_t)0x00ab)  /* ExtendedVlanTaggingOperationConfigurationData */
#define OMCI_CLASSID_ONUG                                       ((uint16_t)0x0100)  /* OnuG */
#define OMCI_CLASSID_ONU2G                                      ((uint16_t)0x0101)  /* Onu2G */
#define OMCI_CLASSID_TCONT                                      ((uint16_t)0x0106)  /* TCont */
#define OMCI_CLASSID_ANIG                                       ((uint16_t)0x0107)  /* AniG */
#define OMCI_CLASSID_UNIG                                       ((uint16_t)0x0108)  /* UniG */
#define OMCI_CLASSID_GEMINTERWORKINGTERMINATIONPOINT            ((uint16_t)0x010a)  /* GemInterworkingTerminationPoint */
#define OMCI_CLASSID_GEMPORTNETWORKCTP                          ((uint16_t)0x010c)  /* GemPortNetworkCtp */
#define OMCI_CLASSID_VPNETWORKCTP                               ((uint16_t)0x010d)  /* VpNetworkCtp */
#define OMCI_CLASSID_GALETHERNETPROFILE                         ((uint16_t)0x0110)  /* GalEthernetProfile */
#define OMCI_CLASSID_THRESHOLDDATA1                             ((uint16_t)0x0111)  /* ThresholdData1 */
#define OMCI_CLASSID_THRESHOLDDATA2                             ((uint16_t)0x0112)  /* ThresholdData2 */
#define OMCI_CLASSID_GALETHERNETPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x0114)  /* GalEthernetPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_PRIORITYQUEUE                              ((uint16_t)0x0115)  /* PriorityQueue */
#define OMCI_CLASSID_TRAFFICSCHEDULER                           ((uint16_t)0x0116)  /* TrafficScheduler */
#define OMCI_CLASSID_TRAFFICDESCRIPTOR                          ((uint16_t)0x0118)  /* TrafficDescriptor */
#define OMCI_CLASSID_MULTICASTGEMINTERWORKINGTERMINATIONPOINT   ((uint16_t)0x0119)  /* MulticastGemInterworkingTerminationPoint */
#define OMCI_CLASSID_PSEUDOWIRETERMINATIONPOINT                 ((uint16_t)0x011a)  /* PseudowireTerminationPoint */
#define OMCI_CLASSID_RTPPSEUDOWIREPARAMETERS                    ((uint16_t)0x011b)  /* RtpPseudowireParameters */
#define OMCI_CLASSID_PSEUDOWIREMAINTENANCEPROFILE               ((uint16_t)0x011c)  /* PseudowireMaintenanceProfile */
#define OMCI_CLASSID_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x011d)  /* PseudowirePerformanceMonitoringHistoryData */
#define OMCI_CLASSID_ETHERNETFLOWTERMINATIONPOINT               ((uint16_t)0x011e)  /* EthernetFlowTerminationPoint */
#define OMCI_CLASSID_DOT1XPORTEXTENSIONPACKAGE                  ((uint16_t)0x0122)  /* Dot1XPortExtensionPackage */
#define OMCI_CLASSID_DOT1XCONFIGURATIONPROFILE                  ((uint16_t)0x0123)  /* Dot1XConfigurationProfile */
#define OMCI_CLASSID_DOT1XPERFORMANCEMONITORINGHISTORYDATA      ((uint16_t)0x0124)  /* Dot1XPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_RADIUSPERFORMANCEMONITORINGHISTORYDATA     ((uint16_t)0x0125)  /* RadiusPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3  ((uint16_t)0x0128)  /* EthernetPerformanceMonitoringHistoryData3 */
#define OMCI_CLASSID_DOT1RATELIMITER                            ((uint16_t)0x012a)  /* Dot1RateLimiter */
#define OMCI_CLASSID_DOT1AGMAINTENANCEDOMAIN                    ((uint16_t)0x012b)  /* Dot1AgMaintenanceDomain */
#define OMCI_CLASSID_DOT1AGMAINTENANCEASSOCIATION               ((uint16_t)0x012c)  /* Dot1AgMaintenanceAssociation */
#define OMCI_CLASSID_DOT1AGDEFAULTMDLEVEL                       ((uint16_t)0x012d)  /* Dot1AgDefaultMdLevel */
#define OMCI_CLASSID_DOT1AGMEP                                  ((uint16_t)0x012e)  /* Dot1AgMep */
#define OMCI_CLASSID_DOT1AGCFMSTACK                             ((uint16_t)0x0131)  /* Dot1AgCfmStack */
#define OMCI_CLASSID_DOT1AGCHASSISMANAGEMENTINFO                ((uint16_t)0x0132)  /* Dot1AgChassisManagementInfo */
#define OMCI_CLASSID_OCTETSTRING                                ((uint16_t)0x0133)  /* OctetString */
#define OMCI_CLASSID_GENERALPURPOSEBUFFER                       ((uint16_t)0x0134)  /* GeneralPurposeBuffer */
#define OMCI_CLASSID_MULTICASTOPERATIONSPROFILE                 ((uint16_t)0x0135)  /* MulticastOperationsProfile */
#define OMCI_CLASSID_MULTICASTSUBSCRIBERCONFIGINFO              ((uint16_t)0x0136)  /* MulticastSubscriberConfigInfo */
#define OMCI_CLASSID_MULTICASTSUBSCRIBERMONITOR                 ((uint16_t)0x0137)  /* MulticastSubscriberMonitor */
#define OMCI_CLASSID_FECPERFORMANCEMONITORINGHISTORYDATA        ((uint16_t)0x0138)  /* FecPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_REANIG                                     ((uint16_t)0x0139)  /* ReAniG */
#define OMCI_CLASSID_PHYSICALPATHTERMINATIONPOINTREUNI          ((uint16_t)0x013a)  /* PhysicalPathTerminationPointReUni */
#define OMCI_CLASSID_REUPSTREAMAMPLIFIER                        ((uint16_t)0x013b)  /* ReUpstreamAmplifier */
#define OMCI_CLASSID_REDOWNSTREAMAMPLIFIER                      ((uint16_t)0x013c)  /* ReDownstreamAmplifier */
#define OMCI_CLASSID_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM ((uint16_t)0x0141)  /* EthernetFramePerformanceMonitoringHistoryDataDownstream */
#define OMCI_CLASSID_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM ((uint16_t)0x0142)  /* EthernetFramePerformanceMonitoringHistoryDataUpstream */
#define OMCI_CLASSID_VDSL2LINECONFIGURATIONEXTENSIONS2          ((uint16_t)0x0143)  /* Vdsl2LineConfigurationExtensions2 */
#define OMCI_CLASSID_XDSLIMPULSENOISEMONITORPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x0144)  /* XdslImpulseNoiseMonitorPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_XDSLLINEINVENTORYANDSTATUSDATAPART5        ((uint16_t)0x0145)  /* XdslLineInventoryAndStatusDataPart5 */
#define OMCI_CLASSID_RECOMMONAMPLIFIERPARAMETERS                ((uint16_t)0x0148)  /* ReCommonAmplifierParameters */
#define OMCI_CLASSID_VIRTUALETHERNETINTERFACEPOINT              ((uint16_t)0x0149)  /* VirtualEthernetInterfacePoint */
#define OMCI_CLASSID_ENHANCEDSECURITYCONTROL                    ((uint16_t)0x014c)  /* EnhancedSecurityControl */
#define OMCI_CLASSID_MPLSPSEUDOWIRETERMINATIONPOINT             ((uint16_t)0x014d)  /* MplsPseudowireTerminationPoint */
#define OMCI_CLASSID_ETHERNETFRAMEEXTENDEDPM                    ((uint16_t)0x014e)  /* EthernetFrameExtendedPm */
#define OMCI_CLASSID_SNMPCONFIGURATIONDATA                      ((uint16_t)0x014f)  /* SnmpConfigurationData */
#define OMCI_CLASSID_ONUDYNAMICPOWERMANAGEMENTCONTROL           ((uint16_t)0x0150)  /* OnuDynamicPowerManagementControl */
#define OMCI_CLASSID_PWATMCONFIGURATIONDATA                     ((uint16_t)0x0151)  /* PwAtmConfigurationData */
#define OMCI_CLASSID_PWATMPERFORMANCEMONITORINGHISTORYDATA      ((uint16_t)0x0152)  /* PwAtmPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_PWETHERNETCONFIGURATIONDATA                ((uint16_t)0x0153)  /* PwEthernetConfigurationData */
#define OMCI_CLASSID_BBFTR069MANAGEMENTSERVER                   ((uint16_t)0x0154)  /* BbfTr069ManagementServer */
#define OMCI_CLASSID_GEMPORTNETWORKCTPPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x0155)  /* GemPortNetworkCtpPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_TCPUDPPERFORMANCEMONITORINGHISTORYDATA     ((uint16_t)0x0156)  /* TcpUdpPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_ENERGYCONSUMPTIONPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x0157)  /* EnergyConsumptionPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_XGPONTCPERFORMANCEMONITORINGHISTORYDATA    ((uint16_t)0x0158)  /* XgPonTcPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x0159)  /* XgPonDownstreamManagementPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_XGPONUPSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x015a)  /* XgPonUpstreamManagementPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_MACBRIDGEPORTICMPV6PROCESSPREASSIGNTABLE   ((uint16_t)0x015c)  /* MacBridgePortIcmpv6ProcessPreAssignTable */
#define OMCI_CLASSID_ETHERNETPSEUDOWIREPARAMETERS               ((uint16_t)0x0190)  /* EthernetPseudowireParameters */
#define OMCI_CLASSID_EPONDOWNSTREAMPERFORMANCEMONITORINGCONFIGURATION ((uint16_t)0x0196)  /* EponDownstreamPerformanceMonitoringConfiguration */
#define OMCI_CLASSID_SIPAGENTCONFIGDATA2                        ((uint16_t)0x0197)  /* SipAgentConfigData2 */
#define OMCI_CLASSID_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATAPART2 ((uint16_t)0x0198)  /* XdslXtuCPerformanceMonitoringHistoryDataPart2 */
#define OMCI_CLASSID_VDSL2LINECONFIGURATIONEXTENSIONS3          ((uint16_t)0x019a)  /* Vdsl2LineConfigurationExtensions3 */
#define OMCI_CLASSID_XDSLCHANNELCONFIGURATIONPROFILEPART2       ((uint16_t)0x019c)  /* XdslChannelConfigurationProfilePart2 */
#define OMCI_CLASSID_XTUDATAGATHERINGCONFIGURATION              ((uint16_t)0x019d)  /* XtuDataGatheringConfiguration */
#define OMCI_CLASSID_XDSLLINEINVENTORYANDSTATUSDATAPART8        ((uint16_t)0x019e)  /* XdslLineInventoryAndStatusDataPart8 */
#define OMCI_CLASSID_VDSL2LINEINVENTORYANDSTATUSDATAPART4       ((uint16_t)0x019f)  /* Vdsl2LineInventoryAndStatusDataPart4 */
#define OMCI_CLASSID_EFMBONDINGGROUP                            ((uint16_t)0x01a2)  /* EfmBondingGroup */
#define OMCI_CLASSID_EFMBONDINGLINK                             ((uint16_t)0x01a3)  /* EfmBondingLink */
#define OMCI_CLASSID_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x01a4)  /* EfmBondingGroupPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2 ((uint16_t)0x01a5)  /* EfmBondingGroupPerformanceMonitoringHistoryDataPart2 */
#define OMCI_CLASSID_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x01a6)  /* EfmBondingLinkPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x01a7)  /* EfmBondingPortPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2 ((uint16_t)0x01a8)  /* EfmBondingPortPerformanceMonitoringHistoryDataPart2 */
#define OMCI_CLASSID_ETHERNETFRAMEEXTENDEDPM64BIT               ((uint16_t)0x01a9)  /* EthernetFrameExtendedPm64Bit */
#define OMCI_CLASSID_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART3   ((uint16_t)0x01ab)  /* PhysicalPathTerminationPointXdslUniPart3 */
#define OMCI_CLASSID_FASTCHANNELCONFIGURATIONPROFILE            ((uint16_t)0x01b0)  /* FastChannelConfigurationProfile */
#define OMCI_CLASSID_FASTDATAPATHCONFIGURATIONPROFILE           ((uint16_t)0x01b1)  /* FastDataPathConfigurationProfile */
#define OMCI_CLASSID_FASTVECTORINGLINECONFIGURATIONEXTENSIONS   ((uint16_t)0x01b2)  /* FastVectoringLineConfigurationExtensions */
#define OMCI_CLASSID_FASTLINEINVENTORYANDSTATUSDATAPART2        ((uint16_t)0x01b4)  /* FastLineInventoryAndStatusDataPart2 */
#define OMCI_CLASSID_FASTXTUCPERFORMANCEMONITORINGHISTORYDATA   ((uint16_t)0x01b5)  /* FastXtuCPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_FASTXTURPERFORMANCEMONITORINGHISTORYDATA   ((uint16_t)0x01b6)  /* FastXtuRPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_TIMESTATUSMESSAGE                          ((uint16_t)0x01b8)  /* TimeStatusMessage */
#define OMCI_CLASSID_ONU3G                                      ((uint16_t)0x01b9)  /* Onu3G */
#define OMCI_CLASSID_TWDMCHANNELMANAGEDENTITY                   ((uint16_t)0x01bb)  /* TwdmChannelManagedEntity */
#define OMCI_CLASSID_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x01bc)  /* TwdmChannelPhyLodsPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x01bd)  /* TwdmChannelXgemPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART1 ((uint16_t)0x01be)  /* TwdmChannelPloamPerformanceMonitoringHistoryDataPart1 */
#define OMCI_CLASSID_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2 ((uint16_t)0x01bf)  /* TwdmChannelPloamPerformanceMonitoringHistoryDataPart2 */
#define OMCI_CLASSID_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3 ((uint16_t)0x01c0)  /* TwdmChannelPloamPerformanceMonitoringHistoryDataPart3 */
#define OMCI_CLASSID_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1 ((uint16_t)0x01c1)  /* TwdmChannelTuningPerformanceMonitoringHistoryDataPart1 */
#define OMCI_CLASSID_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2 ((uint16_t)0x01c2)  /* TwdmChannelTuningPerformanceMonitoringHistoryDataPart2 */
#define OMCI_CLASSID_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3 ((uint16_t)0x01c3)  /* TwdmChannelTuningPerformanceMonitoringHistoryDataPart3 */
#define OMCI_CLASSID_TWDMCHANNELOMCIPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x01c4)  /* TwdmChannelOmciPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_ENHANCEDFECPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x01c5)  /* EnhancedFecPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA ((uint16_t)0x01c6)  /* EnhancedTcPerformanceMonitoringHistoryData */
#define OMCI_CLASSID_ONUMANUFACTURINGDATA                       ((uint16_t)0x01c8)  /* OnuManufacturingData */
#define OMCI_CLASSID_ONUTIMECONFIGURATION                       ((uint16_t)0x01c9)  /* OnuTimeConfiguration */

/* ================================================================= */
/* Attribute descriptors (32-bit): OMCI_ATTR_<ME>_<ATTRIBUTE>         */
/* ================================================================= */
/* --- OnuData (class ID 2 / 0x0002) --- */
#define OMCI_ATTR_ONUDATA_MANAGEDENTITYID                                      OMCI_MAKE_ATTR(0x0002, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONUDATA_MIBDATASYNC                                          OMCI_MAKE_ATTR(0x0002, 1, 1, 1, 0, 0, 1)

/* --- Cardholder (class ID 5 / 0x0005) --- */
#define OMCI_ATTR_CARDHOLDER_MANAGEDENTITYID                                   OMCI_MAKE_ATTR(0x0005, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_CARDHOLDER_ACTUALPLUGINUNITTYPE                              OMCI_MAKE_ATTR(0x0005, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_CARDHOLDER_EXPECTEDPLUGINUNITTYPE                            OMCI_MAKE_ATTR(0x0005, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_CARDHOLDER_EXPECTEDPORTCOUNT                                 OMCI_MAKE_ATTR(0x0005, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_CARDHOLDER_EXPECTEDEQUIPMENTID                               OMCI_MAKE_ATTR(0x0005, 4, 1, 1, 0, 0, 20)
#define OMCI_ATTR_CARDHOLDER_ACTUALEQUIPMENTID                                 OMCI_MAKE_ATTR(0x0005, 5, 1, 0, 0, 0, 20)
#define OMCI_ATTR_CARDHOLDER_PROTECTIONPROFILEPOINTER                          OMCI_MAKE_ATTR(0x0005, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_CARDHOLDER_INVOKEPROTECTIONSWITCH                            OMCI_MAKE_ATTR(0x0005, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_CARDHOLDER_ALARMREPORTINGCONTROL                             OMCI_MAKE_ATTR(0x0005, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_CARDHOLDER_ARCINTERVAL                                       OMCI_MAKE_ATTR(0x0005, 9, 1, 1, 0, 0, 1)

/* --- CircuitPack (class ID 6 / 0x0006) --- */
#define OMCI_ATTR_CIRCUITPACK_MANAGEDENTITYID                                  OMCI_MAKE_ATTR(0x0006, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_CIRCUITPACK_TYPE                                             OMCI_MAKE_ATTR(0x0006, 1, 1, 0, 1, 0, 1)
#define OMCI_ATTR_CIRCUITPACK_NUMBEROFPORTS                                    OMCI_MAKE_ATTR(0x0006, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_CIRCUITPACK_SERIALNUMBER                                     OMCI_MAKE_ATTR(0x0006, 3, 1, 0, 0, 0, 8)
#define OMCI_ATTR_CIRCUITPACK_VERSION                                          OMCI_MAKE_ATTR(0x0006, 4, 1, 0, 0, 0, 14)
#define OMCI_ATTR_CIRCUITPACK_VENDORID                                         OMCI_MAKE_ATTR(0x0006, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_CIRCUITPACK_ADMINISTRATIVESTATE                              OMCI_MAKE_ATTR(0x0006, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_CIRCUITPACK_OPERATIONALSTATE                                 OMCI_MAKE_ATTR(0x0006, 7, 1, 0, 0, 0, 1)
#define OMCI_ATTR_CIRCUITPACK_BRIDGEDORIPIND                                   OMCI_MAKE_ATTR(0x0006, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_CIRCUITPACK_EQUIPMENTID                                      OMCI_MAKE_ATTR(0x0006, 9, 1, 0, 0, 0, 20)
#define OMCI_ATTR_CIRCUITPACK_CARDCONFIGURATION                                OMCI_MAKE_ATTR(0x0006, 10, 1, 1, 1, 0, 1)
#define OMCI_ATTR_CIRCUITPACK_TOTALTCONTBUFFERNUMBER                           OMCI_MAKE_ATTR(0x0006, 11, 1, 0, 0, 0, 1)
#define OMCI_ATTR_CIRCUITPACK_TOTALPRIORITYQUEUENUMBER                         OMCI_MAKE_ATTR(0x0006, 12, 1, 0, 0, 0, 1)
#define OMCI_ATTR_CIRCUITPACK_TOTALTRAFFICSCHEDULERNUMBER                      OMCI_MAKE_ATTR(0x0006, 13, 1, 0, 0, 0, 1)
#define OMCI_ATTR_CIRCUITPACK_POWERSHEDOVERRIDE                                OMCI_MAKE_ATTR(0x0006, 14, 1, 1, 0, 0, 4)

/* --- SoftwareImage (class ID 7 / 0x0007) --- */
#define OMCI_ATTR_SOFTWAREIMAGE_MANAGEDENTITYID                                OMCI_MAKE_ATTR(0x0007, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_SOFTWAREIMAGE_VERSION                                        OMCI_MAKE_ATTR(0x0007, 1, 1, 0, 0, 0, 14)
#define OMCI_ATTR_SOFTWAREIMAGE_ISCOMMITTED                                    OMCI_MAKE_ATTR(0x0007, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_SOFTWAREIMAGE_ISACTIVE                                       OMCI_MAKE_ATTR(0x0007, 3, 1, 0, 0, 0, 1)
#define OMCI_ATTR_SOFTWAREIMAGE_ISVALID                                        OMCI_MAKE_ATTR(0x0007, 4, 1, 0, 0, 0, 1)
#define OMCI_ATTR_SOFTWAREIMAGE_PRODUCTCODE                                    OMCI_MAKE_ATTR(0x0007, 5, 1, 0, 0, 0, 25)
#define OMCI_ATTR_SOFTWAREIMAGE_IMAGEHASH                                      OMCI_MAKE_ATTR(0x0007, 6, 1, 0, 0, 0, 16)

/* --- PhysicalPathTerminationPointEthernetUni (class ID 11 / 0x000b) --- */
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_MANAGEDENTITYID      OMCI_MAKE_ATTR(0x000b, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_EXPECTEDTYPE         OMCI_MAKE_ATTR(0x000b, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_SENSEDTYPE           OMCI_MAKE_ATTR(0x000b, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_AUTODETECTIONCONFIGURATION OMCI_MAKE_ATTR(0x000b, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_ETHERNETLOOPBACKCONFIGURATION OMCI_MAKE_ATTR(0x000b, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_ADMINISTRATIVESTATE  OMCI_MAKE_ATTR(0x000b, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_OPERATIONALSTATE     OMCI_MAKE_ATTR(0x000b, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_CONFIGURATIONIND     OMCI_MAKE_ATTR(0x000b, 7, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_MAXFRAMESIZE         OMCI_MAKE_ATTR(0x000b, 8, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_DTEORDCEIND          OMCI_MAKE_ATTR(0x000b, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_PAUSETIME            OMCI_MAKE_ATTR(0x000b, 10, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_BRIDGEDORIPIND       OMCI_MAKE_ATTR(0x000b, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_ARC                  OMCI_MAKE_ATTR(0x000b, 12, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_ARCINTERVAL          OMCI_MAKE_ATTR(0x000b, 13, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_PPPOEFILTER          OMCI_MAKE_ATTR(0x000b, 14, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTETHERNETUNI_POWERCONTROL         OMCI_MAKE_ATTR(0x000b, 15, 1, 1, 0, 0, 1)

/* --- PhysicalPathTerminationPointCesUni (class ID 12 / 0x000c) --- */
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_MANAGEDENTITYID           OMCI_MAKE_ATTR(0x000c, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_EXPECTEDTYPE              OMCI_MAKE_ATTR(0x000c, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_SENSEDTYPE                OMCI_MAKE_ATTR(0x000c, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_CESLOOPBACKCONFIGURATION  OMCI_MAKE_ATTR(0x000c, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_ADMINISTRATIVESTATE       OMCI_MAKE_ATTR(0x000c, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_OPERATIONALSTATE          OMCI_MAKE_ATTR(0x000c, 5, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_FRAMING                   OMCI_MAKE_ATTR(0x000c, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_ENCODING                  OMCI_MAKE_ATTR(0x000c, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_LINELENGTH                OMCI_MAKE_ATTR(0x000c, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_DS1MODE                   OMCI_MAKE_ATTR(0x000c, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_ARC                       OMCI_MAKE_ATTR(0x000c, 10, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_ARCINTERVAL               OMCI_MAKE_ATTR(0x000c, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTCESUNI_LINETYPE                  OMCI_MAKE_ATTR(0x000c, 12, 1, 1, 0, 0, 1)

/* --- InterworkingVccTerminationPoint (class ID 14 / 0x000e) --- */
#define OMCI_ATTR_INTERWORKINGVCCTERMINATIONPOINT_MANAGEDENTITYID              OMCI_MAKE_ATTR(0x000e, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_INTERWORKINGVCCTERMINATIONPOINT_VCIVALUE                     OMCI_MAKE_ATTR(0x000e, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_INTERWORKINGVCCTERMINATIONPOINT_VPNETWORKCTPCONNECTIVITYPOINTER OMCI_MAKE_ATTR(0x000e, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_INTERWORKINGVCCTERMINATIONPOINT_DEPRECATED1                  OMCI_MAKE_ATTR(0x000e, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_INTERWORKINGVCCTERMINATIONPOINT_DEPRECATED2                  OMCI_MAKE_ATTR(0x000e, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_INTERWORKINGVCCTERMINATIONPOINT_AAL5PROFILEPOINTER           OMCI_MAKE_ATTR(0x000e, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_INTERWORKINGVCCTERMINATIONPOINT_DEPRECATED3                  OMCI_MAKE_ATTR(0x000e, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_INTERWORKINGVCCTERMINATIONPOINT_AALLOOPBACKCONFIGURATION     OMCI_MAKE_ATTR(0x000e, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_INTERWORKINGVCCTERMINATIONPOINT_PPTPCOUNTER                  OMCI_MAKE_ATTR(0x000e, 8, 1, 0, 0, 0, 1)
#define OMCI_ATTR_INTERWORKINGVCCTERMINATIONPOINT_OPERATIONALSTATE             OMCI_MAKE_ATTR(0x000e, 9, 1, 0, 0, 0, 1)

/* --- Aal5Profile (class ID 16 / 0x0010) --- */
#define OMCI_ATTR_AAL5PROFILE_MANAGEDENTITYID                                  OMCI_MAKE_ATTR(0x0010, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_AAL5PROFILE_MAXCPCSPDUSIZE                                   OMCI_MAKE_ATTR(0x0010, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_AAL5PROFILE_AALMODE                                          OMCI_MAKE_ATTR(0x0010, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_AAL5PROFILE_SSCSTYPE                                         OMCI_MAKE_ATTR(0x0010, 3, 1, 1, 1, 0, 1)

/* --- Aal5PerformanceMonitoringHistoryData (class ID 18 / 0x0012) --- */
#define OMCI_ATTR_AAL5PERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID         OMCI_MAKE_ATTR(0x0012, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_AAL5PERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME         OMCI_MAKE_ATTR(0x0012, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_AAL5PERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID       OMCI_MAKE_ATTR(0x0012, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_AAL5PERFORMANCEMONITORINGHISTORYDATA_SUMOFINVALIDCSFIELDERRORS OMCI_MAKE_ATTR(0x0012, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_AAL5PERFORMANCEMONITORINGHISTORYDATA_CRCVIOLATIONS           OMCI_MAKE_ATTR(0x0012, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_AAL5PERFORMANCEMONITORINGHISTORYDATA_REASSEMBLYTIMEREXPIRATIONS OMCI_MAKE_ATTR(0x0012, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_AAL5PERFORMANCEMONITORINGHISTORYDATA_BUFFEROVERFLOWS         OMCI_MAKE_ATTR(0x0012, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_AAL5PERFORMANCEMONITORINGHISTORYDATA_ENCAPPROTOCOLERRORS     OMCI_MAKE_ATTR(0x0012, 7, 1, 0, 0, 0, 4)

/* --- CesServiceProfile (class ID 21 / 0x0015) --- */
#define OMCI_ATTR_CESSERVICEPROFILE_MANAGEDENTITYID                            OMCI_MAKE_ATTR(0x0015, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_CESSERVICEPROFILE_CESBUFFEREDCDVTOLERANCE                    OMCI_MAKE_ATTR(0x0015, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_CESSERVICEPROFILE_CHANNELASSOCIATEDSIGNALLINGCAS             OMCI_MAKE_ATTR(0x0015, 2, 1, 1, 1, 0, 1)

/* --- EthernetPerformanceMonitoringHistoryData (class ID 24 / 0x0018) --- */
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x0018, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME     OMCI_MAKE_ATTR(0x0018, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID   OMCI_MAKE_ATTR(0x0018, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_FCSERRORS           OMCI_MAKE_ATTR(0x0018, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_EXCESSIVECOLLISIONCOUNTER OMCI_MAKE_ATTR(0x0018, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_LATECOLLISIONCOUNTER OMCI_MAKE_ATTR(0x0018, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_FRAMESTOOLONG       OMCI_MAKE_ATTR(0x0018, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_BUFFEROVERFLOWSONRECEIVE OMCI_MAKE_ATTR(0x0018, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_BUFFEROVERFLOWSONTRANSMIT OMCI_MAKE_ATTR(0x0018, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_SINGLECOLLISIONFRAMECOUNTER OMCI_MAKE_ATTR(0x0018, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_MULTIPLECOLLISIONSFRAMECOUNTER OMCI_MAKE_ATTR(0x0018, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_SQECOUNTER          OMCI_MAKE_ATTR(0x0018, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_DEFERREDTRANSMISSIONCOUNTER OMCI_MAKE_ATTR(0x0018, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_INTERNALMACTRANSMITERRORCOUNTER OMCI_MAKE_ATTR(0x0018, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_CARRIERSENSEERRORCOUNTER OMCI_MAKE_ATTR(0x0018, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_ALIGNMENTERRORCOUNTER OMCI_MAKE_ATTR(0x0018, 15, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA_INTERNALMACRECEIVEERRORCOUNTER OMCI_MAKE_ATTR(0x0018, 16, 1, 0, 0, 0, 4)

/* --- MacBridgeServiceProfile (class ID 45 / 0x002d) --- */
#define OMCI_ATTR_MACBRIDGESERVICEPROFILE_MANAGEDENTITYID                      OMCI_MAKE_ATTR(0x002d, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGESERVICEPROFILE_SPANNINGTREEIND                      OMCI_MAKE_ATTR(0x002d, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MACBRIDGESERVICEPROFILE_LEARNINGIND                          OMCI_MAKE_ATTR(0x002d, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MACBRIDGESERVICEPROFILE_PORTBRIDGINGIND                      OMCI_MAKE_ATTR(0x002d, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MACBRIDGESERVICEPROFILE_PRIORITY                             OMCI_MAKE_ATTR(0x002d, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGESERVICEPROFILE_MAXAGE                               OMCI_MAKE_ATTR(0x002d, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGESERVICEPROFILE_HELLOTIME                            OMCI_MAKE_ATTR(0x002d, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGESERVICEPROFILE_FORWARDDELAY                         OMCI_MAKE_ATTR(0x002d, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGESERVICEPROFILE_UNKNOWNMACADDRESSDISCARD             OMCI_MAKE_ATTR(0x002d, 8, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MACBRIDGESERVICEPROFILE_MACLEARNINGDEPTH                     OMCI_MAKE_ATTR(0x002d, 9, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MACBRIDGESERVICEPROFILE_DYNAMICFILTERINGAGEINGTIME           OMCI_MAKE_ATTR(0x002d, 10, 1, 1, 1, 0, 4)

/* --- MacBridgeConfigurationData (class ID 46 / 0x002e) --- */
#define OMCI_ATTR_MACBRIDGECONFIGURATIONDATA_MANAGEDENTITYID                   OMCI_MAKE_ATTR(0x002e, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_MACBRIDGECONFIGURATIONDATA_BRIDGEMACADDRESS                  OMCI_MAKE_ATTR(0x002e, 1, 1, 0, 0, 0, 6)
#define OMCI_ATTR_MACBRIDGECONFIGURATIONDATA_BRIDGEPRIORITY                    OMCI_MAKE_ATTR(0x002e, 2, 1, 0, 0, 0, 2)
#define OMCI_ATTR_MACBRIDGECONFIGURATIONDATA_DESIGNATEDROOT                    OMCI_MAKE_ATTR(0x002e, 3, 1, 0, 0, 0, 8)
#define OMCI_ATTR_MACBRIDGECONFIGURATIONDATA_ROOTPATHCOST                      OMCI_MAKE_ATTR(0x002e, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MACBRIDGECONFIGURATIONDATA_BRIDGEPORTCOUNT                   OMCI_MAKE_ATTR(0x002e, 5, 1, 0, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGECONFIGURATIONDATA_ROOTPORTNUM                       OMCI_MAKE_ATTR(0x002e, 6, 1, 0, 0, 0, 2)
#define OMCI_ATTR_MACBRIDGECONFIGURATIONDATA_HELLOTIME                         OMCI_MAKE_ATTR(0x002e, 7, 1, 0, 0, 0, 2)
#define OMCI_ATTR_MACBRIDGECONFIGURATIONDATA_FORWARDDELAY                      OMCI_MAKE_ATTR(0x002e, 8, 1, 0, 0, 0, 2)

/* --- MacBridgePortConfigurationData (class ID 47 / 0x002f) --- */
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_MANAGEDENTITYID               OMCI_MAKE_ATTR(0x002f, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_BRIDGEIDPOINTER               OMCI_MAKE_ATTR(0x002f, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_PORTNUM                       OMCI_MAKE_ATTR(0x002f, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_TPTYPE                        OMCI_MAKE_ATTR(0x002f, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_TPPOINTER                     OMCI_MAKE_ATTR(0x002f, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_PORTPRIORITY                  OMCI_MAKE_ATTR(0x002f, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_PORTPATHCOST                  OMCI_MAKE_ATTR(0x002f, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_PORTSPANNINGTREEIND           OMCI_MAKE_ATTR(0x002f, 7, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_DEPRECATED1                   OMCI_MAKE_ATTR(0x002f, 8, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_DEPRECATED2                   OMCI_MAKE_ATTR(0x002f, 9, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_PORTMACADDRESS                OMCI_MAKE_ATTR(0x002f, 10, 1, 0, 0, 0, 6)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_OUTBOUNDTDPOINTER             OMCI_MAKE_ATTR(0x002f, 11, 1, 1, 0, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_INBOUNDTDPOINTER              OMCI_MAKE_ATTR(0x002f, 12, 1, 1, 0, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_MACLEARNINGDEPTH              OMCI_MAKE_ATTR(0x002f, 13, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTCONFIGURATIONDATA_LASPIDPOINTER                 OMCI_MAKE_ATTR(0x002f, 14, 1, 1, 1, 0, 2)

/* --- MacBridgePortDesignationData (class ID 48 / 0x0030) --- */
#define OMCI_ATTR_MACBRIDGEPORTDESIGNATIONDATA_MANAGEDENTITYID                 OMCI_MAKE_ATTR(0x0030, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTDESIGNATIONDATA_DESIGNATEDBRIDGEROOTCOSTPORT    OMCI_MAKE_ATTR(0x0030, 1, 1, 0, 0, 0, 24)
#define OMCI_ATTR_MACBRIDGEPORTDESIGNATIONDATA_PORTSTATE                       OMCI_MAKE_ATTR(0x0030, 2, 1, 0, 0, 0, 1)

/* --- MacBridgePortFilterTableData (class ID 49 / 0x0031) --- */
#define OMCI_ATTR_MACBRIDGEPORTFILTERTABLEDATA_MANAGEDENTITYID                 OMCI_MAKE_ATTR(0x0031, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTFILTERTABLEDATA_MACFILTERTABLE                  OMCI_MAKE_ATTR(0x0031, 1, 1, 1, 0, 1, 8)

/* --- MacBridgePortBridgeTableData (class ID 50 / 0x0032) --- */
#define OMCI_ATTR_MACBRIDGEPORTBRIDGETABLEDATA_MANAGEDENTITYID                 OMCI_MAKE_ATTR(0x0032, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTBRIDGETABLEDATA_BRIDGETABLE                     OMCI_MAKE_ATTR(0x0032, 1, 1, 0, 0, 1, 8)

/* --- MacBridgePerformanceMonitoringHistoryData (class ID 51 / 0x0033) --- */
#define OMCI_ATTR_MACBRIDGEPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID    OMCI_MAKE_ATTR(0x0033, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGEPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME    OMCI_MAKE_ATTR(0x0033, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID  OMCI_MAKE_ATTR(0x0033, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGEPERFORMANCEMONITORINGHISTORYDATA_BRIDGELEARNINGENTRYDISCARDCOUNT OMCI_MAKE_ATTR(0x0033, 3, 1, 0, 0, 0, 4)

/* --- MacBridgePortPerformanceMonitoringHistoryData (class ID 52 / 0x0034) --- */
#define OMCI_ATTR_MACBRIDGEPORTPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0034, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x0034, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0034, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTPERFORMANCEMONITORINGHISTORYDATA_FORWARDEDFRAMECOUNTER OMCI_MAKE_ATTR(0x0034, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MACBRIDGEPORTPERFORMANCEMONITORINGHISTORYDATA_DELAYEXCEEDEDDISCARDCOUNTER OMCI_MAKE_ATTR(0x0034, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MACBRIDGEPORTPERFORMANCEMONITORINGHISTORYDATA_MAXIMUMTRANSMISSIONUNITMTUEXCEEDEDDISCARDCOUNTER OMCI_MAKE_ATTR(0x0034, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MACBRIDGEPORTPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDFRAMECOUNTER OMCI_MAKE_ATTR(0x0034, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MACBRIDGEPORTPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDANDDISCARDEDCOUNTER OMCI_MAKE_ATTR(0x0034, 7, 1, 0, 0, 0, 4)

/* --- PhysicalPathTerminationPointPotsUni (class ID 53 / 0x0035) --- */
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_MANAGEDENTITYID          OMCI_MAKE_ATTR(0x0035, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_ADMINISTRATIVESTATE      OMCI_MAKE_ATTR(0x0035, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_DEPRECATED               OMCI_MAKE_ATTR(0x0035, 2, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_ARC                      OMCI_MAKE_ATTR(0x0035, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_ARCINTERVAL              OMCI_MAKE_ATTR(0x0035, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_IMPEDANCE                OMCI_MAKE_ATTR(0x0035, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_TRANSMISSIONPATH         OMCI_MAKE_ATTR(0x0035, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_RXGAIN                   OMCI_MAKE_ATTR(0x0035, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_TXGAIN                   OMCI_MAKE_ATTR(0x0035, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_OPERATIONALSTATE         OMCI_MAKE_ATTR(0x0035, 9, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_HOOKSTATE                OMCI_MAKE_ATTR(0x0035, 10, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_POTSHOLDOVERTIME         OMCI_MAKE_ATTR(0x0035, 11, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_NOMINALFEEDVOLTAGE       OMCI_MAKE_ATTR(0x0035, 12, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTPOTSUNI_LOSSOFSOFTSWITCH         OMCI_MAKE_ATTR(0x0035, 13, 1, 1, 0, 0, 1)

/* --- VoiceServiceProfile (class ID 58 / 0x003a) --- */
#define OMCI_ATTR_VOICESERVICEPROFILE_MANAGEDENTITYID                          OMCI_MAKE_ATTR(0x003a, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_VOICESERVICEPROFILE_ANNOUNCEMENTTYPE                         OMCI_MAKE_ATTR(0x003a, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOICESERVICEPROFILE_JITTERTARGET                             OMCI_MAKE_ATTR(0x003a, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOICESERVICEPROFILE_JITTERBUFFERMAX                          OMCI_MAKE_ATTR(0x003a, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOICESERVICEPROFILE_ECHOCANCELIND                            OMCI_MAKE_ATTR(0x003a, 4, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOICESERVICEPROFILE_PSTNPROTOCOLVARIANT                      OMCI_MAKE_ATTR(0x003a, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOICESERVICEPROFILE_DTMFDIGITLEVELS                          OMCI_MAKE_ATTR(0x003a, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOICESERVICEPROFILE_DTMFDIGITDURATION                        OMCI_MAKE_ATTR(0x003a, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOICESERVICEPROFILE_HOOKFLASHMINIMUMTIME                     OMCI_MAKE_ATTR(0x003a, 8, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOICESERVICEPROFILE_HOOKFLASHMAXIMUMTIME                     OMCI_MAKE_ATTR(0x003a, 9, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOICESERVICEPROFILE_TONEPATTERNTABLE                         OMCI_MAKE_ATTR(0x003a, 10, 1, 1, 0, 1, 20)
#define OMCI_ATTR_VOICESERVICEPROFILE_TONEEVENTTABLE                           OMCI_MAKE_ATTR(0x003a, 11, 1, 1, 0, 1, 7)
#define OMCI_ATTR_VOICESERVICEPROFILE_RINGINGPATTERNTABLE                      OMCI_MAKE_ATTR(0x003a, 12, 1, 1, 0, 1, 5)
#define OMCI_ATTR_VOICESERVICEPROFILE_RINGINGEVENTTABLE                        OMCI_MAKE_ATTR(0x003a, 13, 1, 1, 0, 1, 7)
#define OMCI_ATTR_VOICESERVICEPROFILE_NETWORKSPECIFICEXTENSIONSPOINTER         OMCI_MAKE_ATTR(0x003a, 14, 1, 1, 1, 0, 2)

/* --- VpPerformanceMonitoringHistoryData (class ID 62 / 0x003e) --- */
#define OMCI_ATTR_VPPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID           OMCI_MAKE_ATTR(0x003e, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_VPPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME           OMCI_MAKE_ATTR(0x003e, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VPPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID         OMCI_MAKE_ATTR(0x003e, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VPPERFORMANCEMONITORINGHISTORYDATA_LOSTC01CELLS              OMCI_MAKE_ATTR(0x003e, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VPPERFORMANCEMONITORINGHISTORYDATA_LOSTC0CELLS               OMCI_MAKE_ATTR(0x003e, 4, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VPPERFORMANCEMONITORINGHISTORYDATA_MISINSERTEDCELLS          OMCI_MAKE_ATTR(0x003e, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VPPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDC01CELLS       OMCI_MAKE_ATTR(0x003e, 6, 1, 0, 0, 0, 5)
#define OMCI_ATTR_VPPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDC0CELLS        OMCI_MAKE_ATTR(0x003e, 7, 1, 0, 0, 0, 5)
#define OMCI_ATTR_VPPERFORMANCEMONITORINGHISTORYDATA_IMPAIREDBLOCK             OMCI_MAKE_ATTR(0x003e, 8, 1, 0, 0, 0, 2)

/* --- VlanTaggingOperationConfigurationData (class ID 78 / 0x004e) --- */
#define OMCI_ATTR_VLANTAGGINGOPERATIONCONFIGURATIONDATA_MANAGEDENTITYID        OMCI_MAKE_ATTR(0x004e, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_VLANTAGGINGOPERATIONCONFIGURATIONDATA_UPSTREAMVLANTAGGINGOPERATIONMODE OMCI_MAKE_ATTR(0x004e, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VLANTAGGINGOPERATIONCONFIGURATIONDATA_UPSTREAMVLANTAGTCIVALUE OMCI_MAKE_ATTR(0x004e, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VLANTAGGINGOPERATIONCONFIGURATIONDATA_DOWNSTREAMVLANTAGGINGOPERATIONMODE OMCI_MAKE_ATTR(0x004e, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VLANTAGGINGOPERATIONCONFIGURATIONDATA_ASSOCIATIONTYPE        OMCI_MAKE_ATTR(0x004e, 4, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VLANTAGGINGOPERATIONCONFIGURATIONDATA_ASSOCIATEDMEPOINTER    OMCI_MAKE_ATTR(0x004e, 5, 1, 1, 1, 0, 2)

/* --- MacBridgePortFilterPreAssignTable (class ID 79 / 0x004f) --- */
#define OMCI_ATTR_MACBRIDGEPORTFILTERPREASSIGNTABLE_MANAGEDENTITYID            OMCI_MAKE_ATTR(0x004f, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTFILTERPREASSIGNTABLE_IPV4MULTICASTFILTERING     OMCI_MAKE_ATTR(0x004f, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTFILTERPREASSIGNTABLE_IPV6MULTICASTFILTERING     OMCI_MAKE_ATTR(0x004f, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTFILTERPREASSIGNTABLE_IPV4BROADCASTFILTERING     OMCI_MAKE_ATTR(0x004f, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTFILTERPREASSIGNTABLE_RARPFILTERING              OMCI_MAKE_ATTR(0x004f, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTFILTERPREASSIGNTABLE_IPXFILTERING               OMCI_MAKE_ATTR(0x004f, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTFILTERPREASSIGNTABLE_NETBEUIFILTERING           OMCI_MAKE_ATTR(0x004f, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTFILTERPREASSIGNTABLE_APPLETALKFILTERING         OMCI_MAKE_ATTR(0x004f, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTFILTERPREASSIGNTABLE_BRIDGEMANAGEMENTINFORMATIONFILTERING OMCI_MAKE_ATTR(0x004f, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTFILTERPREASSIGNTABLE_ARPFILTERING               OMCI_MAKE_ATTR(0x004f, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTFILTERPREASSIGNTABLE_POINTTOPOINTPROTOCOLOVERETHERNETPPPOEBROADCASTFILTERING OMCI_MAKE_ATTR(0x004f, 10, 1, 1, 0, 0, 1)

/* --- PhysicalPathTerminationPointVideoUni (class ID 82 / 0x0052) --- */
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOUNI_MANAGEDENTITYID         OMCI_MAKE_ATTR(0x0052, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOUNI_ADMINISTRATIVESTATE     OMCI_MAKE_ATTR(0x0052, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOUNI_OPERATIONALSTATE        OMCI_MAKE_ATTR(0x0052, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOUNI_ARC                     OMCI_MAKE_ATTR(0x0052, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOUNI_ARCINTERVAL             OMCI_MAKE_ATTR(0x0052, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOUNI_POWERCONTROL            OMCI_MAKE_ATTR(0x0052, 5, 1, 1, 0, 0, 1)

/* --- PhysicalPathTerminationPointLctUni (class ID 83 / 0x0053) --- */
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTLCTUNI_MANAGEDENTITYID           OMCI_MAKE_ATTR(0x0053, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTLCTUNI_ADMINISTRATIVESTATE       OMCI_MAKE_ATTR(0x0053, 1, 1, 1, 0, 0, 1)

/* --- VlanTaggingFilterData (class ID 84 / 0x0054) --- */
#define OMCI_ATTR_VLANTAGGINGFILTERDATA_MANAGEDENTITYID                        OMCI_MAKE_ATTR(0x0054, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_VLANTAGGINGFILTERDATA_VLANFILTERLIST                         OMCI_MAKE_ATTR(0x0054, 1, 1, 1, 1, 0, 24)
#define OMCI_ATTR_VLANTAGGINGFILTERDATA_FORWARDOPERATION                       OMCI_MAKE_ATTR(0x0054, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VLANTAGGINGFILTERDATA_NUMBEROFENTRIES                        OMCI_MAKE_ATTR(0x0054, 3, 1, 1, 1, 0, 1)

/* --- EthernetPerformanceMonitoringHistoryData2 (class ID 89 / 0x0059) --- */
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA2_MANAGEDENTITYID    OMCI_MAKE_ATTR(0x0059, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA2_INTERVALENDTIME    OMCI_MAKE_ATTR(0x0059, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA2_THRESHOLDDATA12ID  OMCI_MAKE_ATTR(0x0059, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA2_PPPOEFILTEREDFRAMECOUNTER OMCI_MAKE_ATTR(0x0059, 3, 1, 0, 0, 0, 4)

/* --- PhysicalPathTerminationPointVideoAni (class ID 90 / 0x005a) --- */
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_MANAGEDENTITYID         OMCI_MAKE_ATTR(0x005a, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_ADMINISTRATIVESTATE     OMCI_MAKE_ATTR(0x005a, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_OPERATIONALSTATE        OMCI_MAKE_ATTR(0x005a, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_ARC                     OMCI_MAKE_ATTR(0x005a, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_ARCINTERVAL             OMCI_MAKE_ATTR(0x005a, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_FREQUENCYRANGELOW       OMCI_MAKE_ATTR(0x005a, 5, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_FREQUENCYRANGEHIGH      OMCI_MAKE_ATTR(0x005a, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_SIGNALCAPABILITY        OMCI_MAKE_ATTR(0x005a, 7, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_OPTICALSIGNALLEVEL      OMCI_MAKE_ATTR(0x005a, 8, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_PILOTSIGNALLEVEL        OMCI_MAKE_ATTR(0x005a, 9, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_SIGNALLEVELMIN          OMCI_MAKE_ATTR(0x005a, 10, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_SIGNALLEVELMAX          OMCI_MAKE_ATTR(0x005a, 11, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_PILOTFREQUENCY          OMCI_MAKE_ATTR(0x005a, 12, 1, 1, 0, 0, 4)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_AGCMODE                 OMCI_MAKE_ATTR(0x005a, 13, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_AGCSETTING              OMCI_MAKE_ATTR(0x005a, 14, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_VIDEOLOWEROPTICALTHRESHOLD OMCI_MAKE_ATTR(0x005a, 15, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTVIDEOANI_VIDEOUPPEROPTICALTHRESHOLD OMCI_MAKE_ATTR(0x005a, 16, 1, 1, 0, 0, 1)

/* --- PhysicalPathTerminationPointXdslUniPart1 (class ID 98 / 0x0062) --- */
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x0062, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_LOOPBACKCONFIGURATION OMCI_MAKE_ATTR(0x0062, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_ADMINISTRATIVESTATE OMCI_MAKE_ATTR(0x0062, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_OPERATIONALSTATE    OMCI_MAKE_ATTR(0x0062, 3, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_XDSLLINECONFIGURATIONPROFILE OMCI_MAKE_ATTR(0x0062, 4, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_XDSLSUBCARRIERMASKINGDOWNSTREAMPROFILE OMCI_MAKE_ATTR(0x0062, 5, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_XDSLSUBCARRIERMASKINGUPSTREAMPROFILE OMCI_MAKE_ATTR(0x0062, 6, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_XDSLDOWNSTREAMPOWERSPECTRALDENSITYPSDMASKPROFILE OMCI_MAKE_ATTR(0x0062, 7, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_XDSLDOWNSTREAMRFIBANDSPROFILE OMCI_MAKE_ATTR(0x0062, 8, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_ARC                 OMCI_MAKE_ATTR(0x0062, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_ARCINTERVAL         OMCI_MAKE_ATTR(0x0062, 10, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_MODEMTYPE           OMCI_MAKE_ATTR(0x0062, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_UPSTREAMPSDMASKPROFILE OMCI_MAKE_ATTR(0x0062, 12, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART1_NETWORKSPECIFICEXTENSIONSPOINTER OMCI_MAKE_ATTR(0x0062, 13, 1, 1, 0, 0, 2)

/* --- PhysicalPathTerminationPointXdslUniPart2 (class ID 99 / 0x0063) --- */
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART2_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x0063, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART2_XDSLCHANNELCONFIGURATIONPROFILEFORBEARERCHANNEL0DOWNSTREAM OMCI_MAKE_ATTR(0x0063, 1, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART2_XDSLCHANNELCONFIGURATIONPROFILEFORBEARERCHANNEL1DOWNSTREAM OMCI_MAKE_ATTR(0x0063, 2, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART2_XDSLCHANNELCONFIGURATIONPROFILEFORBEARERCHANNEL2DOWNSTREAM OMCI_MAKE_ATTR(0x0063, 3, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART2_XDSLCHANNELCONFIGURATIONPROFILEFORBEARERCHANNEL3DOWNSTREAM OMCI_MAKE_ATTR(0x0063, 4, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART2_XDSLCHANNELCONFIGURATIONPROFILEFORBEARERCHANNEL0UPSTREAM OMCI_MAKE_ATTR(0x0063, 5, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART2_XDSLCHANNELCONFIGURATIONPROFILEFORBEARERCHANNEL1UPSTREAM OMCI_MAKE_ATTR(0x0063, 6, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART2_XDSLCHANNELCONFIGURATIONPROFILEFORBEARERCHANNEL2UPSTREAM OMCI_MAKE_ATTR(0x0063, 7, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART2_XDSLCHANNELCONFIGURATIONPROFILEFORBEARERCHANNEL3UPSTREAM OMCI_MAKE_ATTR(0x0063, 8, 1, 1, 0, 0, 2)

/* --- XdslLineInventoryAndStatusDataPart1 (class ID 100 / 0x0064) --- */
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_MANAGEDENTITYID          OMCI_MAKE_ATTR(0x0064, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTUCG9941VENDORID        OMCI_MAKE_ATTR(0x0064, 1, 1, 0, 0, 0, 8)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTURG9941VENDORID        OMCI_MAKE_ATTR(0x0064, 2, 1, 0, 0, 0, 8)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTUCSYSTEMVENDORID       OMCI_MAKE_ATTR(0x0064, 3, 1, 0, 0, 0, 8)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTURSYSTEMVENDORID       OMCI_MAKE_ATTR(0x0064, 4, 1, 0, 0, 0, 8)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTUCVERSIONNUMBER        OMCI_MAKE_ATTR(0x0064, 5, 1, 0, 0, 0, 16)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTURVERSIONNUMBER        OMCI_MAKE_ATTR(0x0064, 6, 1, 0, 0, 0, 16)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTUCSERIALNUMBERPART1    OMCI_MAKE_ATTR(0x0064, 7, 1, 0, 0, 0, 16)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTUCSERIALNUMBERPART2    OMCI_MAKE_ATTR(0x0064, 8, 1, 0, 0, 0, 16)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTURSERIALNUMBERPART1    OMCI_MAKE_ATTR(0x0064, 9, 1, 0, 0, 0, 16)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTURSERIALNUMBERPART2    OMCI_MAKE_ATTR(0x0064, 10, 1, 0, 0, 0, 16)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTUCSELFTESTRESULTS      OMCI_MAKE_ATTR(0x0064, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTURSELFTESTRESULTS      OMCI_MAKE_ATTR(0x0064, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTUCTRANSMISSIONSYSTEMCAPABILITY OMCI_MAKE_ATTR(0x0064, 13, 1, 0, 0, 0, 7)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_XTURTRANSMISSIONSYSTEMCAPABILITY OMCI_MAKE_ATTR(0x0064, 14, 1, 0, 0, 0, 7)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART1_INITIALIZATIONSUCCESSFAILURECAUSE OMCI_MAKE_ATTR(0x0064, 15, 1, 0, 0, 0, 1)

/* --- XdslLineInventoryAndStatusDataPart2 (class ID 101 / 0x0065) --- */
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_MANAGEDENTITYID          OMCI_MAKE_ATTR(0x0065, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_XDSLTRANSMISSIONSYSTEM   OMCI_MAKE_ATTR(0x0065, 1, 1, 0, 0, 0, 7)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_LINEPOWERMANAGEMENTSTATE OMCI_MAKE_ATTR(0x0065, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_DOWNSTREAMLINEATTENUATION OMCI_MAKE_ATTR(0x0065, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_UPSTREAMLINEATTENUATION  OMCI_MAKE_ATTR(0x0065, 4, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_DOWNSTREAMSIGNALATTENUATION OMCI_MAKE_ATTR(0x0065, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_UPSTREAMSIGNALATTENUATION OMCI_MAKE_ATTR(0x0065, 6, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_DOWNSTREAMSNRRATIOMARGIN OMCI_MAKE_ATTR(0x0065, 7, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_UPSTREAMSNRMARGIN        OMCI_MAKE_ATTR(0x0065, 8, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_DOWNSTREAMMAXIMUMATTAINABLEDATARATE OMCI_MAKE_ATTR(0x0065, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_UPSTREAMMAXIMUMATTAINABLEDATARATE OMCI_MAKE_ATTR(0x0065, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_DOWNSTREAMACTUALPOWERSPECTRUMDENSITY OMCI_MAKE_ATTR(0x0065, 11, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_UPSTREAMACTUALPOWERSPECTRUMDENSITY OMCI_MAKE_ATTR(0x0065, 12, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_DOWNSTREAMACTUALAGGREGATETRANSMITPOWER OMCI_MAKE_ATTR(0x0065, 13, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_UPSTREAMACTUALAGGREGATETRANSMITPOWER OMCI_MAKE_ATTR(0x0065, 14, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_INITIALIZATIONLASTSTATETRANSMITTEDDOWNSTREAM OMCI_MAKE_ATTR(0x0065, 15, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART2_INITIALIZATIONLASTSTATETRANSMITTEDUPSTREAM OMCI_MAKE_ATTR(0x0065, 16, 1, 0, 0, 0, 1)

/* --- XdslChannelDownstreamStatusData (class ID 102 / 0x0066) --- */
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_MANAGEDENTITYID              OMCI_MAKE_ATTR(0x0066, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_ACTUALINTERLEAVINGDELAY      OMCI_MAKE_ATTR(0x0066, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_ACTUALDATARATE               OMCI_MAKE_ATTR(0x0066, 2, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_PREVIOUSDATARATE             OMCI_MAKE_ATTR(0x0066, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_ACTUALIMPULSENOISEPROTECTION OMCI_MAKE_ATTR(0x0066, 4, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_ACTUALSIZEOFREEDSOLOMONCODEWORD OMCI_MAKE_ATTR(0x0066, 5, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_ACTUALNUMBEROFREEDSOLOMONREDUNDANCYBYTES OMCI_MAKE_ATTR(0x0066, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_ACTUALNUMBEROFBITSPERSYMBOL  OMCI_MAKE_ATTR(0x0066, 7, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_ACTUALINTERLEAVINGDEPTH      OMCI_MAKE_ATTR(0x0066, 8, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_ACTUALINTERLEAVINGBLOCKLENGTH OMCI_MAKE_ATTR(0x0066, 9, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_ACTUALLATENCYPATH            OMCI_MAKE_ATTR(0x0066, 10, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELDOWNSTREAMSTATUSDATA_ACTUALIMPULSENOISEPROTECTIONAGAINSTREPETITIVEELECTRICALIMPULSENOISEACTINPREIN OMCI_MAKE_ATTR(0x0066, 11, 1, 0, 0, 0, 1)

/* --- XdslChannelUpstreamStatusData (class ID 103 / 0x0067) --- */
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_MANAGEDENTITYID                OMCI_MAKE_ATTR(0x0067, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_ACTUALINTERLEAVINGDELAY        OMCI_MAKE_ATTR(0x0067, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_ACTUALDATARATE                 OMCI_MAKE_ATTR(0x0067, 2, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_PREVIOUSDATARATE               OMCI_MAKE_ATTR(0x0067, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_ACTUALIMPULSENOISEPROTECTION   OMCI_MAKE_ATTR(0x0067, 4, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_IMPULSENOISEPROTECTIONREPORTINGMODE OMCI_MAKE_ATTR(0x0067, 5, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_ACTUALSIZEOFREEDSOLOMONCODEWORD OMCI_MAKE_ATTR(0x0067, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_ACTUALNUMBEROFREEDSOLOMONREDUNDANCYBYTES OMCI_MAKE_ATTR(0x0067, 7, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_ACTUALNUMBEROFBITSPERSYMBOL    OMCI_MAKE_ATTR(0x0067, 8, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_ACTUALINTERLEAVINGDEPTH        OMCI_MAKE_ATTR(0x0067, 9, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_ACTUALINTERLEAVINGBLOCKLENGTH  OMCI_MAKE_ATTR(0x0067, 10, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELUPSTREAMSTATUSDATA_ACTUALLATENCYPATH              OMCI_MAKE_ATTR(0x0067, 11, 1, 0, 0, 0, 1)

/* --- XdslLineConfigurationProfilePart2 (class ID 105 / 0x0069) --- */
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_MANAGEDENTITYID            OMCI_MAKE_ATTR(0x0069, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_DOWNSTREAMMINIMUMTIMEINTERVALFORUPSHIFTRATEADAPTATION OMCI_MAKE_ATTR(0x0069, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_UPSTREAMMINIMUMTIMEINTERVALFORUPSHIFTRATEADAPTATION OMCI_MAKE_ATTR(0x0069, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_DOWNSTREAMDOWNSHIFTNOISEMARGIN OMCI_MAKE_ATTR(0x0069, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_UPSTREAMDOWNSHIFTNOISEMARGIN OMCI_MAKE_ATTR(0x0069, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_DOWNSTREAMMINIMUMTIMEINTERVALFORDOWNSHIFTRATEADAPTATION OMCI_MAKE_ATTR(0x0069, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_UPSTREAMMINIMUMTIMEINTERVALFORDOWNSHIFTRATEADAPTATION OMCI_MAKE_ATTR(0x0069, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_XTUIMPEDANCESTATEFORCED    OMCI_MAKE_ATTR(0x0069, 7, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_L0TIME                     OMCI_MAKE_ATTR(0x0069, 8, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_L2TIME                     OMCI_MAKE_ATTR(0x0069, 9, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_DOWNSTREAMMAXIMUMNOMINALPOWERSPECTRALDENSITY OMCI_MAKE_ATTR(0x0069, 10, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_UPSTREAMMAXIMUMNOMINALPOWERSPECTRALDENSITY OMCI_MAKE_ATTR(0x0069, 11, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_DOWNSTREAMMAXIMUMNOMINALAGGREGATETRANSMITPOWER OMCI_MAKE_ATTR(0x0069, 12, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_UPSTREAMMAXIMUMNOMINALAGGREGATETRANSMITPOWER OMCI_MAKE_ATTR(0x0069, 13, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_UPSTREAMMAXIMUMAGGREGATERECEIVEPOWER OMCI_MAKE_ATTR(0x0069, 14, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART2_VDSL2TRANSMISSIONSYSTEMENABLING OMCI_MAKE_ATTR(0x0069, 15, 1, 1, 1, 0, 1)

/* --- XdslLineConfigurationProfilePart3 (class ID 106 / 0x006a) --- */
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_MANAGEDENTITYID            OMCI_MAKE_ATTR(0x006a, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_LOOPDIAGNOSTICSMODEFORCEDLDSF OMCI_MAKE_ATTR(0x006a, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_AUTOMODECOLDSTARTFORCED    OMCI_MAKE_ATTR(0x006a, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_L2ATPR                     OMCI_MAKE_ATTR(0x006a, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_L2ATPRT                    OMCI_MAKE_ATTR(0x006a, 4, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_FORCEINPDOWNSTREAM         OMCI_MAKE_ATTR(0x006a, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_FORCEINPUPSTREAM           OMCI_MAKE_ATTR(0x006a, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_UPDATEREQUESTFLAGFORNEARENDTESTPARAMETERS OMCI_MAKE_ATTR(0x006a, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_UPDATEREQUESTFLAGFORFARENDTESTPARAMETERS OMCI_MAKE_ATTR(0x006a, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_INMINTERARRIVALTIMEOFFSETUPSTREAM OMCI_MAKE_ATTR(0x006a, 9, 1, 1, 0, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_INMINTERARRIVALTIMESTEPUPSTREAM OMCI_MAKE_ATTR(0x006a, 10, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_INMCLUSTERCONTINUATIONVALUEUPSTREAM OMCI_MAKE_ATTR(0x006a, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_INMEQUIVALENTINPMODEUPSTREAM OMCI_MAKE_ATTR(0x006a, 12, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_INMINTERARRIVALTIMEOFFSETDOWNSTREAM OMCI_MAKE_ATTR(0x006a, 13, 1, 1, 0, 0, 2)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_INMINTERARRIVALTIMESTEPDOWNSTREAM OMCI_MAKE_ATTR(0x006a, 14, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_INMCLUSTERCONTINUATIONVALUEDOWNSTREAM OMCI_MAKE_ATTR(0x006a, 15, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLLINECONFIGURATIONPROFILEPART3_INMEQUIVALENTINPMODEDOWNSTREAM OMCI_MAKE_ATTR(0x006a, 16, 1, 1, 0, 0, 1)

/* --- XdslChannelConfigurationProfile (class ID 107 / 0x006b) --- */
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MANAGEDENTITYID              OMCI_MAKE_ATTR(0x006b, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MINIMUMDATARATE              OMCI_MAKE_ATTR(0x006b, 1, 1, 1, 1, 0, 4)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MAXIMUMDATARATE              OMCI_MAKE_ATTR(0x006b, 2, 1, 1, 1, 0, 4)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_RATEADAPTATIONRATIO          OMCI_MAKE_ATTR(0x006b, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MAXIMUMINTERLEAVINGDELAY     OMCI_MAKE_ATTR(0x006b, 4, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_DATARATETHRESHOLDUPSHIFT     OMCI_MAKE_ATTR(0x006b, 5, 1, 1, 1, 0, 4)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_DATARATETHRESHOLDDOWNSHIFT   OMCI_MAKE_ATTR(0x006b, 6, 1, 1, 1, 0, 4)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MINIMUMRESERVEDDATARATE      OMCI_MAKE_ATTR(0x006b, 7, 1, 1, 1, 0, 4)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MINIMUMDATARATEINLOWPOWERSTATE OMCI_MAKE_ATTR(0x006b, 8, 1, 1, 1, 0, 4)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MINIMUMIMPULSENOISEPROTECTION OMCI_MAKE_ATTR(0x006b, 9, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MAXIMUMBITERRORRATIO         OMCI_MAKE_ATTR(0x006b, 10, 1, 1, 1, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MINIMUMIMPULSENOISEPROTECTION8KHZ OMCI_MAKE_ATTR(0x006b, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MAXIMUMDELAYVARIATION        OMCI_MAKE_ATTR(0x006b, 12, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_CHANNELINITIALIZATIONPOLICYSELECTION OMCI_MAKE_ATTR(0x006b, 13, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MINIMUMSOSBITRATEDOWNSTREAM  OMCI_MAKE_ATTR(0x006b, 14, 1, 1, 0, 0, 4)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILE_MINIMUMSOSBITRATEUPSTREAM    OMCI_MAKE_ATTR(0x006b, 15, 1, 1, 0, 0, 4)

/* --- XdslSubcarrierMaskingDownstreamProfile (class ID 108 / 0x006c) --- */
#define OMCI_ATTR_XDSLSUBCARRIERMASKINGDOWNSTREAMPROFILE_MANAGEDENTITYID       OMCI_MAKE_ATTR(0x006c, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLSUBCARRIERMASKINGDOWNSTREAMPROFILE_DOWNSTREAMSUBCARRIERMASK1 OMCI_MAKE_ATTR(0x006c, 1, 1, 1, 1, 0, 16)
#define OMCI_ATTR_XDSLSUBCARRIERMASKINGDOWNSTREAMPROFILE_DOWNSTREAMSUBCARRIERMASK2 OMCI_MAKE_ATTR(0x006c, 2, 1, 1, 0, 0, 16)
#define OMCI_ATTR_XDSLSUBCARRIERMASKINGDOWNSTREAMPROFILE_DOWNSTREAMSUBCARRIERMASK3 OMCI_MAKE_ATTR(0x006c, 3, 1, 1, 0, 0, 16)
#define OMCI_ATTR_XDSLSUBCARRIERMASKINGDOWNSTREAMPROFILE_DOWNSTREAMSUBCARRIERMASK4 OMCI_MAKE_ATTR(0x006c, 4, 1, 1, 0, 0, 16)
#define OMCI_ATTR_XDSLSUBCARRIERMASKINGDOWNSTREAMPROFILE_MASKVALID             OMCI_MAKE_ATTR(0x006c, 5, 1, 1, 0, 0, 1)

/* --- XdslSubcarrierMaskingUpstreamProfile (class ID 109 / 0x006d) --- */
#define OMCI_ATTR_XDSLSUBCARRIERMASKINGUPSTREAMPROFILE_MANAGEDENTITYID         OMCI_MAKE_ATTR(0x006d, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLSUBCARRIERMASKINGUPSTREAMPROFILE_UPSTREAMSUBCARRIERMASK  OMCI_MAKE_ATTR(0x006d, 1, 1, 1, 1, 0, 8)

/* --- XdslPsdMaskProfile (class ID 110 / 0x006e) --- */
#define OMCI_ATTR_XDSLPSDMASKPROFILE_MANAGEDENTITYID                           OMCI_MAKE_ATTR(0x006e, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLPSDMASKPROFILE_PSDMASKTABLE                              OMCI_MAKE_ATTR(0x006e, 1, 1, 1, 0, 1, 4)
#define OMCI_ATTR_XDSLPSDMASKPROFILE_MASKVALID                                 OMCI_MAKE_ATTR(0x006e, 2, 1, 1, 0, 0, 1)

/* --- XdslDownstreamRfiBandsProfile (class ID 111 / 0x006f) --- */
#define OMCI_ATTR_XDSLDOWNSTREAMRFIBANDSPROFILE_MANAGEDENTITYID                OMCI_MAKE_ATTR(0x006f, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLDOWNSTREAMRFIBANDSPROFILE_DOWNSTREAMRFIBANDSTABLE        OMCI_MAKE_ATTR(0x006f, 1, 1, 1, 0, 1, 5)
#define OMCI_ATTR_XDSLDOWNSTREAMRFIBANDSPROFILE_BANDSVALID                     OMCI_MAKE_ATTR(0x006f, 2, 1, 1, 0, 0, 1)

/* --- XdslXtuCPerformanceMonitoringHistoryData (class ID 112 / 0x0070) --- */
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x0070, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME     OMCI_MAKE_ATTR(0x0070, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID   OMCI_MAKE_ATTR(0x0070, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_LOSSOFFRAMESECONDS  OMCI_MAKE_ATTR(0x0070, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_LOSSOFSIGNALSECONDS OMCI_MAKE_ATTR(0x0070, 4, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_LOSSOFLINKSECONDS   OMCI_MAKE_ATTR(0x0070, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_LOSSOFPOWERSECONDS  OMCI_MAKE_ATTR(0x0070, 6, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_ERROREDSECONDSES    OMCI_MAKE_ATTR(0x0070, 7, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_SEVERELYERROREDSECONDS OMCI_MAKE_ATTR(0x0070, 8, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_LINEINITIALIZATIONS OMCI_MAKE_ATTR(0x0070, 9, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_FAILEDLINEINITIALIZATIONS OMCI_MAKE_ATTR(0x0070, 10, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_SHORTINITIALIZATIONS OMCI_MAKE_ATTR(0x0070, 11, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_FAILEDSHORTINITIALIZATIONS OMCI_MAKE_ATTR(0x0070, 12, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_FECSECONDS          OMCI_MAKE_ATTR(0x0070, 13, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_UNAVAILABLESECONDS  OMCI_MAKE_ATTR(0x0070, 14, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_SOSSUCCESSCOUNTNEAREND OMCI_MAKE_ATTR(0x0070, 15, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATA_SOSSUCCESSCOUNTFAREND OMCI_MAKE_ATTR(0x0070, 16, 1, 0, 0, 0, 2)

/* --- XdslXtuRPerformanceMonitoringHistoryData (class ID 113 / 0x0071) --- */
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x0071, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME     OMCI_MAKE_ATTR(0x0071, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID   OMCI_MAKE_ATTR(0x0071, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_LOSSOFFRAMESECONDS  OMCI_MAKE_ATTR(0x0071, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_LOSSOFSIGNALSECONDS OMCI_MAKE_ATTR(0x0071, 4, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_LOSSOFPOWERSECONDS  OMCI_MAKE_ATTR(0x0071, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_ERROREDSECONDS      OMCI_MAKE_ATTR(0x0071, 6, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_SEVERELYERROREDSECONDS OMCI_MAKE_ATTR(0x0071, 7, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_FECSECONDS          OMCI_MAKE_ATTR(0x0071, 8, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_UNAVAILABLESECONDS  OMCI_MAKE_ATTR(0x0071, 9, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_LEFTRDEFECTSECONDS  OMCI_MAKE_ATTR(0x0071, 10, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_ERRORFREEBITSCOUNTER OMCI_MAKE_ATTR(0x0071, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLXTURPERFORMANCEMONITORINGHISTORYDATA_MINIMUMERRORFREETHROUGHPUTMINEFTR OMCI_MAKE_ATTR(0x0071, 12, 1, 0, 0, 0, 4)

/* --- XdslXtuCChannelPerformanceMonitoringHistoryData (class ID 114 / 0x0072) --- */
#define OMCI_ATTR_XDSLXTUCCHANNELPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0072, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLXTUCCHANNELPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x0072, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLXTUCCHANNELPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0072, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLXTUCCHANNELPERFORMANCEMONITORINGHISTORYDATA_CORRECTEDBLOCKS OMCI_MAKE_ATTR(0x0072, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLXTUCCHANNELPERFORMANCEMONITORINGHISTORYDATA_UNCORRECTEDBLOCKS OMCI_MAKE_ATTR(0x0072, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLXTUCCHANNELPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDBLOCKS OMCI_MAKE_ATTR(0x0072, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLXTUCCHANNELPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDBLOCKS OMCI_MAKE_ATTR(0x0072, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLXTUCCHANNELPERFORMANCEMONITORINGHISTORYDATA_CODEVIOLATIONS OMCI_MAKE_ATTR(0x0072, 7, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCCHANNELPERFORMANCEMONITORINGHISTORYDATA_FORWARDERRORCORRECTIONS OMCI_MAKE_ATTR(0x0072, 8, 1, 0, 0, 0, 2)

/* --- XdslXtuRChannelPerformanceMonitoringHistoryData (class ID 115 / 0x0073) --- */
#define OMCI_ATTR_XDSLXTURCHANNELPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0073, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLXTURCHANNELPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x0073, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLXTURCHANNELPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0073, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLXTURCHANNELPERFORMANCEMONITORINGHISTORYDATA_CORRECTEDBLOCKS OMCI_MAKE_ATTR(0x0073, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLXTURCHANNELPERFORMANCEMONITORINGHISTORYDATA_UNCORRECTEDBLOCKS OMCI_MAKE_ATTR(0x0073, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLXTURCHANNELPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDBLOCKS OMCI_MAKE_ATTR(0x0073, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLXTURCHANNELPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDBLOCKS OMCI_MAKE_ATTR(0x0073, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLXTURCHANNELPERFORMANCEMONITORINGHISTORYDATA_CODEVIOLATIONS OMCI_MAKE_ATTR(0x0073, 7, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTURCHANNELPERFORMANCEMONITORINGHISTORYDATA_FORWARDERRORCORRECTIONS OMCI_MAKE_ATTR(0x0073, 8, 1, 0, 0, 0, 2)

/* --- TcAdaptorPerformanceMonitoringHistoryDataXdsl (class ID 116 / 0x0074) --- */
#define OMCI_ATTR_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0074, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL_INTERVALENDTIME OMCI_MAKE_ATTR(0x0074, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0074, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL_NEARENDHECVIOLATIONCOUNT OMCI_MAKE_ATTR(0x0074, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL_NEARENDDELINEATEDTOTALCELLCOUNTCDP OMCI_MAKE_ATTR(0x0074, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL_NEARENDUSERTOTALCELLCOUNTCUP OMCI_MAKE_ATTR(0x0074, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL_NEARENDIDLECELLBITERRORCOUNT OMCI_MAKE_ATTR(0x0074, 6, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL_FARENDHECVIOLATIONCOUNT OMCI_MAKE_ATTR(0x0074, 7, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL_FARENDDELINEATEDTOTALCELLCOUNTCDPFE OMCI_MAKE_ATTR(0x0074, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL_FARENDUSERTOTALCELLCOUNTCUPFE OMCI_MAKE_ATTR(0x0074, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TCADAPTORPERFORMANCEMONITORINGHISTORYDATAXDSL_FARENDIDLECELLBITERRORCOUNT OMCI_MAKE_ATTR(0x0074, 10, 1, 0, 0, 0, 2)

/* --- Ieee8021PMapperServiceProfile (class ID 130 / 0x0082) --- */
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_MANAGEDENTITYID                OMCI_MAKE_ATTR(0x0082, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_TPPOINTER                      OMCI_MAKE_ATTR(0x0082, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_INTERWORKTPPOINTERFORPBITPRIORITY0 OMCI_MAKE_ATTR(0x0082, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_INTERWORKTPPOINTERFORPBITPRIORITY1 OMCI_MAKE_ATTR(0x0082, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_INTERWORKTPPOINTERFORPBITPRIORITY2 OMCI_MAKE_ATTR(0x0082, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_INTERWORKTPPOINTERFORPBITPRIORITY3 OMCI_MAKE_ATTR(0x0082, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_INTERWORKTPPOINTERFORPBITPRIORITY4 OMCI_MAKE_ATTR(0x0082, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_INTERWORKTPPOINTERFORPBITPRIORITY5 OMCI_MAKE_ATTR(0x0082, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_INTERWORKTPPOINTERFORPBITPRIORITY6 OMCI_MAKE_ATTR(0x0082, 8, 1, 1, 1, 0, 2)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_INTERWORKTPPOINTERFORPBITPRIORITY7 OMCI_MAKE_ATTR(0x0082, 9, 1, 1, 1, 0, 2)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_UNMARKEDFRAMEOPTION            OMCI_MAKE_ATTR(0x0082, 10, 1, 1, 1, 0, 1)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_DSCPTOPBITMAPPING              OMCI_MAKE_ATTR(0x0082, 11, 1, 1, 0, 0, 24)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_DEFAULTPBITASSUMPTION          OMCI_MAKE_ATTR(0x0082, 12, 1, 1, 1, 0, 1)
#define OMCI_ATTR_IEEE8021PMAPPERSERVICEPROFILE_TPTYPE                         OMCI_MAKE_ATTR(0x0082, 13, 1, 1, 1, 0, 1)

/* --- OltG (class ID 131 / 0x0083) --- */
#define OMCI_ATTR_OLTG_MANAGEDENTITYID                                         OMCI_MAKE_ATTR(0x0083, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_OLTG_OLTVENDORID                                             OMCI_MAKE_ATTR(0x0083, 1, 1, 1, 0, 0, 4)
#define OMCI_ATTR_OLTG_EQUIPMENTID                                             OMCI_MAKE_ATTR(0x0083, 2, 1, 1, 0, 0, 20)
#define OMCI_ATTR_OLTG_VERSION                                                 OMCI_MAKE_ATTR(0x0083, 3, 1, 1, 0, 0, 14)
#define OMCI_ATTR_OLTG_TIMEOFDAYINFORMATION                                    OMCI_MAKE_ATTR(0x0083, 4, 1, 1, 0, 0, 14)

/* --- OnuPowerShedding (class ID 133 / 0x0085) --- */
#define OMCI_ATTR_ONUPOWERSHEDDING_MANAGEDENTITYID                             OMCI_MAKE_ATTR(0x0085, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONUPOWERSHEDDING_RESTOREPOWERTIMERRESETINTERVAL              OMCI_MAKE_ATTR(0x0085, 1, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ONUPOWERSHEDDING_DATACLASSSHEDDINGINTERVAL                   OMCI_MAKE_ATTR(0x0085, 2, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ONUPOWERSHEDDING_VOICECLASSSHEDDINGINTERVAL                  OMCI_MAKE_ATTR(0x0085, 3, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ONUPOWERSHEDDING_VIDEOOVERLAYCLASSSHEDDINGINTERVAL           OMCI_MAKE_ATTR(0x0085, 4, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ONUPOWERSHEDDING_VIDEORETURNCLASSSHEDDINGINTERVAL            OMCI_MAKE_ATTR(0x0085, 5, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ONUPOWERSHEDDING_DIGITALSUBSCRIBERLINECLASSSHEDDINGINTERVAL  OMCI_MAKE_ATTR(0x0085, 6, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ONUPOWERSHEDDING_ATMCLASSSHEDDINGINTERVAL                    OMCI_MAKE_ATTR(0x0085, 7, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ONUPOWERSHEDDING_CESCLASSSHEDDINGINTERVAL                    OMCI_MAKE_ATTR(0x0085, 8, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ONUPOWERSHEDDING_FRAMECLASSSHEDDINGINTERVAL                  OMCI_MAKE_ATTR(0x0085, 9, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ONUPOWERSHEDDING_SDHSONETCLASSSHEDDINGINTERVAL               OMCI_MAKE_ATTR(0x0085, 10, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ONUPOWERSHEDDING_SHEDDINGSTATUS                              OMCI_MAKE_ATTR(0x0085, 11, 1, 0, 0, 0, 2)

/* --- IpHostConfigData (class ID 134 / 0x0086) --- */
#define OMCI_ATTR_IPHOSTCONFIGDATA_MANAGEDENTITYID                             OMCI_MAKE_ATTR(0x0086, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_IPHOSTCONFIGDATA_IPOPTIONS                                   OMCI_MAKE_ATTR(0x0086, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_IPHOSTCONFIGDATA_MACADDRESS                                  OMCI_MAKE_ATTR(0x0086, 2, 1, 0, 0, 0, 6)
#define OMCI_ATTR_IPHOSTCONFIGDATA_ONUIDENTIFIER                               OMCI_MAKE_ATTR(0x0086, 3, 1, 1, 0, 0, 25)
#define OMCI_ATTR_IPHOSTCONFIGDATA_IPADDRESS                                   OMCI_MAKE_ATTR(0x0086, 4, 1, 1, 0, 0, 4)
#define OMCI_ATTR_IPHOSTCONFIGDATA_MASK                                        OMCI_MAKE_ATTR(0x0086, 5, 1, 1, 0, 0, 4)
#define OMCI_ATTR_IPHOSTCONFIGDATA_GATEWAY                                     OMCI_MAKE_ATTR(0x0086, 6, 1, 1, 0, 0, 4)
#define OMCI_ATTR_IPHOSTCONFIGDATA_PRIMARYDNS                                  OMCI_MAKE_ATTR(0x0086, 7, 1, 1, 0, 0, 4)
#define OMCI_ATTR_IPHOSTCONFIGDATA_SECONDARYDNS                                OMCI_MAKE_ATTR(0x0086, 8, 1, 1, 0, 0, 4)
#define OMCI_ATTR_IPHOSTCONFIGDATA_CURRENTADDRESS                              OMCI_MAKE_ATTR(0x0086, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_IPHOSTCONFIGDATA_CURRENTMASK                                 OMCI_MAKE_ATTR(0x0086, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_IPHOSTCONFIGDATA_CURRENTGATEWAY                              OMCI_MAKE_ATTR(0x0086, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_IPHOSTCONFIGDATA_CURRENTPRIMARYDNS                           OMCI_MAKE_ATTR(0x0086, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_IPHOSTCONFIGDATA_CURRENTSECONDARYDNS                         OMCI_MAKE_ATTR(0x0086, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_IPHOSTCONFIGDATA_DOMAINNAME                                  OMCI_MAKE_ATTR(0x0086, 14, 1, 0, 0, 0, 25)
#define OMCI_ATTR_IPHOSTCONFIGDATA_HOSTNAME                                    OMCI_MAKE_ATTR(0x0086, 15, 1, 0, 0, 0, 25)
#define OMCI_ATTR_IPHOSTCONFIGDATA_RELAYAGENTOPTIONS                           OMCI_MAKE_ATTR(0x0086, 16, 1, 1, 0, 0, 2)

/* --- IpHostPerformanceMonitoringHistoryData (class ID 135 / 0x0087) --- */
#define OMCI_ATTR_IPHOSTPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID       OMCI_MAKE_ATTR(0x0087, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_IPHOSTPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME       OMCI_MAKE_ATTR(0x0087, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_IPHOSTPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID     OMCI_MAKE_ATTR(0x0087, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_IPHOSTPERFORMANCEMONITORINGHISTORYDATA_ICMPERRORS            OMCI_MAKE_ATTR(0x0087, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_IPHOSTPERFORMANCEMONITORINGHISTORYDATA_DNSERRORS             OMCI_MAKE_ATTR(0x0087, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_IPHOSTPERFORMANCEMONITORINGHISTORYDATA_DHCPTIMEOUTS          OMCI_MAKE_ATTR(0x0087, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_IPHOSTPERFORMANCEMONITORINGHISTORYDATA_IPADDRESSCONFLICT     OMCI_MAKE_ATTR(0x0087, 6, 1, 0, 0, 0, 2)
#define OMCI_ATTR_IPHOSTPERFORMANCEMONITORINGHISTORYDATA_OUTOFMEMORY           OMCI_MAKE_ATTR(0x0087, 7, 1, 0, 0, 0, 2)
#define OMCI_ATTR_IPHOSTPERFORMANCEMONITORINGHISTORYDATA_INTERNALERROR         OMCI_MAKE_ATTR(0x0087, 8, 1, 0, 0, 0, 2)

/* --- TcpUdpConfigData (class ID 136 / 0x0088) --- */
#define OMCI_ATTR_TCPUDPCONFIGDATA_MANAGEDENTITYID                             OMCI_MAKE_ATTR(0x0088, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TCPUDPCONFIGDATA_PORTID                                      OMCI_MAKE_ATTR(0x0088, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TCPUDPCONFIGDATA_PROTOCOL                                    OMCI_MAKE_ATTR(0x0088, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_TCPUDPCONFIGDATA_TOSDIFFSERVFIELD                            OMCI_MAKE_ATTR(0x0088, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_TCPUDPCONFIGDATA_IPHOSTPOINTER                               OMCI_MAKE_ATTR(0x0088, 4, 1, 1, 1, 0, 2)

/* --- NetworkAddress (class ID 137 / 0x0089) --- */
#define OMCI_ATTR_NETWORKADDRESS_MANAGEDENTITYID                               OMCI_MAKE_ATTR(0x0089, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_NETWORKADDRESS_SECURITYPOINTER                               OMCI_MAKE_ATTR(0x0089, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_NETWORKADDRESS_ADDRESSPOINTER                                OMCI_MAKE_ATTR(0x0089, 2, 1, 1, 1, 0, 2)

/* --- VoipConfigData (class ID 138 / 0x008a) --- */
#define OMCI_ATTR_VOIPCONFIGDATA_MANAGEDENTITYID                               OMCI_MAKE_ATTR(0x008a, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VOIPCONFIGDATA_AVAILABLESIGNALLINGPROTOCOLS                  OMCI_MAKE_ATTR(0x008a, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VOIPCONFIGDATA_SIGNALLINGPROTOCOLUSED                        OMCI_MAKE_ATTR(0x008a, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VOIPCONFIGDATA_AVAILABLEVOIPCONFIGURATIONMETHODS             OMCI_MAKE_ATTR(0x008a, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_VOIPCONFIGDATA_VOIPCONFIGURATIONMETHODUSED                   OMCI_MAKE_ATTR(0x008a, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VOIPCONFIGDATA_VOIPCONFIGURATIONADDRESSPOINTER               OMCI_MAKE_ATTR(0x008a, 5, 1, 1, 0, 0, 2)
#define OMCI_ATTR_VOIPCONFIGDATA_VOIPCONFIGURATIONSTATE                        OMCI_MAKE_ATTR(0x008a, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VOIPCONFIGDATA_RETRIEVEPROFILE                               OMCI_MAKE_ATTR(0x008a, 7, 0, 1, 0, 0, 1)
#define OMCI_ATTR_VOIPCONFIGDATA_PROFILEVERSION                                OMCI_MAKE_ATTR(0x008a, 8, 1, 0, 0, 0, 25)

/* --- VoipVoiceCtp (class ID 139 / 0x008b) --- */
#define OMCI_ATTR_VOIPVOICECTP_MANAGEDENTITYID                                 OMCI_MAKE_ATTR(0x008b, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_VOIPVOICECTP_USERPROTOCOLPOINTER                             OMCI_MAKE_ATTR(0x008b, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOIPVOICECTP_PPTPPOINTER                                     OMCI_MAKE_ATTR(0x008b, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOIPVOICECTP_VOIPMEDIAPROFILEPOINTER                         OMCI_MAKE_ATTR(0x008b, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOIPVOICECTP_SIGNALLINGCODE                                  OMCI_MAKE_ATTR(0x008b, 4, 1, 1, 1, 0, 1)

/* --- CallControlPerformanceMonitoringHistoryData (class ID 140 / 0x008c) --- */
#define OMCI_ATTR_CALLCONTROLPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID  OMCI_MAKE_ATTR(0x008c, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_CALLCONTROLPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME  OMCI_MAKE_ATTR(0x008c, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_CALLCONTROLPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x008c, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_CALLCONTROLPERFORMANCEMONITORINGHISTORYDATA_CALLSETUPFAILURES OMCI_MAKE_ATTR(0x008c, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_CALLCONTROLPERFORMANCEMONITORINGHISTORYDATA_CALLSETUPTIMER   OMCI_MAKE_ATTR(0x008c, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_CALLCONTROLPERFORMANCEMONITORINGHISTORYDATA_CALLTERMINATEFAILURES OMCI_MAKE_ATTR(0x008c, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_CALLCONTROLPERFORMANCEMONITORINGHISTORYDATA_ANALOGPORTRELEASES OMCI_MAKE_ATTR(0x008c, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_CALLCONTROLPERFORMANCEMONITORINGHISTORYDATA_ANALOGPORTOFFHOOKTIMER OMCI_MAKE_ATTR(0x008c, 7, 1, 0, 0, 0, 4)

/* --- VoipLineStatus (class ID 141 / 0x008d) --- */
#define OMCI_ATTR_VOIPLINESTATUS_MANAGEDENTITYID                               OMCI_MAKE_ATTR(0x008d, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VOIPLINESTATUS_VOIPCODECUSED                                 OMCI_MAKE_ATTR(0x008d, 1, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VOIPLINESTATUS_VOIPVOICESERVERSTATUS                         OMCI_MAKE_ATTR(0x008d, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VOIPLINESTATUS_VOIPPORTSESSIONTYPE                           OMCI_MAKE_ATTR(0x008d, 3, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VOIPLINESTATUS_VOIPCALL1PACKETPERIOD                         OMCI_MAKE_ATTR(0x008d, 4, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VOIPLINESTATUS_VOIPCALL2PACKETPERIOD                         OMCI_MAKE_ATTR(0x008d, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VOIPLINESTATUS_VOIPCALL1DESTADDR                             OMCI_MAKE_ATTR(0x008d, 6, 1, 0, 0, 0, 25)
#define OMCI_ATTR_VOIPLINESTATUS_VOIPCALL2DESTADDR                             OMCI_MAKE_ATTR(0x008d, 7, 1, 0, 0, 0, 25)
#define OMCI_ATTR_VOIPLINESTATUS_VOIPLINESTATE                                 OMCI_MAKE_ATTR(0x008d, 8, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VOIPLINESTATUS_EMERGENCYCALLSTATUS                           OMCI_MAKE_ATTR(0x008d, 9, 1, 0, 0, 0, 1)

/* --- VoipMediaProfile (class ID 142 / 0x008e) --- */
#define OMCI_ATTR_VOIPMEDIAPROFILE_MANAGEDENTITYID                             OMCI_MAKE_ATTR(0x008e, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_VOIPMEDIAPROFILE_FAXMODE                                     OMCI_MAKE_ATTR(0x008e, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_VOICESERVICEPROFILEPOINTER                  OMCI_MAKE_ATTR(0x008e, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOIPMEDIAPROFILE_CODECSELECTION1STORDER                      OMCI_MAKE_ATTR(0x008e, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_PACKETPERIODSELECTION1STORDER               OMCI_MAKE_ATTR(0x008e, 4, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_SILENCESUPPRESSION1STORDER                  OMCI_MAKE_ATTR(0x008e, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_CODECSELECTION2NDORDER                      OMCI_MAKE_ATTR(0x008e, 6, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_PACKETPERIODSELECTION2NDORDER               OMCI_MAKE_ATTR(0x008e, 7, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_SILENCESUPPRESSION2NDORDER                  OMCI_MAKE_ATTR(0x008e, 8, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_CODECSELECTION3RDORDER                      OMCI_MAKE_ATTR(0x008e, 9, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_PACKETPERIODSELECTION3RDORDER               OMCI_MAKE_ATTR(0x008e, 10, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_SILENCESUPPRESSION3RDORDER                  OMCI_MAKE_ATTR(0x008e, 11, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_CODECSELECTION4THORDER                      OMCI_MAKE_ATTR(0x008e, 12, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_PACKETPERIODSELECTION4THORDER               OMCI_MAKE_ATTR(0x008e, 13, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_SILENCESUPPRESSION4THORDER                  OMCI_MAKE_ATTR(0x008e, 14, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_OOBDTMF                                     OMCI_MAKE_ATTR(0x008e, 15, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPMEDIAPROFILE_RTPPROFILEPOINTER                           OMCI_MAKE_ATTR(0x008e, 16, 1, 1, 1, 0, 2)

/* --- RtpProfileData (class ID 143 / 0x008f) --- */
#define OMCI_ATTR_RTPPROFILEDATA_MANAGEDENTITYID                               OMCI_MAKE_ATTR(0x008f, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_RTPPROFILEDATA_LOCALPORTMIN                                  OMCI_MAKE_ATTR(0x008f, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_RTPPROFILEDATA_LOCALPORTMAX                                  OMCI_MAKE_ATTR(0x008f, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_RTPPROFILEDATA_DSCPMARK                                      OMCI_MAKE_ATTR(0x008f, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_RTPPROFILEDATA_PIGGYBACKEVENTS                               OMCI_MAKE_ATTR(0x008f, 4, 1, 1, 1, 0, 1)
#define OMCI_ATTR_RTPPROFILEDATA_TONEEVENTS                                    OMCI_MAKE_ATTR(0x008f, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_RTPPROFILEDATA_DTMFEVENTS                                    OMCI_MAKE_ATTR(0x008f, 6, 1, 1, 1, 0, 1)
#define OMCI_ATTR_RTPPROFILEDATA_CASEVENTS                                     OMCI_MAKE_ATTR(0x008f, 7, 1, 1, 1, 0, 1)
#define OMCI_ATTR_RTPPROFILEDATA_IPHOSTCONFIGPOINTER                           OMCI_MAKE_ATTR(0x008f, 8, 1, 1, 0, 0, 2)

/* --- RtpPerformanceMonitoringHistoryData (class ID 144 / 0x0090) --- */
#define OMCI_ATTR_RTPPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID          OMCI_MAKE_ATTR(0x0090, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_RTPPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME          OMCI_MAKE_ATTR(0x0090, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_RTPPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID        OMCI_MAKE_ATTR(0x0090, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_RTPPERFORMANCEMONITORINGHISTORYDATA_RTPERRORS                OMCI_MAKE_ATTR(0x0090, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_RTPPERFORMANCEMONITORINGHISTORYDATA_PACKETLOSS               OMCI_MAKE_ATTR(0x0090, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_RTPPERFORMANCEMONITORINGHISTORYDATA_MAXIMUMJITTER            OMCI_MAKE_ATTR(0x0090, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_RTPPERFORMANCEMONITORINGHISTORYDATA_MAXIMUMTIMEBETWEENREALTIMETRANSPORTCONTROLPROTOCOLRTCPPACKETS OMCI_MAKE_ATTR(0x0090, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_RTPPERFORMANCEMONITORINGHISTORYDATA_BUFFERUNDERFLOWS         OMCI_MAKE_ATTR(0x0090, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_RTPPERFORMANCEMONITORINGHISTORYDATA_BUFFEROVERFLOWS          OMCI_MAKE_ATTR(0x0090, 8, 1, 0, 0, 0, 4)

/* --- NetworkDialPlanTable (class ID 145 / 0x0091) --- */
#define OMCI_ATTR_NETWORKDIALPLANTABLE_MANAGEDENTITYID                         OMCI_MAKE_ATTR(0x0091, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_NETWORKDIALPLANTABLE_DIALPLANNUMBER                          OMCI_MAKE_ATTR(0x0091, 1, 1, 0, 0, 0, 2)
#define OMCI_ATTR_NETWORKDIALPLANTABLE_DIALPLANTABLEMAXSIZE                    OMCI_MAKE_ATTR(0x0091, 2, 1, 0, 1, 0, 2)
#define OMCI_ATTR_NETWORKDIALPLANTABLE_CRITICALDIALTIMEOUT                     OMCI_MAKE_ATTR(0x0091, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_NETWORKDIALPLANTABLE_PARTIALDIALTIMEOUT                      OMCI_MAKE_ATTR(0x0091, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_NETWORKDIALPLANTABLE_DIALPLANFORMAT                          OMCI_MAKE_ATTR(0x0091, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_NETWORKDIALPLANTABLE_DIALPLANTABLE                           OMCI_MAKE_ATTR(0x0091, 6, 1, 1, 0, 1, 30)

/* --- VoipApplicationServiceProfile (class ID 146 / 0x0092) --- */
#define OMCI_ATTR_VOIPAPPLICATIONSERVICEPROFILE_MANAGEDENTITYID                OMCI_MAKE_ATTR(0x0092, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_VOIPAPPLICATIONSERVICEPROFILE_CIDFEATURES                    OMCI_MAKE_ATTR(0x0092, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPAPPLICATIONSERVICEPROFILE_CALLWAITINGFEATURES            OMCI_MAKE_ATTR(0x0092, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPAPPLICATIONSERVICEPROFILE_CALLPROGRESSORTRANSFERFEATURES OMCI_MAKE_ATTR(0x0092, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOIPAPPLICATIONSERVICEPROFILE_CALLPRESENTATIONFEATURES       OMCI_MAKE_ATTR(0x0092, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOIPAPPLICATIONSERVICEPROFILE_DIRECTCONNECTFEATURE           OMCI_MAKE_ATTR(0x0092, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VOIPAPPLICATIONSERVICEPROFILE_DIRECTCONNECTURIPOINTER        OMCI_MAKE_ATTR(0x0092, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOIPAPPLICATIONSERVICEPROFILE_BRIDGEDLINEAGENTURIPOINTER     OMCI_MAKE_ATTR(0x0092, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOIPAPPLICATIONSERVICEPROFILE_CONFERENCEFACTORYURIPOINTER    OMCI_MAKE_ATTR(0x0092, 8, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VOIPAPPLICATIONSERVICEPROFILE_DIALTONEFEATUREDELAYWARMLINETIMERNEW OMCI_MAKE_ATTR(0x0092, 9, 1, 1, 0, 0, 2)
#define OMCI_ATTR_VOIPAPPLICATIONSERVICEPROFILE_IPHOSTPOINTER                  OMCI_MAKE_ATTR(0x0092, 10, 1, 1, 0, 0, 2)

/* --- VoipFeatureAccessCodes (class ID 147 / 0x0093) --- */
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_MANAGEDENTITYID                       OMCI_MAKE_ATTR(0x0093, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_CANCELCALLWAITING                     OMCI_MAKE_ATTR(0x0093, 1, 1, 1, 0, 0, 5)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_CALLHOLD                              OMCI_MAKE_ATTR(0x0093, 2, 1, 1, 0, 0, 5)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_CALLPARK                              OMCI_MAKE_ATTR(0x0093, 3, 1, 1, 0, 0, 5)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_CALLERIDACTIVATE                      OMCI_MAKE_ATTR(0x0093, 4, 1, 1, 0, 0, 5)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_CALLERIDDEACTIVATE                    OMCI_MAKE_ATTR(0x0093, 5, 1, 1, 0, 0, 5)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_DONOTDISTURBACTIVATION                OMCI_MAKE_ATTR(0x0093, 6, 1, 1, 0, 0, 5)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_DONOTDISTURBDEACTIVATION              OMCI_MAKE_ATTR(0x0093, 7, 1, 1, 0, 0, 5)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_DONOTDISTURBPINCHANGE                 OMCI_MAKE_ATTR(0x0093, 8, 1, 1, 0, 0, 5)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_EMERGENCYSERVICENUMBER                OMCI_MAKE_ATTR(0x0093, 9, 1, 1, 0, 0, 5)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_INTERCOMSERVICE                       OMCI_MAKE_ATTR(0x0093, 10, 1, 1, 0, 0, 5)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_UNATTENDEDBLINDCALLTRANSFER           OMCI_MAKE_ATTR(0x0093, 11, 1, 1, 0, 0, 5)
#define OMCI_ATTR_VOIPFEATUREACCESSCODES_ATTENDEDCALLTRANSFER                  OMCI_MAKE_ATTR(0x0093, 12, 1, 1, 0, 0, 5)

/* --- AuthenticationSecurityMethod (class ID 148 / 0x0094) --- */
#define OMCI_ATTR_AUTHENTICATIONSECURITYMETHOD_MANAGEDENTITYID                 OMCI_MAKE_ATTR(0x0094, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_AUTHENTICATIONSECURITYMETHOD_VALIDATIONSCHEME                OMCI_MAKE_ATTR(0x0094, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_AUTHENTICATIONSECURITYMETHOD_USERNAME1                       OMCI_MAKE_ATTR(0x0094, 2, 1, 1, 0, 0, 25)
#define OMCI_ATTR_AUTHENTICATIONSECURITYMETHOD_PASSWORD                        OMCI_MAKE_ATTR(0x0094, 3, 1, 1, 0, 0, 25)
#define OMCI_ATTR_AUTHENTICATIONSECURITYMETHOD_REALM                           OMCI_MAKE_ATTR(0x0094, 4, 1, 1, 0, 0, 25)
#define OMCI_ATTR_AUTHENTICATIONSECURITYMETHOD_USERNAME2                       OMCI_MAKE_ATTR(0x0094, 5, 1, 1, 0, 0, 25)

/* --- SipConfigPortal (class ID 149 / 0x0095) --- */
#define OMCI_ATTR_SIPCONFIGPORTAL_MANAGEDENTITYID                              OMCI_MAKE_ATTR(0x0095, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_SIPCONFIGPORTAL_CONFIGURATIONTEXTTABLE                       OMCI_MAKE_ATTR(0x0095, 1, 1, 0, 0, 1, 25)

/* --- SipAgentConfigData (class ID 150 / 0x0096) --- */
#define OMCI_ATTR_SIPAGENTCONFIGDATA_MANAGEDENTITYID                           OMCI_MAKE_ATTR(0x0096, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_PROXYSERVERADDRESSPOINTER                 OMCI_MAKE_ATTR(0x0096, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_OUTBOUNDPROXYADDRESSPOINTER               OMCI_MAKE_ATTR(0x0096, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_PRIMARYSIPDNS                             OMCI_MAKE_ATTR(0x0096, 3, 1, 1, 1, 0, 4)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_SECONDARYSIPDNS                           OMCI_MAKE_ATTR(0x0096, 4, 1, 1, 1, 0, 4)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_TCPUDPPOINTER                             OMCI_MAKE_ATTR(0x0096, 5, 1, 1, 0, 0, 2)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_SIPREGEXPTIME                             OMCI_MAKE_ATTR(0x0096, 6, 1, 1, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_SIPREREGHEADSTARTTIME                     OMCI_MAKE_ATTR(0x0096, 7, 1, 1, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_HOSTPARTURI                               OMCI_MAKE_ATTR(0x0096, 8, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_SIPSTATUS                                 OMCI_MAKE_ATTR(0x0096, 9, 1, 0, 0, 0, 1)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_SIPREGISTRAR                              OMCI_MAKE_ATTR(0x0096, 10, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_SOFTSWITCH                                OMCI_MAKE_ATTR(0x0096, 11, 1, 1, 1, 0, 4)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_SIPRESPONSETABLE                          OMCI_MAKE_ATTR(0x0096, 12, 1, 1, 0, 1, 5)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_SIPOPTIONTRANSMITCONTROL                  OMCI_MAKE_ATTR(0x0096, 13, 1, 1, 1, 0, 1)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_SIPURIFORMAT                              OMCI_MAKE_ATTR(0x0096, 14, 1, 1, 1, 0, 1)
#define OMCI_ATTR_SIPAGENTCONFIGDATA_REDUNDANTSIPAGENTPOINTER                  OMCI_MAKE_ATTR(0x0096, 15, 1, 1, 1, 0, 2)

/* --- SipAgentPerformanceMonitoringHistoryData (class ID 151 / 0x0097) --- */
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x0097, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME     OMCI_MAKE_ATTR(0x0097, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID   OMCI_MAKE_ATTR(0x0097, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_TRANSACTIONS        OMCI_MAKE_ATTR(0x0097, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_RXINVITEREQS        OMCI_MAKE_ATTR(0x0097, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_RXINVITERETRANS     OMCI_MAKE_ATTR(0x0097, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_RXNONINVITEREQS     OMCI_MAKE_ATTR(0x0097, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_RXNONINVITERETRANS  OMCI_MAKE_ATTR(0x0097, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_RXRESPONSE          OMCI_MAKE_ATTR(0x0097, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_RXRESPONSERETRANSMISSIONS OMCI_MAKE_ATTR(0x0097, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_TXINVITEREQS        OMCI_MAKE_ATTR(0x0097, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_TXINVITERETRANS     OMCI_MAKE_ATTR(0x0097, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_TXNONINVITEREQS     OMCI_MAKE_ATTR(0x0097, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_TXNONINVITERETRANS  OMCI_MAKE_ATTR(0x0097, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_TXRESPONSE          OMCI_MAKE_ATTR(0x0097, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTPERFORMANCEMONITORINGHISTORYDATA_TXRESPONSERETRANSMISSIONS OMCI_MAKE_ATTR(0x0097, 15, 1, 0, 0, 0, 4)

/* --- SipCallInitiationPerformanceMonitoringHistoryData (class ID 152 / 0x0098) --- */
#define OMCI_ATTR_SIPCALLINITIATIONPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0098, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_SIPCALLINITIATIONPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x0098, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_SIPCALLINITIATIONPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0098, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPCALLINITIATIONPERFORMANCEMONITORINGHISTORYDATA_FAILEDTOCONNECTCOUNTER OMCI_MAKE_ATTR(0x0098, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPCALLINITIATIONPERFORMANCEMONITORINGHISTORYDATA_FAILEDTOVALIDATECOUNTER OMCI_MAKE_ATTR(0x0098, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPCALLINITIATIONPERFORMANCEMONITORINGHISTORYDATA_TIMEOUTCOUNTER OMCI_MAKE_ATTR(0x0098, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPCALLINITIATIONPERFORMANCEMONITORINGHISTORYDATA_FAILURERECEIVEDCOUNTER OMCI_MAKE_ATTR(0x0098, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPCALLINITIATIONPERFORMANCEMONITORINGHISTORYDATA_FAILEDTOAUTHENTICATECOUNTER OMCI_MAKE_ATTR(0x0098, 7, 1, 0, 0, 0, 4)

/* --- SipUserData (class ID 153 / 0x0099) --- */
#define OMCI_ATTR_SIPUSERDATA_MANAGEDENTITYID                                  OMCI_MAKE_ATTR(0x0099, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_SIPUSERDATA_SIPAGENTPOINTER                                  OMCI_MAKE_ATTR(0x0099, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPUSERDATA_USERPARTAOR                                      OMCI_MAKE_ATTR(0x0099, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPUSERDATA_SIPDISPLAYNAME                                   OMCI_MAKE_ATTR(0x0099, 3, 1, 1, 0, 0, 25)
#define OMCI_ATTR_SIPUSERDATA_USERNAMEANDPASSWORD                              OMCI_MAKE_ATTR(0x0099, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPUSERDATA_VOICEMAILSERVERSIPURI                            OMCI_MAKE_ATTR(0x0099, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPUSERDATA_VOICEMAILSUBSCRIPTIONEXPIRATIONTIME              OMCI_MAKE_ATTR(0x0099, 6, 1, 1, 1, 0, 4)
#define OMCI_ATTR_SIPUSERDATA_NETWORKDIALPLANPOINTER                           OMCI_MAKE_ATTR(0x0099, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPUSERDATA_APPLICATIONSERVICESPROFILEPOINTER                OMCI_MAKE_ATTR(0x0099, 8, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPUSERDATA_FEATURECODEPOINTER                               OMCI_MAKE_ATTR(0x0099, 9, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPUSERDATA_PPTPPOINTER                                      OMCI_MAKE_ATTR(0x0099, 10, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPUSERDATA_RELEASETIMER                                     OMCI_MAKE_ATTR(0x0099, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_SIPUSERDATA_RECEIVEROFFHOOKROHTIMER                          OMCI_MAKE_ATTR(0x0099, 12, 1, 1, 0, 0, 1)

/* --- MgcConfigPortal (class ID 154 / 0x009a) --- */
#define OMCI_ATTR_MGCCONFIGPORTAL_MANAGEDENTITYID                              OMCI_MAKE_ATTR(0x009a, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MGCCONFIGPORTAL_CONFIGURATIONTEXTTABLE                       OMCI_MAKE_ATTR(0x009a, 1, 1, 0, 0, 1, 25)

/* --- MgcConfigData (class ID 155 / 0x009b) --- */
#define OMCI_ATTR_MGCCONFIGDATA_MANAGEDENTITYID                                OMCI_MAKE_ATTR(0x009b, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MGCCONFIGDATA_PRIMARYMGC                                     OMCI_MAKE_ATTR(0x009b, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MGCCONFIGDATA_SECONDARYMGC                                   OMCI_MAKE_ATTR(0x009b, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MGCCONFIGDATA_TCPUDPPOINTER                                  OMCI_MAKE_ATTR(0x009b, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MGCCONFIGDATA_VERSION                                        OMCI_MAKE_ATTR(0x009b, 4, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MGCCONFIGDATA_MESSAGEFORMAT                                  OMCI_MAKE_ATTR(0x009b, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MGCCONFIGDATA_MAXIMUMRETRYTIME                               OMCI_MAKE_ATTR(0x009b, 6, 1, 1, 0, 0, 2)
#define OMCI_ATTR_MGCCONFIGDATA_MAXIMUMRETRYATTEMPTS                           OMCI_MAKE_ATTR(0x009b, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MGCCONFIGDATA_SERVICECHANGEDELAY                             OMCI_MAKE_ATTR(0x009b, 8, 1, 1, 0, 0, 2)
#define OMCI_ATTR_MGCCONFIGDATA_TERMINATIONIDBASE                              OMCI_MAKE_ATTR(0x009b, 9, 1, 1, 0, 0, 25)
#define OMCI_ATTR_MGCCONFIGDATA_SOFTSWITCH                                     OMCI_MAKE_ATTR(0x009b, 10, 1, 1, 1, 0, 4)
#define OMCI_ATTR_MGCCONFIGDATA_MESSAGEIDPOINTER                               OMCI_MAKE_ATTR(0x009b, 11, 1, 1, 1, 0, 2)

/* --- MgcPerformanceMonitoringHistoryData (class ID 156 / 0x009c) --- */
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID          OMCI_MAKE_ATTR(0x009c, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME          OMCI_MAKE_ATTR(0x009c, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID        OMCI_MAKE_ATTR(0x009c, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDMESSAGES         OMCI_MAKE_ATTR(0x009c, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDOCTETS           OMCI_MAKE_ATTR(0x009c, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_SENTMESSAGES             OMCI_MAKE_ATTR(0x009c, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_SENTOCTETS               OMCI_MAKE_ATTR(0x009c, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_PROTOCOLERRORS           OMCI_MAKE_ATTR(0x009c, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_TRANSPORTLOSSES          OMCI_MAKE_ATTR(0x009c, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_LASTDETECTEDEVENT        OMCI_MAKE_ATTR(0x009c, 9, 1, 0, 0, 0, 1)
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_LASTDETECTEDEVENTTIME    OMCI_MAKE_ATTR(0x009c, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MGCPERFORMANCEMONITORINGHISTORYDATA_LASTDETECTEDRESETTIME    OMCI_MAKE_ATTR(0x009c, 11, 1, 0, 0, 0, 4)

/* --- LargeString (class ID 157 / 0x009d) --- */
#define OMCI_ATTR_LARGESTRING_MANAGEDENTITYID                                  OMCI_MAKE_ATTR(0x009d, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_LARGESTRING_NUMBEROFPARTS                                    OMCI_MAKE_ATTR(0x009d, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_LARGESTRING_PART1                                            OMCI_MAKE_ATTR(0x009d, 2, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART2                                            OMCI_MAKE_ATTR(0x009d, 3, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART3                                            OMCI_MAKE_ATTR(0x009d, 4, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART4                                            OMCI_MAKE_ATTR(0x009d, 5, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART5                                            OMCI_MAKE_ATTR(0x009d, 6, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART6                                            OMCI_MAKE_ATTR(0x009d, 7, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART7                                            OMCI_MAKE_ATTR(0x009d, 8, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART8                                            OMCI_MAKE_ATTR(0x009d, 9, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART9                                            OMCI_MAKE_ATTR(0x009d, 10, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART10                                           OMCI_MAKE_ATTR(0x009d, 11, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART11                                           OMCI_MAKE_ATTR(0x009d, 12, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART12                                           OMCI_MAKE_ATTR(0x009d, 13, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART13                                           OMCI_MAKE_ATTR(0x009d, 14, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART14                                           OMCI_MAKE_ATTR(0x009d, 15, 1, 1, 0, 0, 25)
#define OMCI_ATTR_LARGESTRING_PART15                                           OMCI_MAKE_ATTR(0x009d, 16, 1, 1, 0, 0, 25)

/* --- OnuRemoteDebug (class ID 158 / 0x009e) --- */
#define OMCI_ATTR_ONUREMOTEDEBUG_MANAGEDENTITYID                               OMCI_MAKE_ATTR(0x009e, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONUREMOTEDEBUG_COMMANDFORMAT                                 OMCI_MAKE_ATTR(0x009e, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONUREMOTEDEBUG_COMMAND                                       OMCI_MAKE_ATTR(0x009e, 2, 0, 1, 0, 0, 25)
#define OMCI_ATTR_ONUREMOTEDEBUG_REPLYTABLE                                    OMCI_MAKE_ATTR(0x009e, 3, 1, 0, 0, 1, 31)

/* --- EquipmentExtensionPackage (class ID 160 / 0x00a0) --- */
#define OMCI_ATTR_EQUIPMENTEXTENSIONPACKAGE_MANAGEDENTITYID                    OMCI_MAKE_ATTR(0x00a0, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_EQUIPMENTEXTENSIONPACKAGE_ENVIRONMENTALSENSE                 OMCI_MAKE_ATTR(0x00a0, 1, 1, 1, 0, 0, 2)
#define OMCI_ATTR_EQUIPMENTEXTENSIONPACKAGE_CONTACTCLOSUREOUTPUT               OMCI_MAKE_ATTR(0x00a0, 2, 1, 1, 0, 0, 2)

/* --- PhysicalPathTerminationPointMocaUni (class ID 162 / 0x00a2) --- */
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_MANAGEDENTITYID          OMCI_MAKE_ATTR(0x00a2, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_LOOPBACKCONFIGURATION    OMCI_MAKE_ATTR(0x00a2, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_ADMINISTRATIVESTATE      OMCI_MAKE_ATTR(0x00a2, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_OPERATIONALSTATE         OMCI_MAKE_ATTR(0x00a2, 3, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_MAXFRAMESIZE             OMCI_MAKE_ATTR(0x00a2, 4, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_ARC                      OMCI_MAKE_ATTR(0x00a2, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_ARCINTERVAL              OMCI_MAKE_ATTR(0x00a2, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_PPPOEFILTER              OMCI_MAKE_ATTR(0x00a2, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_NETWORKSTATUS            OMCI_MAKE_ATTR(0x00a2, 8, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_PASSWORD                 OMCI_MAKE_ATTR(0x00a2, 9, 1, 1, 0, 0, 17)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_PRIVACYENABLED           OMCI_MAKE_ATTR(0x00a2, 10, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_MINIMUMBANDWIDTHALARMTHRESHOLD OMCI_MAKE_ATTR(0x00a2, 11, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_FREQUENCYMASK            OMCI_MAKE_ATTR(0x00a2, 12, 1, 1, 0, 0, 4)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_RFCHANNEL                OMCI_MAKE_ATTR(0x00a2, 13, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTMOCAUNI_LASTOPERATIONALFREQUENCY OMCI_MAKE_ATTR(0x00a2, 14, 1, 0, 0, 0, 2)

/* --- MocaEthernetPerformanceMonitoringHistoryData (class ID 163 / 0x00a3) --- */
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x00a3, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x00a3, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x00a3, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_INCOMINGUNICASTPACKETS OMCI_MAKE_ATTR(0x00a3, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_INCOMINGDISCARDEDPACKETS OMCI_MAKE_ATTR(0x00a3, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_INCOMINGERROREDPACKETS OMCI_MAKE_ATTR(0x00a3, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_INCOMINGUNKNOWNPACKETS OMCI_MAKE_ATTR(0x00a3, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_INCOMINGMULTICASTPACKETS OMCI_MAKE_ATTR(0x00a3, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_INCOMINGBROADCASTPACKETS OMCI_MAKE_ATTR(0x00a3, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_INCOMINGOCTETS  OMCI_MAKE_ATTR(0x00a3, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_OUTGOINGUNICASTPACKETS OMCI_MAKE_ATTR(0x00a3, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_OUTGOINGDISCARDEDPACKETS OMCI_MAKE_ATTR(0x00a3, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_OUTGOINGERROREDPACKETS OMCI_MAKE_ATTR(0x00a3, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_OUTGOINGUNKNOWNPACKETS OMCI_MAKE_ATTR(0x00a3, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_OUTGOINGMULTICASTPACKETS OMCI_MAKE_ATTR(0x00a3, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_OUTGOINGBROADCASTPACKETS OMCI_MAKE_ATTR(0x00a3, 15, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAETHERNETPERFORMANCEMONITORINGHISTORYDATA_OUTGOINGOCTETS  OMCI_MAKE_ATTR(0x00a3, 16, 1, 0, 0, 0, 4)

/* --- MocaInterfacePerformanceMonitoringHistoryData (class ID 164 / 0x00a4) --- */
#define OMCI_ATTR_MOCAINTERFACEPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x00a4, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MOCAINTERFACEPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x00a4, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_MOCAINTERFACEPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x00a4, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MOCAINTERFACEPERFORMANCEMONITORINGHISTORYDATA_PHYTXBROADCASTRATE OMCI_MAKE_ATTR(0x00a4, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MOCAINTERFACEPERFORMANCEMONITORINGHISTORYDATA_NODETABLE      OMCI_MAKE_ATTR(0x00a4, 4, 1, 0, 0, 1, 31)

/* --- Vdsl2LineConfigurationExtensions (class ID 165 / 0x00a5) --- */
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_MANAGEDENTITYID             OMCI_MAKE_ATTR(0x00a5, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_VDSL2PROFILESENABLING       OMCI_MAKE_ATTR(0x00a5, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_VDSL2PSDMASKCLASSSELECTIONCLASSMASK OMCI_MAKE_ATTR(0x00a5, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_VDSL2LIMITPSDMASKS          OMCI_MAKE_ATTR(0x00a5, 3, 1, 1, 1, 0, 8)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_VDSL2US0DISABLING           OMCI_MAKE_ATTR(0x00a5, 4, 1, 1, 1, 0, 8)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_VDSL2US0PSDMASKS            OMCI_MAKE_ATTR(0x00a5, 5, 1, 1, 1, 0, 4)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_VDSL2CARMASKTABLE           OMCI_MAKE_ATTR(0x00a5, 6, 1, 1, 0, 1, 5)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_CARMASKVALID                OMCI_MAKE_ATTR(0x00a5, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_UPBOSHAPED                  OMCI_MAKE_ATTR(0x00a5, 8, 1, 1, 0, 0, 23)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_CYCLICEXTENSION             OMCI_MAKE_ATTR(0x00a5, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_DOWNSTREAMSIGNALTONOISERATIOSNRMODE OMCI_MAKE_ATTR(0x00a5, 10, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_UPSTREAMSNRMODE             OMCI_MAKE_ATTR(0x00a5, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_TRANSMITTERREFERREDVIRTUALNOISEDOWNSTREAMTABLE OMCI_MAKE_ATTR(0x00a5, 12, 1, 1, 0, 1, 3)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_TRANSMITTERREFERREDVIRTUALNOISEUPSTREAMTABLE OMCI_MAKE_ATTR(0x00a5, 13, 1, 1, 0, 1, 3)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_DPBOSHAPED                  OMCI_MAKE_ATTR(0x00a5, 14, 1, 1, 0, 0, 15)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_UPBOKLREFPB                 OMCI_MAKE_ATTR(0x00a5, 15, 1, 1, 0, 0, 2)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS_UPBOSHAPEDAELEMODEUPBOELMT  OMCI_MAKE_ATTR(0x00a5, 16, 1, 1, 0, 0, 1)

/* --- Vdsl2LineInventoryAndStatusDataPart1 (class ID 168 / 0x00a8) --- */
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_MANAGEDENTITYID         OMCI_MAKE_ATTR(0x00a8, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_VDSL2TRANSMISSIONSYSTEMCAPABILITYXTUC OMCI_MAKE_ATTR(0x00a8, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_VDSL2TRANSMISSIONSYSTEM OMCI_MAKE_ATTR(0x00a8, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_VDSL2PROFILE            OMCI_MAKE_ATTR(0x00a8, 3, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_VDSL2LIMITPSDMASKANDBANDPLAN OMCI_MAKE_ATTR(0x00a8, 4, 1, 0, 0, 0, 8)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_VDSL2US0PSDMASK         OMCI_MAKE_ATTR(0x00a8, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_ACTSNRMODEDS            OMCI_MAKE_ATTR(0x00a8, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_HLINGDS                 OMCI_MAKE_ATTR(0x00a8, 7, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_HLOGGDS                 OMCI_MAKE_ATTR(0x00a8, 8, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_QLNGDS                  OMCI_MAKE_ATTR(0x00a8, 9, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_SNRGDS                  OMCI_MAKE_ATTR(0x00a8, 10, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_MREFPSDDSTABLE          OMCI_MAKE_ATTR(0x00a8, 11, 1, 0, 0, 1, 3)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_TRELLISDS               OMCI_MAKE_ATTR(0x00a8, 12, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_ACTUALRATEADAPTATIONMODEDOWNSTREAM OMCI_MAKE_ATTR(0x00a8, 13, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_ACTUALIMPULSENOISEPROTECTIONROBUSTOPERATIONSCHANNELROCDOWNSTREAM OMCI_MAKE_ATTR(0x00a8, 14, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART1_SNRMARGINROCDOWNSTREAM  OMCI_MAKE_ATTR(0x00a8, 15, 1, 0, 0, 0, 2)

/* --- Vdsl2LineInventoryAndStatusDataPart2 (class ID 169 / 0x00a9) --- */
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_MANAGEDENTITYID         OMCI_MAKE_ATTR(0x00a9, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_VDSL2TRANSMISSIONSYSTEMCAPABILITYXTUR OMCI_MAKE_ATTR(0x00a9, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_ACTSNRMODEUS            OMCI_MAKE_ATTR(0x00a9, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_UPBOKLE                 OMCI_MAKE_ATTR(0x00a9, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_HLINGUS                 OMCI_MAKE_ATTR(0x00a9, 4, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_HLOGGUS                 OMCI_MAKE_ATTR(0x00a9, 5, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_QLNGUS                  OMCI_MAKE_ATTR(0x00a9, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_SNRGUS                  OMCI_MAKE_ATTR(0x00a9, 7, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_MREFPSDUSTABLE          OMCI_MAKE_ATTR(0x00a9, 8, 1, 0, 0, 1, 3)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_TRELLISUS               OMCI_MAKE_ATTR(0x00a9, 9, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_ACTUALCE                OMCI_MAKE_ATTR(0x00a9, 10, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_UPBOKLER                OMCI_MAKE_ATTR(0x00a9, 11, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_ACTUALRATEADAPTATIONMODEUPSTREAM OMCI_MAKE_ATTR(0x00a9, 12, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_ACTUALIMPULSENOISEPROTECTIONROCUPSTREAM OMCI_MAKE_ATTR(0x00a9, 13, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART2_SNRMARGINROCUPSTREAM    OMCI_MAKE_ATTR(0x00a9, 14, 1, 0, 0, 0, 2)

/* --- Vdsl2LineInventoryAndStatusDataPart3 (class ID 170 / 0x00aa) --- */
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_MANAGEDENTITYID         OMCI_MAKE_ATTR(0x00aa, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_UPSTREAMBANDSCOUNT      OMCI_MAKE_ATTR(0x00aa, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_DOWNSTREAMBANDSCOUNT    OMCI_MAKE_ATTR(0x00aa, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_DOWNSTREAMLINEATTENUATIONPERBAND OMCI_MAKE_ATTR(0x00aa, 3, 1, 0, 0, 0, 3)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_UPSTREAMLINEATTENUATIONPERBAND OMCI_MAKE_ATTR(0x00aa, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_DOWNSTREAMSIGNALATTENUATIONPERBAND OMCI_MAKE_ATTR(0x00aa, 5, 1, 0, 0, 0, 3)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_UPSTREAMSIGNALATTENUATIONPERBAND OMCI_MAKE_ATTR(0x00aa, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_DOWNSTREAMSNRMARGINPERBAND OMCI_MAKE_ATTR(0x00aa, 7, 1, 0, 0, 0, 3)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_UPSTREAMSNRMARGINPERBAND OMCI_MAKE_ATTR(0x00aa, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_DOWNSTREAMLINEATTENUATIONEXTENSION OMCI_MAKE_ATTR(0x00aa, 9, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_UPSTREAMLINEATTENUATIONEXTENSION OMCI_MAKE_ATTR(0x00aa, 10, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_DOWNSTREAMSIGNALATTENUATIONEXTENSION OMCI_MAKE_ATTR(0x00aa, 11, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_UPSTREAMSIGNALATTENUATIONEXTENSION OMCI_MAKE_ATTR(0x00aa, 12, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_DOWNSTREAMSNRMARGINEXTENSION OMCI_MAKE_ATTR(0x00aa, 13, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART3_UPSTREAMSNRMARGINEXTENSION OMCI_MAKE_ATTR(0x00aa, 14, 1, 0, 0, 0, 1)

/* --- ExtendedVlanTaggingOperationConfigurationData (class ID 171 / 0x00ab) --- */
#define OMCI_ATTR_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x00ab, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA_ASSOCIATIONTYPE OMCI_MAKE_ATTR(0x00ab, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA_RECEIVEDFRAMEVLANTAGGINGOPERATIONTABLEMAXSIZE OMCI_MAKE_ATTR(0x00ab, 2, 1, 0, 0, 0, 2)
#define OMCI_ATTR_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA_INPUTTPID      OMCI_MAKE_ATTR(0x00ab, 3, 1, 1, 0, 0, 2)
#define OMCI_ATTR_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA_OUTPUTTPID     OMCI_MAKE_ATTR(0x00ab, 4, 1, 1, 0, 0, 2)
#define OMCI_ATTR_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA_DOWNSTREAMMODE OMCI_MAKE_ATTR(0x00ab, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA_RECEIVEDFRAMEVLANTAGGINGOPERATIONTABLE OMCI_MAKE_ATTR(0x00ab, 6, 1, 1, 0, 1, 16)
#define OMCI_ATTR_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA_ASSOCIATEDMEPOINTER OMCI_MAKE_ATTR(0x00ab, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA_DSCPTOPBITMAPPING OMCI_MAKE_ATTR(0x00ab, 8, 1, 1, 0, 0, 24)
#define OMCI_ATTR_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA_ENHANCEDMODE   OMCI_MAKE_ATTR(0x00ab, 9, 1, 0, 1, 0, 1)
#define OMCI_ATTR_EXTENDEDVLANTAGGINGOPERATIONCONFIGURATIONDATA_ENHANCEDRECEIVEDFRAMECLASSIFICATIONANDPROCESSINGTABLE OMCI_MAKE_ATTR(0x00ab, 10, 1, 1, 0, 1, 28)

/* --- OnuG (class ID 256 / 0x0100) --- */
#define OMCI_ATTR_ONUG_MANAGEDENTITYID                                         OMCI_MAKE_ATTR(0x0100, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONUG_VENDORID                                                OMCI_MAKE_ATTR(0x0100, 1, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ONUG_VERSION                                                 OMCI_MAKE_ATTR(0x0100, 2, 1, 0, 0, 0, 14)
#define OMCI_ATTR_ONUG_SERIALNUMBER                                            OMCI_MAKE_ATTR(0x0100, 3, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ONUG_TRAFFICMANAGEMENTOPTION                                 OMCI_MAKE_ATTR(0x0100, 4, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONUG_DEPRECATED                                              OMCI_MAKE_ATTR(0x0100, 5, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONUG_BATTERYBACKUP                                           OMCI_MAKE_ATTR(0x0100, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ONUG_ADMINISTRATIVESTATE                                     OMCI_MAKE_ATTR(0x0100, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ONUG_OPERATIONALSTATE                                        OMCI_MAKE_ATTR(0x0100, 8, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONUG_ONUSURVIVALTIME                                         OMCI_MAKE_ATTR(0x0100, 9, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONUG_LOGICALONUID                                            OMCI_MAKE_ATTR(0x0100, 10, 1, 0, 0, 0, 24)
#define OMCI_ATTR_ONUG_LOGICALPASSWORD                                         OMCI_MAKE_ATTR(0x0100, 11, 1, 0, 0, 0, 12)
#define OMCI_ATTR_ONUG_CREDENTIALSSTATUS                                       OMCI_MAKE_ATTR(0x0100, 12, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ONUG_EXTENDEDTCLAYEROPTIONS                                  OMCI_MAKE_ATTR(0x0100, 13, 1, 0, 0, 0, 2)

/* --- Onu2G (class ID 257 / 0x0101) --- */
#define OMCI_ATTR_ONU2G_MANAGEDENTITYID                                        OMCI_MAKE_ATTR(0x0101, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONU2G_EQUIPMENTID                                            OMCI_MAKE_ATTR(0x0101, 1, 1, 0, 0, 0, 20)
#define OMCI_ATTR_ONU2G_OPTICALNETWORKUNITMANAGEMENTANDCONTROLCHANNELOMCCVERSION OMCI_MAKE_ATTR(0x0101, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONU2G_VENDORPRODUCTCODE                                      OMCI_MAKE_ATTR(0x0101, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONU2G_SECURITYCAPABILITY                                     OMCI_MAKE_ATTR(0x0101, 4, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONU2G_SECURITYMODE                                           OMCI_MAKE_ATTR(0x0101, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ONU2G_TOTALPRIORITYQUEUENUMBER                               OMCI_MAKE_ATTR(0x0101, 6, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONU2G_TOTALTRAFFICSCHEDULERNUMBER                            OMCI_MAKE_ATTR(0x0101, 7, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONU2G_DEPRECATED                                             OMCI_MAKE_ATTR(0x0101, 8, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONU2G_TOTALGEMPORTIDNUMBER                                   OMCI_MAKE_ATTR(0x0101, 9, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONU2G_SYSUPTIME                                              OMCI_MAKE_ATTR(0x0101, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ONU2G_CONNECTIVITYCAPABILITY                                 OMCI_MAKE_ATTR(0x0101, 11, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONU2G_CURRENTCONNECTIVITYMODE                                OMCI_MAKE_ATTR(0x0101, 12, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ONU2G_QUALITYOFSERVICEQOSCONFIGURATIONFLEXIBILITY            OMCI_MAKE_ATTR(0x0101, 13, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONU2G_PRIORITYQUEUESCALEFACTOR                               OMCI_MAKE_ATTR(0x0101, 14, 1, 1, 0, 0, 2)

/* --- TCont (class ID 262 / 0x0106) --- */
#define OMCI_ATTR_TCONT_MANAGEDENTITYID                                        OMCI_MAKE_ATTR(0x0106, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TCONT_ALLOCID                                                OMCI_MAKE_ATTR(0x0106, 1, 1, 1, 0, 0, 2)
#define OMCI_ATTR_TCONT_DEPRECATED                                             OMCI_MAKE_ATTR(0x0106, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TCONT_POLICY                                                 OMCI_MAKE_ATTR(0x0106, 3, 1, 1, 0, 0, 1)

/* --- AniG (class ID 263 / 0x0107) --- */
#define OMCI_ATTR_ANIG_MANAGEDENTITYID                                         OMCI_MAKE_ATTR(0x0107, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ANIG_SRINDICATION                                            OMCI_MAKE_ATTR(0x0107, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ANIG_TOTALTCONTNUMBER                                        OMCI_MAKE_ATTR(0x0107, 2, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ANIG_GEMBLOCKLENGTH                                          OMCI_MAKE_ATTR(0x0107, 3, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ANIG_PIGGYBACKDBAREPORTING                                   OMCI_MAKE_ATTR(0x0107, 4, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ANIG_DEPRECATED                                              OMCI_MAKE_ATTR(0x0107, 5, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ANIG_SIGNALFAILTHRESHOLD                                     OMCI_MAKE_ATTR(0x0107, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ANIG_SIGNALDEGRADETHRESHOLD                                  OMCI_MAKE_ATTR(0x0107, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ANIG_ARC                                                     OMCI_MAKE_ATTR(0x0107, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ANIG_ARCINTERVAL                                             OMCI_MAKE_ATTR(0x0107, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ANIG_OPTICALSIGNALLEVEL                                      OMCI_MAKE_ATTR(0x0107, 10, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ANIG_LOWEROPTICALTHRESHOLD                                   OMCI_MAKE_ATTR(0x0107, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ANIG_UPPEROPTICALTHRESHOLD                                   OMCI_MAKE_ATTR(0x0107, 12, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ANIG_ONURESPONSETIME                                         OMCI_MAKE_ATTR(0x0107, 13, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ANIG_TRANSMITOPTICALLEVEL                                    OMCI_MAKE_ATTR(0x0107, 14, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ANIG_LOWERTRANSMITPOWERTHRESHOLD                             OMCI_MAKE_ATTR(0x0107, 15, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ANIG_UPPERTRANSMITPOWERTHRESHOLD                             OMCI_MAKE_ATTR(0x0107, 16, 1, 1, 0, 0, 1)

/* --- UniG (class ID 264 / 0x0108) --- */
#define OMCI_ATTR_UNIG_MANAGEDENTITYID                                         OMCI_MAKE_ATTR(0x0108, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_UNIG_DEPRECATED                                              OMCI_MAKE_ATTR(0x0108, 1, 1, 1, 0, 0, 2)
#define OMCI_ATTR_UNIG_ADMINISTRATIVESTATE                                     OMCI_MAKE_ATTR(0x0108, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_UNIG_MANAGEMENTCAPABILITY                                    OMCI_MAKE_ATTR(0x0108, 3, 1, 0, 0, 0, 1)
#define OMCI_ATTR_UNIG_NONOMCIMANAGEMENTIDENTIFIER                             OMCI_MAKE_ATTR(0x0108, 4, 1, 1, 0, 0, 2)
#define OMCI_ATTR_UNIG_RELAYAGENTOPTIONS                                       OMCI_MAKE_ATTR(0x0108, 5, 1, 1, 0, 0, 2)

/* --- GemInterworkingTerminationPoint (class ID 266 / 0x010a) --- */
#define OMCI_ATTR_GEMINTERWORKINGTERMINATIONPOINT_MANAGEDENTITYID              OMCI_MAKE_ATTR(0x010a, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_GEMINTERWORKINGTERMINATIONPOINT_GEMPORTNETWORKCTPCONNECTIVITYPOINTER OMCI_MAKE_ATTR(0x010a, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GEMINTERWORKINGTERMINATIONPOINT_INTERWORKINGOPTION           OMCI_MAKE_ATTR(0x010a, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_GEMINTERWORKINGTERMINATIONPOINT_SERVICEPROFILEPOINTER        OMCI_MAKE_ATTR(0x010a, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GEMINTERWORKINGTERMINATIONPOINT_INTERWORKINGTERMINATIONPOINTPOINTER OMCI_MAKE_ATTR(0x010a, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GEMINTERWORKINGTERMINATIONPOINT_PPTPCOUNTER                  OMCI_MAKE_ATTR(0x010a, 5, 1, 0, 0, 0, 1)
#define OMCI_ATTR_GEMINTERWORKINGTERMINATIONPOINT_OPERATIONALSTATE             OMCI_MAKE_ATTR(0x010a, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_GEMINTERWORKINGTERMINATIONPOINT_GALPROFILEPOINTER            OMCI_MAKE_ATTR(0x010a, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GEMINTERWORKINGTERMINATIONPOINT_GALLOOPBACKCONFIGURATION     OMCI_MAKE_ATTR(0x010a, 8, 1, 1, 0, 0, 1)

/* --- GemPortNetworkCtp (class ID 268 / 0x010c) --- */
#define OMCI_ATTR_GEMPORTNETWORKCTP_MANAGEDENTITYID                            OMCI_MAKE_ATTR(0x010c, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_GEMPORTNETWORKCTP_PORTID                                     OMCI_MAKE_ATTR(0x010c, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GEMPORTNETWORKCTP_TCONTPOINTER                               OMCI_MAKE_ATTR(0x010c, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GEMPORTNETWORKCTP_DIRECTION                                  OMCI_MAKE_ATTR(0x010c, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_GEMPORTNETWORKCTP_TRAFFICMANAGEMENTPOINTERFORUPSTREAM        OMCI_MAKE_ATTR(0x010c, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GEMPORTNETWORKCTP_TRAFFICDESCRIPTORPROFILEPOINTERFORUPSTREAM OMCI_MAKE_ATTR(0x010c, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GEMPORTNETWORKCTP_UNICOUNTER                                 OMCI_MAKE_ATTR(0x010c, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_GEMPORTNETWORKCTP_PRIORITYQUEUEPOINTERFORDOWNSTREAM          OMCI_MAKE_ATTR(0x010c, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GEMPORTNETWORKCTP_ENCRYPTIONSTATE                            OMCI_MAKE_ATTR(0x010c, 8, 1, 0, 0, 0, 1)
#define OMCI_ATTR_GEMPORTNETWORKCTP_TRAFFICDESCRIPTORPROFILEPOINTERFORDOWNSTREAM OMCI_MAKE_ATTR(0x010c, 9, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GEMPORTNETWORKCTP_ENCRYPTIONKEYRING                          OMCI_MAKE_ATTR(0x010c, 10, 1, 1, 1, 0, 1)

/* --- VpNetworkCtp (class ID 269 / 0x010d) --- */
#define OMCI_ATTR_VPNETWORKCTP_MANAGEDENTITYID                                 OMCI_MAKE_ATTR(0x010d, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_VPNETWORKCTP_VPIVALUE                                        OMCI_MAKE_ATTR(0x010d, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VPNETWORKCTP_UNIPOINTER                                      OMCI_MAKE_ATTR(0x010d, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VPNETWORKCTP_DIRECTION                                       OMCI_MAKE_ATTR(0x010d, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VPNETWORKCTP_DEPRECATED1                                     OMCI_MAKE_ATTR(0x010d, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VPNETWORKCTP_DEPRECATED2                                     OMCI_MAKE_ATTR(0x010d, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VPNETWORKCTP_DEPRECATED3                                     OMCI_MAKE_ATTR(0x010d, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VPNETWORKCTP_DEPRECATED4                                     OMCI_MAKE_ATTR(0x010d, 7, 1, 0, 0, 0, 1)

/* --- GalEthernetProfile (class ID 272 / 0x0110) --- */
#define OMCI_ATTR_GALETHERNETPROFILE_MANAGEDENTITYID                           OMCI_MAKE_ATTR(0x0110, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_GALETHERNETPROFILE_MAXIMUMGEMPAYLOADSIZE                     OMCI_MAKE_ATTR(0x0110, 1, 1, 1, 1, 0, 2)

/* --- ThresholdData1 (class ID 273 / 0x0111) --- */
#define OMCI_ATTR_THRESHOLDDATA1_MANAGEDENTITYID                               OMCI_MAKE_ATTR(0x0111, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_THRESHOLDDATA1_THRESHOLDVALUE1                               OMCI_MAKE_ATTR(0x0111, 1, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA1_THRESHOLDVALUE2                               OMCI_MAKE_ATTR(0x0111, 2, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA1_THRESHOLDVALUE3                               OMCI_MAKE_ATTR(0x0111, 3, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA1_THRESHOLDVALUE4                               OMCI_MAKE_ATTR(0x0111, 4, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA1_THRESHOLDVALUE5                               OMCI_MAKE_ATTR(0x0111, 5, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA1_THRESHOLDVALUE6                               OMCI_MAKE_ATTR(0x0111, 6, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA1_THRESHOLDVALUE7                               OMCI_MAKE_ATTR(0x0111, 7, 1, 1, 1, 0, 4)

/* --- ThresholdData2 (class ID 274 / 0x0112) --- */
#define OMCI_ATTR_THRESHOLDDATA2_MANAGEDENTITYID                               OMCI_MAKE_ATTR(0x0112, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_THRESHOLDDATA2_THRESHOLDVALUE8                               OMCI_MAKE_ATTR(0x0112, 1, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA2_THRESHOLDVALUE9                               OMCI_MAKE_ATTR(0x0112, 2, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA2_THRESHOLDVALUE10                              OMCI_MAKE_ATTR(0x0112, 3, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA2_THRESHOLDVALUE11                              OMCI_MAKE_ATTR(0x0112, 4, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA2_THRESHOLDVALUE12                              OMCI_MAKE_ATTR(0x0112, 5, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA2_THRESHOLDVALUE13                              OMCI_MAKE_ATTR(0x0112, 6, 1, 1, 1, 0, 4)
#define OMCI_ATTR_THRESHOLDDATA2_THRESHOLDVALUE14                              OMCI_MAKE_ATTR(0x0112, 7, 1, 1, 1, 0, 4)

/* --- GalEthernetPerformanceMonitoringHistoryData (class ID 276 / 0x0114) --- */
#define OMCI_ATTR_GALETHERNETPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID  OMCI_MAKE_ATTR(0x0114, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_GALETHERNETPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME  OMCI_MAKE_ATTR(0x0114, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_GALETHERNETPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0114, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GALETHERNETPERFORMANCEMONITORINGHISTORYDATA_DISCARDEDFRAMES  OMCI_MAKE_ATTR(0x0114, 3, 1, 0, 0, 0, 4)

/* --- PriorityQueue (class ID 277 / 0x0115) --- */
#define OMCI_ATTR_PRIORITYQUEUE_MANAGEDENTITYID                                OMCI_MAKE_ATTR(0x0115, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PRIORITYQUEUE_QUEUECONFIGURATIONOPTION                       OMCI_MAKE_ATTR(0x0115, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PRIORITYQUEUE_MAXIMUMQUEUESIZE                               OMCI_MAKE_ATTR(0x0115, 2, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PRIORITYQUEUE_ALLOCATEDQUEUESIZE                             OMCI_MAKE_ATTR(0x0115, 3, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PRIORITYQUEUE_DISCARDBLOCKCOUNTERRESETINTERVAL               OMCI_MAKE_ATTR(0x0115, 4, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PRIORITYQUEUE_THRESHOLDVALUEFORDISCARDEDBLOCKSDUETOBUFFEROVERFLOW OMCI_MAKE_ATTR(0x0115, 5, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PRIORITYQUEUE_RELATEDPORT                                    OMCI_MAKE_ATTR(0x0115, 6, 1, 1, 0, 0, 4)
#define OMCI_ATTR_PRIORITYQUEUE_TRAFFICSCHEDULERPOINTER                        OMCI_MAKE_ATTR(0x0115, 7, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PRIORITYQUEUE_WEIGHT                                         OMCI_MAKE_ATTR(0x0115, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PRIORITYQUEUE_BACKPRESSUREOPERATION                          OMCI_MAKE_ATTR(0x0115, 9, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PRIORITYQUEUE_BACKPRESSURETIME                               OMCI_MAKE_ATTR(0x0115, 10, 1, 1, 0, 0, 4)
#define OMCI_ATTR_PRIORITYQUEUE_BACKPRESSUREOCCURQUEUETHRESHOLD                OMCI_MAKE_ATTR(0x0115, 11, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PRIORITYQUEUE_BACKPRESSURECLEARQUEUETHRESHOLD                OMCI_MAKE_ATTR(0x0115, 12, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PRIORITYQUEUE_PACKETDROPQUEUETHRESHOLDS                      OMCI_MAKE_ATTR(0x0115, 13, 1, 1, 0, 0, 8)
#define OMCI_ATTR_PRIORITYQUEUE_PACKETDROPMAXP                                 OMCI_MAKE_ATTR(0x0115, 14, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PRIORITYQUEUE_QUEUEDROPWQ                                    OMCI_MAKE_ATTR(0x0115, 15, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PRIORITYQUEUE_DROPPRECEDENCECOLOURMARKING                    OMCI_MAKE_ATTR(0x0115, 16, 1, 1, 0, 0, 1)

/* --- TrafficScheduler (class ID 278 / 0x0116) --- */
#define OMCI_ATTR_TRAFFICSCHEDULER_MANAGEDENTITYID                             OMCI_MAKE_ATTR(0x0116, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TRAFFICSCHEDULER_TCONTPOINTER                                OMCI_MAKE_ATTR(0x0116, 1, 1, 1, 0, 0, 2)
#define OMCI_ATTR_TRAFFICSCHEDULER_TRAFFICSCHEDULERPOINTER                     OMCI_MAKE_ATTR(0x0116, 2, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TRAFFICSCHEDULER_POLICY                                      OMCI_MAKE_ATTR(0x0116, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_TRAFFICSCHEDULER_PRIORITYWEIGHT                              OMCI_MAKE_ATTR(0x0116, 4, 1, 1, 0, 0, 1)

/* --- TrafficDescriptor (class ID 280 / 0x0118) --- */
#define OMCI_ATTR_TRAFFICDESCRIPTOR_MANAGEDENTITYID                            OMCI_MAKE_ATTR(0x0118, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TRAFFICDESCRIPTOR_CIR                                        OMCI_MAKE_ATTR(0x0118, 1, 1, 1, 1, 0, 4)
#define OMCI_ATTR_TRAFFICDESCRIPTOR_PIR                                        OMCI_MAKE_ATTR(0x0118, 2, 1, 1, 1, 0, 4)
#define OMCI_ATTR_TRAFFICDESCRIPTOR_CBS                                        OMCI_MAKE_ATTR(0x0118, 3, 1, 1, 1, 0, 4)
#define OMCI_ATTR_TRAFFICDESCRIPTOR_PBS                                        OMCI_MAKE_ATTR(0x0118, 4, 1, 1, 1, 0, 4)
#define OMCI_ATTR_TRAFFICDESCRIPTOR_COLOURMODE                                 OMCI_MAKE_ATTR(0x0118, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_TRAFFICDESCRIPTOR_INGRESSCOLOURMARKING                       OMCI_MAKE_ATTR(0x0118, 6, 1, 1, 1, 0, 1)
#define OMCI_ATTR_TRAFFICDESCRIPTOR_EGRESSCOLOURMARKING                        OMCI_MAKE_ATTR(0x0118, 7, 1, 1, 1, 0, 1)
#define OMCI_ATTR_TRAFFICDESCRIPTOR_METERTYPE                                  OMCI_MAKE_ATTR(0x0118, 8, 1, 0, 1, 0, 1)

/* --- MulticastGemInterworkingTerminationPoint (class ID 281 / 0x0119) --- */
#define OMCI_ATTR_MULTICASTGEMINTERWORKINGTERMINATIONPOINT_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x0119, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MULTICASTGEMINTERWORKINGTERMINATIONPOINT_GEMPORTNETWORKCTPCONNECTIVITYPOINTER OMCI_MAKE_ATTR(0x0119, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MULTICASTGEMINTERWORKINGTERMINATIONPOINT_INTERWORKINGOPTION  OMCI_MAKE_ATTR(0x0119, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MULTICASTGEMINTERWORKINGTERMINATIONPOINT_SERVICEPROFILEPOINTER OMCI_MAKE_ATTR(0x0119, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MULTICASTGEMINTERWORKINGTERMINATIONPOINT_NOTUSED1            OMCI_MAKE_ATTR(0x0119, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MULTICASTGEMINTERWORKINGTERMINATIONPOINT_PPTPCOUNTER         OMCI_MAKE_ATTR(0x0119, 5, 1, 0, 0, 0, 1)
#define OMCI_ATTR_MULTICASTGEMINTERWORKINGTERMINATIONPOINT_OPERATIONALSTATE    OMCI_MAKE_ATTR(0x0119, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_MULTICASTGEMINTERWORKINGTERMINATIONPOINT_GALPROFILEPOINTER   OMCI_MAKE_ATTR(0x0119, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MULTICASTGEMINTERWORKINGTERMINATIONPOINT_NOTUSED2            OMCI_MAKE_ATTR(0x0119, 8, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MULTICASTGEMINTERWORKINGTERMINATIONPOINT_IPV4MULTICASTADDRESSTABLE OMCI_MAKE_ATTR(0x0119, 9, 1, 1, 0, 1, 12)
#define OMCI_ATTR_MULTICASTGEMINTERWORKINGTERMINATIONPOINT_IPV6MULTICASTADDRESSTABLE OMCI_MAKE_ATTR(0x0119, 10, 1, 1, 0, 1, 24)

/* --- PseudowireTerminationPoint (class ID 282 / 0x011a) --- */
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_MANAGEDENTITYID                   OMCI_MAKE_ATTR(0x011a, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_UNDERLYINGTRANSPORT               OMCI_MAKE_ATTR(0x011a, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_SERVICETYPE                       OMCI_MAKE_ATTR(0x011a, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_SIGNALLING                        OMCI_MAKE_ATTR(0x011a, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_TDMUNIPOINTER                     OMCI_MAKE_ATTR(0x011a, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_NORTHSIDEPOINTER                  OMCI_MAKE_ATTR(0x011a, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_FARENDIPINFO                      OMCI_MAKE_ATTR(0x011a, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_PAYLOADSIZE                       OMCI_MAKE_ATTR(0x011a, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_PAYLOADENCAPSULATIONDELAY         OMCI_MAKE_ATTR(0x011a, 8, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_TIMINGMODE                        OMCI_MAKE_ATTR(0x011a, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_TRANSMITCIRCUITID                 OMCI_MAKE_ATTR(0x011a, 10, 1, 1, 0, 0, 8)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_EXPECTEDCIRCUITID                 OMCI_MAKE_ATTR(0x011a, 11, 1, 1, 0, 0, 8)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_RECEIVEDCIRCUITID                 OMCI_MAKE_ATTR(0x011a, 12, 1, 0, 0, 0, 8)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_EXCEPTIONPOLICY                   OMCI_MAKE_ATTR(0x011a, 13, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_ARC                               OMCI_MAKE_ATTR(0x011a, 14, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PSEUDOWIRETERMINATIONPOINT_ARCINTERVAL                       OMCI_MAKE_ATTR(0x011a, 15, 1, 1, 0, 0, 1)

/* --- RtpPseudowireParameters (class ID 283 / 0x011b) --- */
#define OMCI_ATTR_RTPPSEUDOWIREPARAMETERS_MANAGEDENTITYID                      OMCI_MAKE_ATTR(0x011b, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_RTPPSEUDOWIREPARAMETERS_CLOCKREFERENCE                       OMCI_MAKE_ATTR(0x011b, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_RTPPSEUDOWIREPARAMETERS_RTPTIMESTAMPMODE                     OMCI_MAKE_ATTR(0x011b, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_RTPPSEUDOWIREPARAMETERS_PTYPE                                OMCI_MAKE_ATTR(0x011b, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_RTPPSEUDOWIREPARAMETERS_SSRC                                 OMCI_MAKE_ATTR(0x011b, 4, 1, 1, 1, 0, 8)
#define OMCI_ATTR_RTPPSEUDOWIREPARAMETERS_EXPECTEDPTYPE                        OMCI_MAKE_ATTR(0x011b, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_RTPPSEUDOWIREPARAMETERS_EXPECTEDSSRC                         OMCI_MAKE_ATTR(0x011b, 6, 1, 1, 1, 0, 8)

/* --- PseudowireMaintenanceProfile (class ID 284 / 0x011c) --- */
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_MANAGEDENTITYID                 OMCI_MAKE_ATTR(0x011c, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_JITTERBUFFERMAXIMUMDEPTH        OMCI_MAKE_ATTR(0x011c, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_JITTERBUFFERDESIREDDEPTH        OMCI_MAKE_ATTR(0x011c, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_FILLPOLICY                      OMCI_MAKE_ATTR(0x011c, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_MISCONNECTEDPACKETSDECLARATIONPOLICY OMCI_MAKE_ATTR(0x011c, 4, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_MISCONNECTEDPACKETSCLEARPOLICY  OMCI_MAKE_ATTR(0x011c, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_LOSSOFPACKETSDECLARATIONPOLICY  OMCI_MAKE_ATTR(0x011c, 6, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_LOSSOFPACKETSCLEARPOLICY        OMCI_MAKE_ATTR(0x011c, 7, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_BUFFEROVERRUNUNDERRUNDECLARATIONPOLICY OMCI_MAKE_ATTR(0x011c, 8, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_BUFFEROVERRUNUNDERRUNCLEARPOLICY OMCI_MAKE_ATTR(0x011c, 9, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_MALFORMEDPACKETSDECLARATIONPOLICY OMCI_MAKE_ATTR(0x011c, 10, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_MALFORMEDPACKETSCLEARPOLICY     OMCI_MAKE_ATTR(0x011c, 11, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_RBITTRANSMITSETPOLICY           OMCI_MAKE_ATTR(0x011c, 12, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_RBITTRANSMITCLEARPOLICY         OMCI_MAKE_ATTR(0x011c, 13, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_RBITRECEIVEPOLICY               OMCI_MAKE_ATTR(0x011c, 14, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_LBITRECEIVEPOLICY               OMCI_MAKE_ATTR(0x011c, 15, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PSEUDOWIREMAINTENANCEPROFILE_SESTHRESHOLD                    OMCI_MAKE_ATTR(0x011c, 16, 1, 1, 1, 0, 2)

/* --- PseudowirePerformanceMonitoringHistoryData (class ID 285 / 0x011d) --- */
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID   OMCI_MAKE_ATTR(0x011d, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME   OMCI_MAKE_ATTR(0x011d, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x011d, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDPACKETS   OMCI_MAKE_ATTR(0x011d, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDPACKETS OMCI_MAKE_ATTR(0x011d, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_MISSINGPACKETS    OMCI_MAKE_ATTR(0x011d, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_MISORDEREDPACKETSUSABLE OMCI_MAKE_ATTR(0x011d, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_MISORDEREDPACKETSDROPPED OMCI_MAKE_ATTR(0x011d, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_PLAYOUTBUFFERUNDERRUNSOVERRUNS OMCI_MAKE_ATTR(0x011d, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_MALFORMEDPACKETS  OMCI_MAKE_ATTR(0x011d, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_STRAYPACKETS      OMCI_MAKE_ATTR(0x011d, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_REMOTEPACKETLOSS  OMCI_MAKE_ATTR(0x011d, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_TDMLBITPACKETSTRANSMITTED OMCI_MAKE_ATTR(0x011d, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_ES                OMCI_MAKE_ATTR(0x011d, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_SES               OMCI_MAKE_ATTR(0x011d, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PSEUDOWIREPERFORMANCEMONITORINGHISTORYDATA_UAS               OMCI_MAKE_ATTR(0x011d, 15, 1, 0, 0, 0, 4)

/* --- EthernetFlowTerminationPoint (class ID 286 / 0x011e) --- */
#define OMCI_ATTR_ETHERNETFLOWTERMINATIONPOINT_MANAGEDENTITYID                 OMCI_MAKE_ATTR(0x011e, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ETHERNETFLOWTERMINATIONPOINT_DESTINATIONMAC                  OMCI_MAKE_ATTR(0x011e, 1, 1, 1, 1, 0, 6)
#define OMCI_ATTR_ETHERNETFLOWTERMINATIONPOINT_SOURCEMAC                       OMCI_MAKE_ATTR(0x011e, 2, 1, 0, 0, 0, 6)
#define OMCI_ATTR_ETHERNETFLOWTERMINATIONPOINT_TAGPOLICY                       OMCI_MAKE_ATTR(0x011e, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_ETHERNETFLOWTERMINATIONPOINT_TCI                             OMCI_MAKE_ATTR(0x011e, 4, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ETHERNETFLOWTERMINATIONPOINT_LOOPBACK                        OMCI_MAKE_ATTR(0x011e, 5, 1, 1, 0, 0, 1)

/* --- Dot1XPortExtensionPackage (class ID 290 / 0x0122) --- */
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_MANAGEDENTITYID                    OMCI_MAKE_ATTR(0x0122, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_DOT1XENABLE                        OMCI_MAKE_ATTR(0x0122, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_ACTIONREGISTER                     OMCI_MAKE_ATTR(0x0122, 2, 0, 1, 0, 0, 1)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_AUTHENTICATORPAESTATE              OMCI_MAKE_ATTR(0x0122, 3, 1, 0, 0, 0, 1)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_BACKENDAUTHENTICATIONSTATE         OMCI_MAKE_ATTR(0x0122, 4, 1, 0, 0, 0, 1)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_ADMINCONTROLLEDDIRECTIONS          OMCI_MAKE_ATTR(0x0122, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_OPERATIONALCONTROLLEDDIRECTIONS    OMCI_MAKE_ATTR(0x0122, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_AUTHENTICATORCONTROLLEDPORTSTATUS  OMCI_MAKE_ATTR(0x0122, 7, 1, 0, 0, 0, 1)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_QUIETPERIOD                        OMCI_MAKE_ATTR(0x0122, 8, 1, 1, 0, 0, 2)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_SERVERTIMEOUTPERIOD                OMCI_MAKE_ATTR(0x0122, 9, 1, 1, 0, 0, 2)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_REAUTHENTICATIONPERIOD             OMCI_MAKE_ATTR(0x0122, 10, 1, 0, 0, 0, 2)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_REAUTHENTICATIONENABLED            OMCI_MAKE_ATTR(0x0122, 11, 1, 0, 0, 0, 1)
#define OMCI_ATTR_DOT1XPORTEXTENSIONPACKAGE_KEYTRANSMISSIONENABLED             OMCI_MAKE_ATTR(0x0122, 12, 1, 1, 0, 0, 1)

/* --- Dot1XConfigurationProfile (class ID 291 / 0x0123) --- */
#define OMCI_ATTR_DOT1XCONFIGURATIONPROFILE_MANAGEDENTITYID                    OMCI_MAKE_ATTR(0x0123, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_DOT1XCONFIGURATIONPROFILE_CIRCUITIDPREFIX                    OMCI_MAKE_ATTR(0x0123, 1, 1, 1, 0, 0, 2)
#define OMCI_ATTR_DOT1XCONFIGURATIONPROFILE_FALLBACKPOLICY                     OMCI_MAKE_ATTR(0x0123, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_DOT1XCONFIGURATIONPROFILE_AUTHSERVER1                        OMCI_MAKE_ATTR(0x0123, 3, 1, 1, 0, 0, 2)
#define OMCI_ATTR_DOT1XCONFIGURATIONPROFILE_SHAREDSECRETAUTH1                  OMCI_MAKE_ATTR(0x0123, 4, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1XCONFIGURATIONPROFILE_AUTHSERVER2                        OMCI_MAKE_ATTR(0x0123, 5, 1, 1, 0, 0, 2)
#define OMCI_ATTR_DOT1XCONFIGURATIONPROFILE_SHAREDSECRETAUTH2                  OMCI_MAKE_ATTR(0x0123, 6, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1XCONFIGURATIONPROFILE_AUTHSERVER3                        OMCI_MAKE_ATTR(0x0123, 7, 1, 1, 0, 0, 2)
#define OMCI_ATTR_DOT1XCONFIGURATIONPROFILE_SHAREDSECRETAUTH3                  OMCI_MAKE_ATTR(0x0123, 8, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1XCONFIGURATIONPROFILE_OLTPROXYADDRESS                    OMCI_MAKE_ATTR(0x0123, 9, 1, 1, 0, 0, 4)
#define OMCI_ATTR_DOT1XCONFIGURATIONPROFILE_CALLINGSTATIONIDFORMAT             OMCI_MAKE_ATTR(0x0123, 10, 1, 1, 0, 0, 2)

/* --- Dot1XPerformanceMonitoringHistoryData (class ID 292 / 0x0124) --- */
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID        OMCI_MAKE_ATTR(0x0124, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME        OMCI_MAKE_ATTR(0x0124, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID      OMCI_MAKE_ATTR(0x0124, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_EAPOLFRAMESRECEIVED    OMCI_MAKE_ATTR(0x0124, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_EAPOLFRAMESTRANSMITTED OMCI_MAKE_ATTR(0x0124, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_EAPOLSTARTFRAMESRECEIVED OMCI_MAKE_ATTR(0x0124, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_EAPOLLOGOFFFRAMESRECEIVED OMCI_MAKE_ATTR(0x0124, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_INVALIDEAPOLFRAMESRECEIVED OMCI_MAKE_ATTR(0x0124, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_EAPRESPIDFRAMESRECEIVED OMCI_MAKE_ATTR(0x0124, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_EAPRESPONSEFRAMESRECEIVED OMCI_MAKE_ATTR(0x0124, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_EAPINITIALREQUESTFRAMESTRANSMITTED OMCI_MAKE_ATTR(0x0124, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_EAPREQUESTFRAMESTRANSMITTED OMCI_MAKE_ATTR(0x0124, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_EAPLENGTHERRORFRAMESRECEIVED OMCI_MAKE_ATTR(0x0124, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_EAPSUCCESSFRAMESGENERATEDAUTONOMOUSLY OMCI_MAKE_ATTR(0x0124, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_DOT1XPERFORMANCEMONITORINGHISTORYDATA_EAPFAILUREFRAMESGENERATEDAUTONOMOUSLY OMCI_MAKE_ATTR(0x0124, 14, 1, 0, 0, 0, 4)

/* --- RadiusPerformanceMonitoringHistoryData (class ID 293 / 0x0125) --- */
#define OMCI_ATTR_RADIUSPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID       OMCI_MAKE_ATTR(0x0125, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_RADIUSPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME       OMCI_MAKE_ATTR(0x0125, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_RADIUSPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID     OMCI_MAKE_ATTR(0x0125, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_RADIUSPERFORMANCEMONITORINGHISTORYDATA_ACCESSREQUESTPACKETSTRANSMITTED OMCI_MAKE_ATTR(0x0125, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_RADIUSPERFORMANCEMONITORINGHISTORYDATA_ACCESSREQUESTRETRANSMISSIONCOUNT OMCI_MAKE_ATTR(0x0125, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_RADIUSPERFORMANCEMONITORINGHISTORYDATA_ACCESSCHALLENGEPACKETSRECEIVED OMCI_MAKE_ATTR(0x0125, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_RADIUSPERFORMANCEMONITORINGHISTORYDATA_ACCESSACCEPTPACKETSRECEIVED OMCI_MAKE_ATTR(0x0125, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_RADIUSPERFORMANCEMONITORINGHISTORYDATA_ACCESSREJECTPACKETSRECEIVED OMCI_MAKE_ATTR(0x0125, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_RADIUSPERFORMANCEMONITORINGHISTORYDATA_INVALIDRADIUSPACKETSRECEIVED OMCI_MAKE_ATTR(0x0125, 8, 1, 0, 0, 0, 4)

/* --- EthernetPerformanceMonitoringHistoryData3 (class ID 296 / 0x0128) --- */
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_MANAGEDENTITYID    OMCI_MAKE_ATTR(0x0128, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_INTERVALENDTIME    OMCI_MAKE_ATTR(0x0128, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_THRESHOLDDATA12ID  OMCI_MAKE_ATTR(0x0128, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_DROPEVENTS         OMCI_MAKE_ATTR(0x0128, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_OCTETS             OMCI_MAKE_ATTR(0x0128, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_PACKETS            OMCI_MAKE_ATTR(0x0128, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_BROADCASTPACKETS   OMCI_MAKE_ATTR(0x0128, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_MULTICASTPACKETS   OMCI_MAKE_ATTR(0x0128, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_UNDERSIZEPACKETS   OMCI_MAKE_ATTR(0x0128, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_FRAGMENTS          OMCI_MAKE_ATTR(0x0128, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_JABBERS            OMCI_MAKE_ATTR(0x0128, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_PACKETS64OCTETS    OMCI_MAKE_ATTR(0x0128, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_PACKETS65TO127OCTETS OMCI_MAKE_ATTR(0x0128, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_PACKETS128TO255OCTETS OMCI_MAKE_ATTR(0x0128, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_PACKETS256TO511OCTETS OMCI_MAKE_ATTR(0x0128, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_PACKETS512TO1023OCTETS OMCI_MAKE_ATTR(0x0128, 15, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETPERFORMANCEMONITORINGHISTORYDATA3_PACKETS1024TO1518OCTETS OMCI_MAKE_ATTR(0x0128, 16, 1, 0, 0, 0, 4)

/* --- Dot1RateLimiter (class ID 298 / 0x012a) --- */
#define OMCI_ATTR_DOT1RATELIMITER_MANAGEDENTITYID                              OMCI_MAKE_ATTR(0x012a, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_DOT1RATELIMITER_PARENTMEPOINTER                              OMCI_MAKE_ATTR(0x012a, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_DOT1RATELIMITER_TPTYPE                                       OMCI_MAKE_ATTR(0x012a, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1RATELIMITER_UPSTREAMUNICASTFLOODRATEPOINTER              OMCI_MAKE_ATTR(0x012a, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_DOT1RATELIMITER_UPSTREAMBROADCASTRATEPOINTER                 OMCI_MAKE_ATTR(0x012a, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_DOT1RATELIMITER_UPSTREAMMULTICASTPAYLOADRATEPOINTER          OMCI_MAKE_ATTR(0x012a, 5, 1, 1, 1, 0, 2)

/* --- Dot1AgMaintenanceDomain (class ID 299 / 0x012b) --- */
#define OMCI_ATTR_DOT1AGMAINTENANCEDOMAIN_MANAGEDENTITYID                      OMCI_MAKE_ATTR(0x012b, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_DOT1AGMAINTENANCEDOMAIN_MDLEVEL                              OMCI_MAKE_ATTR(0x012b, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1AGMAINTENANCEDOMAIN_MDNAMEFORMAT                         OMCI_MAKE_ATTR(0x012b, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1AGMAINTENANCEDOMAIN_MDNAME1                              OMCI_MAKE_ATTR(0x012b, 3, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1AGMAINTENANCEDOMAIN_MDNAME2                              OMCI_MAKE_ATTR(0x012b, 4, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1AGMAINTENANCEDOMAIN_MAINTENANCEDOMAININTERMEDIATEPOINTHALFFUNCTIONMHFCREATION OMCI_MAKE_ATTR(0x012b, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1AGMAINTENANCEDOMAIN_SENDERIDPERMISSION                   OMCI_MAKE_ATTR(0x012b, 6, 1, 1, 1, 0, 1)

/* --- Dot1AgMaintenanceAssociation (class ID 300 / 0x012c) --- */
#define OMCI_ATTR_DOT1AGMAINTENANCEASSOCIATION_MANAGEDENTITYID                 OMCI_MAKE_ATTR(0x012c, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_DOT1AGMAINTENANCEASSOCIATION_MDPOINTER                       OMCI_MAKE_ATTR(0x012c, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_DOT1AGMAINTENANCEASSOCIATION_SHORTMANAMEFORMAT               OMCI_MAKE_ATTR(0x012c, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1AGMAINTENANCEASSOCIATION_SHORTMANAME1                    OMCI_MAKE_ATTR(0x012c, 3, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1AGMAINTENANCEASSOCIATION_SHORTMANAME2                    OMCI_MAKE_ATTR(0x012c, 4, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1AGMAINTENANCEASSOCIATION_CONTINUITYCHECKMESSAGECCMINTERVAL OMCI_MAKE_ATTR(0x012c, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1AGMAINTENANCEASSOCIATION_ASSOCIATEDVLANS                 OMCI_MAKE_ATTR(0x012c, 6, 1, 1, 0, 0, 2)
#define OMCI_ATTR_DOT1AGMAINTENANCEASSOCIATION_MHFCREATION                     OMCI_MAKE_ATTR(0x012c, 7, 1, 1, 1, 0, 1)

/* --- Dot1AgDefaultMdLevel (class ID 301 / 0x012d) --- */
#define OMCI_ATTR_DOT1AGDEFAULTMDLEVEL_MANAGEDENTITYID                         OMCI_MAKE_ATTR(0x012d, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_DOT1AGDEFAULTMDLEVEL_LAYER2TYPE                              OMCI_MAKE_ATTR(0x012d, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_DOT1AGDEFAULTMDLEVEL_CATCHALLLEVEL                           OMCI_MAKE_ATTR(0x012d, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_DOT1AGDEFAULTMDLEVEL_CATCHALLMHFCREATION                     OMCI_MAKE_ATTR(0x012d, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_DOT1AGDEFAULTMDLEVEL_CATCHALLSENDERIDPERMISSION              OMCI_MAKE_ATTR(0x012d, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_DOT1AGDEFAULTMDLEVEL_DEFAULTMDLEVELTABLE                     OMCI_MAKE_ATTR(0x012d, 5, 1, 1, 0, 1, 29)

/* --- Dot1AgMep (class ID 302 / 0x012e) --- */
#define OMCI_ATTR_DOT1AGMEP_MANAGEDENTITYID                                    OMCI_MAKE_ATTR(0x012e, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_DOT1AGMEP_LAYER2ENTITYPOINTER                                OMCI_MAKE_ATTR(0x012e, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_DOT1AGMEP_LAYER2TYPE                                         OMCI_MAKE_ATTR(0x012e, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1AGMEP_MAPOINTER                                          OMCI_MAKE_ATTR(0x012e, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_DOT1AGMEP_MEPID                                              OMCI_MAKE_ATTR(0x012e, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_DOT1AGMEP_MEPCONTROL                                         OMCI_MAKE_ATTR(0x012e, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1AGMEP_PRIMARYVLAN                                        OMCI_MAKE_ATTR(0x012e, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_DOT1AGMEP_ADMINISTRATIVESTATE                                OMCI_MAKE_ATTR(0x012e, 7, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1AGMEP_CCMANDLTMPRIORITY                                  OMCI_MAKE_ATTR(0x012e, 8, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1AGMEP_EGRESSIDENTIFIER                                   OMCI_MAKE_ATTR(0x012e, 9, 1, 1, 1, 0, 8)
#define OMCI_ATTR_DOT1AGMEP_PEERMEPIDS                                         OMCI_MAKE_ATTR(0x012e, 10, 1, 1, 0, 0, 24)
#define OMCI_ATTR_DOT1AGMEP_ETHAISCONTROL                                      OMCI_MAKE_ATTR(0x012e, 11, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1AGMEP_FAULTALARMTHRESHOLD                                OMCI_MAKE_ATTR(0x012e, 12, 1, 1, 1, 0, 1)
#define OMCI_ATTR_DOT1AGMEP_ALARMDECLARATIONSOAKTIME                           OMCI_MAKE_ATTR(0x012e, 13, 1, 1, 0, 0, 2)
#define OMCI_ATTR_DOT1AGMEP_ALARMCLEARSOAKTIME                                 OMCI_MAKE_ATTR(0x012e, 14, 1, 1, 0, 0, 2)

/* --- Dot1AgCfmStack (class ID 305 / 0x0131) --- */
#define OMCI_ATTR_DOT1AGCFMSTACK_MANAGEDENTITYID                               OMCI_MAKE_ATTR(0x0131, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_DOT1AGCFMSTACK_LAYER2TYPE                                    OMCI_MAKE_ATTR(0x0131, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_DOT1AGCFMSTACK_MPSTATUSTABLE                                 OMCI_MAKE_ATTR(0x0131, 2, 1, 0, 0, 1, 18)
#define OMCI_ATTR_DOT1AGCFMSTACK_CONFIGURATIONERRORLISTTABLE                   OMCI_MAKE_ATTR(0x0131, 3, 1, 0, 0, 1, 5)

/* --- Dot1AgChassisManagementInfo (class ID 306 / 0x0132) --- */
#define OMCI_ATTR_DOT1AGCHASSISMANAGEMENTINFO_MANAGEDENTITYID                  OMCI_MAKE_ATTR(0x0132, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_DOT1AGCHASSISMANAGEMENTINFO_CHASSISIDLENGTH                  OMCI_MAKE_ATTR(0x0132, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_DOT1AGCHASSISMANAGEMENTINFO_CHASSISIDSUBTYPE                 OMCI_MAKE_ATTR(0x0132, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_DOT1AGCHASSISMANAGEMENTINFO_CHASSISIDPART1                   OMCI_MAKE_ATTR(0x0132, 3, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1AGCHASSISMANAGEMENTINFO_CHASSISIDPART2                   OMCI_MAKE_ATTR(0x0132, 4, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1AGCHASSISMANAGEMENTINFO_MANAGEMENTADDRESSDOMAINLENGTH    OMCI_MAKE_ATTR(0x0132, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_DOT1AGCHASSISMANAGEMENTINFO_MANAGEMENTADDRESSDOMAIN1         OMCI_MAKE_ATTR(0x0132, 6, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1AGCHASSISMANAGEMENTINFO_MANAGEMENTADDRESSDOMAIN2         OMCI_MAKE_ATTR(0x0132, 7, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1AGCHASSISMANAGEMENTINFO_MANAGEMENTADDRESSLENGTH          OMCI_MAKE_ATTR(0x0132, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_DOT1AGCHASSISMANAGEMENTINFO_MANAGEMENTADDRESS1               OMCI_MAKE_ATTR(0x0132, 9, 1, 1, 0, 0, 25)
#define OMCI_ATTR_DOT1AGCHASSISMANAGEMENTINFO_MANAGEMENTADDRESS2               OMCI_MAKE_ATTR(0x0132, 10, 1, 1, 0, 0, 25)

/* --- OctetString (class ID 307 / 0x0133) --- */
#define OMCI_ATTR_OCTETSTRING_MANAGEDENTITYID                                  OMCI_MAKE_ATTR(0x0133, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_OCTETSTRING_LENGTH                                           OMCI_MAKE_ATTR(0x0133, 1, 1, 1, 0, 0, 2)
#define OMCI_ATTR_OCTETSTRING_PART1                                            OMCI_MAKE_ATTR(0x0133, 2, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART2                                            OMCI_MAKE_ATTR(0x0133, 3, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART3                                            OMCI_MAKE_ATTR(0x0133, 4, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART4                                            OMCI_MAKE_ATTR(0x0133, 5, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART5                                            OMCI_MAKE_ATTR(0x0133, 6, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART6                                            OMCI_MAKE_ATTR(0x0133, 7, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART7                                            OMCI_MAKE_ATTR(0x0133, 8, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART8                                            OMCI_MAKE_ATTR(0x0133, 9, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART9                                            OMCI_MAKE_ATTR(0x0133, 10, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART10                                           OMCI_MAKE_ATTR(0x0133, 11, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART11                                           OMCI_MAKE_ATTR(0x0133, 12, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART12                                           OMCI_MAKE_ATTR(0x0133, 13, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART13                                           OMCI_MAKE_ATTR(0x0133, 14, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART14                                           OMCI_MAKE_ATTR(0x0133, 15, 1, 1, 0, 0, 25)
#define OMCI_ATTR_OCTETSTRING_PART15                                           OMCI_MAKE_ATTR(0x0133, 16, 1, 1, 0, 0, 25)

/* --- GeneralPurposeBuffer (class ID 308 / 0x0134) --- */
#define OMCI_ATTR_GENERALPURPOSEBUFFER_MANAGEDENTITYID                         OMCI_MAKE_ATTR(0x0134, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_GENERALPURPOSEBUFFER_MAXIMUMSIZE                             OMCI_MAKE_ATTR(0x0134, 1, 1, 1, 1, 0, 4)
#define OMCI_ATTR_GENERALPURPOSEBUFFER_BUFFERTABLE                             OMCI_MAKE_ATTR(0x0134, 2, 1, 0, 0, 1, 31)

/* --- MulticastOperationsProfile (class ID 309 / 0x0135) --- */
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_MANAGEDENTITYID                   OMCI_MAKE_ATTR(0x0135, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_IGMPVERSION                       OMCI_MAKE_ATTR(0x0135, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_IGMPFUNCTION                      OMCI_MAKE_ATTR(0x0135, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_IMMEDIATELEAVE                    OMCI_MAKE_ATTR(0x0135, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_UPSTREAMIGMPTCI                   OMCI_MAKE_ATTR(0x0135, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_UPSTREAMIGMPTAGCONTROL            OMCI_MAKE_ATTR(0x0135, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_UPSTREAMIGMPRATE                  OMCI_MAKE_ATTR(0x0135, 6, 1, 1, 1, 0, 4)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_DYNAMICACCESSCONTROLLISTTABLE     OMCI_MAKE_ATTR(0x0135, 7, 1, 1, 0, 1, 24)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_STATICACCESSCONTROLLISTTABLE      OMCI_MAKE_ATTR(0x0135, 8, 1, 1, 0, 1, 24)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_LOSTGROUPSLISTTABLE               OMCI_MAKE_ATTR(0x0135, 9, 1, 0, 0, 1, 10)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_ROBUSTNESS                        OMCI_MAKE_ATTR(0x0135, 10, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_QUERIERIPADDRESS                  OMCI_MAKE_ATTR(0x0135, 11, 1, 1, 1, 0, 4)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_QUERYINTERVAL                     OMCI_MAKE_ATTR(0x0135, 12, 1, 1, 1, 0, 4)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_QUERYMAXRESPONSETIME              OMCI_MAKE_ATTR(0x0135, 13, 1, 1, 1, 0, 4)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_LASTMEMBERQUERYINTERVAL           OMCI_MAKE_ATTR(0x0135, 14, 1, 1, 0, 0, 4)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_UNAUTHORIZEDJOINREQUESTBEHAVIOUR  OMCI_MAKE_ATTR(0x0135, 15, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MULTICASTOPERATIONSPROFILE_DOWNSTREAMIGMPANDMULTICASTTCI     OMCI_MAKE_ATTR(0x0135, 16, 1, 1, 1, 0, 3)

/* --- MulticastSubscriberConfigInfo (class ID 310 / 0x0136) --- */
#define OMCI_ATTR_MULTICASTSUBSCRIBERCONFIGINFO_MANAGEDENTITYID                OMCI_MAKE_ATTR(0x0136, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MULTICASTSUBSCRIBERCONFIGINFO_METYPE                         OMCI_MAKE_ATTR(0x0136, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MULTICASTSUBSCRIBERCONFIGINFO_MULTICASTOPERATIONSPROFILEPOINTER OMCI_MAKE_ATTR(0x0136, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MULTICASTSUBSCRIBERCONFIGINFO_MAXSIMULTANEOUSGROUPS          OMCI_MAKE_ATTR(0x0136, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MULTICASTSUBSCRIBERCONFIGINFO_MAXMULTICASTBANDWIDTH          OMCI_MAKE_ATTR(0x0136, 4, 1, 1, 1, 0, 4)
#define OMCI_ATTR_MULTICASTSUBSCRIBERCONFIGINFO_BANDWIDTHENFORCEMENT           OMCI_MAKE_ATTR(0x0136, 5, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MULTICASTSUBSCRIBERCONFIGINFO_MULTICASTSERVICEPACKAGETABLE   OMCI_MAKE_ATTR(0x0136, 6, 1, 1, 0, 1, 20)
#define OMCI_ATTR_MULTICASTSUBSCRIBERCONFIGINFO_ALLOWEDPREVIEWGROUPSTABLE      OMCI_MAKE_ATTR(0x0136, 7, 1, 1, 0, 1, 22)

/* --- MulticastSubscriberMonitor (class ID 311 / 0x0137) --- */
#define OMCI_ATTR_MULTICASTSUBSCRIBERMONITOR_MANAGEDENTITYID                   OMCI_MAKE_ATTR(0x0137, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MULTICASTSUBSCRIBERMONITOR_METYPE                            OMCI_MAKE_ATTR(0x0137, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MULTICASTSUBSCRIBERMONITOR_CURRENTMULTICASTBANDWIDTH         OMCI_MAKE_ATTR(0x0137, 2, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MULTICASTSUBSCRIBERMONITOR_JOINMESSAGESCOUNTER               OMCI_MAKE_ATTR(0x0137, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MULTICASTSUBSCRIBERMONITOR_BANDWIDTHEXCEEDEDCOUNTER          OMCI_MAKE_ATTR(0x0137, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_MULTICASTSUBSCRIBERMONITOR_IPV4ACTIVEGROUPLISTTABLE          OMCI_MAKE_ATTR(0x0137, 5, 1, 0, 0, 1, 24)
#define OMCI_ATTR_MULTICASTSUBSCRIBERMONITOR_IPV6ACTIVEGROUPLISTTABLE          OMCI_MAKE_ATTR(0x0137, 6, 1, 0, 0, 1, 31)

/* --- FecPerformanceMonitoringHistoryData (class ID 312 / 0x0138) --- */
#define OMCI_ATTR_FECPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID          OMCI_MAKE_ATTR(0x0138, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_FECPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME          OMCI_MAKE_ATTR(0x0138, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_FECPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID        OMCI_MAKE_ATTR(0x0138, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_FECPERFORMANCEMONITORINGHISTORYDATA_CORRECTEDBYTES           OMCI_MAKE_ATTR(0x0138, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_FECPERFORMANCEMONITORINGHISTORYDATA_CORRECTEDCODEWORDS       OMCI_MAKE_ATTR(0x0138, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_FECPERFORMANCEMONITORINGHISTORYDATA_UNCORRECTABLECODEWORDS   OMCI_MAKE_ATTR(0x0138, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_FECPERFORMANCEMONITORINGHISTORYDATA_TOTALCODEWORDS           OMCI_MAKE_ATTR(0x0138, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_FECPERFORMANCEMONITORINGHISTORYDATA_FECSECONDS               OMCI_MAKE_ATTR(0x0138, 7, 1, 0, 0, 0, 2)

/* --- ReAniG (class ID 313 / 0x0139) --- */
#define OMCI_ATTR_REANIG_MANAGEDENTITYID                                       OMCI_MAKE_ATTR(0x0139, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_REANIG_ADMINISTRATIVESTATE                                   OMCI_MAKE_ATTR(0x0139, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REANIG_OPERATIONALSTATE                                      OMCI_MAKE_ATTR(0x0139, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_REANIG_ARC                                                   OMCI_MAKE_ATTR(0x0139, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REANIG_ARCINTERVAL                                           OMCI_MAKE_ATTR(0x0139, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REANIG_OPTICALSIGNALLEVEL                                    OMCI_MAKE_ATTR(0x0139, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_REANIG_LOWEROPTICALTHRESHOLD                                 OMCI_MAKE_ATTR(0x0139, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REANIG_UPPEROPTICALTHRESHOLD                                 OMCI_MAKE_ATTR(0x0139, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REANIG_TRANSMITOPTICALLEVEL                                  OMCI_MAKE_ATTR(0x0139, 8, 1, 0, 0, 0, 2)
#define OMCI_ATTR_REANIG_LOWERTRANSMITPOWERTHRESHOLD                           OMCI_MAKE_ATTR(0x0139, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REANIG_UPPERTRANSMITPOWERTHRESHOLD                           OMCI_MAKE_ATTR(0x0139, 10, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REANIG_USAGEMODE                                             OMCI_MAKE_ATTR(0x0139, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REANIG_TARGETUPSTREAMFREQUENCY                               OMCI_MAKE_ATTR(0x0139, 12, 1, 1, 0, 0, 4)
#define OMCI_ATTR_REANIG_TARGETDOWNSTREAMFREQUENCY                             OMCI_MAKE_ATTR(0x0139, 13, 1, 1, 0, 0, 4)
#define OMCI_ATTR_REANIG_UPSTREAMSIGNALTRANSMISSIONMODE                        OMCI_MAKE_ATTR(0x0139, 14, 1, 1, 0, 0, 1)

/* --- PhysicalPathTerminationPointReUni (class ID 314 / 0x013a) --- */
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_MANAGEDENTITYID            OMCI_MAKE_ATTR(0x013a, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_ADMINISTRATIVESTATE        OMCI_MAKE_ATTR(0x013a, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_OPERATIONALSTATE           OMCI_MAKE_ATTR(0x013a, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_ARC                        OMCI_MAKE_ATTR(0x013a, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_ARCINTERVAL                OMCI_MAKE_ATTR(0x013a, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_REANIGPOINTER              OMCI_MAKE_ATTR(0x013a, 5, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_TOTALOPTICALRECEIVESIGNALLEVELTABLE OMCI_MAKE_ATTR(0x013a, 6, 1, 0, 0, 1, 4)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_PERBURSTRECEIVESIGNALLEVELTABLE OMCI_MAKE_ATTR(0x013a, 7, 1, 0, 0, 1, 4)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_LOWERRECEIVEOPTICALTHRESHOLD OMCI_MAKE_ATTR(0x013a, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_UPPERRECEIVEOPTICALTHRESHOLD OMCI_MAKE_ATTR(0x013a, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_TRANSMITOPTICALLEVEL       OMCI_MAKE_ATTR(0x013a, 10, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_LOWERTRANSMITPOWERTHRESHOLD OMCI_MAKE_ATTR(0x013a, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_UPPERTRANSMITPOWERTHRESHOLD OMCI_MAKE_ATTR(0x013a, 12, 1, 1, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_ADDITIONALPREAMBLE         OMCI_MAKE_ATTR(0x013a, 13, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_ADDITIONALGUARDTIME        OMCI_MAKE_ATTR(0x013a, 14, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_CONNECTEDONUSTABLE         OMCI_MAKE_ATTR(0x013a, 15, 1, 0, 0, 1, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTREUNI_CLEARONUTABLE              OMCI_MAKE_ATTR(0x013a, 16, 0, 1, 0, 1, 1)

/* --- ReUpstreamAmplifier (class ID 315 / 0x013b) --- */
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_MANAGEDENTITYID                          OMCI_MAKE_ATTR(0x013b, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_ADMINISTRATIVESTATE                      OMCI_MAKE_ATTR(0x013b, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_OPERATIONALSTATE                         OMCI_MAKE_ATTR(0x013b, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_OPERATIONALMODE                          OMCI_MAKE_ATTR(0x013b, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_ARC                                      OMCI_MAKE_ATTR(0x013b, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_ARCINTERVAL                              OMCI_MAKE_ATTR(0x013b, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_REDOWNSTREAMAMPLIFIERPOINTER             OMCI_MAKE_ATTR(0x013b, 6, 1, 1, 0, 0, 2)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_TOTALOPTICALRECEIVESIGNALLEVELTABLE      OMCI_MAKE_ATTR(0x013b, 7, 1, 0, 0, 1, 4)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_PERBURSTRECEIVESIGNALLEVELTABLE          OMCI_MAKE_ATTR(0x013b, 8, 1, 0, 0, 1, 4)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_LOWERRECEIVEOPTICALTHRESHOLD             OMCI_MAKE_ATTR(0x013b, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_UPPERRECEIVEOPTICALTHRESHOLD             OMCI_MAKE_ATTR(0x013b, 10, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_TRANSMITOPTICALSIGNALLEVEL               OMCI_MAKE_ATTR(0x013b, 11, 1, 0, 0, 0, 2)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_LOWERTRANSMITOPTICALTHRESHOLD            OMCI_MAKE_ATTR(0x013b, 12, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REUPSTREAMAMPLIFIER_UPPERTRANSMITOPTICALTHRESHOLD            OMCI_MAKE_ATTR(0x013b, 13, 1, 1, 0, 0, 1)

/* --- ReDownstreamAmplifier (class ID 316 / 0x013c) --- */
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_MANAGEDENTITYID                        OMCI_MAKE_ATTR(0x013c, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_ADMINISTRATIVESTATE                    OMCI_MAKE_ATTR(0x013c, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_OPERATIONALSTATE                       OMCI_MAKE_ATTR(0x013c, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_ARC                                    OMCI_MAKE_ATTR(0x013c, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_ARCINTERVAL                            OMCI_MAKE_ATTR(0x013c, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_OPERATIONALMODE                        OMCI_MAKE_ATTR(0x013c, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_INPUTOPTICALSIGNALLEVEL                OMCI_MAKE_ATTR(0x013c, 6, 1, 0, 0, 0, 2)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_LOWERINPUTOPTICALTHRESHOLD             OMCI_MAKE_ATTR(0x013c, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_UPPERINPUTOPTICALTHRESHOLD             OMCI_MAKE_ATTR(0x013c, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_OUTPUTOPTICALSIGNALLEVEL               OMCI_MAKE_ATTR(0x013c, 9, 1, 0, 0, 0, 2)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_LOWEROUTPUTOPTICALTHRESHOLD            OMCI_MAKE_ATTR(0x013c, 10, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_UPPEROUTPUTOPTICALTHRESHOLD            OMCI_MAKE_ATTR(0x013c, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_REDOWNSTREAMAMPLIFIER_RSSPLITTERCOUPLINGRATIO                OMCI_MAKE_ATTR(0x013c, 12, 1, 0, 0, 0, 1)

/* --- EthernetFramePerformanceMonitoringHistoryDataDownstream (class ID 321 / 0x0141) --- */
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0141, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_INTERVALENDTIME OMCI_MAKE_ATTR(0x0141, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0141, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_DROPEVENTS OMCI_MAKE_ATTR(0x0141, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_OCTETS OMCI_MAKE_ATTR(0x0141, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_PACKETS OMCI_MAKE_ATTR(0x0141, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_BROADCASTPACKETS OMCI_MAKE_ATTR(0x0141, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_MULTICASTPACKETS OMCI_MAKE_ATTR(0x0141, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_CRCERROREDPACKETS OMCI_MAKE_ATTR(0x0141, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_UNDERSIZEPACKETS OMCI_MAKE_ATTR(0x0141, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_OVERSIZEPACKETS OMCI_MAKE_ATTR(0x0141, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_PACKETS64OCTETS OMCI_MAKE_ATTR(0x0141, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_PACKETS65TO127OCTETS OMCI_MAKE_ATTR(0x0141, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_PACKETS128TO255OCTETS OMCI_MAKE_ATTR(0x0141, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_PACKETS256TO511OCTETS OMCI_MAKE_ATTR(0x0141, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_PACKETS512TO1023OCTETS OMCI_MAKE_ATTR(0x0141, 15, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATADOWNSTREAM_PACKETS1024TO1518OCTETS OMCI_MAKE_ATTR(0x0141, 16, 1, 0, 0, 0, 4)

/* --- EthernetFramePerformanceMonitoringHistoryDataUpstream (class ID 322 / 0x0142) --- */
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0142, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_INTERVALENDTIME OMCI_MAKE_ATTR(0x0142, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0142, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_DROPEVENTS OMCI_MAKE_ATTR(0x0142, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_OCTETS OMCI_MAKE_ATTR(0x0142, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_PACKETS OMCI_MAKE_ATTR(0x0142, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_BROADCASTPACKETS OMCI_MAKE_ATTR(0x0142, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_MULTICASTPACKETS OMCI_MAKE_ATTR(0x0142, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_CRCERROREDPACKETS OMCI_MAKE_ATTR(0x0142, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_UNDERSIZEPACKETS OMCI_MAKE_ATTR(0x0142, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_OVERSIZEPACKETS OMCI_MAKE_ATTR(0x0142, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_PACKETS64OCTETS OMCI_MAKE_ATTR(0x0142, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_PACKETS65TO127OCTETS OMCI_MAKE_ATTR(0x0142, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_PACKETS128TO255OCTETS OMCI_MAKE_ATTR(0x0142, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_PACKETS256TO511OCTETS OMCI_MAKE_ATTR(0x0142, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_PACKETS512TO1023OCTETS OMCI_MAKE_ATTR(0x0142, 15, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEPERFORMANCEMONITORINGHISTORYDATAUPSTREAM_PACKETS1024TO1518OCTETS OMCI_MAKE_ATTR(0x0142, 16, 1, 0, 0, 0, 4)

/* --- Vdsl2LineConfigurationExtensions2 (class ID 323 / 0x0143) --- */
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_MANAGEDENTITYID            OMCI_MAKE_ATTR(0x0143, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_SOSTIMEDOWNSTREAM          OMCI_MAKE_ATTR(0x0143, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_SOSTIMEUPSTREAM            OMCI_MAKE_ATTR(0x0143, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_SOSDEGRADEDTONESTHRESHOLDDOWNSTREAM OMCI_MAKE_ATTR(0x0143, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_SOSDEGRADEDTONESTHRESHOLDUPSTREAM OMCI_MAKE_ATTR(0x0143, 4, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_SOSCRCTHRESHOLDDOWNSTREAM  OMCI_MAKE_ATTR(0x0143, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_SOSCRCTHRESHOLDUPSTREAM    OMCI_MAKE_ATTR(0x0143, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_MAXSOSDOWNSTREAM           OMCI_MAKE_ATTR(0x0143, 7, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_MAXSOSUPSTREAM             OMCI_MAKE_ATTR(0x0143, 8, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_SNRMAXOFFSETDOWNSTREAM     OMCI_MAKE_ATTR(0x0143, 9, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_SNRMAXOFFSETUPSTREAM       OMCI_MAKE_ATTR(0x0143, 10, 1, 1, 1, 0, 2)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_ROCMINIMUMIMPULSENOISEPROTECTIONDOWNSTREAM OMCI_MAKE_ATTR(0x0143, 11, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_ROCMINIMUMIMPULSENOISEPROTECTIONUPSTREAM OMCI_MAKE_ATTR(0x0143, 12, 1, 1, 1, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_FEXTDOWNSTREAMTRANSMITTERREFERREDVIRTUALNOISETABLE OMCI_MAKE_ATTR(0x0143, 13, 1, 1, 0, 1, 3)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS2_NEXTDOWNSTREAMTRANSMITTERREFERREDVIRTUALNOISETABLE OMCI_MAKE_ATTR(0x0143, 14, 1, 1, 0, 1, 3)

/* --- XdslImpulseNoiseMonitorPerformanceMonitoringHistoryData (class ID 324 / 0x0144) --- */
#define OMCI_ATTR_XDSLIMPULSENOISEMONITORPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0144, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLIMPULSENOISEMONITORPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x0144, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLIMPULSENOISEMONITORPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0144, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLIMPULSENOISEMONITORPERFORMANCEMONITORINGHISTORYDATA_INMINPEQHISTOGRAMTABLE OMCI_MAKE_ATTR(0x0144, 3, 1, 0, 0, 1, 2)
#define OMCI_ATTR_XDSLIMPULSENOISEMONITORPERFORMANCEMONITORINGHISTORYDATA_INMTOTALMEASUREMENT OMCI_MAKE_ATTR(0x0144, 4, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLIMPULSENOISEMONITORPERFORMANCEMONITORINGHISTORYDATA_INMIATHISTOGRAM OMCI_MAKE_ATTR(0x0144, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLIMPULSENOISEMONITORPERFORMANCEMONITORINGHISTORYDATA_INMINPEQHISTOGRAMLFETABLE OMCI_MAKE_ATTR(0x0144, 6, 1, 0, 0, 1, 2)
#define OMCI_ATTR_XDSLIMPULSENOISEMONITORPERFORMANCEMONITORINGHISTORYDATA_INMTOTALMEASUREMENTLFE OMCI_MAKE_ATTR(0x0144, 7, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLIMPULSENOISEMONITORPERFORMANCEMONITORINGHISTORYDATA_INMIATHISTOGRAMLFE OMCI_MAKE_ATTR(0x0144, 8, 1, 0, 0, 0, 2)

/* --- XdslLineInventoryAndStatusDataPart5 (class ID 325 / 0x0145) --- */
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_MANAGEDENTITYID          OMCI_MAKE_ATTR(0x0145, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_FEXTDOWNSTREAMSNRMARGIN  OMCI_MAKE_ATTR(0x0145, 1, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_NEXTDOWNSTREAMSNRMARGIN  OMCI_MAKE_ATTR(0x0145, 2, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_FEXTUPSTREAMSNRMARGIN    OMCI_MAKE_ATTR(0x0145, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_NEXTUPSTREAMSNRMARGIN    OMCI_MAKE_ATTR(0x0145, 4, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_FEXTDOWNSTREAMMAXIMUMATTAINABLEDATARATE OMCI_MAKE_ATTR(0x0145, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_NEXTDOWNSTREAMMAXIMUMATTAINABLEDATARATE OMCI_MAKE_ATTR(0x0145, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_FEXTUPSTREAMMAXIMUMATTAINABLEDATARATE OMCI_MAKE_ATTR(0x0145, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_NEXTUPSTREAMMAXIMUMATTAINABLEDATARATE OMCI_MAKE_ATTR(0x0145, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_FEXTDOWNSTREAMACTUALPOWERSPECTRALDENSITY OMCI_MAKE_ATTR(0x0145, 9, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_NEXTDOWNSTREAMACTUALPOWERSPECTRALDENSITY OMCI_MAKE_ATTR(0x0145, 10, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_FEXTUPSTREAMACTUALPOWERSPECTRALDENSITY OMCI_MAKE_ATTR(0x0145, 11, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_NEXTUPSTREAMACTUALPOWERSPECTRALDENSITY OMCI_MAKE_ATTR(0x0145, 12, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_FEXTDOWNSTREAMACTUALAGGREGATETRANSMITPOWER OMCI_MAKE_ATTR(0x0145, 13, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_NEXTDOWNSTREAMACTUALAGGREGATETRANSMITPOWER OMCI_MAKE_ATTR(0x0145, 14, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_FEXTUPSTREAMACTUALAGGREGATETRANSMITPOWER OMCI_MAKE_ATTR(0x0145, 15, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART5_NEXTUPSTREAMACTUALAGGREGATETRANSMITPOWER OMCI_MAKE_ATTR(0x0145, 16, 1, 0, 0, 0, 2)

/* --- ReCommonAmplifierParameters (class ID 328 / 0x0148) --- */
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_MANAGEDENTITYID                  OMCI_MAKE_ATTR(0x0148, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_GAIN                             OMCI_MAKE_ATTR(0x0148, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_LOWERGAINTHRESHOLD               OMCI_MAKE_ATTR(0x0148, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_UPPERGAINTHRESHOLD               OMCI_MAKE_ATTR(0x0148, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_TARGETGAIN                       OMCI_MAKE_ATTR(0x0148, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_DEVICETEMPERATURE                OMCI_MAKE_ATTR(0x0148, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_LOWERDEVICETEMPERATURETHRESHOLD  OMCI_MAKE_ATTR(0x0148, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_UPPERDEVICETEMPERATURETHRESHOLD  OMCI_MAKE_ATTR(0x0148, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_DEVICEBIASCURRENT                OMCI_MAKE_ATTR(0x0148, 8, 1, 0, 0, 0, 1)
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_AMPLIFIERSATURATIONOUTPUTPOWER   OMCI_MAKE_ATTR(0x0148, 9, 1, 0, 0, 0, 2)
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_AMPLIFIERNOISEFIGURE             OMCI_MAKE_ATTR(0x0148, 10, 1, 0, 0, 0, 1)
#define OMCI_ATTR_RECOMMONAMPLIFIERPARAMETERS_AMPLIFIERSATURATIONGAIN          OMCI_MAKE_ATTR(0x0148, 11, 1, 0, 0, 0, 1)

/* --- VirtualEthernetInterfacePoint (class ID 329 / 0x0149) --- */
#define OMCI_ATTR_VIRTUALETHERNETINTERFACEPOINT_MANAGEDENTITYID                OMCI_MAKE_ATTR(0x0149, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VIRTUALETHERNETINTERFACEPOINT_ADMINISTRATIVESTATE            OMCI_MAKE_ATTR(0x0149, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VIRTUALETHERNETINTERFACEPOINT_OPERATIONALSTATE               OMCI_MAKE_ATTR(0x0149, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VIRTUALETHERNETINTERFACEPOINT_INTERDOMAINNAME                OMCI_MAKE_ATTR(0x0149, 3, 1, 1, 0, 0, 25)
#define OMCI_ATTR_VIRTUALETHERNETINTERFACEPOINT_TCPUDPPOINTER                  OMCI_MAKE_ATTR(0x0149, 4, 1, 1, 0, 0, 2)
#define OMCI_ATTR_VIRTUALETHERNETINTERFACEPOINT_IANAASSIGNEDPORT               OMCI_MAKE_ATTR(0x0149, 5, 1, 0, 0, 0, 2)

/* --- EnhancedSecurityControl (class ID 332 / 0x014c) --- */
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_MANAGEDENTITYID                      OMCI_MAKE_ATTR(0x014c, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_OLTCRYPTOCAPABILITIES                OMCI_MAKE_ATTR(0x014c, 1, 0, 1, 0, 0, 16)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_OLTRANDOMCHALLENGETABLE              OMCI_MAKE_ATTR(0x014c, 2, 1, 1, 0, 1, 17)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_OLTCHALLENGESTATUS                   OMCI_MAKE_ATTR(0x014c, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_ONUSELECTEDCRYPTOCAPABILITIES        OMCI_MAKE_ATTR(0x014c, 4, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_ONURANDOMCHALLENGETABLE              OMCI_MAKE_ATTR(0x014c, 5, 1, 0, 0, 1, 16)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_ONUAUTHENTICATIONRESULTTABLE         OMCI_MAKE_ATTR(0x014c, 6, 1, 0, 0, 1, 16)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_OLTAUTHENTICATIONRESULTTABLE         OMCI_MAKE_ATTR(0x014c, 7, 1, 1, 0, 1, 17)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_OLTRESULTSTATUS                      OMCI_MAKE_ATTR(0x014c, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_ONUAUTHENTICATIONSTATUS              OMCI_MAKE_ATTR(0x014c, 9, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_MASTERSESSIONKEYNAME                 OMCI_MAKE_ATTR(0x014c, 10, 1, 0, 0, 0, 16)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_BROADCASTKEYTABLE                    OMCI_MAKE_ATTR(0x014c, 11, 1, 1, 0, 1, 18)
#define OMCI_ATTR_ENHANCEDSECURITYCONTROL_EFFECTIVEKEYLENGTH                   OMCI_MAKE_ATTR(0x014c, 12, 1, 0, 0, 0, 2)

/* --- MplsPseudowireTerminationPoint (class ID 333 / 0x014d) --- */
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_MANAGEDENTITYID               OMCI_MAKE_ATTR(0x014d, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_TPTYPE                        OMCI_MAKE_ATTR(0x014d, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_TPPOINTER                     OMCI_MAKE_ATTR(0x014d, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_MPLSLABELINDICATOR            OMCI_MAKE_ATTR(0x014d, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_MPLSPWDIRECTION               OMCI_MAKE_ATTR(0x014d, 4, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_MPLSPWUPLINKLABEL             OMCI_MAKE_ATTR(0x014d, 5, 1, 1, 1, 0, 4)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_MPLSPWDOWNLINKLABEL           OMCI_MAKE_ATTR(0x014d, 6, 1, 1, 1, 0, 4)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_MPLSPWTC                      OMCI_MAKE_ATTR(0x014d, 7, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_MPLSTUNNELDIRECTION           OMCI_MAKE_ATTR(0x014d, 8, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_MPLSTUNNELUPLINKLABEL         OMCI_MAKE_ATTR(0x014d, 9, 1, 1, 1, 0, 4)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_MPLSTUNNELDOWNLINKLABEL       OMCI_MAKE_ATTR(0x014d, 10, 1, 1, 1, 0, 4)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_MPLSTUNNELTC                  OMCI_MAKE_ATTR(0x014d, 11, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_PSEUDOWIRETYPE                OMCI_MAKE_ATTR(0x014d, 12, 1, 1, 1, 0, 2)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_PSEUDOWIRECONTROLWORDPREFERENCE OMCI_MAKE_ATTR(0x014d, 13, 1, 1, 1, 0, 1)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_ADMINISTRATIVESTATE           OMCI_MAKE_ATTR(0x014d, 14, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MPLSPSEUDOWIRETERMINATIONPOINT_OPERATIONALSTATE              OMCI_MAKE_ATTR(0x014d, 15, 1, 0, 0, 0, 1)

/* --- EthernetFrameExtendedPm (class ID 334 / 0x014e) --- */
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_MANAGEDENTITYID                      OMCI_MAKE_ATTR(0x014e, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_INTERVALENDTIME                      OMCI_MAKE_ATTR(0x014e, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_CONTROLBLOCK                         OMCI_MAKE_ATTR(0x014e, 2, 1, 1, 1, 0, 16)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_DROPEVENTS                           OMCI_MAKE_ATTR(0x014e, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_OCTETS                               OMCI_MAKE_ATTR(0x014e, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_FRAMES                               OMCI_MAKE_ATTR(0x014e, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_BROADCASTFRAMES                      OMCI_MAKE_ATTR(0x014e, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_MULTICASTFRAMES                      OMCI_MAKE_ATTR(0x014e, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_CRCERROREDFRAMES                     OMCI_MAKE_ATTR(0x014e, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_UNDERSIZEFRAMES                      OMCI_MAKE_ATTR(0x014e, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_OVERSIZEFRAMES                       OMCI_MAKE_ATTR(0x014e, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_FRAMES64OCTETS                       OMCI_MAKE_ATTR(0x014e, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_FRAMES65TO127OCTETS                  OMCI_MAKE_ATTR(0x014e, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_FRAMES128TO255OCTETS                 OMCI_MAKE_ATTR(0x014e, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_FRAMES256TO511OCTETS                 OMCI_MAKE_ATTR(0x014e, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_FRAMES512TO1023OCTETS                OMCI_MAKE_ATTR(0x014e, 15, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM_FRAMES1024TO1518OCTETS               OMCI_MAKE_ATTR(0x014e, 16, 1, 0, 0, 0, 4)

/* --- SnmpConfigurationData (class ID 335 / 0x014f) --- */
#define OMCI_ATTR_SNMPCONFIGURATIONDATA_MANAGEDENTITYID                        OMCI_MAKE_ATTR(0x014f, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_SNMPCONFIGURATIONDATA_SNMPVERSION                            OMCI_MAKE_ATTR(0x014f, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SNMPCONFIGURATIONDATA_SNMPAGENTADDRESS                       OMCI_MAKE_ATTR(0x014f, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SNMPCONFIGURATIONDATA_SNMPSERVERADDRESS                      OMCI_MAKE_ATTR(0x014f, 3, 1, 1, 1, 0, 4)
#define OMCI_ATTR_SNMPCONFIGURATIONDATA_SNMPSERVERPORT                         OMCI_MAKE_ATTR(0x014f, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SNMPCONFIGURATIONDATA_SECURITYNAMEPOINTER                    OMCI_MAKE_ATTR(0x014f, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SNMPCONFIGURATIONDATA_COMMUNITYFORREAD                       OMCI_MAKE_ATTR(0x014f, 6, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SNMPCONFIGURATIONDATA_COMMUNITYFORWRITE                      OMCI_MAKE_ATTR(0x014f, 7, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SNMPCONFIGURATIONDATA_SYSNAMEPOINTER                         OMCI_MAKE_ATTR(0x014f, 8, 1, 1, 1, 0, 2)

/* --- OnuDynamicPowerManagementControl (class ID 336 / 0x0150) --- */
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_MANAGEDENTITYID             OMCI_MAKE_ATTR(0x0150, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_POWERREDUCTIONMANAGEMENTCAPABILITY OMCI_MAKE_ATTR(0x0150, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_POWERREDUCTIONMANAGEMENTMODE OMCI_MAKE_ATTR(0x0150, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_ITRANSINIT                  OMCI_MAKE_ATTR(0x0150, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_ITXINIT                     OMCI_MAKE_ATTR(0x0150, 4, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_MAXIMUMSLEEPINTERVAL        OMCI_MAKE_ATTR(0x0150, 5, 1, 1, 0, 0, 4)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_MAXIMUMRECEIVEROFFINTERVAL  OMCI_MAKE_ATTR(0x0150, 6, 1, 1, 0, 0, 4)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_MINIMUMAWAREINTERVAL        OMCI_MAKE_ATTR(0x0150, 7, 1, 1, 0, 0, 4)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_MINIMUMACTIVEHELDINTERVAL   OMCI_MAKE_ATTR(0x0150, 8, 1, 1, 0, 0, 2)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_MAXIMUMSLEEPINTERVALEXTENSION OMCI_MAKE_ATTR(0x0150, 9, 1, 1, 0, 0, 8)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_ETHERNETPASSIVEOPTICALNETWORKEPONCAPABILITYEXTENSION OMCI_MAKE_ATTR(0x0150, 10, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_EPONSETUPEXTENSION          OMCI_MAKE_ATTR(0x0150, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_ONUDYNAMICPOWERMANAGEMENTCONTROL_MISSINGCONSECUTIVEBURSTSTHRESHOLD OMCI_MAKE_ATTR(0x0150, 12, 1, 1, 0, 0, 4)

/* --- PwAtmConfigurationData (class ID 337 / 0x0151) --- */
#define OMCI_ATTR_PWATMCONFIGURATIONDATA_MANAGEDENTITYID                       OMCI_MAKE_ATTR(0x0151, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_PWATMCONFIGURATIONDATA_TPTYPE                                OMCI_MAKE_ATTR(0x0151, 1, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PWATMCONFIGURATIONDATA_TRANSPORTTPPOINTER                    OMCI_MAKE_ATTR(0x0151, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PWATMCONFIGURATIONDATA_PPTPATMUNIPOINTER                     OMCI_MAKE_ATTR(0x0151, 3, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PWATMCONFIGURATIONDATA_MAXCELLCONCATENATION                  OMCI_MAKE_ATTR(0x0151, 4, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PWATMCONFIGURATIONDATA_FARENDMAXCELLCONCATENATION            OMCI_MAKE_ATTR(0x0151, 5, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PWATMCONFIGURATIONDATA_ATMCELLLOSSPRIORITYCLPQOSMAPPING      OMCI_MAKE_ATTR(0x0151, 6, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PWATMCONFIGURATIONDATA_TIMEOUTMODE                           OMCI_MAKE_ATTR(0x0151, 7, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PWATMCONFIGURATIONDATA_PWATMMAPPINGTABLE                     OMCI_MAKE_ATTR(0x0151, 8, 1, 1, 0, 1, 21)

/* --- PwAtmPerformanceMonitoringHistoryData (class ID 338 / 0x0152) --- */
#define OMCI_ATTR_PWATMPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID        OMCI_MAKE_ATTR(0x0152, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_PWATMPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME        OMCI_MAKE_ATTR(0x0152, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_PWATMPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID      OMCI_MAKE_ATTR(0x0152, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PWATMPERFORMANCEMONITORINGHISTORYDATA_DOWNSTREAMMISSINGPACKETSCOUNTER OMCI_MAKE_ATTR(0x0152, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PWATMPERFORMANCEMONITORINGHISTORYDATA_DOWNSTREAMREORDEREDPACKETSCOUNTER OMCI_MAKE_ATTR(0x0152, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PWATMPERFORMANCEMONITORINGHISTORYDATA_DOWNSTREAMMISORDEREDPACKETSCOUNTER OMCI_MAKE_ATTR(0x0152, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PWATMPERFORMANCEMONITORINGHISTORYDATA_UPSTREAMTIMEOUTPACKETSCOUNTER OMCI_MAKE_ATTR(0x0152, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PWATMPERFORMANCEMONITORINGHISTORYDATA_UPSTREAMTRANSMITTEDCELLSCOUNTER OMCI_MAKE_ATTR(0x0152, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PWATMPERFORMANCEMONITORINGHISTORYDATA_UPSTREAMDROPPEDCELLSCOUNTER OMCI_MAKE_ATTR(0x0152, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_PWATMPERFORMANCEMONITORINGHISTORYDATA_UPSTREAMRECEIVEDCELLSCOUNTER OMCI_MAKE_ATTR(0x0152, 9, 1, 0, 0, 0, 4)

/* --- PwEthernetConfigurationData (class ID 339 / 0x0153) --- */
#define OMCI_ATTR_PWETHERNETCONFIGURATIONDATA_MANAGEDENTITYID                  OMCI_MAKE_ATTR(0x0153, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_PWETHERNETCONFIGURATIONDATA_MPLSPSEUDOWIRETPPOINTER          OMCI_MAKE_ATTR(0x0153, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_PWETHERNETCONFIGURATIONDATA_TPTYPE                           OMCI_MAKE_ATTR(0x0153, 2, 1, 1, 1, 0, 1)
#define OMCI_ATTR_PWETHERNETCONFIGURATIONDATA_UNIPOINTER                       OMCI_MAKE_ATTR(0x0153, 3, 1, 1, 1, 0, 2)

/* --- BbfTr069ManagementServer (class ID 340 / 0x0154) --- */
#define OMCI_ATTR_BBFTR069MANAGEMENTSERVER_MANAGEDENTITYID                     OMCI_MAKE_ATTR(0x0154, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_BBFTR069MANAGEMENTSERVER_ADMINISTRATIVESTATE                 OMCI_MAKE_ATTR(0x0154, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_BBFTR069MANAGEMENTSERVER_ACSNETWORKADDRESS                   OMCI_MAKE_ATTR(0x0154, 2, 1, 1, 0, 0, 2)
#define OMCI_ATTR_BBFTR069MANAGEMENTSERVER_ASSOCIATEDTAG                       OMCI_MAKE_ATTR(0x0154, 3, 1, 1, 0, 0, 2)

/* --- GemPortNetworkCtpPerformanceMonitoringHistoryData (class ID 341 / 0x0155) --- */
#define OMCI_ATTR_GEMPORTNETWORKCTPPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0155, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_GEMPORTNETWORKCTPPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x0155, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_GEMPORTNETWORKCTPPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0155, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_GEMPORTNETWORKCTPPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDGEMFRAMES OMCI_MAKE_ATTR(0x0155, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_GEMPORTNETWORKCTPPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDGEMFRAMES OMCI_MAKE_ATTR(0x0155, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_GEMPORTNETWORKCTPPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDPAYLOADBYTES OMCI_MAKE_ATTR(0x0155, 5, 1, 0, 0, 0, 8)
#define OMCI_ATTR_GEMPORTNETWORKCTPPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDPAYLOADBYTES OMCI_MAKE_ATTR(0x0155, 6, 1, 0, 0, 0, 8)
#define OMCI_ATTR_GEMPORTNETWORKCTPPERFORMANCEMONITORINGHISTORYDATA_ENCRYPTIONKEYERRORS OMCI_MAKE_ATTR(0x0155, 7, 1, 0, 0, 0, 4)

/* --- TcpUdpPerformanceMonitoringHistoryData (class ID 342 / 0x0156) --- */
#define OMCI_ATTR_TCPUDPPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID       OMCI_MAKE_ATTR(0x0156, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TCPUDPPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME       OMCI_MAKE_ATTR(0x0156, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TCPUDPPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID     OMCI_MAKE_ATTR(0x0156, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TCPUDPPERFORMANCEMONITORINGHISTORYDATA_SOCKETFAILED          OMCI_MAKE_ATTR(0x0156, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TCPUDPPERFORMANCEMONITORINGHISTORYDATA_LISTENFAILED          OMCI_MAKE_ATTR(0x0156, 4, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TCPUDPPERFORMANCEMONITORINGHISTORYDATA_BINDFAILED            OMCI_MAKE_ATTR(0x0156, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TCPUDPPERFORMANCEMONITORINGHISTORYDATA_ACCEPTFAILED          OMCI_MAKE_ATTR(0x0156, 6, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TCPUDPPERFORMANCEMONITORINGHISTORYDATA_SELECTFAILED          OMCI_MAKE_ATTR(0x0156, 7, 1, 0, 0, 0, 2)

/* --- EnergyConsumptionPerformanceMonitoringHistoryData (class ID 343 / 0x0157) --- */
#define OMCI_ATTR_ENERGYCONSUMPTIONPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0157, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ENERGYCONSUMPTIONPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x0157, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ENERGYCONSUMPTIONPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0157, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_ENERGYCONSUMPTIONPERFORMANCEMONITORINGHISTORYDATA_DOZETIME   OMCI_MAKE_ATTR(0x0157, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ENERGYCONSUMPTIONPERFORMANCEMONITORINGHISTORYDATA_CYCLICSLEEPTIME OMCI_MAKE_ATTR(0x0157, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ENERGYCONSUMPTIONPERFORMANCEMONITORINGHISTORYDATA_WATCHFULSLEEPTIME OMCI_MAKE_ATTR(0x0157, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ENERGYCONSUMPTIONPERFORMANCEMONITORINGHISTORYDATA_ENERGYCONSUMED OMCI_MAKE_ATTR(0x0157, 6, 1, 0, 0, 0, 4)

/* --- XgPonTcPerformanceMonitoringHistoryData (class ID 344 / 0x0158) --- */
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID      OMCI_MAKE_ATTR(0x0158, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME      OMCI_MAKE_ATTR(0x0158, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID    OMCI_MAKE_ATTR(0x0158, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_PSBDHECERRORCOUNT    OMCI_MAKE_ATTR(0x0158, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_XGTCHECERRORCOUNT    OMCI_MAKE_ATTR(0x0158, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_UNKNOWNPROFILECOUNT  OMCI_MAKE_ATTR(0x0158, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDXGPONENCAPSULATIONMETHODXGEMFRAMES OMCI_MAKE_ATTR(0x0158, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_FRAGMENTXGEMFRAMES   OMCI_MAKE_ATTR(0x0158, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_XGEMHECLOSTWORDSCOUNT OMCI_MAKE_ATTR(0x0158, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_XGEMKEYERRORS        OMCI_MAKE_ATTR(0x0158, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_XGEMHECERRORCOUNT    OMCI_MAKE_ATTR(0x0158, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDBYTESINNONIDLEXGEMFRAMES OMCI_MAKE_ATTR(0x0158, 11, 1, 0, 0, 0, 8)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDBYTESINNONIDLEXGEMFRAMES OMCI_MAKE_ATTR(0x0158, 12, 1, 0, 0, 0, 8)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_LOSSOFDOWNSTREAMSYNCHRONIZATIONLODSEVENTCOUNT OMCI_MAKE_ATTR(0x0158, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_LODSEVENTRESTOREDCOUNT OMCI_MAKE_ATTR(0x0158, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONTCPERFORMANCEMONITORINGHISTORYDATA_ONUREACTIVATIONBYLODSEVENTS OMCI_MAKE_ATTR(0x0158, 15, 1, 0, 0, 0, 4)

/* --- XgPonDownstreamManagementPerformanceMonitoringHistoryData (class ID 345 / 0x0159) --- */
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0159, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x0159, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0159, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_PLOAMMESSAGEINTEGRITYCHECKMICERRORCOUNT OMCI_MAKE_ATTR(0x0159, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_DOWNSTREAMPLOAMMESSAGESCOUNT OMCI_MAKE_ATTR(0x0159, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_PROFILEMESSAGESRECEIVED OMCI_MAKE_ATTR(0x0159, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_RANGINGTIMEMESSAGESRECEIVED OMCI_MAKE_ATTR(0x0159, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_DEACTIVATEONUIDMESSAGESRECEIVED OMCI_MAKE_ATTR(0x0159, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_DISABLESERIALNUMBERMESSAGESRECEIVED OMCI_MAKE_ATTR(0x0159, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_REQUESTREGISTRATIONMESSAGESRECEIVED OMCI_MAKE_ATTR(0x0159, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_ASSIGNALLOCIDMESSAGESRECEIVED OMCI_MAKE_ATTR(0x0159, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_KEYCONTROLMESSAGESRECEIVED OMCI_MAKE_ATTR(0x0159, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_SLEEPALLOWMESSAGESRECEIVED OMCI_MAKE_ATTR(0x0159, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_BASELINEOMCIMESSAGESRECEIVEDCOUNT OMCI_MAKE_ATTR(0x0159, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_EXTENDEDOMCIMESSAGESRECEIVEDCOUNT OMCI_MAKE_ATTR(0x0159, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_ASSIGNONUIDMESSAGESRECEIVED OMCI_MAKE_ATTR(0x0159, 15, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONDOWNSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_OMCIMICERRORCOUNT OMCI_MAKE_ATTR(0x0159, 16, 1, 0, 0, 0, 4)

/* --- XgPonUpstreamManagementPerformanceMonitoringHistoryData (class ID 346 / 0x015a) --- */
#define OMCI_ATTR_XGPONUPSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x015a, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XGPONUPSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x015a, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XGPONUPSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x015a, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XGPONUPSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_UPSTREAMPLOAMMESSAGECOUNT OMCI_MAKE_ATTR(0x015a, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONUPSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_SERIALNUMBERONUMESSAGECOUNT OMCI_MAKE_ATTR(0x015a, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONUPSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_REGISTRATIONMESSAGECOUNT OMCI_MAKE_ATTR(0x015a, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONUPSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_KEYREPORTMESSAGECOUNT OMCI_MAKE_ATTR(0x015a, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONUPSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_ACKNOWLEDGEMESSAGECOUNT OMCI_MAKE_ATTR(0x015a, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XGPONUPSTREAMMANAGEMENTPERFORMANCEMONITORINGHISTORYDATA_SLEEPREQUESTMESSAGECOUNT OMCI_MAKE_ATTR(0x015a, 8, 1, 0, 0, 0, 4)

/* --- MacBridgePortIcmpv6ProcessPreAssignTable (class ID 348 / 0x015c) --- */
#define OMCI_ATTR_MACBRIDGEPORTICMPV6PROCESSPREASSIGNTABLE_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x015c, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_MACBRIDGEPORTICMPV6PROCESSPREASSIGNTABLE_ICMPV6ERRORMESSAGESPROCESSING OMCI_MAKE_ATTR(0x015c, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTICMPV6PROCESSPREASSIGNTABLE_ICMPV6INFORMATIONALMESSAGESPROCESSING OMCI_MAKE_ATTR(0x015c, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTICMPV6PROCESSPREASSIGNTABLE_ROUTERSOLICITATIONPROCESSING OMCI_MAKE_ATTR(0x015c, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTICMPV6PROCESSPREASSIGNTABLE_ROUTERADVERTISEMENTPROCESSING OMCI_MAKE_ATTR(0x015c, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTICMPV6PROCESSPREASSIGNTABLE_NEIGHBOURSOLICITATIONPROCESSING OMCI_MAKE_ATTR(0x015c, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTICMPV6PROCESSPREASSIGNTABLE_NEIGHBOURADVERTISEMENTPROCESSING OMCI_MAKE_ATTR(0x015c, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTICMPV6PROCESSPREASSIGNTABLE_REDIRECTPROCESSING  OMCI_MAKE_ATTR(0x015c, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTICMPV6PROCESSPREASSIGNTABLE_MULTICASTLISTENERQUERYPROCESSING OMCI_MAKE_ATTR(0x015c, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_MACBRIDGEPORTICMPV6PROCESSPREASSIGNTABLE_UNKNOWNICMPV6PROCESSING OMCI_MAKE_ATTR(0x015c, 9, 1, 1, 0, 0, 1)

/* --- EthernetPseudowireParameters (class ID 400 / 0x0190) --- */
#define OMCI_ATTR_ETHERNETPSEUDOWIREPARAMETERS_MANAGEDENTITYID                 OMCI_MAKE_ATTR(0x0190, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ETHERNETPSEUDOWIREPARAMETERS_MTU                             OMCI_MAKE_ATTR(0x0190, 1, 1, 1, 1, 0, 2)

/* --- EponDownstreamPerformanceMonitoringConfiguration (class ID 406 / 0x0196) --- */
#define OMCI_ATTR_EPONDOWNSTREAMPERFORMANCEMONITORINGCONFIGURATION_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0196, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_EPONDOWNSTREAMPERFORMANCEMONITORINGCONFIGURATION_ERROREDSYMBOLPERIODWINDOW OMCI_MAKE_ATTR(0x0196, 1, 1, 1, 0, 0, 8)
#define OMCI_ATTR_EPONDOWNSTREAMPERFORMANCEMONITORINGCONFIGURATION_ERROREDSYMBOLPERIODTHRESHOLD OMCI_MAKE_ATTR(0x0196, 2, 1, 1, 0, 0, 8)
#define OMCI_ATTR_EPONDOWNSTREAMPERFORMANCEMONITORINGCONFIGURATION_ERROREDFRAMEWINDOW OMCI_MAKE_ATTR(0x0196, 3, 1, 1, 0, 0, 2)
#define OMCI_ATTR_EPONDOWNSTREAMPERFORMANCEMONITORINGCONFIGURATION_ERROREDFRAMETHRESHOLD OMCI_MAKE_ATTR(0x0196, 4, 1, 1, 0, 0, 4)
#define OMCI_ATTR_EPONDOWNSTREAMPERFORMANCEMONITORINGCONFIGURATION_ERROREDFRAMEPERIODWINDOW OMCI_MAKE_ATTR(0x0196, 5, 1, 1, 0, 0, 4)
#define OMCI_ATTR_EPONDOWNSTREAMPERFORMANCEMONITORINGCONFIGURATION_ERROREDFRAMEPERIODTHRESHOLD OMCI_MAKE_ATTR(0x0196, 6, 1, 1, 0, 0, 4)
#define OMCI_ATTR_EPONDOWNSTREAMPERFORMANCEMONITORINGCONFIGURATION_ERROREDFRAMESECONDSSUMMARYWINDOW OMCI_MAKE_ATTR(0x0196, 7, 1, 1, 0, 0, 2)
#define OMCI_ATTR_EPONDOWNSTREAMPERFORMANCEMONITORINGCONFIGURATION_ERROREDFRAMESECONDSSUMMARYTHRESHOLD OMCI_MAKE_ATTR(0x0196, 8, 1, 1, 0, 0, 2)

/* --- SipAgentConfigData2 (class ID 407 / 0x0197) --- */
#define OMCI_ATTR_SIPAGENTCONFIGDATA2_MANAGEDENTITYID                          OMCI_MAKE_ATTR(0x0197, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_SIPAGENTCONFIGDATA2_INUSEOPTIONSTIMER                        OMCI_MAKE_ATTR(0x0197, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPAGENTCONFIGDATA2_ALTERNATEOPTIONSTIMER                    OMCI_MAKE_ATTR(0x0197, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_SIPAGENTCONFIGDATA2_REVERTIVE                                OMCI_MAKE_ATTR(0x0197, 3, 1, 1, 1, 0, 1)
#define OMCI_ATTR_SIPAGENTCONFIGDATA2_CURRENTPROXYSERVERRESOLVEDADDRESS        OMCI_MAKE_ATTR(0x0197, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTCONFIGDATA2_CURRENTPROXYSERVERRESOLVEDNAME           OMCI_MAKE_ATTR(0x0197, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_SIPAGENTCONFIGDATA2_ALTERNATEPROXYSERVERRESOLVEDADDRESS      OMCI_MAKE_ATTR(0x0197, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_SIPAGENTCONFIGDATA2_ALTERNATEPROXYSERVERRESOLVEDNAME         OMCI_MAKE_ATTR(0x0197, 7, 1, 0, 0, 0, 2)

/* --- XdslXtuCPerformanceMonitoringHistoryDataPart2 (class ID 408 / 0x0198) --- */
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATAPART2_MANAGEDENTITYID OMCI_MAKE_ATTR(0x0198, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATAPART2_INTERVALENDTIME OMCI_MAKE_ATTR(0x0198, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATAPART2_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x0198, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATAPART2_LEFTRDEFECTSECONDS OMCI_MAKE_ATTR(0x0198, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATAPART2_ERRORFREEBITSCOUNTER OMCI_MAKE_ATTR(0x0198, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_XDSLXTUCPERFORMANCEMONITORINGHISTORYDATAPART2_MINIMUMERRORFREETHROUGHPUTMINEFTR OMCI_MAKE_ATTR(0x0198, 5, 1, 0, 0, 0, 4)

/* --- Vdsl2LineConfigurationExtensions3 (class ID 410 / 0x019a) --- */
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_MANAGEDENTITYID            OMCI_MAKE_ATTR(0x019a, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_RIPOLICYDS                 OMCI_MAKE_ATTR(0x019a, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_RIPOLICYUS                 OMCI_MAKE_ATTR(0x019a, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_REINITTIMETHRESHOLDDS      OMCI_MAKE_ATTR(0x019a, 3, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_REINITTIMETHRESHOLDUS      OMCI_MAKE_ATTR(0x019a, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_RXREFVNSFUS                OMCI_MAKE_ATTR(0x019a, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_TXREFVNSFDS                OMCI_MAKE_ATTR(0x019a, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_RTXMODEDS                  OMCI_MAKE_ATTR(0x019a, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_RTXMODEUS                  OMCI_MAKE_ATTR(0x019a, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_LEFTRTHRESH                OMCI_MAKE_ATTR(0x019a, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_MAXDELAYOCTETSPLITPARAMETERMDOSPLIT OMCI_MAKE_ATTR(0x019a, 10, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_ATTNDRMETHODATTNDRMETHOD   OMCI_MAKE_ATTR(0x019a, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINECONFIGURATIONEXTENSIONS3_ATTNDRMAXDELAYOCTETSPLITPARAMETERATTNDRMDOSPLIT OMCI_MAKE_ATTR(0x019a, 12, 1, 1, 0, 0, 1)

/* --- XdslChannelConfigurationProfilePart2 (class ID 412 / 0x019c) --- */
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_MANAGEDENTITYID         OMCI_MAKE_ATTR(0x019c, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_MINIMUMEXPECTEDTHROUGHPUTFORRETRANSMISSIONMINETRRTX OMCI_MAKE_ATTR(0x019c, 1, 1, 1, 0, 0, 4)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_MAXIMUMEXPECTEDTHROUGHPUTFORRETRANSMISSIONMAXETRRTX OMCI_MAKE_ATTR(0x019c, 2, 1, 1, 0, 0, 4)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_MAXIMUMNETDATARATEFORRETRANSMISSIONMAXNDRRTX OMCI_MAKE_ATTR(0x019c, 3, 1, 1, 0, 0, 4)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_MAXIMUMDELAYFORRETRANSMISSIONDELAYMAXRTX OMCI_MAKE_ATTR(0x019c, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_MINIMUMDELAYFORRETRANSMISSIONDELAYMINRTX OMCI_MAKE_ATTR(0x019c, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_MINIMUMIMPULSENOISEPROTECTIONAGAINSTSINGLEHIGHIMPULSENOISEEVENTSHINEFORRETRANSMISSIONINPMINSHINERTX OMCI_MAKE_ATTR(0x019c, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_MINIMUMIMPULSENOISEPROTECTIONAGAINSTSHINEFORRETRANSMISSIONFORSYSTEMSUSING8625KHZSUBCARRIERSPACINGINPMIN8SHINERTX OMCI_MAKE_ATTR(0x019c, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_SHINERATIORTX           OMCI_MAKE_ATTR(0x019c, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_MINIMUMIMPULSENOISEPROTECTIONAGAINSTREINFORRETRANSMISSIONINPMINREINRTX OMCI_MAKE_ATTR(0x019c, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_MINIMUMIMPULSENOISEPROTECTIONAGAINSTREINFORRETRANSMISSIONFORSYSTEMSUSING8625KHZSUBCARRIERSPACINGINPMIN8REINRTX OMCI_MAKE_ATTR(0x019c, 10, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_REININTERARRIVALTIMEFORRETRANSMISSIONIATREINRTX OMCI_MAKE_ATTR(0x019c, 11, 1, 1, 0, 0, 1)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_TARGETNETDATARATETARGETNDR OMCI_MAKE_ATTR(0x019c, 12, 1, 1, 0, 0, 4)
#define OMCI_ATTR_XDSLCHANNELCONFIGURATIONPROFILEPART2_TARGETEXPECTEDTHROUGHPUTFORRETRANSMISSIONTARGETETR OMCI_MAKE_ATTR(0x019c, 13, 1, 1, 0, 0, 4)

/* --- XtuDataGatheringConfiguration (class ID 413 / 0x019d) --- */
#define OMCI_ATTR_XTUDATAGATHERINGCONFIGURATION_MANAGEDENTITYID                OMCI_MAKE_ATTR(0x019d, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_XTUDATAGATHERINGCONFIGURATION_LOGGINGDEPTHEVENTPERCENTAGEPEREVENTVTUOLOGGINGDEPTHEVENTPERCENTAGEOITABLE OMCI_MAKE_ATTR(0x019d, 1, 1, 1, 0, 1, 2)
#define OMCI_ATTR_XTUDATAGATHERINGCONFIGURATION_LOGGINGDEPTHEVENTPERCENTAGEPEREVENTVTURLOGGINGDEPTHEVENTPERCENTAGERITABLE OMCI_MAKE_ATTR(0x019d, 2, 1, 1, 0, 1, 2)
#define OMCI_ATTR_XTUDATAGATHERINGCONFIGURATION_LOGGINGDEPTHFORVTUOREPORTINGVTURLOGGINGDEPTHREPORTINGO OMCI_MAKE_ATTR(0x019d, 3, 1, 1, 0, 0, 2)
#define OMCI_ATTR_XTUDATAGATHERINGCONFIGURATION_LOGGINGDEPTHFORVTURREPORTINGVTURLOGGINGDEPTHREPORTINGR OMCI_MAKE_ATTR(0x019d, 4, 1, 1, 0, 0, 2)
#define OMCI_ATTR_XTUDATAGATHERINGCONFIGURATION_LOGGINGDATAREPORTNEWEREVENTSFIRSTVTURLOGGINGREPORTNEWERFIRST OMCI_MAKE_ATTR(0x019d, 5, 1, 1, 0, 0, 1)

/* --- XdslLineInventoryAndStatusDataPart8 (class ID 414 / 0x019e) --- */
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART8_MANAGEDENTITYID          OMCI_MAKE_ATTR(0x019e, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART8_RETRANSMISSIONUSEDDOWNSTREAMRTXUSEDDS OMCI_MAKE_ATTR(0x019e, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART8_RETRANSMISSIONUSEDUPSTREAMRTXUSEDUS OMCI_MAKE_ATTR(0x019e, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART8_DATETIMESTAMPINGOFNEARENDTESTPARAMETERSSTAMPTESTNE OMCI_MAKE_ATTR(0x019e, 3, 1, 0, 0, 0, 7)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART8_DATETIMESTAMPINGOFFARENDTESTPARAMETERSSTAMPTESTFE OMCI_MAKE_ATTR(0x019e, 4, 1, 0, 0, 0, 7)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART8_DATETIMESTAMPINGOFLASTSUCCESSFULDOWNSTREAMOLROPERATIONSTAMPOLRDS OMCI_MAKE_ATTR(0x019e, 5, 1, 0, 0, 0, 7)
#define OMCI_ATTR_XDSLLINEINVENTORYANDSTATUSDATAPART8_DATETIMESTAMPINGOFLASTSUCCESSFULUPSTREAMOLROPERATIONSTAMPOLRUS OMCI_MAKE_ATTR(0x019e, 6, 1, 0, 0, 0, 7)

/* --- Vdsl2LineInventoryAndStatusDataPart4 (class ID 415 / 0x019f) --- */
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_MANAGEDENTITYID         OMCI_MAKE_ATTR(0x019f, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_VTUOESTIMATEDUPSTREAMPOWERBACKOFFELECTRICALLENGTHPERBANDUPBOKLEPB OMCI_MAKE_ATTR(0x019f, 1, 1, 0, 0, 0, 4)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_VTURESTIMATEDUPSTREAMPOWERBACKOFFELECTRICALLENGTHPERBANDUPBOKLERPB OMCI_MAKE_ATTR(0x019f, 2, 1, 0, 0, 0, 3)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_UPBODOWNSTREAMRECEIVERSIGNALLEVELTHRESHOLDRXTHRSHDS OMCI_MAKE_ATTR(0x019f, 3, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_UPBOUPSTREAMRECEIVERSIGNALLEVELTHRESHOLDRXTHRSHUS OMCI_MAKE_ATTR(0x019f, 4, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_ACTUALALTERNATIVEELECTRICALLENGTHESTIMATIONMODEACTAELEMODE OMCI_MAKE_ATTR(0x019f, 5, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_ACTUALDOWNSTREAMRIPOLICYACTRIPOLICYDS OMCI_MAKE_ATTR(0x019f, 6, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_ACTUALUPSTREAMRIPOLICYACTRIPOLICYUS OMCI_MAKE_ATTR(0x019f, 7, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_ATTNDRACTUALMETHODATTNDRACTMETHOD OMCI_MAKE_ATTR(0x019f, 8, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_ATTNDRDOWNSTREAMACTUALIMPULSENOISEPROTECTIONATTNDRACTINPDS OMCI_MAKE_ATTR(0x019f, 9, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_ATTNDRUPSTREAMACTUALIMPULSENOISEPROTECTIONATTNDRACTINPUS OMCI_MAKE_ATTR(0x019f, 10, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_ATTNDRDOWNSTREAMACTUALIMPULSENOISEPROTECTIONAGAINSTREINATTNDRACTINPREINDS OMCI_MAKE_ATTR(0x019f, 11, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_ATTNDRUPSTREAMACTUALIMPULSENOISEPROTECTIONAGAINSTREINATTNDRACTINPREINUS OMCI_MAKE_ATTR(0x019f, 12, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_ATTNDRDOWNSTREAMACTUALDELAYATTNDRACTDELAYDS OMCI_MAKE_ATTR(0x019f, 13, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_ATTNDRUPSTREAMACTUALDELAYATTNDRACTDELAYUS OMCI_MAKE_ATTR(0x019f, 14, 1, 0, 0, 0, 1)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_NEARENDAGGREGATEACHIEVABLENETDATARATEAGGACHNDRNE OMCI_MAKE_ATTR(0x019f, 15, 1, 0, 0, 0, 4)
#define OMCI_ATTR_VDSL2LINEINVENTORYANDSTATUSDATAPART4_FARENDAGGREGATEACHIEVABLENETDATARATEAGGACHNDRFE OMCI_MAKE_ATTR(0x019f, 16, 1, 0, 0, 0, 4)

/* --- EfmBondingGroup (class ID 418 / 0x01a2) --- */
#define OMCI_ATTR_EFMBONDINGGROUP_MANAGEDENTITYID                              OMCI_MAKE_ATTR(0x01a2, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGGROUP_GROUPID                                      OMCI_MAKE_ATTR(0x01a2, 1, 1, 1, 1, 0, 6)
#define OMCI_ATTR_EFMBONDINGGROUP_MINIMUMUPSTREAMGROUPRATE                     OMCI_MAKE_ATTR(0x01a2, 2, 1, 1, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUP_MINIMUMDOWNSTREAMGROUPRATE                   OMCI_MAKE_ATTR(0x01a2, 3, 1, 1, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUP_GROUPALARMENABLE                             OMCI_MAKE_ATTR(0x01a2, 4, 1, 1, 1, 0, 1)

/* --- EfmBondingLink (class ID 419 / 0x01a3) --- */
#define OMCI_ATTR_EFMBONDINGLINK_MANAGEDENTITYID                               OMCI_MAKE_ATTR(0x01a3, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGLINK_ASSOCIATEDGROUPMEID                           OMCI_MAKE_ATTR(0x01a3, 1, 1, 1, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGLINK_LINKALARMENABLE                               OMCI_MAKE_ATTR(0x01a3, 2, 1, 1, 1, 0, 1)

/* --- EfmBondingGroupPerformanceMonitoringHistoryData (class ID 420 / 0x01a4) --- */
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01a4, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x01a4, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01a4, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_RXBADFRAGMENTS OMCI_MAKE_ATTR(0x01a4, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_RXLOSTFRAGMENTS OMCI_MAKE_ATTR(0x01a4, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_RXLOSTSTARTS OMCI_MAKE_ATTR(0x01a4, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_RXLOSTENDS   OMCI_MAKE_ATTR(0x01a4, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_RXFRAMES     OMCI_MAKE_ATTR(0x01a4, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_TXFRAMES     OMCI_MAKE_ATTR(0x01a4, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_RXBYTES      OMCI_MAKE_ATTR(0x01a4, 9, 1, 0, 0, 0, 8)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_TXBYTES      OMCI_MAKE_ATTR(0x01a4, 10, 1, 0, 0, 0, 8)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_TXDISCARDEDFRAMES OMCI_MAKE_ATTR(0x01a4, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATA_TXDISCARDEDBYTES OMCI_MAKE_ATTR(0x01a4, 12, 1, 0, 0, 0, 4)

/* --- EfmBondingGroupPerformanceMonitoringHistoryDataPart2 (class ID 421 / 0x01a5) --- */
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01a5, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_INTERVALENDTIME OMCI_MAKE_ATTR(0x01a5, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01a5, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_RXUNICASTFRAMES OMCI_MAKE_ATTR(0x01a5, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_TXUNICASTFRAMES OMCI_MAKE_ATTR(0x01a5, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_RXUNICASTBYTES OMCI_MAKE_ATTR(0x01a5, 5, 1, 0, 0, 0, 8)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_TXUNICASTBYTES OMCI_MAKE_ATTR(0x01a5, 6, 1, 0, 0, 0, 8)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_RXBROADCASTFRAMES OMCI_MAKE_ATTR(0x01a5, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_TXBROADCASTFRAMES OMCI_MAKE_ATTR(0x01a5, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_RXBROADCASTBYTES OMCI_MAKE_ATTR(0x01a5, 9, 1, 0, 0, 0, 8)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_TXBROADCASTBYTES OMCI_MAKE_ATTR(0x01a5, 10, 1, 0, 0, 0, 8)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_RXMULTICASTFRAMES OMCI_MAKE_ATTR(0x01a5, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_TXMULTICASTFRAMES OMCI_MAKE_ATTR(0x01a5, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_RXMULTICASTBYTES OMCI_MAKE_ATTR(0x01a5, 13, 1, 0, 0, 0, 8)
#define OMCI_ATTR_EFMBONDINGGROUPPERFORMANCEMONITORINGHISTORYDATAPART2_TXMULTICASTBYTES OMCI_MAKE_ATTR(0x01a5, 14, 1, 0, 0, 0, 8)

/* --- EfmBondingLinkPerformanceMonitoringHistoryData (class ID 422 / 0x01a6) --- */
#define OMCI_ATTR_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01a6, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x01a6, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01a6, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA_RXERROREDFRAGMENTS OMCI_MAKE_ATTR(0x01a6, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA_RXSMALLFRAGMENTS OMCI_MAKE_ATTR(0x01a6, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA_RXLARGEFRAGMENTS OMCI_MAKE_ATTR(0x01a6, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA_RXDISCARDEDFRAGMENTS OMCI_MAKE_ATTR(0x01a6, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA_RXFCSERRORS   OMCI_MAKE_ATTR(0x01a6, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA_RXCODINGERRORS OMCI_MAKE_ATTR(0x01a6, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA_RXFRAGMENTS   OMCI_MAKE_ATTR(0x01a6, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGLINKPERFORMANCEMONITORINGHISTORYDATA_TXFRAGMENTS   OMCI_MAKE_ATTR(0x01a6, 10, 1, 0, 0, 0, 4)

/* --- EfmBondingPortPerformanceMonitoringHistoryData (class ID 423 / 0x01a7) --- */
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01a7, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x01a7, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01a7, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATA_RXFRAMES      OMCI_MAKE_ATTR(0x01a7, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATA_TXFRAMES      OMCI_MAKE_ATTR(0x01a7, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATA_RXBYTES       OMCI_MAKE_ATTR(0x01a7, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATA_TXBYTES       OMCI_MAKE_ATTR(0x01a7, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATA_TXDISCARDEDFRAMES OMCI_MAKE_ATTR(0x01a7, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATA_TXDISCARDEDBYTES OMCI_MAKE_ATTR(0x01a7, 8, 1, 0, 0, 0, 4)

/* --- EfmBondingPortPerformanceMonitoringHistoryDataPart2 (class ID 424 / 0x01a8) --- */
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01a8, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_INTERVALENDTIME OMCI_MAKE_ATTR(0x01a8, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01a8, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_RXUNICASTFRAMES OMCI_MAKE_ATTR(0x01a8, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_TXUNICASTFRAMES OMCI_MAKE_ATTR(0x01a8, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_RXUNICASTBYTES OMCI_MAKE_ATTR(0x01a8, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_TXUNICASTBYTES OMCI_MAKE_ATTR(0x01a8, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_RXBROADCASTFRAMES OMCI_MAKE_ATTR(0x01a8, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_TXBROADCASTFRAMES OMCI_MAKE_ATTR(0x01a8, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_RXBROADCASTBYTES OMCI_MAKE_ATTR(0x01a8, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_TXBROADCASTBYTES OMCI_MAKE_ATTR(0x01a8, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_RXMULTICASTFRAMES OMCI_MAKE_ATTR(0x01a8, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_TXMULTICASTFRAMES OMCI_MAKE_ATTR(0x01a8, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_RXMULTICASTBYTES OMCI_MAKE_ATTR(0x01a8, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_EFMBONDINGPORTPERFORMANCEMONITORINGHISTORYDATAPART2_TXMULTICASTBYTES OMCI_MAKE_ATTR(0x01a8, 14, 1, 0, 0, 0, 4)

/* --- EthernetFrameExtendedPm64Bit (class ID 425 / 0x01a9) --- */
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_MANAGEDENTITYID                 OMCI_MAKE_ATTR(0x01a9, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_INTERVALENDTIME                 OMCI_MAKE_ATTR(0x01a9, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_CONTROLBLOCK                    OMCI_MAKE_ATTR(0x01a9, 2, 1, 1, 1, 0, 16)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_DROPEVENTS                      OMCI_MAKE_ATTR(0x01a9, 3, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_OCTETS                          OMCI_MAKE_ATTR(0x01a9, 4, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_FRAMES                          OMCI_MAKE_ATTR(0x01a9, 5, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_BROADCASTFRAMES                 OMCI_MAKE_ATTR(0x01a9, 6, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_MULTICASTFRAMES                 OMCI_MAKE_ATTR(0x01a9, 7, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_CRCERROREDFRAMES                OMCI_MAKE_ATTR(0x01a9, 8, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_UNDERSIZEFRAMES                 OMCI_MAKE_ATTR(0x01a9, 9, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_OVERSIZEFRAMES                  OMCI_MAKE_ATTR(0x01a9, 10, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_FRAMES64OCTETS                  OMCI_MAKE_ATTR(0x01a9, 11, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_FRAMES65TO127OCTETS             OMCI_MAKE_ATTR(0x01a9, 12, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_FRAMES128TO255OCTETS            OMCI_MAKE_ATTR(0x01a9, 13, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_FRAMES256TO511OCTETS            OMCI_MAKE_ATTR(0x01a9, 14, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_FRAMES512TO1023OCTETS           OMCI_MAKE_ATTR(0x01a9, 15, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ETHERNETFRAMEEXTENDEDPM64BIT_FRAMES1024TO1518OCTETS          OMCI_MAKE_ATTR(0x01a9, 16, 1, 0, 0, 0, 8)

/* --- PhysicalPathTerminationPointXdslUniPart3 (class ID 427 / 0x01ab) --- */
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART3_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x01ab, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART3_FASTLINECONFIGURATIONPROFILE OMCI_MAKE_ATTR(0x01ab, 1, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART3_FASTDATAPATHCONFIGURATIONPROFILE OMCI_MAKE_ATTR(0x01ab, 2, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART3_FASTCHANNELCONFIGURATIONPROFILEFORBEARERCHANNEL0DOWNSTREAM OMCI_MAKE_ATTR(0x01ab, 3, 1, 1, 0, 0, 2)
#define OMCI_ATTR_PHYSICALPATHTERMINATIONPOINTXDSLUNIPART3_FASTXDSLCHANNELCONFIGURATIONPROFILEFORBEARERCHANNEL0UPSTREAM OMCI_MAKE_ATTR(0x01ab, 4, 1, 1, 0, 0, 2)

/* --- FastChannelConfigurationProfile (class ID 432 / 0x01b0) --- */
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_MANAGEDENTITYID              OMCI_MAKE_ATTR(0x01b0, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_MAXIMUMNETDATARATEMAXNDR     OMCI_MAKE_ATTR(0x01b0, 1, 1, 1, 0, 0, 4)
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_MINIMUMEXPECTEDTHROUGHPUTMINETR OMCI_MAKE_ATTR(0x01b0, 2, 1, 1, 0, 0, 4)
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_MAXIMUMGAMMADATARATEMAXGDR   OMCI_MAKE_ATTR(0x01b0, 3, 1, 1, 0, 0, 4)
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_MINIMUMGAMMADATARATEMINGDR   OMCI_MAKE_ATTR(0x01b0, 4, 1, 1, 0, 0, 4)
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_MAXIMUMDELAYDELAYMAX         OMCI_MAKE_ATTR(0x01b0, 5, 1, 1, 0, 0, 4)
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_MINIMUMIMPULSENOISEPROTECTIONAGAINSTSHINEINPMINSHINE OMCI_MAKE_ATTR(0x01b0, 6, 1, 1, 0, 0, 2)
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_SHINERATIOSHINERATIO         OMCI_MAKE_ATTR(0x01b0, 7, 1, 1, 0, 0, 1)
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_MINIMUMIMPULSENOISEPROTECTIONAGAINSTREININPMINREIN OMCI_MAKE_ATTR(0x01b0, 8, 1, 1, 0, 0, 1)
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_REININTERARRIVALTIMEIATREIN  OMCI_MAKE_ATTR(0x01b0, 9, 1, 1, 0, 0, 1)
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_MINIMUMREEDSOLOMONRFECNFECRATIORNRATIO OMCI_MAKE_ATTR(0x01b0, 10, 1, 1, 0, 0, 1)
#define OMCI_ATTR_FASTCHANNELCONFIGURATIONPROFILE_RTXTCTESTMODERTXTESTMODE     OMCI_MAKE_ATTR(0x01b0, 11, 1, 1, 0, 0, 1)

/* --- FastDataPathConfigurationProfile (class ID 433 / 0x01b1) --- */
#define OMCI_ATTR_FASTDATAPATHCONFIGURATIONPROFILE_MANAGEDENTITYID             OMCI_MAKE_ATTR(0x01b1, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_FASTDATAPATHCONFIGURATIONPROFILE_TPSTCTESTMODETPSTESTMODE    OMCI_MAKE_ATTR(0x01b1, 1, 1, 1, 0, 0, 1)

/* --- FastVectoringLineConfigurationExtensions (class ID 434 / 0x01b2) --- */
#define OMCI_ATTR_FASTVECTORINGLINECONFIGURATIONEXTENSIONS_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x01b2, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_FASTVECTORINGLINECONFIGURATIONEXTENSIONS_FEXTCANCELLATIONENABLINGDISABLINGUPSTREAMFEXTTOCANCELENABLEUS OMCI_MAKE_ATTR(0x01b2, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_FASTVECTORINGLINECONFIGURATIONEXTENSIONS_FEXTCANCELLATIONENABLINGDISABLINGDOWNSTREAMFEXTTOCANCELENABLEDS OMCI_MAKE_ATTR(0x01b2, 2, 1, 1, 0, 0, 1)

/* --- FastLineInventoryAndStatusDataPart2 (class ID 436 / 0x01b4) --- */
#define OMCI_ATTR_FASTLINEINVENTORYANDSTATUSDATAPART2_MANAGEDENTITYID          OMCI_MAKE_ATTR(0x01b4, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_FASTLINEINVENTORYANDSTATUSDATAPART2_DATETIMESTAMPINGOFLASTSUCCESSFULDOWNSTREAMFRAOPERATIONSTAMPFRADS OMCI_MAKE_ATTR(0x01b4, 1, 1, 0, 0, 0, 7)
#define OMCI_ATTR_FASTLINEINVENTORYANDSTATUSDATAPART2_DATETIMESTAMPINGOFLASTSUCCESSFULUPSTREAMFRAOPERATIONSTAMPFRAUS OMCI_MAKE_ATTR(0x01b4, 2, 1, 0, 0, 0, 7)
#define OMCI_ATTR_FASTLINEINVENTORYANDSTATUSDATAPART2_DATETIMESTAMPINGOFLASTSUCCESSFULDOWNSTREAMRPAOPERATIONSTAMPRPADS OMCI_MAKE_ATTR(0x01b4, 3, 1, 0, 0, 0, 7)
#define OMCI_ATTR_FASTLINEINVENTORYANDSTATUSDATAPART2_DATETIMESTAMPINGOFLASTSUCCESSFULUPSTREAMRPAOPERATIONSTAMPRPAUS OMCI_MAKE_ATTR(0x01b4, 4, 1, 0, 0, 0, 7)
#define OMCI_ATTR_FASTLINEINVENTORYANDSTATUSDATAPART2_DATETIMESTAMPINGOFLASTSUCCESSFULDOWNSTREAMTIGAOPERATIONSTAMPTIGA OMCI_MAKE_ATTR(0x01b4, 5, 1, 0, 0, 0, 7)

/* --- FastXtuCPerformanceMonitoringHistoryData (class ID 437 / 0x01b5) --- */
#define OMCI_ATTR_FASTXTUCPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x01b5, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_FASTXTUCPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME     OMCI_MAKE_ATTR(0x01b5, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_FASTXTUCPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID   OMCI_MAKE_ATTR(0x01b5, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_FASTXTUCPERFORMANCEMONITORINGHISTORYDATA_SUCCESSFULFRACOUNTER OMCI_MAKE_ATTR(0x01b5, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_FASTXTUCPERFORMANCEMONITORINGHISTORYDATA_SUCCESSFULRPACOUNTER OMCI_MAKE_ATTR(0x01b5, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_FASTXTUCPERFORMANCEMONITORINGHISTORYDATA_SUCCESSFULTIGACOUNTER OMCI_MAKE_ATTR(0x01b5, 5, 1, 0, 0, 0, 4)

/* --- FastXtuRPerformanceMonitoringHistoryData (class ID 438 / 0x01b6) --- */
#define OMCI_ATTR_FASTXTURPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID     OMCI_MAKE_ATTR(0x01b6, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_FASTXTURPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME     OMCI_MAKE_ATTR(0x01b6, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_FASTXTURPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID   OMCI_MAKE_ATTR(0x01b6, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_FASTXTURPERFORMANCEMONITORINGHISTORYDATA_SUCCESSFULFRACOUNTER OMCI_MAKE_ATTR(0x01b6, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_FASTXTURPERFORMANCEMONITORINGHISTORYDATA_SUCCESSFULRPACOUNTER OMCI_MAKE_ATTR(0x01b6, 4, 1, 0, 0, 0, 4)

/* --- TimeStatusMessage (class ID 440 / 0x01b8) --- */
#define OMCI_ATTR_TIMESTATUSMESSAGE_MANAGEDENTITYID                            OMCI_MAKE_ATTR(0x01b8, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TIMESTATUSMESSAGE_DOMAINNUMBER                               OMCI_MAKE_ATTR(0x01b8, 1, 1, 1, 0, 0, 1)
#define OMCI_ATTR_TIMESTATUSMESSAGE_FLAGFIELD                                  OMCI_MAKE_ATTR(0x01b8, 2, 1, 1, 0, 0, 1)
#define OMCI_ATTR_TIMESTATUSMESSAGE_CURRENTUTCOFFSET                           OMCI_MAKE_ATTR(0x01b8, 3, 1, 1, 0, 0, 2)
#define OMCI_ATTR_TIMESTATUSMESSAGE_PRIORITY1                                  OMCI_MAKE_ATTR(0x01b8, 4, 1, 1, 0, 0, 1)
#define OMCI_ATTR_TIMESTATUSMESSAGE_CLOCKCLASS                                 OMCI_MAKE_ATTR(0x01b8, 5, 1, 1, 0, 0, 1)
#define OMCI_ATTR_TIMESTATUSMESSAGE_ACCURACY                                   OMCI_MAKE_ATTR(0x01b8, 6, 1, 1, 0, 0, 1)
#define OMCI_ATTR_TIMESTATUSMESSAGE_OFFSETSCALEDLOGVARIANCE                    OMCI_MAKE_ATTR(0x01b8, 7, 1, 1, 0, 0, 2)
#define OMCI_ATTR_TIMESTATUSMESSAGE_PRIORITY2                                  OMCI_MAKE_ATTR(0x01b8, 8, 1, 1, 0, 0, 1)

/* --- Onu3G (class ID 441 / 0x01b9) --- */
#define OMCI_ATTR_ONU3G_MANAGEDENTITYID                                        OMCI_MAKE_ATTR(0x01b9, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONU3G_FLASHMEMORYPERFORMANCEVALUE                            OMCI_MAKE_ATTR(0x01b9, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONU3G_LATESTRESTARTREASON                                    OMCI_MAKE_ATTR(0x01b9, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ONU3G_TOTALNUMBEROFSTATUSSNAPSHOTS                           OMCI_MAKE_ATTR(0x01b9, 3, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONU3G_NUMBEROFVALIDSTATUSSNAPSHOTS                           OMCI_MAKE_ATTR(0x01b9, 4, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONU3G_NEXTSTATUSSNAPSHOTINDEX                                OMCI_MAKE_ATTR(0x01b9, 5, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONU3G_STATUSSNAPSHOTRECORDTABLE                              OMCI_MAKE_ATTR(0x01b9, 6, 1, 0, 0, 0, 25)
#define OMCI_ATTR_ONU3G_SNAPACTION                                             OMCI_MAKE_ATTR(0x01b9, 7, 0, 1, 0, 0, 1)
#define OMCI_ATTR_ONU3G_MOSTRECENTSTATUSSNAPSHOT                               OMCI_MAKE_ATTR(0x01b9, 8, 1, 0, 0, 0, 25)
#define OMCI_ATTR_ONU3G_RESETACTION                                            OMCI_MAKE_ATTR(0x01b9, 9, 0, 1, 0, 0, 1)
#define OMCI_ATTR_ONU3G_ENHANCEDMODE                                           OMCI_MAKE_ATTR(0x01b9, 10, 1, 0, 0, 0, 1)

/* --- TwdmChannelManagedEntity (class ID 443 / 0x01bb) --- */
#define OMCI_ATTR_TWDMCHANNELMANAGEDENTITY_MANAGEDENTITYID                     OMCI_MAKE_ATTR(0x01bb, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_TWDMCHANNELMANAGEDENTITY_ACTIVECHANNELINDICATION             OMCI_MAKE_ATTR(0x01bb, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELMANAGEDENTITY_OPERATIONALCHANNELINDICATION        OMCI_MAKE_ATTR(0x01bb, 2, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELMANAGEDENTITY_DOWNSTREAMWAVELENGTHCHANNEL         OMCI_MAKE_ATTR(0x01bb, 3, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELMANAGEDENTITY_UPSTREAMWAVELENGTHCHANNEL           OMCI_MAKE_ATTR(0x01bb, 4, 1, 0, 0, 0, 1)

/* --- TwdmChannelPhyLodsPerformanceMonitoringHistoryData (class ID 444 / 0x01bc) --- */
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01bc, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x01bc, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01bc, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_TOTALRECEIVEDWORDSPROTECTEDBYBITINTERLEAVEDPARITY32BIP32 OMCI_MAKE_ATTR(0x01bc, 3, 1, 0, 0, 0, 8)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_BIP32BITERRORCOUNT OMCI_MAKE_ATTR(0x01bc, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_CORRECTEDPSBDHECERRORCOUNT OMCI_MAKE_ATTR(0x01bc, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_UNCORRECTABLEPSBDHECERRORCOUNT OMCI_MAKE_ATTR(0x01bc, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_CORRECTEDDOWNSTREAMFSHEADERHECERRORCOUNT OMCI_MAKE_ATTR(0x01bc, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_UNCORRECTABLEDOWNSTREAMFSHEADERHECERRORCOUNT OMCI_MAKE_ATTR(0x01bc, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_TOTALNUMBEROFLODSEVENTS OMCI_MAKE_ATTR(0x01bc, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_LODSEVENTSRESTOREDINOPERATINGTWDMCHANNEL OMCI_MAKE_ATTR(0x01bc, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_LODSEVENTSRESTOREDINPROTECTIONTWDMCHANNEL OMCI_MAKE_ATTR(0x01bc, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_LODSEVENTSRESTOREDINDISCRETIONARYTWDMCHANNEL OMCI_MAKE_ATTR(0x01bc, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_LODSEVENTSRESULTINGINREACTIVATION OMCI_MAKE_ATTR(0x01bc, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_LODSEVENTSRESULTINGINREACTIVATIONAFTERRETUNINGTOPROTECTIONTWDMCHANNEL OMCI_MAKE_ATTR(0x01bc, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPHYLODSPERFORMANCEMONITORINGHISTORYDATA_LODSEVENTSRESULTINGINREACTIVATIONAFTERRETUNINGTODISCRETIONARYTWDMCHANNEL OMCI_MAKE_ATTR(0x01bc, 15, 1, 0, 0, 0, 4)

/* --- TwdmChannelXgemPerformanceMonitoringHistoryData (class ID 445 / 0x01bd) --- */
#define OMCI_ATTR_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01bd, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x01bd, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA64BITID OMCI_MAKE_ATTR(0x01bd, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA_TOTALTRANSMITTEDXGEMFRAMES OMCI_MAKE_ATTR(0x01bd, 3, 1, 0, 0, 0, 8)
#define OMCI_ATTR_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDXGEMFRAMESWITHLFBITNOTSET OMCI_MAKE_ATTR(0x01bd, 4, 1, 0, 0, 0, 8)
#define OMCI_ATTR_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA_TOTALRECEIVEDXGEMFRAMES OMCI_MAKE_ATTR(0x01bd, 5, 1, 0, 0, 0, 8)
#define OMCI_ATTR_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDXGEMFRAMESWITHXGEMHEADERHECERRORS OMCI_MAKE_ATTR(0x01bd, 6, 1, 0, 0, 0, 8)
#define OMCI_ATTR_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA_FSWORDSLOSTTOXGEMHEADERHECERRORS OMCI_MAKE_ATTR(0x01bd, 7, 1, 0, 0, 0, 8)
#define OMCI_ATTR_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA_XGEMENCRYPTIONKEYERRORS OMCI_MAKE_ATTR(0x01bd, 8, 1, 0, 0, 0, 8)
#define OMCI_ATTR_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA_TOTALTRANSMITTEDBYTESINNONIDLEXGEMFRAMES OMCI_MAKE_ATTR(0x01bd, 9, 1, 0, 0, 0, 8)
#define OMCI_ATTR_TWDMCHANNELXGEMPERFORMANCEMONITORINGHISTORYDATA_TOTALRECEIVEDBYTESINNONIDLEXGEMFRAMES OMCI_MAKE_ATTR(0x01bd, 10, 1, 0, 0, 0, 8)

/* --- TwdmChannelPloamPerformanceMonitoringHistoryDataPart1 (class ID 446 / 0x01be) --- */
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART1_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01be, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART1_INTERVALENDTIME OMCI_MAKE_ATTR(0x01be, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART1_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01be, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART1_PLOAMMICERRORS OMCI_MAKE_ATTR(0x01be, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART1_DOWNSTREAMPLOAMMESSAGECOUNT OMCI_MAKE_ATTR(0x01be, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART1_RANGINGTIMEMESSAGECOUNT OMCI_MAKE_ATTR(0x01be, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART1_PROTECTIONCONTROLMESSAGECOUNT OMCI_MAKE_ATTR(0x01be, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART1_ADJUSTTXWAVELENGTHMESSAGECOUNT OMCI_MAKE_ATTR(0x01be, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART1_ADJUSTTXWAVELENGTHADJUSTMENTAMPLITUDE OMCI_MAKE_ATTR(0x01be, 8, 1, 0, 0, 0, 4)

/* --- TwdmChannelPloamPerformanceMonitoringHistoryDataPart2 (class ID 447 / 0x01bf) --- */
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01bf, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_INTERVALENDTIME OMCI_MAKE_ATTR(0x01bf, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01bf, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_SYSTEMPROFILEMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_CHANNELPROFILEMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_BURSTPROFILEMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_ASSIGNONUIDMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_UNSATISFIEDADJUSTTXWAVELENGTHREQUESTS OMCI_MAKE_ATTR(0x01bf, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_DEACTIVATEONUIDMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_DISABLESERIALNUMBERMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_REQUESTREGISTRATIONMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_ASSIGNALLOCIDMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_KEYCONTROLMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_SLEEPALLOWMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLCOMPLETEDMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 15, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART2_CALIBRATIONREQUESTMESSAGECOUNT OMCI_MAKE_ATTR(0x01bf, 16, 1, 0, 0, 0, 4)

/* --- TwdmChannelPloamPerformanceMonitoringHistoryDataPart3 (class ID 448 / 0x01c0) --- */
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01c0, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_INTERVALENDTIME OMCI_MAKE_ATTR(0x01c0, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01c0, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_UPSTREAMPLOAMMESSAGECOUNT OMCI_MAKE_ATTR(0x01c0, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_SERIALNUMBERONUINBANDMESSAGECOUNT OMCI_MAKE_ATTR(0x01c0, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_SERIALNUMBERONUAMCCMESSAGECOUNT OMCI_MAKE_ATTR(0x01c0, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_REGISTRATIONMESSAGECOUNT OMCI_MAKE_ATTR(0x01c0, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_KEYREPORTMESSAGECOUNT OMCI_MAKE_ATTR(0x01c0, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_ACKNOWLEDGEMENTMESSAGECOUNT OMCI_MAKE_ATTR(0x01c0, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_SLEEPREQUESTMESSAGECOUNT OMCI_MAKE_ATTR(0x01c0, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_TUNINGRESPONSEACKNACKMESSAGECOUNT OMCI_MAKE_ATTR(0x01c0, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_TUNINGRESPONSECOMPLETEUROLLBACKMESSAGECOUNT OMCI_MAKE_ATTR(0x01c0, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_POWERCONSUMPTIONREPORTMESSAGECOUNT OMCI_MAKE_ATTR(0x01c0, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELPLOAMPERFORMANCEMONITORINGHISTORYDATAPART3_CHANGEPOWERLEVELPARAMETERERRORCOUNT OMCI_MAKE_ATTR(0x01c0, 13, 1, 0, 0, 0, 4)

/* --- TwdmChannelTuningPerformanceMonitoringHistoryDataPart1 (class ID 449 / 0x01c1) --- */
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01c1, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_INTERVALENDTIME OMCI_MAKE_ATTR(0x01c1, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01c1, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSFORRXONLYORRXANDTX OMCI_MAKE_ATTR(0x01c1, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSFORTXONLY OMCI_MAKE_ATTR(0x01c1, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSREJECTEDINTSFC OMCI_MAKE_ATTR(0x01c1, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSREJECTEDDSXXX OMCI_MAKE_ATTR(0x01c1, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSREJECTEDUSXXX OMCI_MAKE_ATTR(0x01c1, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSFULFILLEDWITHONUREACQUIREDATTARGETCHANNEL OMCI_MAKE_ATTR(0x01c1, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSFAILEDDUETOTARGETDSWAVELENGTHCHANNELNOTFOUND OMCI_MAKE_ATTR(0x01c1, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSFAILEDDUETONOFEEDBACKINTARGETDSWAVELENGTHCHANNEL OMCI_MAKE_ATTR(0x01c1, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSRESOLVEDWITHONUREACQUIREDATDISCRETIONARYCHANNEL OMCI_MAKE_ATTR(0x01c1, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSROLLBACKCOMDS OMCI_MAKE_ATTR(0x01c1, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSROLLBACKDSXXX OMCI_MAKE_ATTR(0x01c1, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSROLLBACKUSXXX OMCI_MAKE_ATTR(0x01c1, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART1_TUNINGCONTROLREQUESTSFAILEDWITHONUREACTIVATION OMCI_MAKE_ATTR(0x01c1, 15, 1, 0, 0, 0, 4)

/* --- TwdmChannelTuningPerformanceMonitoringHistoryDataPart2 (class ID 450 / 0x01c2) --- */
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01c2, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_INTERVALENDTIME OMCI_MAKE_ATTR(0x01c2, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01c2, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDDSALBL OMCI_MAKE_ATTR(0x01c2, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDDSVOID OMCI_MAKE_ATTR(0x01c2, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDDSPART OMCI_MAKE_ATTR(0x01c2, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDDSTUNR OMCI_MAKE_ATTR(0x01c2, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDDSLNRT OMCI_MAKE_ATTR(0x01c2, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDDSLNCD OMCI_MAKE_ATTR(0x01c2, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDUSALBL OMCI_MAKE_ATTR(0x01c2, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDUSVOID OMCI_MAKE_ATTR(0x01c2, 10, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDUSTUNR OMCI_MAKE_ATTR(0x01c2, 11, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDUSCLBR OMCI_MAKE_ATTR(0x01c2, 12, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDUSLKTP OMCI_MAKE_ATTR(0x01c2, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDUSLNRT OMCI_MAKE_ATTR(0x01c2, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART2_TUNINGCONTROLREQUESTSREJECTEDUSLNCD OMCI_MAKE_ATTR(0x01c2, 15, 1, 0, 0, 0, 4)

/* --- TwdmChannelTuningPerformanceMonitoringHistoryDataPart3 (class ID 451 / 0x01c3) --- */
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01c3, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3_INTERVALENDTIME OMCI_MAKE_ATTR(0x01c3, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01c3, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3_TUNINGCONTROLREQUESTSROLLBACKDSALBL OMCI_MAKE_ATTR(0x01c3, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3_TUNINGCONTROLREQUESTSROLLBACKDSLKTP OMCI_MAKE_ATTR(0x01c3, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3_TUNINGCONTROLREQUESTSROLLBACKUSALBL OMCI_MAKE_ATTR(0x01c3, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3_TUNINGCONTROLREQUESTSROLLBACKUSVOID OMCI_MAKE_ATTR(0x01c3, 6, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3_TUNINGCONTROLREQUESTSROLLBACKUSTUNR OMCI_MAKE_ATTR(0x01c3, 7, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3_TUNINGCONTROLREQUESTSROLLBACKUSLKTP OMCI_MAKE_ATTR(0x01c3, 8, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3_TUNINGCONTROLREQUESTSROLLBACKUSLNRT OMCI_MAKE_ATTR(0x01c3, 9, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELTUNINGPERFORMANCEMONITORINGHISTORYDATAPART3_TUNINGCONTROLREQUESTSROLLBACKUSLNCD OMCI_MAKE_ATTR(0x01c3, 10, 1, 0, 0, 0, 4)

/* --- TwdmChannelOmciPerformanceMonitoringHistoryData (class ID 452 / 0x01c4) --- */
#define OMCI_ATTR_TWDMCHANNELOMCIPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID OMCI_MAKE_ATTR(0x01c4, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELOMCIPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME OMCI_MAKE_ATTR(0x01c4, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_TWDMCHANNELOMCIPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA12ID OMCI_MAKE_ATTR(0x01c4, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_TWDMCHANNELOMCIPERFORMANCEMONITORINGHISTORYDATA_OMCIBASELINEMESSAGECOUNT OMCI_MAKE_ATTR(0x01c4, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELOMCIPERFORMANCEMONITORINGHISTORYDATA_OMCIEXTENDEDMESSAGECOUNT OMCI_MAKE_ATTR(0x01c4, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_TWDMCHANNELOMCIPERFORMANCEMONITORINGHISTORYDATA_OMCIMICERRORCOUNT OMCI_MAKE_ATTR(0x01c4, 5, 1, 0, 0, 0, 4)

/* --- EnhancedFecPerformanceMonitoringHistoryData (class ID 453 / 0x01c5) --- */
#define OMCI_ATTR_ENHANCEDFECPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID  OMCI_MAKE_ATTR(0x01c5, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ENHANCEDFECPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME  OMCI_MAKE_ATTR(0x01c5, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ENHANCEDFECPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA64BITID OMCI_MAKE_ATTR(0x01c5, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_ENHANCEDFECPERFORMANCEMONITORINGHISTORYDATA_CORRECTEDBYTES   OMCI_MAKE_ATTR(0x01c5, 3, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ENHANCEDFECPERFORMANCEMONITORINGHISTORYDATA_CORRECTEDCODEWORDS OMCI_MAKE_ATTR(0x01c5, 4, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ENHANCEDFECPERFORMANCEMONITORINGHISTORYDATA_UNCORRECTABLECODEWORDS OMCI_MAKE_ATTR(0x01c5, 5, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ENHANCEDFECPERFORMANCEMONITORINGHISTORYDATA_TOTALCODEWORDS   OMCI_MAKE_ATTR(0x01c5, 6, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ENHANCEDFECPERFORMANCEMONITORINGHISTORYDATA_FECSECONDS       OMCI_MAKE_ATTR(0x01c5, 7, 1, 0, 0, 0, 2)

/* --- EnhancedTcPerformanceMonitoringHistoryData (class ID 454 / 0x01c6) --- */
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_MANAGEDENTITYID   OMCI_MAKE_ATTR(0x01c6, 0, 1, 0, 1, 0, 2)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_INTERVALENDTIME   OMCI_MAKE_ATTR(0x01c6, 1, 1, 0, 0, 0, 1)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_THRESHOLDDATA64BITID OMCI_MAKE_ATTR(0x01c6, 2, 1, 1, 1, 0, 2)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_PSBDHECERRORCOUNT OMCI_MAKE_ATTR(0x01c6, 3, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_XGTCHECERRORCOUNT OMCI_MAKE_ATTR(0x01c6, 4, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_UNKNOWNPROFILECOUNT OMCI_MAKE_ATTR(0x01c6, 5, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDXGEMFRAMES OMCI_MAKE_ATTR(0x01c6, 6, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_FRAGMENTXGEMFRAMES OMCI_MAKE_ATTR(0x01c6, 7, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_XGEMHECLOSTWORDSCOUNT OMCI_MAKE_ATTR(0x01c6, 8, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_XGEMKEYERRORS     OMCI_MAKE_ATTR(0x01c6, 9, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_XGEMHECERRORCOUNT OMCI_MAKE_ATTR(0x01c6, 10, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_TRANSMITTEDBYTESINNONIDLEXGEMFRAMES OMCI_MAKE_ATTR(0x01c6, 11, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_RECEIVEDBYTESINNONIDLEXGEMFRAMES OMCI_MAKE_ATTR(0x01c6, 12, 1, 0, 0, 0, 8)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_LODSEVENTCOUNT    OMCI_MAKE_ATTR(0x01c6, 13, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_LODSEVENTRESTOREDCOUNT OMCI_MAKE_ATTR(0x01c6, 14, 1, 0, 0, 0, 4)
#define OMCI_ATTR_ENHANCEDTCPERFORMANCEMONITORINGHISTORYDATA_ONUREACTIVATIONBYLODSEVENTS OMCI_MAKE_ATTR(0x01c6, 15, 1, 0, 0, 0, 4)

/* --- OnuManufacturingData (class ID 456 / 0x01c8) --- */
#define OMCI_ATTR_ONUMANUFACTURINGDATA_MANAGEDENTITYID                         OMCI_MAKE_ATTR(0x01c8, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONUMANUFACTURINGDATA_MANUFACTURERNAME                        OMCI_MAKE_ATTR(0x01c8, 1, 1, 0, 0, 0, 25)
#define OMCI_ATTR_ONUMANUFACTURINGDATA_SERIALNUMBER1                           OMCI_MAKE_ATTR(0x01c8, 2, 1, 0, 0, 0, 25)
#define OMCI_ATTR_ONUMANUFACTURINGDATA_SERIALNUMBER2                           OMCI_MAKE_ATTR(0x01c8, 3, 1, 0, 0, 0, 25)
#define OMCI_ATTR_ONUMANUFACTURINGDATA_MODELNAME                               OMCI_MAKE_ATTR(0x01c8, 4, 1, 0, 0, 0, 25)
#define OMCI_ATTR_ONUMANUFACTURINGDATA_MANUFACTURINGDATE                       OMCI_MAKE_ATTR(0x01c8, 5, 1, 0, 0, 0, 25)
#define OMCI_ATTR_ONUMANUFACTURINGDATA_HARDWAREREVISION                        OMCI_MAKE_ATTR(0x01c8, 6, 1, 0, 0, 0, 25)
#define OMCI_ATTR_ONUMANUFACTURINGDATA_FIRMWAREREVISION                        OMCI_MAKE_ATTR(0x01c8, 7, 1, 0, 0, 0, 25)

/* --- OnuTimeConfiguration (class ID 457 / 0x01c9) --- */
#define OMCI_ATTR_ONUTIMECONFIGURATION_MANAGEDENTITYID                         OMCI_MAKE_ATTR(0x01c9, 0, 1, 0, 0, 0, 2)
#define OMCI_ATTR_ONUTIMECONFIGURATION_CURRENTLOCALONUTIME                     OMCI_MAKE_ATTR(0x01c9, 1, 1, 0, 0, 0, 7)
#define OMCI_ATTR_ONUTIMECONFIGURATION_TIMEQUALIFICATIONBLOCK                  OMCI_MAKE_ATTR(0x01c9, 2, 1, 1, 0, 0, 2)

#endif /* OMCI_ME_H */
