//
// Created by zimo-wu on 2026/12/20.
//
#include "bmi088.h"
#include "spi.h"
#include "gpio.h"

#define acc_port GPIOA
#define gyro_port GPIOA
#define acc_pin GPIO_PIN_5
#define gyro_pin GPIO_PIN_4

#define SPI_timeout 100

static uint8_t acc_read_reg(uint8_t reg)
{
uint8_t tx[3]={(uint8_t)reg|0x80,0,0};
    uint8_t rx[3]={0};
    HAL_GPIO_WritePin(acc_port, acc_pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi2, tx, rx, 3, SPI_timeout);
    HAL_GPIO_WritePin(acc_port, acc_pin, GPIO_PIN_SET);

    return rx[2];
}
static uint8_t gyro_read_reg(uint8_t reg) {
    uint8_t tx[2]={(uint8_t)reg|0x80,0};
    uint8_t rx[2]={0};
    HAL_GPIO_WritePin(gyro_port, gyro_pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(&hspi2,tx,rx, 2, SPI_timeout);
    HAL_GPIO_WritePin(gyro_port,gyro_pin,GPIO_PIN_SET);
    return rx[1];
}
uint8_t bmi088_acc_id(void) {
    (void) acc_read_reg(0x00);
    return acc_read_reg(0x00);
}
uint8_t bmi088_gyro_id(void) {
    return gyro_read_reg(0x00);
}
static void acc_write_reg(uint8_t reg, uint8_t val)
{
    uint8_t tx[2] = { reg, val };

    HAL_GPIO_WritePin(acc_port, acc_pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, tx, 2, SPI_timeout);
    HAL_GPIO_WritePin(acc_port, acc_pin, GPIO_PIN_SET);
}
void bmi088_acc_init(void) {
        (void)acc_read_reg(0x00);

        acc_write_reg(0x7C, 0x00);  //进入工作模式
        HAL_Delay(5);
        acc_write_reg(0x7D, 0x04);  //打开加速度计
        HAL_Delay(5);
        acc_write_reg(0x40, 0xA8);  //采样率100hz
        acc_write_reg(0x41, 0x00);  //加速度量程
        HAL_Delay(10);
}
int16_t bmi088_acc_axis(uint8_t lsb_reg) {
    uint8_t lo = acc_read_reg(lsb_reg);        //低字节
    uint8_t hi = acc_read_reg(lsb_reg + 1);    // 高字节（下一个地址）
    return (int16_t)((hi << 8) | lo);          //拼成 16 位
}

uint8_t bmi088_acc_reg(uint8_t reg)
{
    return acc_read_reg(reg);
}
static void gyro_write_reg(uint8_t reg, uint8_t val)
{
    uint8_t tx[2] = { reg, val };

    HAL_GPIO_WritePin(gyro_port, gyro_pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, tx, 2, SPI_timeout);
    HAL_GPIO_WritePin(gyro_port, gyro_pin, GPIO_PIN_SET);
}

void bmi088_gyro_init(void)
{
    gyro_write_reg(0x0F, 0x00);   /* ±2000 dps */
    gyro_write_reg(0x10, 0x02);   /*采样率加带宽消抖1000Hz, BW 116Hz */
    gyro_write_reg(0x11, 0x00);   /* 运行模式 normal mode */
    HAL_Delay(5);
}

int16_t bmi088_gyro_axis(uint8_t lsb_reg)
{
    uint8_t lo = gyro_read_reg(lsb_reg);
    uint8_t hi = gyro_read_reg(lsb_reg + 1);
    return (int16_t)((hi << 8) | lo);
}