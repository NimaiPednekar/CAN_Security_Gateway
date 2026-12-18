#include <zephyr/drivers/gpio.h>
#include "button.h"

void button_isr(const struct device *port, struct gpio_callback *cb, gpio_port_pins_t pins){

}

int button_init(struct button *button){

    if(button == NULL){
        return -EINVAL;
    }

    if(!gpio_is_ready_dt(button->button_spec)){
        return -ENODEV;
    }

    int ret = gpio_pin_configure_dt(button->button_spec, GPIO_INPUT);

    if(ret < 0){
        return ret;
    }

    // 1. Init the gpio_callback structure

    // 2. install the button isr (add callback)

    // 3. configure the pin for interrupt (edge or level triggering)
}

