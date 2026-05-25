// We will focuse on E1000_DEV_ID_82540EM
// cause it's testable on qemu
#include <linux/init.h>
#include <linux/pci.h>
#include <linux/ioport.h>
#include <linux/etherdevice.h>

#include "e1000.h"
#include "e1000_hw.h"

#define BAR_0		0
#define BAR_1		1

static const struct pci_device_id e1000_pci_ids[] = {
    { PCI_DEVICE(0x8086, 0x100e) }, /* Intel 82540EM */
    { 0, }
};
void e1000_set_media_type(struct e1000_hw *hw);
void e1000_get_bus_info(struct e1000_hw *hw);
static int e1000_init_hw_struct(struct e1000_adapter *adapter,
				struct e1000_hw *hw);

s32 e1000_reset_hw(struct e1000_hw *hw);
int e1000_open(struct net_device *netdev);
int e1000_close(struct net_device *netdev);
void e1000_init_eeprom_params(struct e1000_hw *hw);

static void e1000_rar_set(struct e1000_hw *hw, const u8 *addr, u32 index)
{
	u32 rar_low, rar_high;

	rar_low = ((u32)addr[0] | ((u32)addr[1] << 8) |
		   ((u32)addr[2] << 16) | ((u32)addr[3] << 24));
	rar_high = ((u32)addr[4] | ((u32)addr[5] << 8)) | E1000_RAH_AV;

	E1000_WRITE_REG_ARRAY(hw, RA, (index << 1), rar_low);
	E1000_WRITE_FLUSH();
	E1000_WRITE_REG_ARRAY(hw, RA, ((index << 1) + 1), rar_high);
	E1000_WRITE_FLUSH();
}

static void e1000_read_mac_addr_hw(struct e1000_hw *hw, u8 *mac)
{
	u32 rar_low, rar_high;

	rar_low = E1000_READ_REG_ARRAY(hw, RA, 0);
	rar_high = E1000_READ_REG_ARRAY(hw, RA, 1);

	mac[0] = rar_low & 0xff;
	mac[1] = (rar_low >> 8) & 0xff;
	mac[2] = (rar_low >> 16) & 0xff;
	mac[3] = (rar_low >> 24) & 0xff;
	mac[4] = rar_high & 0xff;
	mac[5] = (rar_high >> 8) & 0xff;
}

static void e1000_set_netdev_mac(struct net_device *netdev, struct e1000_hw *hw)
{
	u8 mac[ETH_ALEN];

	e1000_read_mac_addr_hw(hw, mac);
	if (!is_valid_ether_addr(mac))
		eth_hw_addr_random(netdev);
	else
		eth_hw_addr_set(netdev, mac);

	e1000_rar_set(hw, netdev->dev_addr, 0);
}

void e1000_set_media_type(struct e1000_hw *hw)
{
	u32 status;

	status = er32(STATUS);
	if (status & E1000_STATUS_TBIMODE) {
		hw->media_type = e1000_media_type_fiber;
	} else {
		hw->media_type = e1000_media_type_copper;
	}
}

void e1000_get_bus_info(struct e1000_hw *hw)
{
	u32 status;

	status = er32(STATUS);
	hw->bus_type = (status & E1000_STATUS_PCIX_MODE) ?
		e1000_bus_type_pcix : e1000_bus_type_pci;

	if (hw->bus_type == e1000_bus_type_pci) {
		hw->bus_speed = (status & E1000_STATUS_PCI66) ?
			e1000_bus_speed_66 : e1000_bus_speed_33;
	} else {
		switch (status & E1000_STATUS_PCIX_SPEED) {
		case E1000_STATUS_PCIX_SPEED_66:
			hw->bus_speed = e1000_bus_speed_66;
			break;
		case E1000_STATUS_PCIX_SPEED_100:
			hw->bus_speed = e1000_bus_speed_100;
			break;
		case E1000_STATUS_PCIX_SPEED_133:
			hw->bus_speed = e1000_bus_speed_133;
			break;
		default:
			hw->bus_speed = e1000_bus_speed_reserved;
			break;
		}
	}
	hw->bus_width = (status & E1000_STATUS_BUS64) ?
		e1000_bus_width_64 : e1000_bus_width_32;
}

