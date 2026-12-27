
#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

// UART 9600 baud
void UART_Init(void)
{
    UBRR0H = 0;
    UBRR0L = 103;

    UCSR0B = (1 << RXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

int main(void)
{
    uint8_t alarm = 0;
    uint8_t buzzer_state = 0;

    uint16_t led_time = 0;
    uint16_t buzzer_time = 0;

    // LED D7
    DDRD |= (1 << PD7);

    // Buzzer D8 (PB0)
    // Đặt LOW trước khi cấu hình OUTPUT
    PORTB &= ~(1 << PB0);
    DDRB |= (1 << DDB0);

    // Tắt LED và còi khi khởi động
    PORTD &= ~(1 << PD7);
    PORTB &= ~(1 << PB0);

    UART_Init();

    while (1)
    {
        // Nhận lệnh từ ESP32
        if (UCSR0A & (1 << RXC0))
        {
            char data = UDR0;

            if (data == '1')
                alarm = 1;

            else if (data == '0')
                alarm = 0;
        }

        if (alarm)
        {
            // LED nhấp nháy 2 Hz
            led_time++;

            if (led_time >= 250)
            {
                PORTD ^= (1 << PD7);
                led_time = 0;
            }

            // Buzzer: 150 ms kêu, 100 ms nghỉ
            buzzer_time++;

            if (buzzer_state == 0 && buzzer_time >= 1)
            {
                // HIGH: BẬT còi qua S8050
                PORTB |= (1 << PB0);

                buzzer_state = 1;
                buzzer_time = 0;
            }
            else if (buzzer_state == 1 && buzzer_time >= 150)
            {
                // LOW: TẮT còi qua S8050
                PORTB &= ~(1 << PB0);

                buzzer_state = 2;
                buzzer_time = 0;
            }
            else if (buzzer_state == 2 && buzzer_time >= 100)
            {
                buzzer_state = 0;
                buzzer_time = 0;
            }
        }
        else
        {
            // Tắt toàn bộ báo động
            PORTB &= ~(1 << PB0);
            PORTD &= ~(1 << PD7);

            buzzer_state = 0;
            led_time = 0;
            buzzer_time = 0;
        }

        _delay_ms(1);
    }
}
