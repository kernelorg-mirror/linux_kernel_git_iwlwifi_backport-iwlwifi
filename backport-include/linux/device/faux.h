/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Copyright (C) 2026 Intel Corporation
 */
#ifndef __BACKPORT_LINUX_DEVICE_FAUX_H
#define __BACKPORT_LINUX_DEVICE_FAUX_H
#include <linux/version.h>

#if LINUX_VERSION_IS_GEQ(6,14,0)
#include_next <linux/device/faux.h>
#else
#include <linux/platform_device.h>
#include <linux/err.h>

/*
 * The faux bus was added in 6.14 by commit 35fa2d88ca94 ("driver core: add a
 * faux bus for use when a simple device/bus is needed"). On older kernels fall
 * back to a simple platform device, which is exactly what cfg80211 used before
 * switching to the faux bus.
 */
#define faux_device platform_device

struct faux_device_ops {
	int (*probe)(struct faux_device *faux_dev);
	void (*remove)(struct faux_device *faux_dev);
};

static inline struct faux_device *
faux_device_create(const char *name, struct device *parent,
		   const struct faux_device_ops *faux_ops)
{
	struct platform_device *pdev;

	pdev = platform_device_register_simple(name, PLATFORM_DEVID_NONE,
					       NULL, 0);
	if (IS_ERR(pdev))
		return NULL;

	return pdev;
}

static inline void faux_device_destroy(struct faux_device *faux_dev)
{
	if (faux_dev)
		platform_device_unregister(faux_dev);
}
#endif /* < 6.14 */

#endif /* __BACKPORT_LINUX_DEVICE_FAUX_H */
