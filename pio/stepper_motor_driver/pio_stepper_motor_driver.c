/**
 * Copyright (c) 2026 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/pio.h"
#include "stepper_motor_driver.pio.h"

// Generates STEP/DIR signals for a stepper motor driver (A4988, DRV8825,
// TMC2209, ...) and counts the steps output. The motor runs forwards, then
// backwards, and the position is printed while it moves.

// STEP on this GPIO, DIR is on STEP_PIN + 1
#ifndef STEP_PIN
#define STEP_PIN 2
#endif

#define STEP_RATE 1000.0f // steps per second

int main() {
    stdio_init_all();
    printf("PIO step/dir example\n");

    PIO pio;
    uint sm;
    uint offset;
    bool success = pio_claim_free_sm_and_add_program_for_gpio_range(&stepper_motor_driver_program, &pio, &sm, &offset, STEP_PIN, 2, true);
    hard_assert(success);

    stepper_motor_driver_program_init(pio, sm, offset, STEP_PIN);

    while (true) {
        stepper_motor_driver_start(pio, sm, offset, STEP_RATE, true);
        for (int i = 0; i < 10; i++) {
            sleep_ms(200);
            printf("forwards,  position %d\n", (int)stepper_motor_driver_get_stepcount(pio, sm));
        }

        stepper_motor_driver_set_speed(pio, sm, STEP_RATE, false);
        for (int i = 0; i < 10; i++) {
            sleep_ms(200);
            printf("backwards, position %d\n", (int)stepper_motor_driver_get_stepcount(pio, sm));
        }

        stepper_motor_driver_stop(pio, sm);
        printf("stopped,   position %d\n", (int)stepper_motor_driver_get_stepcount(pio, sm));
        sleep_ms(1000);
    }
}