static int e1000_init_hw_struct(struct e1000_adapter *adapter,
				struct e1000_hw *hw)
{
	struct pci_dev *pdev = adapter->pdev;

	/* PCI config space info */
	hw->vendor_id = pdev->vendor;
	hw->device_id = pdev->device;
	hw->subsystem_vendor_id = pdev->subsystem_vendor;
	hw->subsystem_id = pdev->subsystem_device;
	hw->revision_id = pdev->revision;

	pci_read_config_word(pdev, PCI_COMMAND, &hw->pci_cmd_word);

	hw->max_frame_size = adapter->netdev->mtu +
			     ENET_HEADER_SIZE + ETHERNET_FCS_SIZE;
	hw->min_frame_size = MINIMUM_ETHERNET_FRAME_SIZE;

	/* identify the MAC */
	hw->mac_type = e1000_82540;

	e1000_set_media_type(hw);
	e1000_get_bus_info(hw);

	hw->wait_autoneg_complete = false;
	hw->tbi_compatibility_en = true;
	hw->adaptive_ifs = true;

	/* Copper options */

	if (hw->media_type == e1000_media_type_copper) {
		hw->mdix = AUTO_ALL_MODES;
		hw->disable_polarity_correction = false;
		hw->master_slave = e1000_ms_hw_default;
	}

	return 0;
}

int e1000_open(struct net_device *netdev)
{

	return 0;
}

int e1000_close(struct net_device *netdev)
{

	return 0;
}

static netdev_tx_t e1000_xmit_frame(struct sk_buff *skb,
				    struct net_device *netdev)
{
	netdev_tx_t devtx;
	return devtx;
}

static void e1000_set_rx_mode(struct net_device *netdev)
{

}

static int e1000_set_mac(struct net_device *netdev, void *p)
{

	return 0;
}

static void e1000_tx_timeout(struct net_device *netdev, unsigned int __always_unused txqueue)
{

}

static int e1000_change_mtu(struct net_device *netdev, int new_mtu)
{

	return 0;
}

static int e1000_ioctl(struct net_device *netdev, struct ifreq *ifr, int cmd)
{

	return 0;
}
static int e1000_vlan_rx_add_vid(struct net_device *netdev,
				 __be16 proto, u16 vid)
{

	return 0;
}

static int e1000_vlan_rx_kill_vid(struct net_device *netdev,
				  __be16 proto, u16 vid)
{

	return 0;
}

static void e1000_netpoll(struct net_device *netdev)
{

}

static netdev_features_t e1000_fix_features(struct net_device *netdev,
	netdev_features_t features)
{

	return features;
}

static int e1000_set_features(struct net_device *netdev,
	netdev_features_t features)
{
	return 0;
}

static const struct net_device_ops e1000_netdev_ops = {
	.ndo_open		= e1000_open,
	.ndo_stop		= e1000_close,
	.ndo_start_xmit		= e1000_xmit_frame,
	.ndo_set_rx_mode	= e1000_set_rx_mode,
	.ndo_set_mac_address	= e1000_set_mac,
	.ndo_tx_timeout		= e1000_tx_timeout,
	.ndo_change_mtu		= e1000_change_mtu,
	.ndo_eth_ioctl		= e1000_ioctl,
	.ndo_validate_addr	= eth_validate_addr,
	.ndo_vlan_rx_add_vid	= e1000_vlan_rx_add_vid,
	.ndo_vlan_rx_kill_vid	= e1000_vlan_rx_kill_vid,
#ifdef CONFIG_NET_POLL_CONTROLLER
	.ndo_poll_controller	= e1000_netpoll,
#endif
	.ndo_fix_features	= e1000_fix_features,
	.ndo_set_features	= e1000_set_features,
};

