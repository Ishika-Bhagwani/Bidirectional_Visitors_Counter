#include<reg51.h>

// P1 connected to LCD data pins
#define lcd P1

// pins P3.6 and P3.7 to rs and e pins of LCD display
sbit rs = P3^6;
sbit e  = P3^7;

// IR sensors connected to Port 2
sbit s1 = P2^0;
sbit s2 = P2^1;

// ASCII values for digits 0-9
int no[10] = {48,49,50,51,52,53,54,55,56,57};

// function declarations
void delay(int);
void cmd(unsigned char);
void display(unsigned char);
void init(void);
void view(int);
void string(char *);
int count = 0;


// delay function
void delay(int d)
{
    unsigned char i = 0;

    for(; d > 0; d--)
    {
        for(i = 250; i > 0; i--);
        for(i = 248; i > 0; i--);
    }
}


// command function
void cmd(unsigned char c)
{
    lcd = c;
    rs = 0;
    e = 1;
    delay(5);
    e = 0;
}


// display data to LCD
void display(unsigned char c)
{
    lcd = c;
    rs = 1;
    e = 1;
    delay(5);
    e = 0;
}


// display string
void string(char *p)
{
    while(*p)
    {
        display(*p++);
    }
}


// initialize LCD
void init(void)
{
    cmd(0x38);
    cmd(0x0C);
    cmd(0x01);
    cmd(0x80);
}


// display number
void view(int n)
{
    cmd(0xC6);
    display(no[(n/10)%10]);
    display(no[n%10]);
}


// main program
void main()
{
    init();

    string(" COEP ");
    cmd(0xC0);
    string(" Welcome ");
    delay(500);

    cmd(0x01);
    cmd(0x80);
    string("Visitor Counter");
    cmd(0xC6);

    view(count);

    while(1)
    {
        if(s1 == 0)
        {
            while(s2 == 0);

            if(count != 99)
                count = count + 1;

            while(s2 == 1);

            view(count);
        }

        else if(s2 == 0)
        {
            while(s1 == 0);

            if(count != 0)
                count = count - 1;

            while(s1 == 1);

            view(count);
        }
    }
}