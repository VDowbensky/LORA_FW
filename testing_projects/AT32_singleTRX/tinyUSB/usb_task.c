#include "usb_task.h"

static void cdc_task(void);

uint8_t tud_rx_buffer[TUD_RXBUFSIZE];
volatile uint32_t tud_rxcount = 0;

void tud_mount_cb(void) 
{
  //blink_interval_ms = BLINK_MOUNTED;
}

// Invoked when device is unmounted
void tud_umount_cb(void) 
{
  //blink_interval_ms = BLINK_NOT_MOUNTED;
}

// if(!tud_cdc_n_connected(0)) return;
// uint8_t tx_buf[64];
static void cdc_task(void) 
{
	uint8_t rx_buf[64];
	if(tud_cdc_available())
	{
		uint16_t rx_cnt = tud_cdc_read(rx_buf, sizeof(rx_buf));
		for(uint16_t i = 0; i < rx_cnt; i++) ringbuf_push(&cdc_rx_ring,rx_buf[i]);
	}
	//send pending TX data
	uint32_t avail = tud_cdc_write_available();
	if (avail > 0)
	{
		uint8_t tx_buf[64];
		uint32_t tx_cnt = 0;
		uint32_t max_len = (avail < sizeof(tx_buf)) ? avail : sizeof(tx_buf);
		while (tx_cnt < max_len)
		{
			int32_t v = ringbuf_pop(&cdc_tx_ring);
			if (v == -1) 
			{
				tud_cdc_write_flush();
				break;
			}
			tx_buf[tx_cnt++] = (uint8_t)v;
		}
		if (tx_cnt > 0)
		{
			tud_cdc_write(tx_buf, tx_cnt);
		}
		if (tx_cnt > 63) tud_cdc_write_flush();
	}
}


void usb_task(void)
{
	tud_task();
	cdc_task();
}

void cdc_print(uint8_t itf,char* str)
{
	while(*str != 0)
	{
		tud_cdc_n_write_char(itf,*str);
		str++;
	}
	tud_cdc_n_write_flush(itf);
}
