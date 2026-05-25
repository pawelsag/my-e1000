#pragma once
#include "e1000_hw.h"
#include "e1000_defines.h"

#define AUTO_ALL_MODES		0

struct e1000_adapter {

    struct e1000_hw hw;

    struct net_device *netdev;
	struct pci_dev *pdev;
    int msg_enable;
    int bars;
	int need_ioport;
    unsigned int flags;
};