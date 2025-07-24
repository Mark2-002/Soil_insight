#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <stdio.h>
#include <zephyr/drivers/gpio.h>


#define ADS1115_ADDR 0x48
#define I2C0_NODE DT_NODELABEL(mysensor)
static const struct i2c_dt_spec i2c_dev = I2C_DT_SPEC_GET(I2C0_NODE);
const struct device *gpio_dev = DEVICE_DT_GET(DT_NODELABEL(gpio0));
uint16_t mfg_data[18];
int16_t ads1115_read_adc()
{
    uint8_t config[3] = {0x01, 0xC1, 0x83}; // Continuous, 8 SPS, ±0.512V
    uint8_t read_buf[2] = {0};
    uint8_t reg_pointer = 0x00;

    if (i2c_write(i2c_dev.bus, config, 3, ADS1115_ADDR) != 0)
    {
        printk("I2C write failed\n");
        return 0;
    }

    k_sleep(K_MSEC(125)); // 8 SPS = 125ms/conversion

    if (i2c_write_read(i2c_dev.bus, ADS1115_ADDR, &reg_pointer, 1, read_buf, 2) != 0)
    {
        printk("I2C read failed\n");
        return 0;
    }

    return (read_buf[0] << 8) | read_buf[1];
}
int main(void)
{
   
    if (!i2c_dev.bus)
    {
        printk("Failed to get I2C device\n");
        return;
    }
    while (1)
	{
        uint8_t led_Idx2 = 0;
        for (int led_Idx =22; led_Idx <30 ; led_Idx++)
		{
            if(led_Idx==26||led_Idx==27){
                continue;
            }
            gpio_pin_configure(gpio_dev,  led_Idx, GPIO_OUTPUT);
			gpio_pin_set(gpio_dev, led_Idx, 1);
			// gpio_pin_toggle(gpio_dev, 22);
			printk("\nLed %d is ON\n", led_Idx);
			uint32_t sum = 0;
            for (int i = 0; i < 10; i++)
            {
            sum += ads1115_read_adc();
            k_sleep(K_MSEC(125));
            }
            uint16_t adc_value = sum / 10;
            float voltage = (adc_value * 4.096) / 32768.0f;
            printk("ADC Value: %d, Voltage: %.3f V\n", adc_value, voltage);
			gpio_pin_set(gpio_dev, 0 + led_Idx, 0);
			printk("Led %d is OFF\n", led_Idx);
			// gpio_pin_clear(gpio_dev, led_Idx);
      
            voltage = voltage * 1000;
            mfg_data[led_Idx2] = (int)voltage / 100;
            mfg_data[led_Idx2 + 1] = (int)voltage / 10 % 10;
            mfg_data[led_Idx2 + 2] = (int)voltage % 10;
            led_Idx2 += 3;
        }
        printk("\nPktData:- ");
		
		for (int j = 0; j < 18; j++)
		{
			// printk(" %d", mfg_data[j]);
			printk(" %d", mfg_data[j]);
			printk("%d", mfg_data[j+1]);
			printk("%d", mfg_data[j+2]);
			j += 2;
		}
		printk("\n");
	}
	return 0;
}
