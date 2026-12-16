/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Auto-extracted from GW040-NS xpon.ko (EcoNet EN7523) */
#ifndef _ECNT_PON_IOCTL_H_
#define _ECNT_PON_IOCTL_H_

#include <linux/ioctl.h>

/* PHY commands (magic 0xd7) - 7 ioctls */
#define ECNT_PHY_IOW_0x01_4  0x4004d701  /* _IOW(0xd7, 0x01, 4) */
#define ECNT_PHY_IOW_0x03_4  0x4004d703  /* _IOW(0xd7, 0x03, 4) */
#define ECNT_PHY_IOW_0x04_4  0x4004d704  /* _IOW(0xd7, 0x04, 4) */
#define ECNT_PHY_IOR_0x01_4  0x8004d701  /* _IOR(0xd7, 0x01, 4) */ /* FUN_0003f800 */
#define ECNT_PHY_IOR_0x02_4  0x8004d702  /* _IOR(0xd7, 0x02, 4) */
#define ECNT_PHY_IOR_0x04_4  0x8004d704  /* _IOR(0xd7, 0x04, 4) */ /* __ECNT_HOOK */
#define ECNT_PHY_IOR_0x07_4  0x8004d707  /* _IOR(0xd7, 0x07, 4) */ /* FUN_0003fa50 */

/* EPON commands (magic 0xd8) - 0 ioctls */

