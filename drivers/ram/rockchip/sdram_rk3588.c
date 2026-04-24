// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2021 Rockchip Electronics Co., Ltd.
 */

#include <common.h>
#include <dm.h>
#include <ram.h>
#include <syscon.h>
#include <asm/io.h>
#include <asm/arch-rockchip/clock.h>
#include <asm/arch-rockchip/grf_rk3588.h>
#include <asm/arch-rockchip/sdram.h>

struct dram_info {
	struct ram_info info;
	struct rk3588_pmu1grf *pmugrf;
};

static int rk3588_dmc_probe(struct udevice *dev)
{
	struct dram_info *priv = dev_get_priv(dev);
	size_t ch0_size, ch1_size;
	u32 os_reg2, os_reg3, os_reg4, os_reg5;

	priv->pmugrf = syscon_get_first_range(ROCKCHIP_SYSCON_PMUGRF);
	os_reg2 = readl(&priv->pmugrf->os_reg[2]);
	os_reg3 = readl(&priv->pmugrf->os_reg[3]);
	os_reg4 = readl(&priv->pmugrf->os_reg[4]);
	os_reg5 = readl(&priv->pmugrf->os_reg[5]);
	priv->info.base = CFG_SYS_SDRAM_BASE;
	printf("rk3588_dmc_probe: PMUGRF os_reg[2]=0x%08x os_reg[3]=0x%08x os_reg[4]=0x%08x os_reg[5]=0x%08x\n",
	       os_reg2, os_reg3, os_reg4, os_reg5);
	ch0_size = rockchip_sdram_size((phys_addr_t)&priv->pmugrf->os_reg[2]);
	ch1_size = rockchip_sdram_size((phys_addr_t)&priv->pmugrf->os_reg[4]);
	priv->info.size = ch0_size + ch1_size;
	printf("rk3588_dmc_probe: ch0_size=0x%lx ch1_size=0x%lx total=0x%lx\n",
	       (unsigned long)ch0_size, (unsigned long)ch1_size,
	       (unsigned long)priv->info.size);

	return 0;
}

static int rk3588_dmc_get_info(struct udevice *dev, struct ram_info *info)
{
	struct dram_info *priv = dev_get_priv(dev);

	*info = priv->info;

	return 0;
}

static struct ram_ops rk3588_dmc_ops = {
	.get_info = rk3588_dmc_get_info,
};

static const struct udevice_id rk3588_dmc_ids[] = {
	{ .compatible = "rockchip,rk3588-dmc" },
	{ }
};

U_BOOT_DRIVER(dmc_rk3588) = {
	.name = "rockchip_rk3588_dmc",
	.id = UCLASS_RAM,
	.of_match = rk3588_dmc_ids,
	.ops = &rk3588_dmc_ops,
	.probe = rk3588_dmc_probe,
	.priv_auto = sizeof(struct dram_info),
};
