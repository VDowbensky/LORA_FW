./objects/main.o: ..\app\main.c ..\periph\at32f413_wk_config.h \
  ..\..\AT32F413\cmsis\cm4\device_support\at32f413.h \
  ..\..\AT32F413\cmsis\cm4\core_support\core_cm4.h \
  ..\..\AT32F413\cmsis\cm4\device_support\system_at32f413.h \
  ..\..\AT32F413\drivers\inc\at32f413_def.h ..\periph\at32f413_conf.h \
  ..\..\AT32F413\drivers\inc\at32f413_acc.h \
  ..\..\AT32F413\drivers\inc\at32f413_adc.h \
  ..\..\AT32F413\drivers\inc\at32f413_bpr.h \
  ..\..\AT32F413\drivers\inc\at32f413_can.h \
  ..\..\AT32F413\drivers\inc\at32f413_crc.h \
  ..\..\AT32F413\drivers\inc\at32f413_crm.h \
  ..\..\AT32F413\drivers\inc\at32f413_debug.h \
  ..\..\AT32F413\drivers\inc\at32f413_dma.h \
  ..\..\AT32F413\drivers\inc\at32f413_exint.h \
  ..\..\AT32F413\drivers\inc\at32f413_flash.h \
  ..\..\AT32F413\drivers\inc\at32f413_gpio.h \
  ..\..\AT32F413\drivers\inc\at32f413_i2c.h \
  ..\..\AT32F413\drivers\inc\at32f413_misc.h \
  ..\..\AT32F413\drivers\inc\at32f413_pwc.h \
  ..\..\AT32F413\drivers\inc\at32f413_rtc.h ..\periph\rtc.h \
  ..\..\AT32F413\drivers\inc\at32f413_sdio.h \
  ..\..\AT32F413\drivers\inc\at32f413_spi.h \
  ..\..\AT32F413\drivers\inc\at32f413_tmr.h \
  ..\..\AT32F413\drivers\inc\at32f413_usart.h \
  ..\..\AT32F413\drivers\inc\at32f413_usb.h \
  ..\..\AT32F413\drivers\inc\at32f413_wdt.h \
  ..\..\AT32F413\drivers\inc\at32f413_wwdt.h ..\periph\wk_adc.h \
  ..\periph\wk_debug.h ..\periph\wk_exint.h ..\periph\wk_rtc.h \
  ..\periph\wk_spi.h ..\periph\wk_usart.h ..\periph\wk_usbfs.h \
  ..\periph\wk_wdt.h ..\periph\wk_gpio.h ..\app\usb_app.h \
  ..\periph\wk_system.h ..\app\app_cli.h ..\cli\command_interpreter.h \
  ..\app\bsp.h ..\periph\at32f413_int.h ..\SSD1306\gui.h \
  ..\SSD1306\ssd1306.h ..\SSD1306\ssd1306_interface.h ..\SSD1306\test.h \
  ..\radioproc\radio_proc.h ..\radiofunc\radio_func.h \
  ..\radiofunc\userdata_defs.h ..\..\radiodriver\sx126x\sx126x.h \
  ..\..\radiodriver\sx126x\sx126x_status.h \
  ..\..\radiodriver\sx128x\sx128x.h ..\..\radiodriver\lr11xx\lr11xx.h \
  ..\..\radiodriver\lr11xx\lr_fhss_v1_base_types.h \
  ..\..\radiodriver\lr11xx\lr11xx_bootloader.h \
  ..\..\radiodriver\lr11xx\lr11xx_bootloader_types.h \
  ..\..\radiodriver\lr11xx\lr11xx_types.h \
  ..\..\radiodriver\lr11xx\lr11xx_crypto_engine.h \
  ..\..\radiodriver\lr11xx\lr11xx_crypto_engine_types.h \
  ..\..\radiodriver\lr11xx\lr11xx_driver_version.h \
  ..\..\radiodriver\lr11xx\lr11xx_gnss.h \
  ..\..\radiodriver\lr11xx\lr11xx_gnss_types.h \
  ..\..\radiodriver\lr11xx\lr11xx_hal.h \
  ..\..\radiodriver\lr11xx\lr11xx_lr_fhss.h \
  ..\..\radiodriver\lr11xx\lr11xx_lr_fhss_types.h \
  ..\..\radiodriver\lr11xx\lr11xx_radio.h \
  ..\..\radiodriver\lr11xx\lr11xx_radio_types.h \
  ..\..\radiodriver\lr11xx\lr11xx_radio_timings.h \
  ..\..\radiodriver\lr11xx\lr11xx_regmem.h \
  ..\..\radiodriver\lr11xx\lr11xx_rttof.h \
  ..\..\radiodriver\lr11xx\lr11xx_rttof_types.h \
  ..\..\radiodriver\lr11xx\lr11xx_system.h \
  ..\..\radiodriver\lr11xx\lr11xx_system_types.h \
  ..\..\radiodriver\lr11xx\lr11xx_wifi.h \
  ..\..\radiodriver\lr11xx\lr11xx_wifi_types.h \
  ..\..\radiodriver\lr20xx\lr20xx.h \
  ..\..\radiodriver\lr20xx\lr_fhss_v1_base_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_driver_version.h \
  ..\..\radiodriver\lr20xx\lr20xx_hal.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_bluetooth_le.h \
  ..\..\radiodriver\lr20xx\lr20xx_status.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_bluetooth_le_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_bpsk.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_bpsk_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_common.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_common_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_fifo.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_fifo_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_flrc.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_flrc_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_fsk.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_fsk_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_fsk_common_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_lora.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_lora_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_lr_fhss.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_lr_fhss_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_ook.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_ook_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_oqpsk_15_4.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_oqpsk_15_4_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_wi_sun.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_wi_sun_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_wm_bus.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_wm_bus_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_z_wave.h \
  ..\..\radiodriver\lr20xx\lr20xx_radio_z_wave_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_regmem.h \
  ..\..\radiodriver\lr20xx\lr20xx_rttof.h \
  ..\..\radiodriver\lr20xx\lr20xx_rttof_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_system.h \
  ..\..\radiodriver\lr20xx\lr20xx_system_types.h \
  ..\..\radiodriver\lr20xx\lr20xx_workarounds.h \
  ..\radioproc\common_defs.h ..\radioproc\sx126x_proc.h ..\app\flash.h \
  ..\..\radiodriver\sx126x\sx126x_regs.h ..\radioproc\sx127x_proc.h \
  ..\..\radiodriver\sx127x\sx1276_regs.h ..\radiohal\sx127x_interface.h \
  ..\radioproc\sx128x_proc.h ..\..\radiodriver\sx128x\sx128x_regs.h \
  ..\radioproc\lr112x_proc.h ..\radioproc\lr202x_proc.h \
  ..\..\radiodriver\pan3029\pan_rf.h ..\radiohal\pan_interface.h \
  ..\radioproc\pan_proc.h ..\..\mesh\meshtastic.h \
  ..\..\mesh\meshtastic_pb.h ..\..\mesh\pb_functions.h \
  ..\app\test_packet.h ..\app\keypad.h ..\app\ring_buffer.h \
  ..\tinyUSB\src\tusb.h ..\tinyUSB\src\common\tusb_common.h \
  ..\tinyUSB\src\tusb_option.h ..\tinyUSB\src\common\tusb_compiler.h \
  ..\tinyUSB\tusb_config.h ..\tinyUSB\src\common\tusb_mcu.h \
  ..\tinyUSB\src\common\tusb_verify.h ..\tinyUSB\src\common\tusb_types.h \
  ..\tinyUSB\src\common\tusb_debug.h ..\tinyUSB\src\osal\osal.h \
  ..\tinyUSB\src\osal\osal_none.h ..\tinyUSB\src\common\tusb_fifo.h \
  ..\tinyUSB\src\device\usbd.h ..\tinyUSB\src\class\cdc\cdc_device.h \
  ..\tinyUSB\src\class\cdc\cdc.h ..\tinyUSB\usb_task.h ..\app\retarget.h \
  ..\app\menu.h ..\app\num_input.h