void e1000_init_eeprom_params(struct e1000_hw *hw)
{
	struct e1000_eeprom_info *eeprom = &hw->eeprom;
	u32 eecd = er32(EECD);

	eeprom->type = e1000_eeprom_microwire;
	eeprom->opcode_bits = 3;
	eeprom->delay_usec = 50;
	if (eecd & E1000_EECD_SIZE) {
		eeprom->word_size = 256;
		eeprom->address_bits = 8;
	} else {
		eeprom->word_size = 64;
		eeprom->address_bits = 6;
	}
}

static void e1000_write_reg_io(struct e1000_hw *hw, u32 offset, u32 value)
{
	unsigned long io_addr = hw->io_base;
	unsigned long io_data = hw->io_base + 4;

	outl(io_addr, offset);
	outl(io_data, value);
}

static s32 e1000_get_auto_rd_done(struct e1000_hw *hw)
{
	msleep(5);
	return E1000_SUCCESS;
}

s32 e1000_reset_hw(struct e1000_hw *hw)
{
	u32 ctrl;
	u32 ctrl_ext;
	u32 manc;
	u32 led_ctrl;
	s32 ret_val;

	/* Clear interrupt mask to stop board from generating interrupts */
	ew32(IMC, 0xffffffff);

	/* Disable the Transmit and Receive units.  Then delay to allow
	 * any pending transactions to complete before we hit the MAC with
	 * the global reset.
	 */
	ew32(RCTL, 0);
	ew32(TCTL, E1000_TCTL_PSP);
	E1000_WRITE_FLUSH();

	/* Delay to allow any outstanding PCI transactions to complete before
	 * resetting the device
	 */
	msleep(10);

	ctrl = er32(CTRL);

	/* Must reset the PHY before resetting the MAC */
	if ((hw->mac_type == e1000_82541) || (hw->mac_type == e1000_82547)) {
		ew32(CTRL, (ctrl | E1000_CTRL_PHY_RST));
		E1000_WRITE_FLUSH();
		msleep(5);
	}

	/* Issue a global reset to the MAC.  This will reset the chip's
	 * transmit, receive, DMA, and link units.  It will not effect
	 * the current PCI configuration.  The global reset bit is self-
	 * clearing, and should clear within a microsecond.
	 */

	/* These controllers can't ack the 64-bit write when issuing the
	 * reset, so use IO-mapping as a workaround to issue the reset
	 */
	E1000_WRITE_REG_IO(hw, CTRL, (ctrl | E1000_CTRL_RST));

	/* After MAC reset, force reload of EEPROM to restore power-on settings
	 * to device.  Later controllers reload the EEPROM automatically, so
	 * just wait for reload to complete.
	 */

	/* Auto read done will delay 5ms or poll based on mac type */
	e1000_get_auto_rd_done(hw);

	/* Disable HW ARPs on ASF enabled adapters */
	manc = er32(MANC);
	manc &= ~(E1000_MANC_ARP_EN);
	ew32(MANC, manc);

	/* Clear interrupt mask to stop board from generating interrupts */
	ew32(IMC, 0xffffffff);

	/* Clear any pending interrupt events. */
	er32(ICR);

	return E1000_SUCCESS;
}