/* GPON commands (magic 0xd9) - 97 ioctls */
#define ECNT_GPON_IOW_0x23_1  0x4001d923  /* _IOW(0xd9, 0x23, 1) */
#define ECNT_GPON_IOW_0x24_1  0x4001d924  /* _IOW(0xd9, 0x24, 1) */
#define ECNT_GPON_IOW_0x25_1  0x4001d925  /* _IOW(0xd9, 0x25, 1) */ /* gpon_dvt_eqd_adjustment */
#define ECNT_GPON_IOW_0x35_1  0x4001d935  /* _IOW(0xd9, 0x35, 1) */ /* gponDevSetInternalDelayFineTune */
#define ECNT_GPON_IOW_0x0C_2  0x4002d90c  /* _IOW(0xd9, 0x0c, 2) */ /* gponDevSetIdleGemThreshold */
#define ECNT_GPON_IOW_0x11_2  0x4002d911  /* _IOW(0xd9, 0x11, 2) */ /* gponDevSetDBABlockSize */
#define ECNT_GPON_IOW_0x30_2  0x4002d930  /* _IOW(0xd9, 0x30, 2) */ /* gponDevClearGemPortCounter */
#define ECNT_GPON_IOW_0x34_2  0x4002d934  /* _IOW(0xd9, 0x34, 2) */ /* gponDevSetResponseTime */
#define ECNT_GPON_IOW_0x46_2  0x4002d946  /* _IOW(0xd9, 0x46, 2) */ /* gponDevSetDbaSlightModifyTotal */
#define ECNT_GPON_IOW_0x47_2  0x4002d947  /* _IOW(0xd9, 0x47, 2) */ /* gponDevClearGemPortCounter */
#define ECNT_GPON_IOW_0x48_2  0x4002d948  /* _IOW(0xd9, 0x48, 2) */ /* gponDevSetDbaSlightModifyYellow */
#define ECNT_GPON_IOW_0x01_4  0x4004d901  /* _IOW(0xd9, 0x01, 4) */
#define ECNT_GPON_IOW_0x02_4  0x4004d902  /* _IOW(0xd9, 0x02, 4) */ /* gponDevSetDBABlockSize */
#define ECNT_GPON_IOW_0x03_4  0x4004d903  /* _IOW(0xd9, 0x03, 4) */
#define ECNT_GPON_IOW_0x04_4  0x4004d904  /* _IOW(0xd9, 0x04, 4) */ /* gpon_act_change_gpon_state */
#define ECNT_GPON_IOW_0x05_4  0x4004d905  /* _IOW(0xd9, 0x05, 4) */
#define ECNT_GPON_IOW_0x06_4  0x4004d906  /* _IOW(0xd9, 0x06, 4) */
#define ECNT_GPON_IOW_0x07_4  0x4004d907  /* _IOW(0xd9, 0x07, 4) */
#define ECNT_GPON_IOW_0x12_4  0x4004d912  /* _IOW(0xd9, 0x12, 4) */
#define ECNT_GPON_IOW_0x13_4  0x4004d913  /* _IOW(0xd9, 0x13, 4) */
#define ECNT_GPON_IOW_0x15_4  0x4004d915  /* _IOW(0xd9, 0x15, 4) */
#define ECNT_GPON_IOW_0x16_4  0x4004d916  /* _IOW(0xd9, 0x16, 4) */
#define ECNT_GPON_IOW_0x20_4  0x4004d920  /* _IOW(0xd9, 0x20, 4) */
#define ECNT_GPON_IOW_0x33_4  0x4004d933  /* _IOW(0xd9, 0x33, 4) */ /* gponDevSetCounterType */
#define ECNT_GPON_IOW_0x36_4  0x4004d936  /* _IOW(0xd9, 0x36, 4) */
#define ECNT_GPON_IOW_0x37_4  0x4004d937  /* _IOW(0xd9, 0x37, 4) */
#define ECNT_GPON_IOW_0x38_4  0x4004d938  /* _IOW(0xd9, 0x38, 4) */ /* gponDevSetKeySwithTime */
#define ECNT_GPON_IOW_0x39_4  0x4004d939  /* _IOW(0xd9, 0x39, 4) */
#define ECNT_GPON_IOW_0x3A_4  0x4004d93a  /* _IOW(0xd9, 0x3a, 4) */ /* gponDevClearHwCounter */
#define ECNT_GPON_IOW_0x3B_4  0x4004d93b  /* _IOW(0xd9, 0x3b, 4) */ /* gponDevSetDyingGaspNum */
#define ECNT_GPON_IOW_0x3C_4  0x4004d93c  /* _IOW(0xd9, 0x3c, 4) */
#define ECNT_GPON_IOW_0x3D_4  0x4004d93d  /* _IOW(0xd9, 0x3d, 4) */
#define ECNT_GPON_IOW_0x3E_4  0x4004d93e  /* _IOW(0xd9, 0x3e, 4) */ /* gponDevSetFilterExtBurstLengthPLOAM */
#define ECNT_GPON_IOW_0x3F_4  0x4004d93f  /* _IOW(0xd9, 0x3f, 4) */ /* gponDevSetFilterUpstreamOverheadPLOAM */
#define ECNT_GPON_IOW_0x40_4  0x4004d940  /* _IOW(0xd9, 0x40, 4) */
#define ECNT_GPON_IOW_0x41_4  0x4004d941  /* _IOW(0xd9, 0x41, 4) */ /* gponDevSetDbaBackdoor */
#define ECNT_GPON_IOW_0x42_4  0x4004d942  /* _IOW(0xd9, 0x42, 4) */ /* gponDevSetDbaBackdoorTotal */
#define ECNT_GPON_IOW_0x43_4  0x4004d943  /* _IOW(0xd9, 0x43, 4) */
#define ECNT_GPON_IOW_0x44_4  0x4004d944  /* _IOW(0xd9, 0x44, 4) */ /* gponDevSetDbaBackdoorYellow */
#define ECNT_GPON_IOW_0x45_4  0x4004d945  /* _IOW(0xd9, 0x45, 4) */ /* gponDevSetDbaSlightModify */
#define ECNT_GPON_IOW_0x49_4  0x4004d949  /* _IOW(0xd9, 0x49, 4) */ /* gponDevSetO3O4PloamCtrl */
#define ECNT_GPON_IOW_0x4B_4  0x4004d94b  /* _IOW(0xd9, 0x4b, 4) */ /* gpon_dvt_aes_key_switch_by_sw */
#define ECNT_GPON_IOW_0x4C_4  0x4004d94c  /* _IOW(0xd9, 0x4c, 4) */ /* gpon_dvt_sw_reset */
#define ECNT_GPON_IOW_0x4D_4  0x4004d94d  /* _IOW(0xd9, 0x4d, 4) */ /* gponDevSetDbaSlightModify */
#define ECNT_GPON_IOW_0x4E_4  0x4004d94e  /* _IOW(0xd9, 0x4e, 4) */ /* while */
#define ECNT_GPON_IOW_0x50_4  0x4004d950  /* _IOW(0xd9, 0x50, 4) */ /* ploam_send_sleep_request_msg */
#define ECNT_GPON_IOW_0x52_4  0x4004d952  /* _IOW(0xd9, 0x52, 4) */ /* ploam_send_dying_gasp */
#define ECNT_GPON_IOW_0x53_4  0x4004d953  /* _IOW(0xd9, 0x53, 4) */ /* gpon_dvt_tod */
#define ECNT_GPON_IOW_0x57_4  0x4004d957  /* _IOW(0xd9, 0x57, 4) */
#define ECNT_GPON_IOW_0x5A_4  0x4004d95a  /* _IOW(0xd9, 0x5a, 4) */ /* stop_omci_oam_monitor */
#define ECNT_GPON_IOW_0x60_4  0x4004d960  /* _IOW(0xd9, 0x60, 4) */ /* GET_HIR */
#define ECNT_GPON_IOW_0x62_4  0x4004d962  /* _IOW(0xd9, 0x62, 4) */ /* GET_HIR */
#define ECNT_GPON_IOW_0x64_4  0x4004d964  /* _IOW(0xd9, 0x64, 4) */ /* gponDevSetDbaShiftModify */
#define ECNT_GPON_IOW_0x65_4  0x4004d965  /* _IOW(0xd9, 0x65, 4) */
#define ECNT_GPON_IOW_0x66_4  0x4004d966  /* _IOW(0xd9, 0x66, 4) */
#define ECNT_GPON_IOW_0x67_4  0x4004d967  /* _IOW(0xd9, 0x67, 4) */ /* GET_HIR */
#define ECNT_GPON_IOW_0x6A_4  0x4004d96a  /* _IOW(0xd9, 0x6a, 4) */ /* gponDevSetDyingGaspIntvl */
#define ECNT_GPON_IOW_0x6B_4  0x4004d96b  /* _IOW(0xd9, 0x6b, 4) */
#define ECNT_GPON_IOR_0x08_4  0x8004d908  /* _IOR(0xd9, 0x08, 4) */ /* gponDevDumpCsr */
#define ECNT_GPON_IOR_0x09_4  0x8004d909  /* _IOR(0xd9, 0x09, 4) */ /* gponDevGetIntMask */
#define ECNT_GPON_IOR_0x0A_4  0x8004d90a  /* _IOR(0xd9, 0x0a, 4) */ /* gponDevDumpGemInfo */
#define ECNT_GPON_IOR_0x0B_4  0x8004d90b  /* _IOR(0xd9, 0x0b, 4) */
#define ECNT_GPON_IOR_0x0D_4  0x8004d90d  /* _IOR(0xd9, 0x0d, 4) */
#define ECNT_GPON_IOR_0x10_4  0x8004d910  /* _IOR(0xd9, 0x10, 4) */ /* memset */
#define ECNT_GPON_IOR_0x11_4  0x8004d911  /* _IOR(0xd9, 0x11, 4) */ /* gponDevDumpTcontInfo */
#define ECNT_GPON_IOR_0x14_4  0x8004d914  /* _IOR(0xd9, 0x14, 4) */
#define ECNT_GPON_IOR_0x15_4  0x8004d915  /* _IOR(0xd9, 0x15, 4) */
#define ECNT_GPON_IOR_0x17_4  0x8004d917  /* _IOR(0xd9, 0x17, 4) */
#define ECNT_GPON_IOR_0x20_4  0x8004d920  /* _IOR(0xd9, 0x20, 4) */
#define ECNT_GPON_IOR_0x21_4  0x8004d921  /* _IOR(0xd9, 0x21, 4) */
#define ECNT_GPON_IOR_0x23_4  0x8004d923  /* _IOR(0xd9, 0x23, 4) */
#define ECNT_GPON_IOR_0x30_4  0x8004d930  /* _IOR(0xd9, 0x30, 4) */
#define ECNT_GPON_IOR_0x31_4  0x8004d931  /* _IOR(0xd9, 0x31, 4) */
#define ECNT_GPON_IOR_0x32_4  0x8004d932  /* _IOR(0xd9, 0x32, 4) */ /* gponDevDumpGemInfo */
#define ECNT_GPON_IOR_0x33_4  0x8004d933  /* _IOR(0xd9, 0x33, 4) */ /* gponDevGetCounterType */
#define ECNT_GPON_IOR_0x34_4  0x8004d934  /* _IOR(0xd9, 0x34, 4) */ /* gponDevGetResponseTime */
#define ECNT_GPON_IOR_0x35_4  0x8004d935  /* _IOR(0xd9, 0x35, 4) */ /* gponDevGetSuperframe */
#define ECNT_GPON_IOR_0x36_4  0x8004d936  /* _IOR(0xd9, 0x36, 4) */
#define ECNT_GPON_IOR_0x39_4  0x8004d939  /* _IOR(0xd9, 0x39, 4) */
#define ECNT_GPON_IOR_0x3A_4  0x8004d93a  /* _IOR(0xd9, 0x3a, 4) */ /* gponDevGetResponseTime */
#define ECNT_GPON_IOR_0x3B_4  0x8004d93b  /* _IOR(0xd9, 0x3b, 4) */ /* gponDevGetDyingGaspNum */
#define ECNT_GPON_IOR_0x3C_4  0x8004d93c  /* _IOR(0xd9, 0x3c, 4) */
#define ECNT_GPON_IOR_0x3D_4  0x8004d93d  /* _IOR(0xd9, 0x3d, 4) */ /* gponDevGetDyingGaspMode */
#define ECNT_GPON_IOR_0x3E_4  0x8004d93e  /* _IOR(0xd9, 0x3e, 4) */ /* gponDevGetFilterExtBurstLengthPLOAM */
#define ECNT_GPON_IOR_0x3F_4  0x8004d93f  /* _IOR(0xd9, 0x3f, 4) */ /* gponDevGetFilterUpstreamOverheadPLOAM */
#define ECNT_GPON_IOR_0x40_4  0x8004d940  /* _IOR(0xd9, 0x40, 4) */
#define ECNT_GPON_IOR_0x41_4  0x8004d941  /* _IOR(0xd9, 0x41, 4) */
#define ECNT_GPON_IOR_0x45_4  0x8004d945  /* _IOR(0xd9, 0x45, 4) */
#define ECNT_GPON_IOR_0x49_4  0x8004d949  /* _IOR(0xd9, 0x49, 4) */ /* gponDevGetO3O4PloamCtrl */
#define ECNT_GPON_IOR_0x4A_4  0x8004d94a  /* _IOR(0xd9, 0x4a, 4) */ /* gponDevGetTxSyncOffset */
#define ECNT_GPON_IOR_0x54_4  0x8004d954  /* _IOR(0xd9, 0x54, 4) */
#define ECNT_GPON_IOR_0x55_4  0x8004d955  /* _IOR(0xd9, 0x55, 4) */
#define ECNT_GPON_IOR_0x61_4  0x8004d961  /* _IOR(0xd9, 0x61, 4) */ /* GET_HIR */
#define ECNT_GPON_IOR_0x63_4  0x8004d963  /* _IOR(0xd9, 0x63, 4) */ /* GET_HIR */
#define ECNT_GPON_IOR_0x6A_4  0x8004d96a  /* _IOR(0xd9, 0x6a, 4) */ /* gponDevGetDyingGaspIntvl */
#define ECNT_GPON_IOR_0x6C_4  0x8004d96c  /* _IOR(0xd9, 0x6c, 4) */
#define ECNT_GPON_IOR_0x6D_4  0x8004d96d  /* _IOR(0xd9, 0x6d, 4) */

