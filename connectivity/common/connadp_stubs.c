#include <linux/errno.h>
#include <linux/types.h>
#include <wmt_build_in_adapter.h>
#include <connectivity_build_in_adapter.h>

unsigned int wifi_irq;
pm_callback_t mtk_wcn_cmb_sdio_pm_cb;
void *mtk_wcn_cmb_sdio_pm_data;

void wmt_export_platform_bridge_register(struct wmt_platform_bridge *cb) {}
void wmt_export_platform_bridge_unregister(void) {}
void wmt_export_mtk_wcn_cmb_sdio_disable_eirq(void) {}
int wmt_export_mtk_wcn_sdio_irq_flag_set(int flag) { return 0; }

int connectivity_export_mmc_io_rw_direct(struct mmc_card *card, int write,
					 unsigned int fn, unsigned int addr,
					 u8 in, u8 *out)
{
	return -EOPNOTSUPP;
}

void connectivity_export_dump_thread_state(const char *name) {}
void connectivity_export_show_stack(struct task_struct *tsk, unsigned long *sp) {}
