#include "mbed.h"

#define SHT40_ADDR (0x44 << 1)

SPI spi(p5, p6, p7);  ///p6  from proto1 pcb  // mosi, miso, sclk
DigitalOut cs(p27);  // p8 removed passwordbecause of clash with g. display// this is cs , in display it is STB


void displayfloat(float num, char *buffer)
{
    sprintf(buffer, "%.2f", num);
}

void displaychar(unsigned int  mychar)
{
int counter;
unsigned int myint= 0x0;
 

    
    cs = 0;
    
    myint= (0xFA00 | (mychar));
    spi.write(myint);
    cs=1;
    for (counter=0;counter<1000;counter++);   //wait(.01);
    
    return;

}

void displayinitialize()
{
int counter;
    spi.format(16,3);
    spi.frequency(1000000);  // spi freq  10 KHz

 
 
////// DISPLAY1
    cs = 0;
    spi.write(0xF830);
    cs=1;
      for (counter=0;counter<1000;counter++);//wait(.01);
    
   
    cs = 0;
    spi.write(0xF80C); //0C
    cs=1;
      for (counter=0;counter<1000;counter++);// wait(.01);

return;
}

void displaychar_line2(unsigned int  mychar)
{
int counter1,counter2;
 
 unsigned int myint= 0x0; 
 
  
   cs = 0;
   spi.write(0xF80C);  //0C
   cs=1;
     for (counter1=0;counter1<1000;counter1++);// wait(.01);
     
   cs = 0;
    
    if (mychar == '*'){ mychar = '%'; } // added to make line2 * key work like %
    
    myint= (0xFA00 | (mychar));
    spi.write(myint);
    cs=1;
      for (counter2=0;counter2<1000;counter2++);// wait(.01);

return;
}

void displaygotofirstchar(int lineno )
{
int counter1,counter2; 
  if (lineno == 1)
  {
   cs = 0;
   spi.write(0xF880);
   cs=1;
     for (counter1=0;counter1<1000;counter1++);// wait(.01);
   cs  =1;   
  }
  else if (lineno==2)
  {
   cs = 0;
   spi.write(0xF8C0);
   cs=1;
     for (counter2=0;counter2<1000;counter2++); //wait(.01);
   cs  =1;   
  
  };

return;  
}

void writestringspi_line1(char *s)
{

char *mystr;
mystr = s;

while (*mystr)
{

displaychar(*mystr);


//pc.printf("%c",*mystr);

mystr = mystr+1;

}
return;
}

void writestringspi_line2(char *s)
{

char *mystr;
mystr = s;

while (*mystr)
{

displaychar(*mystr);


//pc.printf("%c",*mystr);

mystr = mystr+1;

}
return;
}


I2C i2c(p9, p10);  // SDA, SCL


bool sht40_read(float &temp_c, float &rh) {
    char cmd[1] = {0xFD}; //high precision mode (6.2-8.2ms)
    if (i2c.write(SHT40_ADDR, cmd, 1) != 0) return false;

    wait_us(10000);  //10ms wait

    char data[6];
    if (i2c.read(SHT40_ADDR, data, 6) != 0) return false;

    uint16_t t_raw  = ((uint16_t)data[0] << 8) | data[1];
    uint16_t rh_raw = ((uint16_t)data[3] << 8) | data[4];

    temp_c = -45.0f + 175.0f * ((float)t_raw  / 65535.0f);
    rh     =  -6.0f + 125.0f * ((float)rh_raw / 65535.0f);
    rh = (rh < 0) ? 0 : (rh > 100) ? 100 : rh;

    return true;
}

int main() {
    i2c.frequency(100000);
    displayinitialize();
    
   
    float temp, rh;
    char buffer[9];

    while (true) {
        
        if (sht40_read(temp, rh)) {
            printf("T=%.2fC  RH=%.2f%%\n", temp, rh);

            displaygotofirstchar(1);
            writestringspi_line1("T: ");
            displayfloat(temp, buffer);
            writestringspi_line1(buffer);
            writestringspi_line1("C");
            
            displaygotofirstchar(2);
            writestringspi_line2("H: ");
            displayfloat(rh, buffer);
            writestringspi_line2(buffer);
            writestringspi_line2("%");
            

        } else {
            printf("READ FAILED\n");
        }

        printf("---\n");
        wait_us(500000);
    }
}


