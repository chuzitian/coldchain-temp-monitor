#include "ds18b20.h"

static void ds18b20_io_out_od_low(const DS18B20_Bus *bus)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = bus->pin;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(bus->port, &GPIO_InitStruct);
    HAL_GPIO_WritePin(bus->port, bus->pin, GPIO_PIN_RESET);
}

static void ds18b20_io_in_pullup(const DS18B20_Bus *bus)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = bus->pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(bus->port, &GPIO_InitStruct);
}

static uint8_t ds18b20_read_pin(const DS18B20_Bus *bus)
{
    return (uint8_t)HAL_GPIO_ReadPin(bus->port, bus->pin);
}

static uint8_t ds18b20_reset_and_presence(const DS18B20_Bus *bus)
{
    // 主机复位：拉低 480us
    ds18b20_io_out_od_low(bus);
    Delay_us(480);
    // 释放总线并等待 15~60us
    ds18b20_io_in_pullup(bus);
    Delay_us(70);

    // 存在脉冲应为低电平
    uint8_t presence = (ds18b20_read_pin(bus) == 0) ? 0 : 1;

    // 等待存在脉冲结束
    Delay_us(410);
    return presence; // 0=存在, 1=不存在
}

static void ds18b20_write_bit(const DS18B20_Bus *bus, uint8_t bit)
{
    if (bit)
    {
        // 写 1：拉低 1~15us 后释放
        ds18b20_io_out_od_low(bus);
        Delay_us(6);
        ds18b20_io_in_pullup(bus);
        Delay_us(64);
    }
    else
    {
        // 写 0：拉低 60us 后释放
        ds18b20_io_out_od_low(bus);
        Delay_us(60);
        ds18b20_io_in_pullup(bus);
        Delay_us(10);
    }
}

static uint8_t ds18b20_read_bit(const DS18B20_Bus *bus)
{
    uint8_t bit = 0;
    // 发起读时隙
    ds18b20_io_out_od_low(bus);
    Delay_us(6);
    ds18b20_io_in_pullup(bus);
    Delay_us(9);

    bit = ds18b20_read_pin(bus) ? 1 : 0;
    Delay_us(55);
    return bit;
}

static void ds18b20_write_byte(const DS18B20_Bus *bus, uint8_t data)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        ds18b20_write_bit(bus, data & 0x01);
        data >>= 1;
    }
}

static uint8_t ds18b20_read_byte(const DS18B20_Bus *bus)
{
    uint8_t data = 0;
    for (uint8_t i = 0; i < 8; i++)
    {
        data >>= 1;
        if (ds18b20_read_bit(bus))
        {
            data |= 0x80;
        }
    }
    return data;
}

uint8_t DS18B20_InitBus(const DS18B20_Bus *bus)
{
    if (bus == NULL || bus->port == NULL)
    {
        return 1;
    }
    return ds18b20_reset_and_presence(bus);
}

uint8_t DS18B20_ReadTemp_x10_Bus(const DS18B20_Bus *bus, int16_t *out_temp_x10)
{
    if (bus == NULL || bus->port == NULL)
    {
        return 1;
    }
    if (out_temp_x10 == NULL)
    {
        return 1;
    }

    if (ds18b20_reset_and_presence(bus) != 0)
    {
        return 2;
    }

    // 跳过 ROM，启动温度转换
    ds18b20_write_byte(bus, 0xCC);
    ds18b20_write_byte(bus, 0x44);

    // 12 位转换最长 750ms
    Delay_ms(750);

    if (ds18b20_reset_and_presence(bus) != 0)
    {
        return 3;
    }

    // 跳过 ROM，读暂存器
    ds18b20_write_byte(bus, 0xCC);
    ds18b20_write_byte(bus, 0xBE);

    uint8_t temp_l = ds18b20_read_byte(bus);
    uint8_t temp_h = ds18b20_read_byte(bus);

    // 忽略剩余暂存器字节
    for (uint8_t i = 0; i < 7; i++)
    {
        (void)ds18b20_read_byte(bus);
    }

    int16_t raw = (int16_t)((temp_h << 8) | temp_l);
    // raw 单位为 1/16 ℃
    // temp_x10 = raw * 10 / 16，做四舍五入
    int32_t v = (int32_t)raw * 10;
    if (v >= 0)
    {
        v = (v + 8) / 16;
    }
    else
    {
        v = (v - 8) / 16;
    }

    *out_temp_x10 = (int16_t)v;
    return 0;
}

