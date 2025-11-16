/**
 * @file drv_mcp4725.h
 * @author Chimipupu(https://github.com/Chimipupu)
 * @brief MCP4725アプリヘッダー (for PicoSDK)
 * @version 0.1
 * @date 2025-11-16
 * 
 * @copyright Copyright (c) 2025 Chimipupu All Rights Reserved.
 * 
 */

#ifndef DRV_DAC_MCP4725_H
#define DRV_DAC_MCP4725_H

// C Std Lib
#include <string.h>
#include <stdint.h>

// PicoSDK
#include "hardware/i2c.h"
#include "pico/time.h"

// ---------------------------------------------------
// [コンパイルスイッチ]
#define DBG_DAC_MCP4725

// ---------------------------------------------------
// [Define]
#define I2C_SLAVE_ADDR_MCP4725          0x60 // MCP4725 I2Cスレーブアドレス(0x60)

#define DAC_CMD_WRITE_REG               0x40 // MCP4725 レジスタ書き込みコマンド/Write DAC Register: (C2 = 0, C1 = 1, C0 = 0)
#define DAC_CMD_WRITE_REG_AND_EEPROM    0x70 // MCP4725 レジスタ&EEPROM書き込みコマンド/Write DAC Register and EEPROM: (C2 = 0, C1 = 1, C0 = 1)

typedef struct {
    uint16_t dac_data;    // MCP4725 12bit DACデータ
    uint16_t eeprom_data; // MCP4725 12bit EEPROMデータ
} dac_mcp4725_data_t;

// ---------------------------------------------------
// [Prototype]
void drv_dac_mcp4725_write_fast_mode(uint16_t data);
void drv_dac_mcp4725_write_reg(uint16_t data);
void drv_dac_mcp4725_write_reg_and_eeprom(uint16_t data);
void drv_dac_mcp4725_read(dac_mcp4725_data_t *p_data);
void drv_dac_mcp4725_init(void);

#ifdef DBG_DAC_MCP4725
void dbg_dac_mcp4725(void);
#endif

#endif // DRV_DAC_MCP4725_H