#include "esp_8266_uart.h"

//¶¨Òå·¢ËÍ»º³åÇøÊý×é
uint8_t uart2_tx_buf[ESP_8266_UART_TX_BUF_SIZE];

//¶¨Òå½ÓÊÕ»º³åÇøÊý×é
uint8_t uart2_rx_buf[ESP_8266_UART_RX_BUF_SIZE];
//½ÓÊÕ»º³åÇø½ÓÊÕÄÚÈÝµÄ³¤¶È
uint8_t uart2_rx_buf_len;
//½ÓÊÕ»º³åÇø½ÓÊÕÄÚÈÝÊÇ·ñ½ÓÊÕÍê³É
uint8_t uart2_rx_buf_finish;

// 最近一次 AT 命令接收到的原始响应（用于打印调试）
static char s_last_at_resp[ESP_8266_UART_RX_BUF_SIZE + 1];


//´®¿Ú³õÊ¼»¯
void esp_8266_uart_init(void)
{
    //ÅäÖÃ¿ªÆô½ÓÊÕÖÐ¶Ï
    HAL_UARTEx_ReceiveToIdle_IT(&huart2, uart2_rx_buf, ESP_8266_UART_RX_BUF_SIZE-1);
}


//Æ´½ÓÖ¸Áî×Ö·û´®£¬Ê¹ÓÃusart2·¢ËÍ¸ø8266
void esp_8266_uart_printf(char * fmt,...)
{
    //¶¨Òå¿É±ä³¤ÈÝÆ÷±äÁ¿
    va_list vl;
    //³õÊ¼»¯¿É±ä³¤ÈÝÆ÷
    va_start(vl, fmt);
    //½«fmt¸ñÊ½»¯×Ö·û´®µÄÕ¼Î»·û£¬ÓÃvlÈÝÆ÷ÖÐµÄ¿É±ä³¤²ÎÊý±äÁ¿Ìæ»»
    //½«Ìæ»»ºóµÄ×Ö·û´®£¬´æ´¢µ½bufÊý×éÖÐ
    (void)vsnprintf((char *)uart2_tx_buf, ESP_8266_UART_TX_BUF_SIZE, fmt, vl);
    //¼ÆËã·¢ËÍ»º³åÇøÓÐÐ§µÄ×Ö·û´®³¤¶È
    va_end(vl);
    uint16_t len = (uint16_t)strlen((char *)uart2_tx_buf);
    
    //Ê¹ÓÃuart2´®¿Ú½«Æ´½ÓºÃµÄÃüÁî×Ö·û´®·¢ËÍ³öÈ¥(8266)
    HAL_UART_Transmit(&huart2,uart2_tx_buf,len,HAL_MAX_DELAY);
}


//·¢ËÍATÖ¸Áî
//cmd: Òª·¢ËÍ¸ø8266µÄÖ¸Áî
//ack: ÆÚÍûµÃµ½µÄ8266µÄÏìÓ¦ÄÚÈÝ
//timeout: µÈ´ýÏìÓ¦Ê±µÄ³¬Ê±Ê±¼ä
uint8_t esp_8266_send_at_cmd(char * cmd,char * ack,uint32_t timeout)
{
    //ÖØÖÃ»º³åÇø
    esp_8266_uart_rx_buf_reset();
    s_last_at_resp[0] = '\0';
    
    //·¢ËÍATÖ¸Áî
    printf("[AT CMD] Sending: %s\r\n", cmd);
    esp_8266_uart_printf("%s\r\n",cmd);
    //ÅÐ¶ÏackÄÚÈÝºÍtimeoutÒªÇó
    if(ack==NULL||timeout==0)
    {
        //·¢ËÍÈÎÎñÍê³É£¬Ö±½Ó·µ»ØOK
        return ESP_8266_EOK;
    }

    //ÓÃÓÚ½ÓÊÕÏìÓ¦ÄÚÈÝ
    uint8_t * ret = NULL;
    
    while(timeout>0)
    {
        //»ñÈ¡½ÓÊÕµÄÄÚÈÝ
        ret = esp_8266_uart_rx_get_frame();
        if(ret!=NULL)
        {
            (void)snprintf(s_last_at_resp, sizeof(s_last_at_resp), "%s", (const char *)ret);
            printf("[AT RESP] Received: [%s]\r\n", (char *)ret);

            // 先匹配 ack
            if(ack!=NULL && strstr((char *)ret,ack)!=NULL)
            {
                printf("[AT OK] Got expected: %s\r\n", ack);
                return ESP_8266_EOK;
            }

            // 再匹配明确错误，避免一直等 timeout
            if(strstr((char *)ret,"ERROR")!=NULL || strstr((char *)ret,"CME ERROR")!=NULL)
            {
                printf("[AT ERROR] Got error response\r\n");
                return ESP_8266_ERROR;
            }

            // 其他内容丢弃，继续等
            esp_8266_uart_rx_buf_reset();
        }
        
        timeout--;
        //Ã¿´ÎµÈ´ý1ms
        HAL_Delay(1);
    }
    
    //·µ»Ø³¬Ê±´íÎó×´Ì¬
    printf("[AT TIMEOUT] No response after %ums\r\n", (unsigned int)timeout);
    return ESP_8266_ETIMEOUT;
}

const char * esp_8266_get_last_at_resp(void)
{
    return s_last_at_resp;
}

// ÖØÖÃuart½ÓÊÕ»º³å
void esp_8266_uart_rx_buf_reset(void)
{
    //ÖØÖÃ½ÓÊÕ»º³åÇø³¤¶ÈÎª0
    uart2_rx_buf_len = 0;
    //½ÓÊÕ×´Ì¬Îª0
    uart2_rx_buf_finish = 0;
}

//´Ó½ÓÊÕ»º³åÇøÖÐ£¬»ñÈ¡½ÓÊÕµ½µÄÏìÓ¦ÄÚÈÝ
uint8_t * esp_8266_uart_rx_get_frame(void)
{
    //ÅÐ¶Ï½ÓÊÕµÄ×´Ì¬ÊÇ·ñÊÇÍê³É×´Ì¬
    if(uart2_rx_buf_finish==1)
    {
        //ÉèÖÃ½ÓÊÕÄÚÈÝµÄ½áÊø±ê¼Ç
        uart2_rx_buf[uart2_rx_buf_len]='\0';
        return uart2_rx_buf;
    }
    return NULL;
}

//ÊµÏÖ½ÓÊÕÖÐ¶ÏµÄ´¦Àí
//Size: ±¾´Î½ÓÊÕÖÐ¶Ï´¥·¢Ê±£¬½ÓÊÕµ½µÄÒ»Åú×Ö·û´®µÄ³¤¶È
extern uint8_t uart1_rx_buf_len;
extern uint8_t uart1_rx_buf_finish;

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) 
{
    if(huart->Instance == USART1)
    {
        uart1_rx_buf_len = Size;
        uart1_rx_buf_finish = 1;
        // 注意：此处不需要在中断里立即重启，主循环中处理完后再重启
    }
    else if(huart->Instance == USART2)
    {
        //½ÓÊÕÍê³ÉÊ±£¬ÉèÖÃ½ÓÊÕÄÚÈÝµÄ³¤¶È
        uart2_rx_buf_len = Size;
        //ÉèÖÃ½ÓÊÕÍê³É±ê¼Ç
        uart2_rx_buf_finish = 1;
        // ¿ªÆôÏÂÒ»´Î½ÓÊÕ
        HAL_UARTEx_ReceiveToIdle_IT(&huart2,uart2_rx_buf,ESP_8266_UART_RX_BUF_SIZE-1);
    }
}
