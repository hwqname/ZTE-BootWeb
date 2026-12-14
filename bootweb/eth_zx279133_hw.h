/* eth_zx279133_hw.h - ZX279133 以太网配置
 * 新增文件
 * 
 * 关键差异：F7610UV3 的 4 个 GE 口全部是 SoC 内嵌 PHY（PhyMnf=ZTE），
 * 不走 mdio_bus，无外部 PHY 寄存器初始化。
 * 实测：/sys/bus/mdio_bus/devices/ 为空，/proc/mdio 为空。
 */
#ifndef __ETH_ZX279133_HW_H__
#define __ETH_ZX279133_HW_H__

/* EMAC 控制器基地址（ZX279133）*/
#define ZX279133_EMAC0_BASE       0x10200000
#define ZX279133_EMAC1_BASE       0x10210000

/* 内嵌 PHY 配置寄存器 */
#define ZX279133_INTEPHY_BASE     0x10d00000

/* 端口数：4 x GE */
#define ZX279133_PORT_COUNT       4

/* 接口模式：GMII */
#define ZX279133_PORT_MODE_GMII   0x1

/* 无需外部 PHY 初始化序列，留空数组即可 */
typedef struct {
    unsigned int reg;
    unsigned int val;
} phy_reg_t;

/* 空序列：内嵌 PHY 由 SoC 硬件自初始化，BootWeb 不需要写 PHY 寄存器 */
static const phy_reg_t zx279133_phy_init_seq[] = {
    { 0, 0 }  /* terminator */
};

#endif /* __ETH_ZX279133_HW_H__ */
