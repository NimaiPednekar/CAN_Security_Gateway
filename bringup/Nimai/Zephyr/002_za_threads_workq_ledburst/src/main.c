#include <zephyr/devicetree.h>
#include <stdio.h>
#include "main.h"
#include "led.h"
#include "button.h"

// check for alias
#if !DT_HAS_ALIAS(led0)
	#error "Missing devicetree alias led0, Add it under /aliases node"
#endif

// 1. Get the LED device from the devicetree using the led0 alias.
static const struct gpio_dt_spec led_spec = GPIO_DT_SPEC_GET(NODE_IDENT_LED0, gpios);
static const struct gpio_dt_spec button_spec = GPIO_DT_SPEC_GET(NODE_IDENT_BUTTON0, gpios);

static struct button usr_button;

int main(void){

	usr_button.button_spec = &button_spec;

	if(led_init(&led_spec) < 0){
		return 0;
	}

	if(button_init(&usr_button) < 0){
		return 0;
	}

	// 4. Loop forever: toggle the LED and sleep for 500 milliseconds.
	while(1){

		if(led_toggle(&led_spec) < 0){
			return 0;
		}

		// 5. Optionally print a message to the console each cycle.
		printf("\nLED_STATE: %s %s\n\r", led_get_label(), led_get_state() ? "ON" : "OFF");
		k_msleep(led_get_blink_period_ms());
	}

}