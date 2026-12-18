#ifndef BUTTON_H
#define BUTTON_H

struct button {
    const struct gpio_dt_spec *button_spec;
    struct gpio_callback button_cb;
    // user callback
    // user data
};

int button_init(struct button *button);

#endif