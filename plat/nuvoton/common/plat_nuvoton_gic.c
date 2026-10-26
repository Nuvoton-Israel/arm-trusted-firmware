/*
 * Copyright (c) 2016-2023, ARM Limited and Contributors. All rights reserved.
 *
 * Copyright (C) 2022-2023 Nuvoton Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <common/interrupt_props.h>
#include <drivers/arm/gicv2.h>
#include <plat/common/platform.h>
#include <platform_def.h>
#include <common/debug.h>

static const interrupt_prop_t g0_interrupt_props[] = {
	INTR_PROP_DESC(FIQ_SMP_CALL_SGI, PLAT_WDG_PRI,
			GICV2_INTR_GROUP0, GIC_INTR_CFG_EDGE),
	/* All watchdog pre-timeout interrupts share the same EL3 dispatcher. */
	INTR_PROP_DESC(NPCM845X_WDG_INT0, PLAT_WDG_PRI,
			GICV2_INTR_GROUP0, GIC_INTR_CFG_LEVEL),
	INTR_PROP_DESC(NPCM845X_WDG_INT1, PLAT_WDG_PRI,
			GICV2_INTR_GROUP0, GIC_INTR_CFG_LEVEL),
	INTR_PROP_DESC(NPCM845X_WDG_INT2, PLAT_WDG_PRI,
			GICV2_INTR_GROUP0, GIC_INTR_CFG_LEVEL),
#if NPCM845X_OPTEE_FWD_TEST
	INTR_PROP_DESC(OPTEE_FWD_TIMER_ID, PLAT_OPTEE_FWD_PRI,
			GICV2_INTR_GROUP0, GIC_INTR_CFG_LEVEL),
	INTR_PROP_DESC(OPTEE_FWD_SGI_ID, PLAT_OPTEE_FWD_PRI,
			GICV2_INTR_GROUP0, GIC_INTR_CFG_EDGE),
#endif
};

static unsigned int target_mask_array[PLATFORM_CORE_COUNT];

gicv2_driver_data_t arm_gic_data = {
	.gicd_base = BASE_GICD_BASE,
	.gicc_base = BASE_GICC_BASE,
	.interrupt_props = g0_interrupt_props,
	.interrupt_props_num = ARRAY_SIZE(g0_interrupt_props),
	.target_masks = target_mask_array,
	.target_masks_num = ARRAY_SIZE(target_mask_array),
};

void plat_gic_driver_init(void)
{
	INFO("Function: %s:%d\n", __func__, __LINE__);
	gicv2_driver_init(&arm_gic_data);
	INFO("Function: %s:%d\n", __func__, __LINE__);
}

void plat_gic_init(void)
{
	gicv2_distif_init();
	gicv2_pcpu_distif_init();
	gicv2_set_pe_target_mask(plat_my_core_pos());
	gicv2_cpuif_enable();
}

void plat_gic_cpuif_enable(void)
{
	gicv2_cpuif_enable();
}

void plat_gic_cpuif_disable(void)
{
	gicv2_cpuif_disable();
}

void plat_gic_pcpu_init(void)
{
	gicv2_pcpu_distif_init();
	gicv2_set_pe_target_mask(plat_my_core_pos());
}
