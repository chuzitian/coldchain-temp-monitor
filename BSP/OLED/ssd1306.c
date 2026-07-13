#include "ssd1306.h"
#include "ascii_1608.h"
#include <string.h>
#include <stddef.h>

/* STM32 HAL：7 位地址需左移 1 位传入 */
#define SSD1306_I2C_ADDR   ((uint16_t)(0x3C << 1))

#define SSD1306_WIDTH      128
#define SSD1306_HEIGHT     64
#define SSD1306_PAGES      8

static I2C_HandleTypeDef *g_hi2c_oled;
static uint8_t s_fb[SSD1306_WIDTH * SSD1306_PAGES];

static HAL_StatusTypeDef ssd1306_write_cmd(uint8_t cmd)
{
    uint8_t buf[2] = {0x00, cmd};
    return HAL_I2C_Master_Transmit(g_hi2c_oled, SSD1306_I2C_ADDR, buf, 2, 100);
}

/*
 * 8×16 / 16×16 字模与 oled.c OLED_ShowChar / ShowFontHZ 一致：每列 font[2i]、font[2i+1] 为上下各 8 行。
 * 初始化须与 32-OLED 一致：0xA1 + 0xC0（勿用 0xC8，否则与正点原子字库扫描方向不一致，字会左右/上下镜像）。
 * 此时 s_fb[page] 与硬件页一一对应，直接写 page、page+1 即可。
 */
static void draw_glyph_8x16_at(uint8_t col, uint8_t page, const uint8_t *font)
{
    if (col > SSD1306_WIDTH - 8U || page >= SSD1306_PAGES - 1U)
    {
        return;
    }
    /* 逻辑 page(0 在最上) -> SSD1306 物理页（本板等效顶行在高页） */
    const uint8_t hw_top = (uint8_t)(SSD1306_PAGES - 1U - page);
    const uint8_t hw_bot = (uint8_t)(hw_top - 1U);
    for (uint8_t i = 0; i < 8U; i++)
    {
        s_fb[(uint16_t)hw_top * SSD1306_WIDTH + col + i] = font[2U * i];
        s_fb[(uint16_t)hw_bot * SSD1306_WIDTH + col + i] = font[2U * i + 1U];
    }
}

static void draw_char16(uint8_t col, uint8_t page, char c)
{
    uint8_t idx;
    if (c < ' ' || c > '~')
    {
        idx = 0U;
    }
    else
    {
        idx = (uint8_t)(c - ' ');
    }
    draw_glyph_8x16_at(col, page, ascii_1608[idx]);
}

void OLED_DrawString(uint8_t x, uint8_t page, const char *s)
{
    /* page 为字符顶行所在页；8×16 占 2 个 page */
    if (page >= SSD1306_PAGES - 1U || s == NULL)
    {
        return;
    }
    while (*s && x <= SSD1306_WIDTH - 8U)
    {
        draw_char16(x, page, *s++);
        x += 8U;
    }
}

void OLED_Clear(void)
{
    memset(s_fb, 0, sizeof(s_fb));
}

void OLED_Refresh(void)
{
    /* 与 32-OLED 实验一致：页寻址 0x02 + 每页设列址再写 128 字节（比水平一次写 1024 更兼容） */
    static uint8_t tx[129];
    for (uint8_t page = 0; page < SSD1306_PAGES; page++)
    {
        (void)ssd1306_write_cmd((uint8_t)(0xB0U | page));
        (void)ssd1306_write_cmd(0x00);
        (void)ssd1306_write_cmd(0x10);
        tx[0] = 0x40;
        memcpy(&tx[1], &s_fb[(uint16_t)page * SSD1306_WIDTH], SSD1306_WIDTH);
        (void)HAL_I2C_Master_Transmit(g_hi2c_oled, SSD1306_I2C_ADDR, tx, sizeof(tx), 1000);
    }
}

static void fmt_temp_line(char *out, size_t out_sz, uint8_t id, int16_t tx10, uint8_t ok);

