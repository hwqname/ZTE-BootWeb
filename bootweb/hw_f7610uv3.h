/* hw_f7610uv3.h - F7610UV3 (ZX279133) 板级定义
 * 新增文件，不影响其他机型
 */
#ifndef __HW_F7610UV3_H__
#define __HW_F7610UV3_H__

/* ===== SoC / 板型 ===== */
#define SOC_ZX279133            1
#define BOARD_F7610UV3          1
#define BOARD_NAME              "F7610UV3"
#define SOC_NAME                "ZX279133"

/* ===== Flash: HYF2GQ4UAACAE (扬贺扬 2Gb SPI NAND) =====
 * 实测确认：256MB，128KB block，2048B page，128B OOB
 * Flash ID: c9,52,c9,52,00,00,00,00  (0xC9 = 扬贺扬)
 */
#define FLASH_TOTAL_SIZE        0x10000000  /* 256 MB */
#define FLASH_BLOCK_SIZE        0x00020000  /* 128 KB */
#define FLASH_PAGE_SIZE         2048
#define FLASH_OOB_SIZE          128
#define FLASH_PAGES_PER_BLOCK   (FLASH_BLOCK_SIZE / FLASH_PAGE_SIZE)  /* 64 */
#define FLASH_TOTAL_BLOCKS      (FLASH_TOTAL_SIZE / FLASH_BLOCK_SIZE) /* 2048 */

/* ===== MTD 分区 ===== */
#define MTD_PART_COUNT          14

/* ===== 能力开关（F7610UV3 特有）=====
 * 实测确认：无外部 PHY、无 LED/按键注册、无 dbus 分区、无 2.5G/10GE
 */
#define HAS_EXTERNAL_PHY        0   /* 4xGE 全 SoC 内嵌，PhyMnf=ZTE */
#define HAS_LED                 0   /* /sys/class/leds 为空 */
#define HAS_KEY                 0   /* /sys/class/input 无 event */
#define HAS_DBUS                0   /* 无 dbus 分区（G7615 有）*/
#define HAS_2G5_PORT            0   /* 无 2.5G 口 */
#define HAS_DOWNLINK_OPTICAL    0   /* 无下行光口，仅上行 PON */

/* ===== 网络：EMAC0 四口 GE，GMII 接口 =====
 * 来自 /proc/capability/ethernetmac：
 *   eth0~eth3 共用 EMAC 0，Port 0~3，GMII，PhyMnf=ZTE
 */
#define EMAC_BASE_PORT          0
#define EMAC_PORT_COUNT         4
#define EMAC_IF_MODE            1   /* GMII */

/* ===== PON =====
 * ponmode=0（当前），rec_ponmode=6（推荐 EPON）
 * 注意：改 tagparam 光模代码后常出现"不收光"，需额外处理
 */
#define PON_MODE_CURRENT        0
#define PON_MODE_RECOMMENDED    6

/* ===== CSP 双槽 =====
 * 实测：baseaddress=0x1700000, current=0, v1/v2 均 0x83（完好）
 * 注意：0x1700000 是内存加载地址，与 wlan 分区的 flash 偏移数值相同但含义不同
 */
#define CSP_BASE_ADDRESS        0x1700000
#define CSP_SLOT_COUNT          2

/* ===== 只读分区白名单 =====
 * 写坏无法通过 A/B 回退恢复，Web 界面只读不写
 */
#define RO_PART_UBOOT           "u-boot"
#define RO_PART_OTHERS          "others"
#define RO_PART_TAGPARAM        "parameter tags"  /* 含 PON 光模配置！ */
#define RO_PART_WLAN            "wlan"            /* 无线校准 */

#endif /* __HW_F7610UV3_H__ */
