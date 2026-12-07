sbit LCD_RS at RD0_bit;
sbit LCD_EN at RD1_bit;
sbit LCD_D4 at RD2_bit;
sbit LCD_D5 at RD3_bit;
sbit LCD_D6 at RD4_bit;
sbit LCD_D7 at RD5_bit;

sbit LCD_RS_Direction at TRISD0_bit;
sbit LCD_EN_Direction at TRISD1_bit;
sbit LCD_D4_Direction at TRISD2_bit;
sbit LCD_D5_Direction at TRISD3_bit;
sbit LCD_D6_Direction at TRISD4_bit;
sbit LCD_D7_Direction at TRISD5_bit;

#define MAX_ATTEMPTS 3

#define BTN1 RB2_bit
#define BTN2 RB1_bit
#define BTN3 RB0_bit
#define BTN_RESET RB3_bit
#define ACCESS_LED RE0_bit

const unsigned char password[3] = {3, 1, 2};
const unsigned char seg[4] = {0x3F, 0x06, 0x5B, 0x4F};

unsigned char entry[3];
unsigned char count = 0;
unsigned char attempts = MAX_ATTEMPTS;
unsigned char state = 0;

void show_attempts() {
    PORTC = attempts;
    PORTA = (PORTA & 0x80) | seg[attempts];
}

void show_prompt() {
    unsigned char i;

    Lcd_Cmd(_LCD_CLEAR);
    Lcd_Out(1, 1, "Enter code:");

    for (i = 0; i < 3; i++) {
        if (i < count)
            Lcd_Chr(2, i + 1, '*');
        else
            Lcd_Chr(2, i + 1, '_');
    }

    Lcd_Out(2, 7, "Left:");
    Lcd_Chr(2, 12, '0' + attempts);
}

void system_reset() {
    attempts = MAX_ATTEMPTS;
    count = 0;
    state = 0;
    ACCESS_LED = 0;
    show_attempts();
    show_prompt();
}

unsigned char read_button() {
    if (!BTN1) {
        Delay_ms(30);
        if (!BTN1) {
            while (!BTN1);
            Delay_ms(30);
            return 1;
        }
    }
    if (!BTN2) {
        Delay_ms(30);
        if (!BTN2) {
            while (!BTN2);
            Delay_ms(30);
            return 2;
        }
    }
    if (!BTN3) {
        Delay_ms(30);
        if (!BTN3) {
            while (!BTN3);
            Delay_ms(30);
            return 3;
        }
    }
    return 0;
}

unsigned char check_code() {
    unsigned char i;

    for (i = 0; i < 3; i++) {
        if (entry[i] != password[i])
            return 0;
    }
    return 1;
}

void main() {
    unsigned char b;

    ANSEL = 0;
    ANSELH = 0;
    CM1CON0 = 0;
    CM2CON0 = 0;

    TRISA = 0x00;
    TRISB = 0x0F;
    TRISC = 0x00;
    TRISD = 0x00;
    TRISE0_bit = 0;

    OPTION_REG = OPTION_REG & 0x7F;
    WPUB = 0x0F;

    PORTA = 0;
    PORTC = 0;
    PORTD = 0;
    PORTE = 0;

    Lcd_Init();
    Lcd_Cmd(_LCD_CURSOR_OFF);
    system_reset();

    while (1) {
        if (!BTN_RESET) {
            Delay_ms(30);
            if (!BTN_RESET) {
                while (!BTN_RESET);
                Delay_ms(30);
                system_reset();
            }
        }

        if (state != 0)
            continue;

        b = read_button();
        if (b == 0)
            continue;

        entry[count] = b;
        count++;
        show_prompt();

        if (count == 3) {
            if (check_code()) {
                state = 1;
                ACCESS_LED = 1;
                Lcd_Cmd(_LCD_CLEAR);
                Lcd_Out(1, 1, "Access Granted");
            } else {
                attempts--;
                show_attempts();
                count = 0;
                Lcd_Cmd(_LCD_CLEAR);
                if (attempts == 0) {
                    state = 2;
                    Lcd_Out(1, 1, "System Locked");
                    Lcd_Out(2, 1, "Press Reset");
                } else {
                    Lcd_Out(1, 1, "Wrong Code");
                    Delay_ms(1000);
                    show_prompt();
                }
            }
        }
    }
}