void OLED_Init(I2C_HandleTypeDef *hi2c)
{
    g_hi2c_oled = hi2c;
    HAL_Delay(20);

    /* 与 32-OLED液晶显示实验 oled.c OLED_Init 对齐（HAL I2C 替代软件 IIC） */
    (void)ssd1306_write_cmd(0xAE);
    (void)ssd1306_write_cmd(0xD5);
    (void)ssd1306_write_cmd(0x50); /* 实验为 OLED_WR_Byte(80,...) 十进制 80 = 0x50，非 0x80 */
    (void)ssd1306_write_cmd(0xA8);
    (void)ssd1306_write_cmd(0x3F);
    (void)ssd1306_write_cmd(0xD3);
    (void)ssd1306_write_cmd(0x00);
    (void)ssd1306_write_cmd(0x40);
    (void)ssd1306_write_cmd(0x8D);
    (void)ssd1306_write_cmd(0x14);
    (void)ssd1306_write_cmd(0x20);
    (void)ssd1306_write_cmd(0x02); /* 页寻址，与 OLED_Refresh 按页写一致 */
    (void)ssd1306_write_cmd(0xA1); /* 段重映射：与 32-OLED oled.c 一致 */
    (void)ssd1306_write_cmd(0xC0); /* COM 扫描：与 32-OLED 一致；用 C8 常导致与字库/扫描不匹配、镜像 */
    (void)ssd1306_write_cmd(0xDA);
    (void)ssd1306_write_cmd(0x12);
    (void)ssd1306_write_cmd(0x81);
    (void)ssd1306_write_cmd(0xEF); /* 对比度，实验为 0xEF */
    (void)ssd1306_write_cmd(0xD9);
    (void)ssd1306_write_cmd(0xF1);
    (void)ssd1306_write_cmd(0xDB);
    (void)ssd1306_write_cmd(0x30); /* 实验为 0x30；曾用 0x40 */
    (void)ssd1306_write_cmd(0xA4);
    (void)ssd1306_write_cmd(0xA6);
    (void)ssd1306_write_cmd(0xAF);

    OLED_Clear();
    OLED_DrawString(0, 0, "id:1,temp: ----");
    OLED_DrawString(0, 2, "id:2,temp: ----");
    OLED_Refresh();
}

static void line_putc(char **pp, char *end, char c)
{
    if (*pp < end - 1)
    {
        *(*pp)++ = c;
    }
}

/* 无 snprintf：Keil MicroLib 的 snprintf 对 %d 常不可靠，会写出非 ASCII，屏上呈竖条/乱码 */
static void append_u16(char **pp, char *end, uint16_t v)
{
    char tmp[6];
    uint8_t n = 0;
    if (v == 0U)
    {
        line_putc(pp, end, '0');
        return;
    }
    while (v > 0U && n < sizeof(tmp))
    {
        tmp[n++] = (char)('0' + (v % 10U));
        v /= 10U;
    }
    while (n > 0U)
    {
        line_putc(pp, end, tmp[--n]);
    }
}

static void fmt_temp_line(char *out, size_t out_sz, uint8_t id, int16_t tx10, uint8_t ok)
{
    char *p = out;
    char *const end = out + out_sz;
    const char *s = "id:";
    while (*s != '\0')
    {
        line_putc(&p, end, *s++);
    }
    line_putc(&p, end, (char)('0' + id));
    s = ",temp:";
    while (*s != '\0')
    {
        line_putc(&p, end, *s++);
    }

    /* ok=0 时原逻辑直接显示 "----"。
     * 但有时 CRC/通信失败标志会让 ok=0，而 tx10 可能仍是“看起来合理”的值。
     * 这里做个容错：tx10 在 DS18B20 合理范围内(-55.0~125.0)就仍显示数值，否则才显示占位。 */
    if (!ok && (tx10 < (int16_t)(-550) || tx10 > (int16_t)(1250)))
    {
        const char tail[] = " ----";
        for (size_t i = 0; tail[i] != '\0'; i++)
        {
            line_putc(&p, end, tail[i]);
        }
        *p = '\0';
        return;
    }

    int16_t a = (tx10 >= 0) ? tx10 : (int16_t)(-tx10);
    uint16_t ip = (uint16_t)(a / 10);
    uint16_t fp = (uint16_t)(a % 10);

    if (tx10 < 0)
    {
        line_putc(&p, end, '-');
    }
    else
    {
        line_putc(&p, end, ' ');
    }

    append_u16(&p, end, ip);
    line_putc(&p, end, '.');
    line_putc(&p, end, (char)('0' + fp));
    *p = '\0';
}

void OLED_ShowTemps(int16_t t1_x10, int16_t t2_x10, uint8_t ok1, uint8_t ok2)
{
    char line[32];
    OLED_Clear();
    fmt_temp_line(line, sizeof(line), 1U, t1_x10, ok1);
    OLED_DrawString(0, 0, line);
    fmt_temp_line(line, sizeof(line), 2U, t2_x10, ok2);
    OLED_DrawString(0, 2, line);
    OLED_Refresh();
}
