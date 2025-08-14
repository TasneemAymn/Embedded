// Developed by Tass
// Light Intensity Control System using LDR and ADC
// This program reads light intensity and controls LEDs accordingly

#include <avr/io.h>
#include <util/delay.h>
#include "adc.h"
#include "Dio.h"
#include "Lcd_Driver.h"
#include "ldr_sensor.h"

#define D1 PD0
#define D2 PD1
#define D3 PD2

int main() {
	GPIO_INIT_PIN(PORT_D, D1, OUTPUT);
	GPIO_INIT_PIN(PORT_D, D2, OUTPUT);
	GPIO_INIT_PIN(PORT_D, D3, OUTPUT);
	
	LCD_INIT();
	ADC_Init(AVCC_REF);
	
	while (1) {
		// Read raw ADC value from LDR sensor
		uint16_t raw_adc = ADC_Read(ldr_channel);
		uint8_t light_percentage = (uint8_t)((raw_adc * 100UL) / 1023UL); // Convert to percentage
		
		LCD_CLEAR();
		LCD_SET_CURSOR(0, 0);
		
		if (light_percentage >= 90) {
			GPIO_WRITE_PIN(PORT_D, D1, LOW);
			GPIO_WRITE_PIN(PORT_D, D2, LOW);
			GPIO_WRITE_PIN(PORT_D, D3, LOW);
			LCD_WRITE_STRING("Sunny Room");
			} else if (light_percentage >= 60) {
			GPIO_WRITE_PIN(PORT_D, D1, HIGH);
			GPIO_WRITE_PIN(PORT_D, D2, LOW);
			GPIO_WRITE_PIN(PORT_D, D3, LOW);
			LCD_WRITE_STRING("Low Lights");
			} else if (light_percentage >= 40) {
			GPIO_WRITE_PIN(PORT_D, D1, HIGH);
			GPIO_WRITE_PIN(PORT_D, D2, HIGH);
			GPIO_WRITE_PIN(PORT_D, D3, LOW);
			LCD_WRITE_STRING("Normal Lights");
			} else {
			GPIO_WRITE_PIN(PORT_D, D1, HIGH);
			GPIO_WRITE_PIN(PORT_D, D2, HIGH);
			GPIO_WRITE_PIN(PORT_D, D3, HIGH);
			LCD_WRITE_STRING("Dark Room");
		}
		
		_delay_ms(500); // Delay to prevent flickering
	}
}
