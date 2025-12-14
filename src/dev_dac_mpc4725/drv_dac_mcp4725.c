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
static bool s_is_i2c_dac_found = false;

// ---------------------------------------------------
// [Prototype]
static void drv_i2c_init(void);
// static void dac_i2c_read(uint8_t *p_buf);
// static void dac_i2c_write(uint8_t *p_buf);

// ---------------------------------------------------
// [Static関数]
bool i2c_slave_scan(i2c_inst_t *p_i2c_port, uint8_t target_addr)
{
    bool ret = false;
    int32_t if_ret = 0xFF;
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

        if_ret = i2c_write_blocking(p_i2c_port, addr, &dummy, 1, true);
        if (if_ret >= 0) {
            printf(" * ");
            slave_addr_buf[slave_count] = addr;
            slave_count++;
            if (addr == target_addr) {
                ret = true;
            }
        } else {
            printf(" - ");
        }

        if ((addr & 0x0F) == 0x0F) {
            printf("\n");
        }
    }

    printf("\nI2C Scan complete! (Slave:%d", slave_count);
    for (uint8_t i = 0; i < slave_count; i++)
    {
        printf(", 0x%02X", slave_addr_buf[i]);
    }
    printf(")\n");

    return ret;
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

// ---------------------------------------------------
// [API]

/**
 * @brief MCP4725初期化
 * 
 */
void drv_dac_mcp4725_init(void)
{
    drv_i2c_init();
    s_is_i2c_dac_found = i2c_slave_scan(I2C_PORT, I2C_SLAVE_ADDR_MCP4725);
    if (s_is_i2c_dac_found != true)
    {
        printf("[Error] MCP4725 (addr 0x%02X) not found!\n", I2C_SLAVE_ADDR_MCP4725);
        while(1)
        {
            // NOP
        };
    }

    printf("[DEBUG] MCP4725 (addr 0x%02X) found!\n", I2C_SLAVE_ADDR_MCP4725);
}

void drv_dac_mcp4725_write_fast_mode(uint16_t data)
{
    // TODO:
}

void drv_dac_mcp4725_write_reg(uint16_t data)
{
    // TODO:
}

void drv_dac_mcp4725_write_reg_and_eeprom(uint16_t data)
{
    // TODO:
}

void drv_dac_mcp4725_read(dac_mcp4725_data_t *p_data)
{
    uint8_t cmd = DAC_CMD_WRITE_REG_AND_EEPROM;
    uint8_t buf[5] = {0};

    i2c_read_blocking(I2C_PORT, I2C_SLAVE_ADDR_MCP4725, &buf[0], 5, false);
    p_data->dac_data = (((uint16_t)buf[1]) << 4) | ((uint16_t)buf[2]);
    p_data->eeprom_data = (((uint16_t)buf[3]) << 8) | ((uint16_t)buf[4]);
}

#ifdef DBG_DAC_MCP4725
void dbg_dac_mcp4725(void)
{
    dac_mcp4725_data_t mp4725_data;

    drv_dac_mcp4725_read(&mp4725_data);
    printf("MCP4725 Read DAC Data(12bit) = 0x%04X\n", mp4725_data.dac_data);
    printf("MCP4725 Read EEPROM Data(12bit) = 0x%04X\n", mp4725_data.eeprom_data);
}
#endif