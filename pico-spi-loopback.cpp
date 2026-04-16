#include <stdio.h>
#include <string>
#include <iostream>
#include "pico/stdlib.h"
#include "hardware/spi.h"

#define MAIN_SPI_PORT spi0
#define MAIN_PIN_SCK 2
#define MAIN_PIN_MOSI 3
#define MAIN_PIN_MISO 4
#define MAIN_PIN_CS 5

#define SUB_SPI_PORT spi1
#define SUB_PIN_SCK 10
#define SUB_PIN_MISO 11
#define SUB_PIN_MOSI 12
#define SUB_PIN_CS 13

int main()
{
    stdio_init_all();

    spi_init(MAIN_SPI_PORT, 1000*1000);
    spi_set_format(MAIN_SPI_PORT, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    gpio_set_function(MAIN_PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(MAIN_PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(MAIN_PIN_MOSI, GPIO_FUNC_SPI);

    gpio_init(MAIN_PIN_CS);
    gpio_set_dir(MAIN_PIN_CS,GPIO_OUT);
    gpio_put(MAIN_PIN_CS, 1);

    spi_init(SUB_SPI_PORT, 1000*1000);
    spi_set_slave(SUB_SPI_PORT,true);
    spi_set_format(SUB_SPI_PORT, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
    gpio_set_function(SUB_PIN_MISO, GPIO_FUNC_SPI);
    gpio_set_function(SUB_PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(SUB_PIN_MOSI, GPIO_FUNC_SPI);
    gpio_set_function(SUB_PIN_CS, GPIO_FUNC_SPI);

    const uint8_t s[] = {'H', 'e', 'l', 'l', 'o', '\n'};
    sleep_ms(2000);

    while (true) {

        uint8_t buf[16]={};

        gpio_put(MAIN_PIN_CS, 0);
        spi_write_blocking(MAIN_SPI_PORT,s, sizeof(s));
        while(spi_is_busy(MAIN_SPI_PORT)){

        }
        sleep_us(5);
        gpio_put(MAIN_PIN_CS, 1);

        sleep_ms(10);

        int n = 0;
        while(spi_is_readable(SUB_SPI_PORT) && n < (int)sizeof(buf) -1){
            spi_read_blocking(SUB_SPI_PORT,0,&buf[n],1);
            n++;
        }
        buf[n]='\0';

        printf("%s",buf);

        sleep_ms(1000);
    }
}
