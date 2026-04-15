# STM32 EXTI Interrupt (Register Level)

## Description
STM32F401 external interrupt example using registers.
Push button on PB1 triggers EXTI1 interrupt.
LED on PB0 toggles inside ISR.

## Pin Configuration
PB0 -> Output (LED)
PB1 -> Input (Pull-up, Button)

## Working
- PB1 stays HIGH (pull-up)
- Button press -> LOW
- Falling edge triggers EXTI1
- ISR toggles PB0

## Initialization
- Enable GPIOB clock
- Set PB0 as output
- Set PB1 as input with pull-up
- Enable SYSCFG clock
- Map EXTI1 to PB1
- Enable EXTI1 mask
- Set falling edge trigger
- Enable NVIC interrupt

## ISR Logic
EXTI1_IRQHandler():
    if PR1 set:
        toggle LED (PB0)
        clear PR1

## Output
Button press -> LED toggles

## Tools Used
- STM32F401
- Proteus
