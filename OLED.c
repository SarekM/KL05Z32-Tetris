#include "MKL05Z4.h"
#include "spi.h"
#include "OLED.h"

#define RES (1<<10)
#define DC	(1<<11)
#define CS	(1<<5)


void oled_init(){
	
	SIM->SCGC5 |= SIM_SCGC5_PORTB_MASK;      // Wlaczenie portu B
	SIM->SCGC5 |= SIM_SCGC5_PORTA_MASK;      // Wlaczenie portu A
	PORTA->PCR[5] = PORT_PCR_MUX(1);
	PORTB->PCR[10] = PORT_PCR_MUX(1);	
	PORTB->PCR[11] = PORT_PCR_MUX(1);
	PTB->PDDR |= (1<<10)|(1<<11);	//rola jako wyjscia
	PTA->PDDR |= (1<<5);
	PTB->PSOR = RES|DC;	// HIGH
	PTA->PSOR = CS;	// HIGH
	
	//display reset
	PTB->PCOR = RES;
	for (volatile uint32_t i = 0; i < 10000; i++) { }
	PTB->PSOR = RES;
	for (volatile uint32_t i = 0; i < 10000; i++) { } 
	
	//set D/C pin low (command mode)
	PTB->PCOR = DC;
	
	PTA->PCOR = CS;	

	spi_slave_write(0xA8);//Set MUX ratio
	spi_slave_write(0x3F);
	spi_slave_write(0xD3);//Set display offset
	spi_slave_write(0x00);
	spi_slave_write(0x40);//set display start line
	spi_slave_write(0xA1);//set segment re-map
	spi_slave_write(0xC8);//set COM output scan direction
	spi_slave_write(0xDA);//SH1106 COM pad configuration
	spi_slave_write(0x12); // alternative COM mapping
	spi_slave_write(0x81);//Set contrast control
	spi_slave_write(0x7F);
	spi_slave_write(0xA4); // display GDDRAM contents
	spi_slave_write(0xA6);//set normal display
	spi_slave_write(0xD5);//set oscilator frequency
	spi_slave_write(0x80);
	spi_slave_write(0xAD);//SH1106 DC-DC control
	spi_slave_write(0x8B);//enable DC-DC converter
	spi_slave_write(0xAF);///display on
	
	PTA->PSOR = CS;
	

}

void oled_write(uint8_t* pxbuf){
    PTA->PCOR = CS;

    for (uint8_t page = 0; page < 8; page++) {
        PTB->PCOR = DC;                 // command mode
        spi_slave_write((uint8_t)(0xB0 | page)); // select page 0..7
        spi_slave_write(0x02);          // column offset for 128x64 glass on 132-column RAM
        spi_slave_write(0x10);          // column high nibble = 0

        PTB->PSOR = DC;                 // data mode
        for (uint8_t column = 0; column < 128; column++) {
            spi_slave_write(pxbuf[column+(128*page)]);      // all 8 pixels in this column on
						//spi_slave_write(0xFF);
        }
    }

    PTA->PSOR = CS;
}