/* IF commands (magic 0xda) - 25 ioctls */
#define ECNT_IF_IOW_0x2B_1  0x4001da2b  /* _IOW(0xda, 0x2b, 1) */ /* xmcs_set_rogue_state */
#define ECNT_IF_IOW_0x50_2  0x4002da50  /* _IOW(0xda, 0x50, 2) */ /* xmcs_check_allocid_exist */
#define ECNT_IF_IOW_0x01_4  0x4004da01  /* _IOW(0xda, 0x01, 4) */
#define ECNT_IF_IOW_0x03_4  0x4004da03  /* _IOW(0xda, 0x03, 4) */
#define ECNT_IF_IOW_0x05_4  0x4004da05  /* _IOW(0xda, 0x05, 4) */
#define ECNT_IF_IOW_0x06_4  0x4004da06  /* _IOW(0xda, 0x06, 4) */
#define ECNT_IF_IOW_0x08_4  0x4004da08  /* _IOW(0xda, 0x08, 4) */
#define ECNT_IF_IOW_0x0A_4  0x4004da0a  /* _IOW(0xda, 0x0a, 4) */
#define ECNT_IF_IOW_0x0B_4  0x4004da0b  /* _IOW(0xda, 0x0b, 4) */
#define ECNT_IF_IOW_0x0C_4  0x4004da0c  /* _IOW(0xda, 0x0c, 4) */
#define ECNT_IF_IOW_0x20_4  0x4004da20  /* _IOW(0xda, 0x20, 4) */ /* FUN_0003b7b4 */
#define ECNT_IF_IOW_0x21_4  0x4004da21  /* _IOW(0xda, 0x21, 4) */ /* xmcs_set_link_detection */
#define ECNT_IF_IOW_0x24_4  0x4004da24  /* _IOW(0xda, 0x24, 4) */ /* xmcs_set_wan_cnt_stats */
#define ECNT_IF_IOW_0x25_4  0x4004da25  /* _IOW(0xda, 0x25, 4) */
#define ECNT_IF_IOW_0x29_4  0x4004da29  /* _IOW(0xda, 0x29, 4) */
#define ECNT_IF_IOW_0x42_4  0x4004da42  /* _IOW(0xda, 0x42, 4) */
#define ECNT_IF_IOW_0x43_4  0x4004da43  /* _IOW(0xda, 0x43, 4) */
#define ECNT_IF_IOW_0x45_4  0x4004da45  /* _IOW(0xda, 0x45, 4) */
#define ECNT_IF_IOW_0x47_4  0x4004da47  /* _IOW(0xda, 0x47, 4) */
#define ECNT_IF_IOW_0x4A_4  0x4004da4a  /* _IOW(0xda, 0x4a, 4) */
#define ECNT_IF_IOW_0x4B_4  0x4004da4b  /* _IOW(0xda, 0x4b, 4) */ /* xmcs_remove_tcont_info */
#define ECNT_IF_IOW_0x4F_4  0x4004da4f  /* _IOW(0xda, 0x4f, 4) */ /* gpon_stop_silence */
#define ECNT_IF_IOW_0x81_4  0x4004da81  /* _IOW(0xda, 0x81, 4) */
#define ECNT_IF_IOW_0x83_4  0x4004da83  /* _IOW(0xda, 0x83, 4) */
#define ECNT_IF_IOW_0x84_4  0x4004da84  /* _IOW(0xda, 0x84, 4) */

/* FDET commands (magic 0xdb) - 4 ioctls */
#define ECNT_FDET_IOW_0x03_4  0x4004db03  /* _IOW(0xdb, 0x03, 4) */
#define ECNT_FDET_IOR_0x01_4  0x8004db01  /* _IOR(0xdb, 0x01, 4) */ /* FUN_0003f324 */
#define ECNT_FDET_IOR_0x02_4  0x8004db02  /* _IOR(0xdb, 0x02, 4) */
#define ECNT_FDET_IOR_0x03_4  0x8004db03  /* _IOR(0xdb, 0x03, 4) */ /* _raw_spin_lock_irqsave */

#endif /* _ECNT_PON_IOCTL_H_ */
