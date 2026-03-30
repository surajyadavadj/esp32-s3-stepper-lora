#include "sx1278.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "freertos/task.h"
#include <string.h>

#define PIN_MISO 13
#define PIN_MOSI 11
#define PIN_SCK  12
#define PIN_CS   5
#define PIN_RST  14
#define PIN_DIO0  4

static spi_device_handle_t spi;

/* ---------- SPI ---------- */

static uint8_t read_reg(uint8_t reg)
{
    uint8_t tx[2] = {reg & 0x7F, 0};
    uint8_t rx[2];

    spi_transaction_t t = {
        .length = 16,
        .tx_buffer = tx,
        .rx_buffer = rx,
    };

    spi_device_transmit(spi, &t);
    return rx[1];
}

static void write_reg(uint8_t reg, uint8_t val)
{
    uint8_t tx[2] = {reg | 0x80, val};

    spi_transaction_t t = {
        .length = 16,
        .tx_buffer = tx,
    };

    spi_device_transmit(spi, &t);
}

/* ---------- INIT ---------- */

void lora_init()
{
    spi_bus_config_t buscfg = {
        .miso_io_num = PIN_MISO,
        .mosi_io_num = PIN_MOSI,
        .sclk_io_num = PIN_SCK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1
    };

    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 1000000,
        .mode = 0,
        .spics_io_num = PIN_CS,
        .queue_size = 1,
    };

    spi_bus_initialize(SPI2_HOST, &buscfg, SPI_DMA_CH_AUTO);
    spi_bus_add_device(SPI2_HOST, &devcfg, &spi);

    gpio_set_direction(PIN_RST, GPIO_MODE_OUTPUT);
    gpio_set_direction(PIN_DIO0, GPIO_MODE_INPUT);

    /* reset */
    gpio_set_level(PIN_RST, 0);
    vTaskDelay(pdMS_TO_TICKS(100));
    gpio_set_level(PIN_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(100));

    /* LoRa mode */
    write_reg(0x01, 0x80);

    /* freq 433MHz */
    write_reg(0x06, 0x6C);
    write_reg(0x07, 0x80);
    write_reg(0x08, 0x00);

    /* PA config */
    write_reg(0x09, 0xFF);

    /* standby */
    write_reg(0x01, 0x81);
}

/* ---------- SEND ---------- */

void lora_send(uint8_t *data, uint8_t len)
{
    // DIO0 = TX DONE
    write_reg(0x40, 0x40);

    write_reg(0x0E, 0);
    write_reg(0x0D, 0);

    for(int i=0;i<len;i++)
        write_reg(0x00, data[i]);

    write_reg(0x22, len);

    // TX mode
    write_reg(0x01, 0x83);

    int timeout = 0;

    while(!gpio_get_level(PIN_DIO0))
    {
        vTaskDelay(pdMS_TO_TICKS(10));
        timeout++;

        if(timeout > 200)
        {
            printf("❌ TX TIMEOUT\n");
            break;
        }
    }

    printf("✅ TX DONE\n");

    // clear IRQ
    write_reg(0x12, 0xFF);

    // standby
    write_reg(0x01, 0x81);
}



/* ---------- RECEIVE ---------- */

int lora_receive(uint8_t *buf)
{
    write_reg(0x01, 0x85); // RX mode

    if(gpio_get_level(PIN_DIO0))
    {
        int len = read_reg(0x13);

        write_reg(0x0D, read_reg(0x10));

        for(int i=0;i<len;i++)
            buf[i] = read_reg(0x00);

        write_reg(0x12, 0xFF); // clear IRQ

        return len;
    }

    return 0;
}
void lora_set_rx_mode()
{
    write_reg(0x01, 0x85); // RX continuous
}