#include "MKL05Z4.h"
#include "spi.h"
#include "OLED.h"


uint8_t buf[128*64/8] = {255};

int main(void){

spi_init(SPI_MODE_0, 1000000,SPI_SIDE_MASTER);
oled_init();
oled_write(buf);
	

while(1) {
	for(uint16_t i = 0; i < 1024; i++){
	buf[i] = 255;
	oled_write(buf);
	}
	for(uint16_t i = 0; i < 1024; i++){
	buf[i] = 0;
	oled_write(buf);
	}

}
}
