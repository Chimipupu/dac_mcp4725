/**
 * @file drv_mcp4725.c
 * @author Chimipupu(https://github.com/Chimipupu)
 * @brief MCP4725アプリ (for PicoSDK)
 * @version 0.1
 * @date 2025-11-16
 * 
 * @copyright Copyright (c) 2025 Chimipupu All Rights Reserved.
 * 
 */

#include "drv_dac_mcp4725.h"

// ---------------------------------------------------
// [Include]

// C Std Lib
#include <string.h>
#include <stdint.h>

// PicoSDK
#include "hardware/i2c.h"
#include "pico/time.h"

// My Src Inc
#include "common.h"

// ---------------------------------------------------
// [Define]

// ---------------------------------------------------
// [Global]

// ---------------------------------------------------
// [Static]

// ---------------------------------------------------
// [Prototype]
static void drv_i2c_init(void);
static int32_t platform_i2c_write(void *p_handle, uint8_t reg, const uint8_t *p_buf, uint16_t len);
static int32_t platform_i2c_read(void *p_handle, uint8_t reg, uint8_t *p_buf, uint16_t len);

// ---------------------------------------------------
// [Static関数]
void i2c_slave_scan(i2c_inst_t *p_i2c_port)
{
    int32_t ret = 0xFF;
    uint8_t addr, dummy = 0x00;
    uint8_t slave_count = 0;
    uint8_t slave_addr_buf[128] = {0};

    memset(&slave_addr_buf[0], 0x00, sizeof(slave_addr_buf));

    // 7bitのI2Cスレーブアドレス(0x00～0x7F)をスキャン
    printf("Scanning I2C bus...\n");
    printf("       0  1  2  3  4  5  6  7  8  9  A  B  C  D  E  F\n");
    for (addr = 0; addr <= 0x7F; addr++)
    {
        if ((addr & 0x0F) == 0) {
            printf("0x%02X: ", addr & 0xF0);
        }

        ret = i2c_write_blocking(p_i2c_port, addr, &dummy, 1, true);
        if (ret >= 0) {
            printf(" * ");
            slave_addr_buf[slave_count] = addr;
            slave_count++;
        } else {
            printf(" - ");
        }

        if ((addr & 0x0F) == 0x0F) {
            printf("\n");
        }
    }

    printf("\nI2C Scan complete! (Slave:%d", slave_count);
    for (uint8_t i = 0; i < slave_count; i++) {
        printf(", 0x%02X", slave_addr_buf[i]);
    }
    printf(")\n");
}

static void drv_i2c_init(void)
{
    // i2c_init(I2C_PORT, 100*1000);
    i2c_init(I2C_PORT, 400*1000);
    // i2c_init(I2C_PORT, 1000*1000);

    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);
}

static int32_t platform_i2c_write(void *p_handle, uint8_t reg, const uint8_t *p_buf, uint16_t len)
{
    i2c_write_blocking(p_handle, I2C_SLAVE_ADDR_MCP4725, &reg,    1, false);
    i2c_write_blocking(p_handle, I2C_SLAVE_ADDR_MCP4725, p_buf, len, false);
}

static int32_t platform_i2c_read(void *p_handle, uint8_t reg, uint8_t *p_buf, uint16_t len)
{
    i2c_write_blocking(p_handle, I2C_SLAVE_ADDR_MCP4725, &reg,   1, false);
    i2c_read_blocking(p_handle, I2C_SLAVE_ADDR_MCP4725, p_buf, len, false);
}

static void dac_config_init(void)
{
    // TODO:
}

// ---------------------------------------------------
// [Global関数]

/**
 * @brief MCP4725初期化
 * 
 */
void drv_dac_mcp4725_init(void)
{
    drv_i2c_init();
    i2c_slave_scan(I2C_PORT);
    dac_config_init();
}