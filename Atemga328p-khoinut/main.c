#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

/* Khoi tao UART 9600 baud */
void UART_Init(void)
{
    UBRR0H = 0;
    UBRR0L = 103;

    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

/* Gui 1 ky tu UART */
void UART_SendChar(char data)
{
    while (!(UCSR0A & (1 << UDRE0)));

    UDR0 = data;
}

/* Doc trang thai nut: 1 = nha, 0 = nhan */
uint8_t Button_Read(void)
{
    return (PIND & (1 << PD2)) ? 1 : 0;
}

int main(void)
{
    /* PD2 la ngo vao nut */
    DDRD &= ~(1 << DDD2);

    /* Bat dien tro keo len noi */
    PORTD |= (1 << PORTD2);

    UART_Init();

    /* Cho ESP32 khoi dong */
    _delay_ms(10000);

    /* Bao dong ban dau OFF */
    UART_SendChar('0');

    uint8_t last_read = Button_Read();
    uint8_t stable_button = last_read;

    while (1)
    {
        uint8_t reading = Button_Read();

        /* Phat hien nut thay doi trang thai */
        if (reading != last_read)
        {
            last_read = reading;

            /* Chong doi nut */
            _delay_ms(30);

            reading = Button_Read();

            if (reading != stable_button)
            {
                stable_button = reading;

                if (stable_button == 0)
                {
                    /* Nut duoc nhan / NO dong */
                    UART_SendChar('1');
                }
                else
                {
                    /* Nut duoc nha / NO mo */
                    UART_SendChar('0');
                }
            }
        }
    }
}
