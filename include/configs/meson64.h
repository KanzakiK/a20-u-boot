/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Configuration for Amlogic Meson 64bits SoCs
 * (C) Copyright 2016 Beniamino Galvani <b.galvani@gmail.com>
 */

#ifndef __MESON64_CONFIG_H
#define __MESON64_CONFIG_H

/* Generic Interrupt Controller Definitions */
#if (defined(CONFIG_MESON_AXG) || defined(CONFIG_MESON_G12A))
#define GICD_BASE			0xffc01000
#define GICC_BASE			0xffc02000
#else /* MESON GXL and GXBB */
#define GICD_BASE			0xc4301000
#define GICC_BASE			0xc4302000
#endif

/* For splashscreen */
#ifdef CONFIG_DM_VIDEO
#define STDOUT_CFG "vidconsole,serial"
#else
#define STDOUT_CFG "serial"
#endif

#ifdef CONFIG_USB_KEYBOARD
#define STDIN_CFG "usbkbd,serial"
#else
#define STDIN_CFG "serial"
#endif

#define CONFIG_CPU_ARMV8
#define CONFIG_REMAKE_ELF
#define CONFIG_SYS_MAXARGS		32
#define CONFIG_SYS_MALLOC_LEN		(32 << 20)
#define CONFIG_SYS_CBSIZE		1024

#define CONFIG_SYS_SDRAM_BASE		0
#define CONFIG_SYS_INIT_SP_ADDR		0x20000000
#define CONFIG_SYS_LOAD_ADDR		CONFIG_SYS_TEXT_BASE
#define CONFIG_SYS_BOOTM_LEN		(64 << 20) /* 64 MiB */

/* ROM USB boot support, auto-execute boot.scr at scriptaddr */
#define BOOTENV_DEV_ROMUSB(devtypeu, devtypel, instance) \
	"bootcmd_romusb=" \
		"if test \"${boot_source}\" = \"usb\" && " \
				"test -n \"${scriptaddr}\"; then " \
			"echo '(ROM USB boot)'; " \
			"source ${scriptaddr}; " \
		"fi\0"

#define BOOTENV_DEV_NAME_ROMUSB(devtypeu, devtypel, instance)	\
		"romusb "

#ifdef CONFIG_CMD_USB
#define BOOT_TARGET_DEVICES_USB(func) func(USB, usb, 0)
#else
#define BOOT_TARGET_DEVICES_USB(func)
#endif

#ifdef CONFIG_CMD_NVME
	#define BOOT_TARGET_NVME(func) func(NVME, nvme, 0)
#else
	#define BOOT_TARGET_NVME(func)
#endif

#ifndef BOOT_TARGET_DEVICES
#define BOOT_TARGET_DEVICES(func) \
	func(ROMUSB, romusb, na)  \
	func(MMC, mmc, 0) \
	func(MMC, mmc, 1) \
	func(MMC, mmc, 2) \
	BOOT_TARGET_DEVICES_USB(func) \
	BOOT_TARGET_NVME(func) \
	func(PXE, pxe, na) \
	func(DHCP, dhcp, na)
#endif

#include <config_distro_bootcmd.h>
#undef CONFIG_BOOTCOMMAND
#define CONFIG_BOOTCOMMAND "bootmenu"

#ifndef CONFIG_EXTRA_ENV_SETTINGS
#define CONFIG_EXTRA_ENV_SETTINGS \
	"stdin=" STDIN_CFG "\0" \
	"stdout=" STDOUT_CFG "\0" \
	"stderr=" STDOUT_CFG "\0" \
	"fdt_addr_r=0x08008000\0" \
	"scriptaddr=0x08000000\0" \
	"kernel_addr_r=0x08080000\0" \
	"pxefile_addr_r=0x01080000\0" \
	"fdtoverlay_addr_r=0x01000000\0" \
	"ramdisk_addr_r=0x13000000\0" \
	"fdtfile=amlogic/" CONFIG_DEFAULT_DEVICE_TREE ".dtb\0" \
	"bootmenu_0=Boot Linux (TF card)=run distro_bootcmd\0" \
	"bootmenu_1=Boot Android=mmc dev 2; mw.b 0x3000000 0x42 1; mmc write 0x3000000 0x26c000 1; reset\0" \
	"bootmenu_2=Rescue: USB burn (Amlogic)=mmc dev 2; mw.b 0x3000000 0x43 1; mmc write 0x3000000 0x26c000 1; reset\0" \
	"bootmenu_3=Rescue: UMS (TF card to PC)=ums 0 mmc 1\0" \
	"bootmenu_4=Rescue: UMS (eMMC to PC)=ums 0 mmc 2\0" \
	"bootmenu_5=Rescue: fastboot=fastboot usb 0\0" \
	"bootmenu_delay=2\0" \
	"bootmenu_title=Powkiddy A20 MultiBoot\0" \
	"fastboot_raw_partition_cache=0x36000 0x230000\0" \
	"fastboot_raw_partition_env=0x26a000 0x4000\0" \
	"fastboot_raw_partition_logo=0x272000 0x4000\0" \
	"fastboot_raw_partition_recovery=0x27a000 0xc000\0" \
	"fastboot_raw_partition_misc=0x28a000 0x4000\0" \
	"fastboot_raw_partition_dtbo=0x292000 0x4000\0" \
	"fastboot_raw_partition_cri_data=0x29a000 0x4000\0" \
	"fastboot_raw_partition_param=0x2a2000 0x8000\0" \
	"fastboot_raw_partition_boot=0x2ae000 0x8000\0" \
	"fastboot_raw_partition_rsv=0x2ba000 0x8000\0" \
	"fastboot_raw_partition_metadata=0x2c6000 0x8000\0" \
	"fastboot_raw_partition_vbmeta=0x2d2000 0x1000\0" \
	"fastboot_raw_partition_tee=0x2d7000 0x10000\0" \
	"fastboot_raw_partition_vendor=0x2eb000 0xa0000\0" \
	"fastboot_raw_partition_odm=0x38f000 0x40000\0" \
	"fastboot_raw_partition_system=0x3d3000 0x280000\0" \
	"fastboot_raw_partition_product=0x657000 0x40000\0" \
	BOOTENV
#endif


#endif /* __MESON64_CONFIG_H */