static const char e1000_driver_name[] = "e1000";
static int e1000_probe(struct pci_dev *pdev, const struct pci_device_id *ent)
{
	int bars, err, i;
	struct net_device *netdev;
	struct e1000_adapter *adapter = NULL;
	struct e1000_hw *hw;

	// we want MMIO bar and PMIO bar
	bars = pci_select_bars(pdev, IORESOURCE_MEM | IORESOURCE_IO);
	err = pci_enable_device(pdev);

	if (err)
		return err;

	err = pci_request_selected_regions(pdev, bars, e1000_driver_name);
	if (err)
		goto err_pci_reg;

	pci_set_master(pdev);
	err = pci_save_state(pdev);
	if (err)
		goto err_alloc_etherdev;

	netdev = alloc_etherdev(sizeof(struct e1000_adapter));
	if (!netdev)
		goto err_alloc_etherdev;

	SET_NETDEV_DEV(netdev, &pdev->dev);

	pci_set_drvdata(pdev, netdev);
	adapter = netdev_priv(netdev);

	adapter->netdev = netdev;
	adapter->pdev = pdev;
	adapter->bars = bars;
	adapter->need_ioport = 1;

	hw = &adapter->hw;
	hw->adapter = adapter;
	// get virtual address of PCI BAR_0 mapped address
	// BIOS is assigning physical MMIO address for PCI physical function
	// when CPU is writting to that address request is being propagted to PCI root complex 
	// later offset is caluclated based on assigned address in PCI BAR_0
	hw->hw_addr = pci_ioremap_bar(pdev, BAR_0);
	if (!hw->hw_addr)
		goto err_ioremap;

	for (i = BAR_1; i < PCI_STD_NUM_BARS; i++) {
		if (pci_resource_len(pdev, i) == 0)
			continue;

		if (pci_resource_flags(pdev, i) & IORESOURCE_IO) {
			hw->io_base = pci_resource_start(pdev, i);
			break;
		}
	}

	err = e1000_init_hw_struct(adapter, hw);
	if (err)
		goto err_sw_init;

	err = dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(64));
	if (err) {
		err = dma_set_mask_and_coherent(&pdev->dev, DMA_BIT_MASK(32));
		if (err) {
			dev_err(&pdev->dev, "No usable DMA configuration\n");
			goto err_dma;
		}
	}

	netdev->netdev_ops = &e1000_netdev_ops;

	e1000_init_eeprom_params(hw);

	e1000_reset_hw(hw);

	e1000_set_netdev_mac(netdev, hw);

	err = register_netdev(netdev);
	if (err)
		goto err_register;

	dev_info(&pdev->dev, "Intel PRO/1000 Network Connection\n");
	return 0;

err_register:
err_dma:
err_sw_init:
err_ioremap:
	//disable_dev = !test_and_set_bit(__E1000_DISABLED, &adapter->flags);
	free_netdev(netdev);
err_alloc_etherdev:
	pci_release_selected_regions(pdev, bars);
err_pci_reg:
		pci_disable_device(pdev);
	return err;
}

static void e1000_remove(struct pci_dev *pdev)
{
	struct net_device *netdev = pci_get_drvdata(pdev);
	struct e1000_adapter *adapter = netdev_priv(netdev);

	unregister_netdev(netdev);
	if (adapter->hw.hw_addr)
		pci_iounmap(pdev, adapter->hw.hw_addr);
	free_netdev(netdev);
	pci_release_selected_regions(pdev, adapter->bars);
	pci_disable_device(pdev);
}

static void e1000_shutdown(struct pci_dev *pdev)
{
}

MODULE_DESCRIPTION("Intel(R) PRO/1000 Network Driver");
MODULE_LICENSE("GPL");

static struct pci_driver e1000_driver = {
	.name     = e1000_driver_name,
	.id_table = e1000_pci_ids,
	.probe    = e1000_probe,
	.remove   = e1000_remove,
	.shutdown = e1000_shutdown,
};

/**
 * e1000_init_module - Driver Registration Routine
 *
 * e1000_init_module is the first routine called when the driver is
 * loaded. All it does is register with the PCI subsystem.
 **/
static int __init e1000_init_module(void)
{
	int ret;
	ret = pci_register_driver(&e1000_driver);
	return ret;
}

module_init(e1000_init_module);

/**
 * e1000_exit_module - Driver Exit Cleanup Routine
 *
 * e1000_exit_module is called just before the driver is removed
 * from memory.
 **/
static void __exit e1000_exit_module(void)
{
	pci_unregister_driver(&e1000_driver);
}


module_exit(e1000_exit_module);