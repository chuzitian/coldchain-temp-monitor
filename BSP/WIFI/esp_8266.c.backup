#include "esp_8266.h"


// ESP8266 Ó²¼þ¸´Î»(hw_reset hardware)
//Ó²¼þ¸´Î»:Í¨¹ýRSTÒý½Å£¬À­¸ßÀ­µÍÊµÏÖÓ²¼þ¸´Î»
//Èí¼þ¸´Î»:Í¨¹ý·¢ËÍAT+RSTÖ¸ÁîÊµÏÖÈí¼þ¸´Î»
uint8_t esp_8266_hw_reset(void)
{
    //Ó²¼þÖØÖÃ8266:Ê±ÐòÒªÇó
    ESP_8266_HW_RST(0);
    //µÍµçÆ½³ÖÐø100ms
    HAL_Delay(200);
    ESP_8266_HW_RST(1);
    //¸ßµçÆ½³ÖÐø¸ü³¤Ê±¼äÈÈ8266ÓÐ×ã¹»Ê±¼äÆô¶¯
    HAL_Delay(1500);
    
    //¼ì²âÖØÆôºó8266ÊÇ·ñÕý³£
    uint8_t ret = esp_8266_send_at_cmd("AT","OK",1000);
    if(ret != ESP_8266_EOK)
    {
        const char *resp = esp_8266_get_last_at_resp();
        printf("[DEBUG] esp_8266_hw_reset failed, resp: [%s]\r\n", resp);
    }
    return ret;
}

//³õÊ¼8266£¬ÄÜÁ¬ÉÏwifi
uint8_t esp_8266_init(void)
{
    const uint8_t MAX_RETRY = 3;
    uint8_t retry;
    uint8_t ret;
    
    //ÏÈ½øÐÐÍ¨Ñ¶´®¿Ú³õÊ¼»¯£¬¿ªÆô½ÓÊÕÖÐ¶Ï
    esp_8266_uart_init();
    
    //ÏÈ½øÐÐ8266µÄÖØÖÃ
    for(retry = 0; retry < MAX_RETRY; retry++)
    {
        ret = esp_8266_hw_reset();
        if(ret == ESP_8266_EOK)
        {
            printf("esp_8266_hw_reset success!\r\n");
            break;
        }
        HAL_Delay(500);
        printf("esp_8266_hw_reset retry %d/%d...!\r\n", retry + 1, MAX_RETRY);
    }
    if(ret != ESP_8266_EOK)
    {
        printf("esp_8266_hw_reset failed after %d retries\r\n", MAX_RETRY);
        return ESP_8266_ERROR;
    }
    
    //ÉèÖÃwifiµÄ¹¤×÷Ä£Ê½Îªstation
    HAL_Delay(500);
    for(retry = 0; retry < MAX_RETRY; retry++)
    {
        ret = esp_8266_send_at_cmd("AT+CWMODE=1","OK",1000);
        if(ret == ESP_8266_EOK)
        {
            printf("AT+CWMODE=1 success!\r\n");
            break;
        }
        HAL_Delay(500);
        printf("AT+CWMODE=1 retry %d/%d...!\r\n", retry + 1, MAX_RETRY);
    }
    if(ret != ESP_8266_EOK)
    {
        printf("AT+CWMODE=1 failed after %d retries\r\n", MAX_RETRY);
        return ESP_8266_ERROR;
    }
    
    //ÐÞ¸ÄÍê¹¤×÷Ä£Ê½Ö®ºó£¬½øÐÐÈí¼þ¸´Î»
    HAL_Delay(500);
    for(retry = 0; retry < MAX_RETRY; retry++)
    {
        ret = esp_8266_send_at_cmd("AT+RST","OK",2000);
        if(ret == ESP_8266_EOK)
        {
            printf("AT+RST success!\r\n");
            break;
        }
        HAL_Delay(500);
        printf("AT+RST retry %d/%d...!\r\n", retry + 1, MAX_RETRY);
    }
    if(ret != ESP_8266_EOK)
    {
        printf("AT+RST failed after %d retries\r\n", MAX_RETRY);
        return ESP_8266_ERROR;
    }
    
    //µÈ´ýESP8266ÖØÆôÍê³É
    HAL_Delay(2000);
    
    //¹Ø±Õ»ØÏÔ
    for(retry = 0; retry < MAX_RETRY; retry++)
    {
        ret = esp_8266_send_at_cmd("ATE0","OK",1000);
        if(ret == ESP_8266_EOK)
        {
            printf("ATE0 success!\r\n");
            break;
        }
        HAL_Delay(500);
        printf("ATE0 retry %d/%d...!\r\n", retry + 1, MAX_RETRY);
    }
    if(ret != ESP_8266_EOK)
    {
        printf("ATE0 failed after %d retries\r\n", MAX_RETRY);
        return ESP_8266_ERROR;
    }
    
    //¿ªÆôDHCP
    HAL_Delay(500);
    for(retry = 0; retry < MAX_RETRY; retry++)
    {
        ret = esp_8266_send_at_cmd("AT+CWDHCP=1,1","OK",1000);
        if(ret == ESP_8266_EOK)
        {
            printf("AT+CWDHCP=1,1 success!\r\n");
            break;
        }
        HAL_Delay(500);
        printf("AT+CWDHCP=1,1 retry %d/%d...!\r\n", retry + 1, MAX_RETRY);
    }
    if(ret != ESP_8266_EOK)
    {
        printf("AT+CWDHCP=1,1 failed after %d retries\r\n", MAX_RETRY);
        return ESP_8266_ERROR;
    }
    
    //Á¬½ÓWIFI
    char buf[64];
    sprintf(buf,"AT+CWJAP=\"%s\",\"%s\"",DEMO_WIFI_SSID,DEMO_WIFI_PWD);
    for(retry = 0; retry < MAX_RETRY; retry++)
    {
        ret = esp_8266_send_at_cmd(buf,"OK",15000); // WIFIÁ¬½ÓÐèÒª¸ü³¤Ê±¼ä
        if(ret == ESP_8266_EOK)
        {
            printf("%s success!\r\n",buf);
            break;
        }
        HAL_Delay(500);
        printf("%s retry %d/%d...!\r\n",buf, retry + 1, MAX_RETRY);
    }
    if(ret != ESP_8266_EOK)
    {
        printf("%s failed after %d retries\r\n",buf, MAX_RETRY);
        return ESP_8266_ERROR;
    }
    
    //»ñÈ¡·ÖÅäµÄip
    HAL_Delay(1000);
    for(retry = 0; retry < MAX_RETRY; retry++)
    {
        ret = esp_8266_send_at_cmd("AT+CIFSR", "CIFSR", 2000);
        if(ret == ESP_8266_EOK)
        {
            break;
        }
        HAL_Delay(500);
        printf("AT+CIFSR retry %d/%d....!\r\n", retry + 1, MAX_RETRY);
    }
    if(ret == ESP_8266_EOK)
    {
        //Èç¹û»ñÈ¡ip³É¹¦£¬½«½ÓÊÕ»º³åÇøµÄÄÚÈÝÊä³ö
        printf("%s\r\n",esp_8266_uart_rx_get_frame());
        printf("AT+CIFSR success!\r\n");
    }
    else
    {
        printf("AT+CIFSR failed after %d retries\r\n", MAX_RETRY);
    }
    
    //ÖØÖÃ»º³åÇø
    esp_8266_uart_rx_buf_reset();
    
    return ESP_8266_EOK;
}


