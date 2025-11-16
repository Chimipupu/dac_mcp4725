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

// ---------------------------------------------------
// [コンパイルスイッチ]

// ---------------------------------------------------
// [Define]
#define I2C_SLAVE_ADDR_MCP4725    0x60

// ---------------------------------------------------
// [Prototype]
void drv_dac_mcp4725_init(void);

#endif // DRV_DAC_MCP4725_H